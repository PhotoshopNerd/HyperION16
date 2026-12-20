juce_add_console_app(HyperION16Tests
    PRODUCT_NAME "HyperION16Tests"
)

juce_generate_juce_header(HyperION16Tests)

target_sources(HyperION16Tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/HyperION16Phase5Tests.cpp"
)

target_include_directories(HyperION16Tests PRIVATE
    "${PROJECT_SOURCE_DIR}/Source"
)

target_link_libraries(HyperION16Tests PRIVATE
    HyperION16Core
    HyperION16Sanitizers
    juce::juce_audio_formats
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)

if(NOT HYPERION16_ENABLE_ASAN AND NOT HYPERION16_ENABLE_TSAN)
    target_link_libraries(HyperION16Tests PRIVATE juce::juce_recommended_lto_flags)
endif()

target_compile_definitions(HyperION16Tests PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
)

add_test(NAME HyperION16_Phase5_Suite COMMAND HyperION16Tests)
set_tests_properties(HyperION16_Phase5_Suite PROPERTIES
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
