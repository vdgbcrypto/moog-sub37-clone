cmake_minimum_required(VERSION 3.22)
project(Sub37Clone VERSION 0.1.0)

set(JUCE_DIR "C:/JUCE" CACHE PATH "JUCE root")
add_subdirectory(${JUCE_DIR} ${CMAKE_BINARY_DIR}/juce_build)

juce_add_plugin(Sub37Clone
    COMPANY_NAME             "vdgbcrypto"
    PLUGIN_MANUFACTURER_CODE Vdgb
    PLUGIN_CODE              Sb37
    FORMATS                  VST3
    IS_SYNTH                 TRUE
    NEEDS_MIDI_INPUT         TRUE
    NEEDS_MIDI_OUTPUT        FALSE
    IS_MIDI_EFFECT          FALSE
    VST3_CATEGORIES          "Synth"
    COPY_PLUGIN_AFTER_BUILD  FALSE
)

target_sources(Sub37Clone PRIVATE
    Source/PluginProcessor.cpp Source/PluginProcessor.h
    Source/PluginEditor.cpp    Source/PluginEditor.h)

target_compile_definitions(Sub37Clone PRIVATE
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(Sub37Clone PRIVATE juce::juce_dsp juce::juce_audio_utils)

target_compile_options(Sub37Clone PRIVATE
    $<$<AND:$<CONFIG:Release>,$<CXX_COMPILER_ID:MSVC>>:/O2 /Oi /GL /fp:fast>
    $<$<AND:$<CONFIG:Release>,$<NOT:$<CXX_COMPILER_ID:MSVC>>>:-O3 -ffast-math>)

# Offline DSP verification harness (note-on -> RMS/peak decay)
add_executable(dsp_test dsp_test.cpp Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_include_directories(dsp_test PRIVATE Source)
target_compile_definitions(dsp_test PRIVATE
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(dsp_test PRIVATE juce::juce_dsp juce::juce_audio_utils
    juce::juce_audio_basics juce::juce_audio_processors juce::juce_core)
