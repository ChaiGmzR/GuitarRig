cmake_minimum_required(VERSION 3.22)

project(GuitarRig VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE as subdirectory
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../JUCE ${CMAKE_CURRENT_BINARY_DIR}/JUCE)

# Create the audio plugin
juce_add_plugin(GuitarRig
    COMPANY_NAME "GuitarRigStudio"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE GrSt
    PLUGIN_CODE Grig
    FORMATS Standalone VST3 AU          # Standalone para uso directo con iRig
    PRODUCT_NAME "Guitar Rig Studio"
)

# Source files
target_sources(GuitarRig PRIVATE
    # DSP
    Source/DSP/NoiseGate.cpp
    Source/DSP/NoiseGate.h
    Source/DSP/Overdrive.cpp
    Source/DSP/Overdrive.h
    Source/DSP/Crunch.cpp
    Source/DSP/Crunch.h
    Source/DSP/Fuzz.cpp
    Source/DSP/Fuzz.h
    Source/DSP/Boost.cpp
    Source/DSP/Boost.h
    Source/DSP/SuperOverdrive.cpp
    Source/DSP/SuperOverdrive.h
    Source/DSP/DelayEffect.cpp
    Source/DSP/DelayEffect.h
    Source/DSP/ReverbEffect.cpp
    Source/DSP/ReverbEffect.h
    Source/DSP/AmpSimulator.cpp
    Source/DSP/AmpSimulator.h
    Source/DSP/CabSimulator.cpp
    Source/DSP/CabSimulator.h
    Source/DSP/Compressor.cpp
    Source/DSP/Compressor.h
    Source/DSP/Chorus.cpp
    Source/DSP/Chorus.h
    Source/DSP/Phaser.cpp
    Source/DSP/Phaser.h
    Source/DSP/EQ.cpp
    Source/DSP/EQ.h

    # UI
    Source/UI/PedalComponent.cpp
    Source/UI/PedalComponent.h
    Source/UI/KnobLookAndFeel.cpp
    Source/UI/KnobLookAndFeel.h
    Source/UI/AmpComponent.cpp
    Source/UI/AmpComponent.h
    Source/UI/PedalBoardComponent.cpp
    Source/UI/PedalBoardComponent.h
    Source/UI/SignalChainComponent.cpp
    Source/UI/SignalChainComponent.h
    Source/UI/HeaderComponent.cpp
    Source/UI/HeaderComponent.h

    # Core
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_definitions(GuitarRig PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(GuitarRig
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
