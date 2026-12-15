#pragma once

#include "ApplicationSettings.h"
#include <juce_gui_basics/juce_gui_basics.h>

struct DataLoggerSettings {
    juce::File destination;
    juce::String name;
    std::uint32_t seconds = 0;

    void load();

    void save() const;

private:
    static juce::File getFile();
};
