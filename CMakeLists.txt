cmake_minimum_required(VERSION 3.22)
project(444_1_hz VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(4441hz_dsp STATIC
    src/SynthEngine.cpp
    src/Presets.cpp
)

target_include_directories(4441hz_dsp PUBLIC src)

if (MSVC)
    target_compile_options(4441hz_dsp PRIVATE /W4)
else()
    target_compile_options(4441hz_dsp PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(4441hz_demo src/main.cpp)
target_link_libraries(4441hz_demo PRIVATE 4441hz_dsp)

option(BUILD_4441HZ_PLUGIN "Build the Windows VST3 and CLAP plugin" ON)

if (BUILD_4441HZ_PLUGIN)
    include(FetchContent)

    # Dependencies are fetched during the first configure on a Windows machine.
    # Pinning versions keeps the plugin reproducible for releases.
    set(JUCE_VERSION "8.0.8" CACHE STRING "JUCE version")
    FetchContent_Declare(juce
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        ${JUCE_VERSION}
        GIT_SHALLOW    TRUE
    )
    FetchContent_Declare(clap_juce_extensions
        GIT_REPOSITORY https://github.com/free-audio/clap-juce-extensions.git
        GIT_TAG        main
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(juce clap_juce_extensions)

 juce_add_plugin(4441hz
        COMPANY_NAME              "444.1 hz"
        BUNDLE_ID                 "com.4441hz.synth"
        PLUGIN_MANUFACTURER_CODE  HzHz
        PLUGIN_CODE               Hz41
        FORMATS                   VST3
        PRODUCT_NAME              "444.1 hz"
        IS_SYNTH                  TRUE
        NEEDS_MIDI_INPUT          TRUE
        NEEDS_MIDI_OUTPUT         FALSE
        COPY_PLUGIN_AFTER_BUILD   TRUE
        EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    )

    juce_generate_juce_header(4441hz)

target_compile_definitions(4441hz
    PUBLIC
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_sources(4441hz PRIVATE
    src/PluginProcessor.cpp
    src/PluginEditor.cpp
)
    target_link_libraries(4441hz PRIVATE
        4441hz_dsp
        juce::juce_audio_utils
        juce::juce_gui_extra
    )

    clap_juce_extensions_plugin(TARGET 4441hz
        CLAP_ID       "com.4441hz.synth"
        CLAP_FEATURES instrument synthesizer
    )
endif()

