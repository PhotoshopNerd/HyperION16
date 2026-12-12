# =========================================================================
# HyperION16 — Consolidated Phase 1–5 CMake & Unit Test Harness Snippet
# Append or include() this from your root CMakeLists.txt
# =========================================================================

option(HYPERION16_BUILD_TESTS "Build HyperION16 Phase 5 unit & migration test harness" ON)

# Register all Phase 1-5 headers on the main HyperION16 target (for IDE indexing)
target_sources(HyperION16 PRIVATE
    # Phase 1
    Source/Synth/VoiceSaturation.h
    Source/Synth/SubNoiseRingMod.h
    Source/Synth/DualFilterRouter.h
    # Phase 2
    Source/Synth/ArpeggiatorEngine.h
    Source/Synth/PortamentoGlide.h
    Source/Synth/VoicePoolManager.h
    Source/Synth/SoftKnobBank.h
    # Phase 3
    Source/DSP/FX/PartEQCharacter.h
    Source/DSP/FX/FreqShifterEngine.h
    Source/DSP/FX/FilterDelayEngine.h
    Source/DSP/FX/VocoderEngine.h
    Source/DSP/FX/AtomizerEngine.h
    # Phase 4
    Source/Synth/SynthPart.h
    Source/Synth/MultiTimbralEngine.h
    Source/Synth/MultiPerformanceSerializer.h
    Source/UI/MultiMixerView.h
    # Phase 5
    Source/Synth/SIMDVoiceKernels.h
    Source/Synth/ControlRateModulator.h
)

# Ensure JUCE DSP module is linked (required for juce::dsp::SIMDRegister)
target_link_libraries(HyperION16 PRIVATE juce::juce_dsp)

if(HYPERION16_BUILD_TESTS)
    enable_testing()

    juce_add_console_app(HyperION16Tests
        PRODUCT_NAME "HyperION16Tests"
    )

    juce_generate_juce_header(HyperION16Tests)

    target_sources(HyperION16Tests PRIVATE
        Tests/HyperION16Phase5Tests.cpp
    )

    target_include_directories(HyperION16Tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/Source
    )

    target_link_libraries(HyperION16Tests PRIVATE
        juce::juce_core
        juce::juce_data_structures
        juce::juce_events
        juce::juce_audio_basics
        juce::juce_audio_processors
        juce::juce_dsp
    )

    target_compile_definitions(HyperION16Tests PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
    )

    add_test(NAME HyperION16_Phase5_Suite COMMAND HyperION16Tests)
endif()
