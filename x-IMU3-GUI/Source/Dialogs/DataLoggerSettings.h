#pragma once

#include "ApplicationSettings.h"
#include <juce_gui_basics/juce_gui_basics.h>

struct DataLoggerSettings {
    juce::File file = ApplicationSettings::getDirectory().getChildFile("Data Logger Settings.xml");

    juce::File destination = ApplicationSettings::getDirectory().getChildFile("Data Logger");
    juce::String name;
    std::uint32_t seconds = 0;

    void load();

    void save() const;
};
