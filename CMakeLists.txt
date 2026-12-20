cmake_minimum_required(VERSION 3.22)
project(HyperION16 VERSION 0.8.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(HYPERION16_BUILD_TESTS "Build the HyperION16 test suite" ON)
option(HYPERION16_ENABLE_ASAN "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(HYPERION16_ENABLE_TSAN "Enable ThreadSanitizer" OFF)

if(HYPERION16_ENABLE_ASAN AND HYPERION16_ENABLE_TSAN)
    message(FATAL_ERROR "HYPERION16_ENABLE_ASAN and HYPERION16_ENABLE_TSAN cannot be enabled together")
endif()

if((HYPERION16_ENABLE_ASAN OR HYPERION16_ENABLE_TSAN)
        AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    message(FATAL_ERROR "HyperION16 sanitizers require Clang or GCC")
endif()

add_library(HyperION16Sanitizers INTERFACE)
if(HYPERION16_ENABLE_ASAN)
    target_compile_options(HyperION16Sanitizers INTERFACE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
    target_link_options(HyperION16Sanitizers INTERFACE -fsanitize=address,undefined)
elseif(HYPERION16_ENABLE_TSAN)
    target_compile_options(HyperION16Sanitizers INTERFACE
        -fsanitize=thread
        -fno-omit-frame-pointer
    )
    target_link_options(HyperION16Sanitizers INTERFACE -fsanitize=thread)
endif()

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

# Shared header-only core library (UI Theme, LookAndFeel, Visualizers, DSP, FX, MIDI)
add_library(HyperION16Core INTERFACE)
target_include_directories(HyperION16Core INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/Shared"
)

juce_add_plugin(HyperION16
    COMPANY_NAME "Redtails Audio Lab"
    BUNDLE_ID "com.RedtailsAudioLab.HyperION16"
    PLUGIN_MANUFACTURER_CODE Rtal
    PLUGIN_CODE Hy16
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "HyperION16"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(HyperION16)

target_sources(HyperION16 PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/Synth/WavetableBank.cpp
    Source/Synth/RawWavLoader.cpp
    Source/Synth/PatchTranslator.cpp
    Source/Synth/PresetManager.cpp
    # Active synth headers used for IDE indexing.
    Source/Synth/VoiceSaturation.h
    Source/Synth/SubNoiseRingMod.h
    Source/Synth/DualFilterRouter.h
    Source/Synth/ArpeggiatorEngine.h
    Source/Synth/PortamentoGlide.h
    Source/Synth/VoicePoolManager.h
    Source/Synth/SoftKnobBank.h
    Source/DSP/FX/PartEQCharacter.h
    Source/DSP/FX/FreqShifterEngine.h
    Source/Synth/SynthPart.h
    Source/Synth/MultiTimbralEngine.h
    Source/Synth/MultiPerformanceSerializer.h
    Source/Synth/SIMDVoiceKernels.h
    Source/UI/MultiMixerView.h
    Source/UI/ArpeggiatorGridView.h
)

target_include_directories(HyperION16 PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Source"
)

target_compile_definitions(HyperION16
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_VST3_CAN_REPLACE_EFFECTS=0
        JUCE_VST3_EMULATE_MIDI_CC_WITH_PARAMETERS=0
)

target_link_libraries(HyperION16
    PRIVATE
        HyperION16Core
        HyperION16Sanitizers
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

if(NOT HYPERION16_ENABLE_ASAN AND NOT HYPERION16_ENABLE_TSAN)
    target_link_libraries(HyperION16 PUBLIC juce::juce_recommended_lto_flags)
endif()

if(HYPERION16_BUILD_TESTS)
    enable_testing()
    add_subdirectory(Tests)
endif()
