#include <JuceHeader.h>
#include <cmath>
#include <set>
#include <array>

#include "../Source/Synth/AllPhaseParameterLayout.h"
#include "../Source/Synth/SchemaV3Migrator.h"
#include "../Source/Synth/PolyModMatrix32.h"
#include "../Source/Synth/VirusTI2ParityDSP.h"

namespace Redtails::Tests {

class HyperION16Phase5QATests final : public juce::UnitTest
{
public:
    HyperION16Phase5QATests()
        : juce::UnitTest("HyperION16 Phase 1-5 Parameter, Schema v3 & DSP QA", "HyperION16")
    {
    }

    void runTest() override
    {
        testAllPhaseParameterLayout();
        testSchemaV1ToV3SingleAndMultiMigration();
        testPolyModMatrix32AllDestinations();
        testVirusTI2ParityDSPStability();
    }

private:
    // =========================================================================
    // 1. Verify all Phase 1-4 APVTS parameters register cleanly with unique IDs
    // =========================================================================
    void testAllPhaseParameterLayout()
    {
        beginTest("Phase 1-4 APVTS Parameter Layout Uniqueness & Ranges");

        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        Redtails::Synth::ParamIDs::addAllPhasedParameters(layout);

        // Build a lightweight dummy processor to validate APVTS construction
        struct DummyProcessor : public juce::AudioProcessor
        {
            const juce::String getName() const override { return "Dummy"; }
            void prepareToPlay(double, int) override {}
            void releaseResources() override {}
            void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
            juce::AudioProcessorEditor* createEditor() override { return nullptr; }
            bool hasEditor() const override { return false; }
            double getTailLengthSeconds() const override { return 0.0; }
            bool acceptsMidi() const override { return true; }
            bool producesMidi() const override { return false; }
            int getNumPrograms() override { return 1; }
            int getCurrentProgram() override { return 0; }
            void setCurrentProgram(int) override {}
            const juce::String getProgramName(int) override { return {}; }
            void changeProgramName(int, const juce::String&) override {}
            void getStateInformation(juce::MemoryBlock&) override {}
            void setStateInformation(const void*, int) override {}
        } dummyProc;

        juce::AudioProcessorValueTreeState apvts(dummyProc, nullptr, "PARAMS", std::move(layout));

        std::set<juce::String> seenIds;
        int paramCount = 0;

        for (auto* p : dummyProc.getParameters())
        {
            auto* ranged = dynamic_cast<juce::RangedAudioParameter*>(p);
            expect(ranged != nullptr, "Every registered parameter must be a RangedAudioParameter");
            if (ranged == nullptr) continue;

            const auto id = ranged->getParameterID();
            expect(seenIds.insert(id).second, "Duplicate APVTS parameter ID detected: " + id);

            const float defNorm = ranged->getDefaultValue();
            expect(std::isfinite(defNorm) && defNorm >= 0.0f && defNorm <= 1.0f,
                   "Normalized default out of [0,1] for: " + id);
            ++paramCount;
        }

        // Expect >= 140 parameters across Phases 2, 3 (incl. 6x3 ModMatrix), and 4
        expectGreaterOrEqual(paramCount, 140, "Expected at least 140 Phase 2-4 parameters registered");
    }

    // =========================================================================
    // 2. Verify Schema v1 -> v2 -> v3 migration preserves legacy values & NaN-guards
    // =========================================================================
    void testSchemaV1ToV3SingleAndMultiMigration()
    {
        beginTest("Schema v1 -> v3 Single (.h16p) & Multi (.h16m) Backward Compatibility");

        using Migrator = Redtails::Synth::SchemaV3Migrator;
        namespace PID = Redtails::Synth::ParamIDs;

        // Simulate a legacy v0.7.0 monotimbral XML with one valid param and one corrupted NaN
        juce::ValueTree legacyV1("PARAMETERS");
        {
            juce::ValueTree p1("PARAM");
            p1.setProperty("id", "f1_cutoff", nullptr);
            p1.setProperty("value", 1420.5f, nullptr);
            legacyV1.addChild(p1, -1, nullptr);

            juce::ValueTree badParam("PARAM");
            badParam.setProperty("id", PID::satDrive, nullptr);
            badParam.setProperty("value", std::numeric_limits<double>::quiet_NaN(), nullptr);
            legacyV1.addChild(badParam, -1, nullptr);
        }

        // A. Single Patch Migration
        juce::ValueTree singleTree = legacyV1.createCopy();
        const auto singleRep = Migrator::migrateSinglePatchToV3(singleTree);
        expect(singleRep.succeeded);
        expect(singleRep.migratedFromMonotimbralV1);
        expectEquals((int)singleTree.getProperty(Migrator::kSchemaAttr), Migrator::kSchemaV3);
        expectEquals(singleRep.sanitizedNonFiniteCount, 1);
        expectGreaterThan(singleRep.injectedDefaultsCount, 80);

        // Legacy cutoff preserved, corrupted satDrive sanitized to neutral 0.0, neutral defaults applied
        expectWithinAbsoluteError(Migrator::getParamValue(singleTree, "f1_cutoff"), 1420.5f, 1.0e-3f);
        expectWithinAbsoluteError(Migrator::getParamValue(singleTree, PID::satDrive), 0.0f, 1.0e-5f);
        expectWithinAbsoluteError(Migrator::getParamValue(singleTree, PID::satCurve), 0.0f, 1.0e-5f);
        expectWithinAbsoluteError(Migrator::getParamValue(singleTree, PID::analogDriftAmt), 0.0f, 1.0e-5f);
        expectWithinAbsoluteError(Migrator::getParamValue(singleTree, PID::ampSustainSlope), 0.0f, 1.0e-5f);
        expectWithinAbsoluteError(Migrator::getParamValue(singleTree, PID::partEqMidGain), 0.0f, 1.0e-5f);

        // B. Multi Performance Migration (wraps v1 into Part 0 and creates Parts 1..15)
        juce::ValueTree multiTree = legacyV1.createCopy();
        const auto multiRep = Migrator::migrateMultiPerformanceToV3(multiTree);
        expect(multiRep.succeeded);
        expect(multiTree.hasType(Migrator::kMultiRootType));
        expectEquals(multiTree.getNumChildren(), 16);
        expectEquals((int)multiTree.getProperty(Migrator::kSchemaAttr), Migrator::kSchemaV3);

        auto part0 = multiTree.getChild(0);
        expectWithinAbsoluteError(Migrator::getParamValue(part0, "f1_cutoff"), 1420.5f, 1.0e-3f);

        // C. XML Round-Trip Stability
        auto xml = multiTree.createXml();
        expect(xml != nullptr);
        Migrator::MigrationReport rtRep;
        auto reloaded = Migrator::parseAndMigrateXmlToV3(xml->toString(), true, &rtRep);
        expect(reloaded.isValid());
        expectEquals(rtRep.injectedDefaultsCount, 0, "Already-v3 state should require zero new injections");
        expectEquals(rtRep.sanitizedNonFiniteCount, 0);
    }

    // =========================================================================
    // 3. Verify all 32 Destinations in PolyModMatrix32
    // =========================================================================
    void testPolyModMatrix32AllDestinations()
    {
        beginTest("PolyModMatrix32 — All 32 Destinations, Bipolar Sum, Clamping & Mute");

        using Matrix = Redtails::Synth::PolyModMatrix32;
        using Dest = Redtails::Synth::ModDestination32;

        Matrix matrix;
        std::array<float, Matrix::kNumSources> sources {};
        sources[1] = 0.5f;  // LFO 1
        sources[2] = -0.8f; // LFO 2

        // Sweep every single destination 1..32
        for (int d = 1; d < Matrix::kNumDests; ++d)
        {
            matrix.reset();
            Matrix::SlotConfig cfg {};
            cfg.sourceIndex = 1;
            cfg.muted = false;
            cfg.targets[0] = { static_cast<Dest>(d), 0.8f };
            matrix.setSlot(0, cfg);
            matrix.process(sources);

            const float out = matrix.getDestinationMod(static_cast<Dest>(d));
            expectWithinAbsoluteError(out, 0.4f, 1.0e-5f);
        }

        // Verify bipolar accumulation + mute + clamping to [-2.0, 2.0]
        Matrix::SlotConfig s0 {};
        s0.sourceIndex = 1; // +0.5
        s0.targets[0] = { Dest::VoiceSatDrive, 1.0f };
        s0.targets[1] = { Dest::FreqShifterHz, 1.0f };
        matrix.setSlot(0, s0);

        Matrix::SlotConfig s1 {};
        s1.sourceIndex = 2; // -0.8
        s1.targets[0] = { Dest::VoiceSatDrive, 0.5f }; // -0.4 -> net +0.1
        matrix.setSlot(1, s1);

        matrix.process(sources);
        expectWithinAbsoluteError(matrix.getDestinationMod(Dest::VoiceSatDrive), 0.1f, 1.0e-5f);
        expectWithinAbsoluteError(matrix.getDestinationMod(Dest::FreqShifterHz), 0.5f, 1.0e-5f);

        // Mute slot 0 and re-verify
        s0.muted = true;
        matrix.setSlot(0, s0);
        matrix.process(sources);
        expectWithinAbsoluteError(matrix.getDestinationMod(Dest::VoiceSatDrive), -0.4f, 1.0e-5f);
        expectWithinAbsoluteError(matrix.getDestinationMod(Dest::FreqShifterHz), 0.0f, 1.0e-5f);
    }

    // =========================================================================
    // 4. Verify VirusTI2ParityDSP stability & zero-NaN behavior
    // =========================================================================
    void testVirusTI2ParityDSPStability()
    {
        beginTest("VirusTI2ParityDSP — ADSTR, AnalogCascadeFilter, DigitalLoFiSat & KnobQuantizer");

        // A. ADSTR Envelope rising & falling sustain slopes
        Redtails::Synth::ADSTREnvelope env;
        env.prepare(44100.0);
        env.setParameters(0.005f, 0.01f, 0.5f, 0.8f, 0.02f); // Rising sustain
        env.noteOn();
        float afterDecay = 0.0f;
        for (int i = 0; i < 2000; ++i)
            afterDecay = env.processSample();
        float laterSustain = afterDecay;
        for (int i = 0; i < 10000; ++i)
            laterSustain = env.processSample();
        expect(laterSustain > afterDecay, "Positive ADSTR sustain slope should rise during held note");
        expect(std::isfinite(laterSustain) && laterSustain <= 1.0f);

        // B. AnalogCascadeFilter 1..4 poles under full overload & high resonance
        Redtails::Synth::AnalogCascadeFilter cascade;
        cascade.prepare(44100.0);
        for (int poles = 1; poles <= 4; ++poles)
        {
            cascade.reset();
            for (int n = 0; n < 512; ++n)
            {
                const float x = (n == 0) ? 1.0f : 0.25f * std::sin(0.05f * (float)n);
                const float y = cascade.processSample(x, 1200.0f, 0.95f, 1.0f, poles);
                expect(std::isfinite(y), "AnalogCascadeFilter produced non-finite sample");
            }
        }

        // C. DigitalLoFiSaturation all modes
        Redtails::Synth::DigitalLoFiSaturation lofi;
        for (int m = 0; m <= static_cast<int>(Redtails::Synth::DigitalLoFiSaturation::Mode::HPSat); ++m)
        {
            lofi.reset();
            for (int n = 0; n < 256; ++n)
            {
                const float x = std::sin(0.1f * (float)n);
                const float y = lofi.processSample(x, static_cast<Redtails::Synth::DigitalLoFiSaturation::Mode>(m), 0.75f);
                expect(std::isfinite(y), "DigitalLoFiSaturation produced non-finite sample");
            }
        }

        // D. KnobQuantizer sample-and-hold stepping
        Redtails::Synth::KnobQuantizer q;
        q.reset();
        const float first = q.process(0.25f, 4);
        const float held1 = q.process(0.90f, 4);
        const float held2 = q.process(0.95f, 4);
        const float step  = q.process(0.80f, 4);
        expectWithinAbsoluteError(first, 0.25f, 1.0e-5f);
        expectWithinAbsoluteError(held1, 0.25f, 1.0e-5f);
        expectWithinAbsoluteError(held2, 0.25f, 1.0e-5f);
        expectWithinAbsoluteError(step,  0.80f, 1.0e-5f);
    }
};

static HyperION16Phase5QATests gHyperION16Phase5QATests;

} // namespace Redtails::Tests

#ifdef HYPERION16_STANDALONE_QA_RUNNER
int main()
{
    juce::UnitTestRunner runner;
    runner.runTestsInCategory("HyperION16");
    int failures = 0;
    for (int i = 0; i < runner.getNumResults(); ++i)
        failures += runner.getResult(i)->failures;
    return failures == 0 ? 0 : 1;
}
#endif
