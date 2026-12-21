#include <JuceHeader.h>
#include <cmath>
#include <array>
#include <iostream>

#include "../Source/Synth/SIMDVoiceKernels.h"
#include "../Source/Synth/ControlRateModulator.h"
#include "../Source/Synth/MultiPerformanceSerializer.h"

namespace Redtails::Tests {

// =========================================================================
// 1. Legacy v0.7.0 Monotimbral Preset Migration & .h16m Round-Trip Tests
// =========================================================================
class PresetMigrationTests final : public juce::UnitTest {
public:
    PresetMigrationTests() : juce::UnitTest("HyperION16 Preset Migration & .h16m Serializer") {}

    void runTest() override {
        beginTest("v0.7.0 Legacy Monotimbral XML auto-migrates into Part 1 (Omni)");
        {
            juce::ValueTree legacyPatch("HyperION16Patch");
            legacyPatch.setProperty("filter1Cutoff", 1420.5f, nullptr);
            legacyPatch.setProperty("unisonDetune", 0.37f, nullptr);

            Redtails::Synth::MultiTimbralEngine engine;
            // Enable another part beforehand to ensure migration cleanly disables Parts 2..16
            engine.getPart(3).routing.enabled = true;

            const bool ok = Redtails::Synth::MultiPerformanceSerializer::deserializeMultiOrMigrateLegacy(legacyPatch, engine);
            expect(ok, "Legacy migration should return true");
            expect(engine.getActiveEditPart() == 0, "Active edit part should default to Part 0");
            expect(engine.getPart(0).routing.enabled, "Part 0 should be enabled");
            expect(engine.getPart(0).routing.midiChannel == 0, "Part 0 should default to Omni (0) for backward compat");
            expect(engine.getPart(0).routing.outputBusIndex == 0, "Part 0 should route to Main Out 1/2");
            expectWithinAbsoluteError(
                static_cast<float>(engine.getPart(0).patchState.getProperty("filter1Cutoff", 0.0f)),
                1420.5f, 1.0e-3f);

            for (int p = 1; p < Redtails::Synth::MultiTimbralEngine::kNumParts; ++p)
                expect(!engine.getPart(p).routing.enabled, "Parts 2..16 must be disabled after v0.7.0 migration");
        }

        beginTest(".h16m 16-Part Multi Performance full XML round-trip");
        {
            Redtails::Synth::MultiTimbralEngine src;
            src.setActiveEditPart(2);

            auto& p2 = src.getPart(2);
            p2.routing.enabled = true;
            p2.routing.partName = "Virus Acid Lead";
            p2.routing.midiChannel = 3;
            p2.routing.lowKey = 36;
            p2.routing.highKey = 96;
            p2.routing.outputBusIndex = 4; // Out 9/10
            p2.routing.reverbSend = 0.42f;
            p2.updateArpeggiatorState([](auto& config, auto& arpeggiator) {
                config.mode = Redtails::Synth::ArpMode::UpDown;
                config.numSteps = 16;
                config.swing01 = 0.35f;
                arpeggiator.getStep(5).tie = true;
                arpeggiator.getStep(5).velocity = 121;
            });
            p2.softKnobs.getAssignment(0).customLabel = "Bite";
            p2.softKnobs.getAssignment(0).targetParamId = "satDrive";

            const auto tree = Redtails::Synth::MultiPerformanceSerializer::serializeMultiPerformance(src, "Live Set 01");
            auto xml = tree.createXml();
            expect(xml != nullptr, "XML creation must succeed");

            const auto restoredTree = juce::ValueTree::fromXml(*xml);
            Redtails::Synth::MultiTimbralEngine dst;
            expect(Redtails::Synth::MultiPerformanceSerializer::deserializeMultiOrMigrateLegacy(restoredTree, dst));

            expectEquals(dst.getActiveEditPart(), 2);
            const auto& r2 = dst.getPart(2);
            expect(r2.routing.enabled);
            expectEquals(r2.routing.partName, juce::String("Virus Acid Lead"));
            expectEquals(r2.routing.midiChannel, 3);
            expectEquals(r2.routing.lowKey, 36);
            expectEquals(r2.routing.highKey, 96);
            expectEquals(r2.routing.outputBusIndex, 4);
            expectWithinAbsoluteError(r2.routing.reverbSend, 0.42f, 1.0e-4f);
            const auto arpState = r2.getArpeggiatorStateSnapshot();
            expect(arpState.config.mode == Redtails::Synth::ArpMode::UpDown);
            expect(arpState.steps[5].tie);
            expectEquals(static_cast<int>(arpState.steps[5].velocity), 121);
            expectEquals(r2.softKnobs.getAssignment(0).customLabel, juce::String("Bite"));
            expectEquals(r2.softKnobs.getAssignment(0).targetParamId, juce::String("satDrive"));
        }
    }
};

// =========================================================================
// 2. SIMD Wavetable & SVF Filter Numerical Parity Tests
// =========================================================================
class SIMDKernelTests final : public juce::UnitTest {
public:
    SIMDKernelTests() : juce::UnitTest("HyperION16 SIMD Wavetable & SVF Parity") {}

    void runTest() override {
        using Kernel = Redtails::Synth::SIMDWavetableKernel;
        using Vec = Kernel::Vec;
        constexpr size_t kLanes = Kernel::kLanes;

        beginTest("SIMD Wavetable matches analytical sine wave");
        {
            std::array<float, Kernel::kTableSize + 4> sineTable {};
            for (int i = 0; i < Kernel::kTableSize + 4; ++i) {
                sineTable[i] = std::sin(6.28318530718f * static_cast<float>(i % Kernel::kTableSize)
                                        / static_cast<float>(Kernel::kTableSize));
            }

            alignas(32) float initPhases[kLanes];
            alignas(32) float incs[kLanes];
            for (size_t l = 0; l < kLanes; ++l) {
                initPhases[l] = 0.1f * static_cast<float>(l);
                incs[l] = 440.0f / 48000.0f;
            }

            Vec phases = Vec::fromRawArray(initPhases);
            const Vec incVec = Vec::fromRawArray(incs);

            for (int n = 0; n < 256; ++n) {
                const Vec out = Kernel::renderCubicLanes(sineTable.data(), phases, incVec);
                alignas(32) float outArr[kLanes];
                out.copyToRawArray(outArr);

                for (size_t l = 0; l < kLanes; ++l) {
                    const float expected = std::sin(6.28318530718f * (initPhases[l] + static_cast<float>(n) * incs[l]));
                    expectWithinAbsoluteError(outArr[l], expected, 1.0e-3f);
                }
            }
        }

        beginTest("SIMD SVF Filter Bank stability & LP attenuation");
        {
            Redtails::Synth::SIMDSVFFilterBank svf;
            svf.prepare(48000.0);

            std::array<float, kLanes> cutoffs {};
            std::array<float, kLanes> res {};
            cutoffs.fill(500.0f);
            res.fill(0.2f);
            svf.setCoefficients(cutoffs, res);

            float maxOut = 0.0f;
            for (int n = 0; n < 512; ++n) {
                // Feed Nyquist alternating +1/-1 impulse train; 500 Hz LP must strongly attenuate it
                const float nyquist = (n % 2 == 0) ? 1.0f : -1.0f;
                const Vec y = svf.processSample(Vec::expand(nyquist),
                                                Redtails::Synth::SIMDSVFFilterBank::Mode::LowPass, 1.0f);
                alignas(32) float yArr[kLanes];
                y.copyToRawArray(yArr);
                for (size_t l = 0; l < kLanes; ++l) {
                    expect(std::isfinite(yArr[l]), "SVF output must remain finite");
                    if (n > 64) maxOut = std::max(maxOut, std::abs(yArr[l]));
                }
            }
            expect(maxOut < 0.05f, "500 Hz LP filter should heavily attenuate Nyquist signal");
        }
    }
};

// =========================================================================
// 3. 32-Sample Control-Rate Decimation Ramp Tests
// =========================================================================
class ControlRateDecimationTests final : public juce::UnitTest {
public:
    ControlRateDecimationTests() : juce::UnitTest("HyperION16 32-Sample Control-Rate Decimation") {}

    void runTest() override {
        beginTest("Arbitrary non-multiple block sizes split cleanly and interpolate without zippering");
        {
            Redtails::Synth::ControlRateModulator mod;
            Redtails::Synth::ControlRateTargets init {};
            init.cutoff1Hz = 200.0f;
            mod.reset(init);

            int totalSamplesProcessed = 0;
            int controlTicks = 0;
            float lastCutoff = 200.0f;

            // Test odd block size (77 = 32 + 32 + 13)
            constexpr int kBlockLen = 77;
            Redtails::Synth::ControlRateModulator::processSubBlocks(
                kBlockLen,
                [&](int offset, int chunk) {
                    ++controlTicks;
                    Redtails::Synth::ControlRateTargets next = mod.getCurrent();
                    next.cutoff1Hz = 200.0f + 10.0f * static_cast<float>(offset + chunk);
                    mod.setNextSubBlockTarget(next, chunk);
                },
                [&](int /*offset*/, int chunk) {
                    for (int i = 0; i < chunk; ++i) {
                        const auto& t = mod.advanceSample();
                        expect(t.cutoff1Hz >= lastCutoff - 1.0e-4f, "Ramp must be monotonically increasing");
                        lastCutoff = t.cutoff1Hz;
                        ++totalSamplesProcessed;
                    }
                });

            expectEquals(controlTicks, 3);
            expectEquals(totalSamplesProcessed, kBlockLen);
            expectWithinAbsoluteError(lastCutoff, 200.0f + 10.0f * kBlockLen, 1.0e-2f);
        }
    }
};

class MultiTimbralRoutingTests final : public juce::UnitTest {
public:
    MultiTimbralRoutingTests() : juce::UnitTest("HyperION16 Multi-Timbral Routing") {}

    void runTest() override {
        beginTest("Muted solo parts do not solo the performance");
        {
            Redtails::Synth::MultiTimbralEngine engine;
            auto& part = engine.getPart(0);
            part.routing.solo = true;
            part.routing.muted = true;
            part.syncRoutingToAudio();
            expect(!engine.isAnyPartSoloed());

            part.routing.muted = false;
            part.syncRoutingToAudio();
            expect(engine.isAnyPartSoloed());
        }
    }
};

class ArpeggiatorModeTests final : public juce::UnitTest {
public:
    ArpeggiatorModeTests() : juce::UnitTest("HyperION16 Canonical Arpeggiator Modes") {}

    void runTest() override {
        beginTest("Legacy parameter modes retain their meanings with extensions");
        expectEquals(static_cast<int>(Redtails::Synth::ArpMode::AsPlayed), 6);
        expectEquals(static_cast<int>(Redtails::Synth::ArpMode::DownUp), 7);
        expectEquals(static_cast<int>(Redtails::Synth::ArpMode::Converge), 8);
        expectEquals(static_cast<int>(Redtails::Synth::ArpMode::Diverge), 9);
        {
            int legacyMode = 0;
            int extensionMode = 0;
            Redtails::Synth::mapCanonicalArpModeToParameters(4, legacyMode, extensionMode);
            expectEquals(legacyMode, 6);
            expectEquals(extensionMode, 1);
            Redtails::Synth::mapCanonicalArpModeToParameters(8, legacyMode, extensionMode);
            expectEquals(legacyMode, 6);
            expectEquals(extensionMode, 3);
        }

        beginTest("Factory patterns retain As Played behavior");
        {
            Redtails::Synth::ArpeggiatorEngine arp;
            Redtails::Synth::ArpConfig config;
            arp.loadFactoryPattern(3, config);
            expect(config.mode == Redtails::Synth::ArpMode::AsPlayed);
            arp.loadFactoryPattern(21, config);
            expect(config.mode == Redtails::Synth::ArpMode::AsPlayed);
        }

        beginTest("Root state version 2 canonical modes migrate once");
        {
            juce::ValueTree state("PARAMETERS");
            state.setProperty("stateFormatVersion", 2, nullptr);
            juce::ValueTree arpMode("PARAM");
            arpMode.setProperty("id", "arpMode", nullptr);
            arpMode.setProperty("value", 4, nullptr);
            state.appendChild(arpMode, nullptr);

            Redtails::Synth::migrateArpModeParameterState(state);
            expectWithinAbsoluteError(static_cast<float>(arpMode.getProperty("value")), 6.0f, 1.0e-6f);
            auto extension = state.getChild(1);
            expectWithinAbsoluteError(static_cast<float>(extension.getProperty("value")), 1.0f, 1.0e-6f);
            Redtails::Synth::migrateArpModeParameterState(state);
            expectWithinAbsoluteError(static_cast<float>(arpMode.getProperty("value")), 6.0f, 1.0e-6f);
            expectWithinAbsoluteError(static_cast<float>(extension.getProperty("value")), 1.0f, 1.0e-6f);
        }

        beginTest("Unversioned legacy mode 6 remains As Played");
        {
            juce::ValueTree state("PARAMETERS");
            juce::ValueTree arpMode("PARAM");
            arpMode.setProperty("id", "arpMode", nullptr);
            arpMode.setProperty("value", 6, nullptr);
            state.appendChild(arpMode, nullptr);

            Redtails::Synth::migrateArpModeParameterState(state);
            expectWithinAbsoluteError(static_cast<float>(arpMode.getProperty("value")), 6.0f, 1.0e-6f);
            const auto extension = state.getChild(1);
            expectWithinAbsoluteError(static_cast<float>(extension.getProperty("value")), 0.0f, 1.0e-6f);
        }

        beginTest("Arpeggiator emits the first note at the incoming MIDI sample offset");
        {
            Redtails::Synth::ArpeggiatorEngine arp;
            arp.prepare(48000.0, 64);
            Redtails::Synth::ArpConfig config;
            config.mode = Redtails::Synth::ArpMode::Up;

            juce::MidiBuffer midi;
            midi.addEvent(juce::MidiMessage::noteOn(1, 60, static_cast<juce::uint8>(100)), 7);
            arp.processBlock(midi, 32, config, 120.0, true);

            bool foundNoteOnAtInputOffset = false;
            for (const auto event : midi) {
                if (event.getMessage().isNoteOn() && event.samplePosition == 7)
                    foundNoteOnAtInputOffset = true;
            }
            expect(foundNoteOnAtInputOffset);
        }

        beginTest("Schema-v2 multi parts migrate their legacy mode indices");
        {
            Redtails::Synth::MultiTimbralEngine engine;
            auto legacyPart = Redtails::Synth::MultiPerformanceSerializer::serializePart(
                engine.getPart(0));
            legacyPart.setProperty("schemaVersion", 2, nullptr);
            auto arpTree = legacyPart.getChildWithName("Arpeggiator");
            arpTree.setProperty("mode", 6, nullptr);
            juce::ValueTree parameterTree("PARAMETERS");
            juce::ValueTree arpModeParameter("PARAM");
            arpModeParameter.setProperty("id", "arpMode", nullptr);
            arpModeParameter.setProperty("value", 6.0f, nullptr);
            parameterTree.appendChild(arpModeParameter, nullptr);
            legacyPart.appendChild(parameterTree, nullptr);

            Redtails::Synth::SynthPart restored;
            Redtails::Synth::MultiPerformanceSerializer::deserializePart(legacyPart, restored);
            const auto arpState = restored.getArpeggiatorStateSnapshot();
            expect(arpState.config.mode == Redtails::Synth::ArpMode::AsPlayed);
            const auto migratedArpMode = restored.patchState.getChild(0);
            expectWithinAbsoluteError(static_cast<float>(migratedArpMode.getProperty("value")), 6.0f, 1.0e-6f);
            const auto migratedExtension = restored.patchState.getChild(1);
            expect(migratedExtension.getProperty("id").toString() == "arpModeExtended");
            expectWithinAbsoluteError(static_cast<float>(migratedExtension.getProperty("value")), 0.0f, 1.0e-6f);
        }

        beginTest("Schema-v3 canonical multi parts migrate to extended parameters");
        {
            Redtails::Synth::MultiTimbralEngine engine;
            auto canonicalPart = Redtails::Synth::MultiPerformanceSerializer::serializePart(
                engine.getPart(0));
            canonicalPart.setProperty("schemaVersion", 3, nullptr);
            auto arpTree = canonicalPart.getChildWithName("Arpeggiator");
            arpTree.setProperty("mode", 4, nullptr);
            juce::ValueTree parameterTree("PARAMETERS");
            parameterTree.setProperty("stateFormatVersion", 2, nullptr);
            juce::ValueTree arpModeParameter("PARAM");
            arpModeParameter.setProperty("id", "arpMode", nullptr);
            arpModeParameter.setProperty("value", 4.0f, nullptr);
            parameterTree.appendChild(arpModeParameter, nullptr);
            canonicalPart.appendChild(parameterTree, nullptr);

            Redtails::Synth::SynthPart restored;
            Redtails::Synth::MultiPerformanceSerializer::deserializePart(canonicalPart, restored);
            const auto arpState = restored.getArpeggiatorStateSnapshot();
            expect(arpState.config.mode == Redtails::Synth::ArpMode::DownUp);
            const auto migratedArpMode = restored.patchState.getChild(0);
            expectWithinAbsoluteError(static_cast<float>(migratedArpMode.getProperty("value")), 6.0f, 1.0e-6f);
            const auto migratedExtension = restored.patchState.getChild(1);
            expectWithinAbsoluteError(static_cast<float>(migratedExtension.getProperty("value")), 1.0f, 1.0e-6f);
        }
    }
};

class SynthPartPassthroughNoteTests final : public juce::UnitTest {
public:
    SynthPartPassthroughNoteTests() : juce::UnitTest("HyperION16 Arpeggiator Passthrough Note Ownership") {}

    void runTest() override {
        beginTest("Note-off reaches voices when arp is enabled after a direct note-on");
        {
            Redtails::Synth::SynthPart part;
            part.initialise(0);
            part.prepare(48000.0, 64);
            part.routing.midiChannel = 0;
            part.syncRoutingToAudio();

            juce::MidiBuffer noteOn;
            noteOn.addEvent(juce::MidiMessage::noteOn(1, 60, static_cast<juce::uint8>(100)), 2);
            part.preparePartMidi(noteOn, 64, 120.0, true);

            part.updateArpeggiatorState([](auto& config, auto&) {
                config.mode = Redtails::Synth::ArpMode::Up;
            });
            juce::MidiBuffer noteOff;
            noteOff.addEvent(juce::MidiMessage::noteOff(1, 60), 11);
            part.preparePartMidi(noteOff, 64, 120.0, true);

            bool foundNoteOff = false;
            for (const auto event : part.getMidiBuffer()) {
                if (event.getMessage().isNoteOff()
                    && event.getMessage().getNoteNumber() == 60
                    && event.samplePosition == 11)
                    foundNoteOff = true;
            }
            expect(foundNoteOff);
        }

        beginTest("Disabling a part clears direct-note ownership before it is re-enabled");
        {
            Redtails::Synth::SynthPart part;
            part.initialise(0);
            part.prepare(48000.0, 64);
            part.routing.midiChannel = 0;
            part.syncRoutingToAudio();

            juce::MidiBuffer oldNoteOn;
            oldNoteOn.addEvent(juce::MidiMessage::noteOn(1, 60, static_cast<juce::uint8>(100)), 0);
            part.preparePartMidi(oldNoteOn, 64, 120.0, true);

            part.routing.enabled = false;
            part.syncRoutingToAudio();
            juce::MidiBuffer empty;
            part.preparePartMidi(empty, 64, 120.0, true);

            part.routing.enabled = true;
            part.syncRoutingToAudio();
            part.updateArpeggiatorState([](auto& config, auto&) {
                config.mode = Redtails::Synth::ArpMode::Up;
            });
            juce::MidiBuffer newNoteOn;
            newNoteOn.addEvent(juce::MidiMessage::noteOn(1, 60, static_cast<juce::uint8>(100)), 0);
            part.preparePartMidi(newNoteOn, 64, 120.0, true);

            juce::MidiBuffer newNoteOff;
            newNoteOff.addEvent(juce::MidiMessage::noteOff(1, 60), 3);
            part.preparePartMidi(newNoteOff, 64, 120.0, true);

            bool foundArpNoteOff = false;
            for (const auto event : part.getMidiBuffer()) {
                if (event.getMessage().isNoteOff()
                    && event.getMessage().getNoteNumber() == 60)
                    foundArpNoteOff = true;
            }
            expect(foundArpNoteOff);
        }
    }
};

static PresetMigrationTests presetMigrationTests;
static SIMDKernelTests simdKernelTests;
static ControlRateDecimationTests controlRateDecimationTests;
static MultiTimbralRoutingTests multiTimbralRoutingTests;
static ArpeggiatorModeTests arpeggiatorModeTests;
static SynthPartPassthroughNoteTests synthPartPassthroughNoteTests;

} // namespace Redtails::Tests

int main() {
    juce::ScopedJuceInitialiser_GUI juceInit;
    juce::UnitTestRunner runner;
    runner.setAssertOnFailure(false);
    runner.runAllTests();

    int totalFailures = 0;
    for (int i = 0; i < runner.getNumResults(); ++i) {
        if (const auto* r = runner.getResult(i))
            totalFailures += r->failures;
    }
    return (totalFailures == 0) ? 0 : 1;
}
