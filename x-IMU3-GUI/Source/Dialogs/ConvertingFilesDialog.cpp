#include <BinaryData.h>
#include "ConvertingFilesDialog.h"

ConvertingFilesDialog::ConvertingFilesDialog(std::unique_ptr<ximu3::FileConverter> fileConverter_, std::function<void(bool failed)> completeCallback_)
    : Dialog(BinaryData::sd_card_svg, "Converting Files", "Cancel", ""),
      fileConverter(std::move(fileConverter_)),
      completeCallback(std::move(completeCallback_)) {
    addAndMakeVisible(progressBar);

    setSize(dialogWidth, calculateHeight(1));

    startTimerHz(10);
}

void ConvertingFilesDialog::resized() {
    Dialog::resized();

    progressBar.setBounds(getContentBounds().removeFromTop(UILayout::textComponentHeight));
}

void ConvertingFilesDialog::timerCallback() {
    const auto progress = fileConverter->getProgress();

    progressBarValue = (double) (progress.percentage / 100.0f);
    progressBar.setTextToDisplay(juce::String(juce::roundToInt(progress.percentage)) + "% (" + juce::File::descriptionOfSizeInBytes((juce::int64) progress.bytes_processed) + " of " + juce::File::descriptionOfSizeInBytes((juce::int64) progress.bytes_total) + ")");

    switch (progress.status) {
        case ximu3::XIMU3_FileConverterStatusInProgress:
            break;
        case ximu3::XIMU3_FileConverterStatusComplete:
            stopTimer();
            juce::Timer::callAfterDelay(1000, [&, self = SafePointer<juce::Component>(this)] {
                if (self == nullptr) {
                    return;
                }

                completeCallback(false);
            });
            break;
        case ximu3::XIMU3_FileConverterStatusFailed:
            stopTimer();
            completeCallback(true);
            break;
    }
}
