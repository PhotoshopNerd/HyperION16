cmake_minimum_required(VERSION 3.22)
project(HyperION16 VERSION 0.6.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

target_compile_options(HyperION16 PRIVATE
    $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<CONFIG:Release>>:/O2 /Oi /Ot /fp:fast>
    $<$<AND:$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>,$<CONFIG:Release>>:-O3 -fno-math-errno -fno-trapping-math -fno-signed-zeros -freciprocal-math>
)
