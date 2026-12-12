# HyperION16 — Phase 5 Optimization, Migration & Release QA Guide

## Included Files
Extract `Source/` and `Tests/` into the root of your `HyperION16` repository:
- `Source/Synth/SIMDVoiceKernels.h` — `juce::dsp::SIMDRegister<float>` parallel wavetable cubic interpolation (`SIMDWavetableKernel`) and parallel TPT SVF filter bank (`SIMDSVFFilterBank`) processing 4 lanes (SSE2/NEON) or 8 lanes (AVX) per instruction.
- `Source/Synth/ControlRateModulator.h` — 32-sample control-rate modulation decimation (`ControlRateModulator::processSubBlocks`) with zipper-free linear per-sample parameter ramps while preserving sample-accurate audio-rate `PolyModMatrix`.
- `Tests/HyperION16Phase5Tests.cpp` — Automated JUCE UnitTest suite validating v0.7.0 preset migration, `.h16m` multi-performance XML round-trip, SIMD wavetable/SVF numerical parity, and 32-sample decimation.
- `Tests/CMakeLists.txt` — Consolidated CMake snippet registering all Phase 1–5 headers, linking `juce::juce_dsp`, and enabling `ctest`.

## 1. Enable in Root `CMakeLists.txt`
Add a single line at the bottom of your root `CMakeLists.txt`:
```cmake
include(Tests/CMakeLists.txt)
```

## 2. Build & Run the Automated Test Suite
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DHYPERION16_BUILD_TESTS=ON
cmake --build build --target HyperION16Tests --config Release
ctest --test-dir build --output-on-failure -C Release
```

## 3. Using 32-Sample Control-Rate Decimation in `HyperION16Voice`
Wrap your voice's `renderNextBlock(...)` inner loop with `ControlRateModulator::processSubBlocks`:
```cpp
Redtails::Synth::ControlRateModulator::processSubBlocks(
    numSamples,
    [&](int /*offset*/, int chunk) {
        // Evaluate slow LFOs, envelopes, Soft Knobs, and Arp Step Mod once every 32 samples
        auto nextTargets = evaluateSlowModMatrix();
        controlMod.setNextSubBlockTarget(nextTargets, chunk);
    },
    [&](int offset, int chunk) {
        for (int i = 0; i < chunk; ++i) {
            const auto& targets = controlMod.advanceSample();
            // Audio-rate PolyModMatrix + SIMD wavetable + ZDF filter remain sample-accurate
            renderSingleSample(offset + i, targets);
        }
    });
```
