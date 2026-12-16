# HyperION16 DAW Recall Fix Summary

## Included Files
- `Source/PluginProcessor.cpp`
- `Source/Synth/MultiPerformanceSerializer.h`

## Required One-Line Addition in `Source/PluginProcessor.h`
Add the following member to `HyperION16AudioProcessor` (next to `currentProgramIndex`):

```cpp
std::atomic<double> lastStateRestoreTimeMs { -10000.0 };
```

## What Was Fixed
1. **Multi ValueTree Tag Mismatch (`PluginProcessor.cpp`):** `setStateInformation()` and `loadMultiPerformanceFile()` now look for `"HyperION16Multi"` (matching `serializeMultiPerformance()`), with `"HyperION16MultiPerformance"` as a fallback.
2. **Part Patch ValueTree Tag Mismatch (`MultiPerformanceSerializer.h`):** `deserializePart()` now reads `"PARAMETERS"` (the APVTS root type), with `"HyperION16Patch"` as a fallback.
3. **DAW `setCurrentProgram()` Overwrite Guard (`PluginProcessor.cpp`):** `setCurrentProgram()` ignores redundant program-index calls and any host call within 2 seconds of `setStateInformation()` so DAWs can no longer wipe recalled patches with Factory Preset #0.
4. **Audio-Thread Routing & APVTS Sync (`PluginProcessor.cpp`, `MultiPerformanceSerializer.h`):** Added `syncActivePartFromProcessorState()` and `multiEngine.syncAllRoutingToAudio()` after state deserialization so restored part routing and parameters take effect immediately.
