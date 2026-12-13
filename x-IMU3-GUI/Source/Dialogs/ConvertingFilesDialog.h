#pragma once

#include "Dialog.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include "Ximu3.hpp"

class ConvertingFilesDialog : public Dialog, private juce::Timer {
public:
    ConvertingFilesDialog(std::unique_ptr<ximu3::FileConverter> fileConverter_, std::function<void(bool failed)> completeCallback_);

    void resized() override;

private:
    double progressBarValue = 0.0;
    juce::ProgressBar progressBar{progressBarValue};

    std::unique_ptr<ximu3::FileConverter> fileConverter;
    std::function<void(bool failed)> completeCallback;

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ConvertingFilesDialog)
};
