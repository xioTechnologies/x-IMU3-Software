#include "CustomLookAndFeel.h"
#include "DataLoggerSettingsDialog.h"

DataLoggerSettingsDialog::DataLoggerSettingsDialog(const DataLoggerSettings &settings) : Dialog(BinaryData::settings_svg, "Data Logger Settings", "Start") {
    addAndMakeVisible(destinationLabel);
    addAndMakeVisible(destinationSelector);
    addAndMakeVisible(nameLabel);
    addAndMakeVisible(nameValue);
    addAndMakeVisible(timeLabel);
    addAndMakeVisible(timeValue);
    addAndMakeVisible(timeUnit);

    std::ignore = settings.destination.createDirectory();

    destinationSelector.setFiles({settings.destination});
    nameValue.setDefaultText("Logged Data " + juce::Time::getCurrentTime().formatted("%Y-%m-%d %H-%M-%S"));
    nameValue.setText(settings.name, false);

    for (const auto &unit: timeUnits) {
        timeUnit.addItem(unit.name, timeUnit.getNumItems() + 1);
    }

    timeUnit.setSelectedItemIndex(0, juce::dontSendNotification);
    if (settings.seconds != 0) {
        for (int index = 1; index < (int) timeUnits.size(); index++) {
            if ((settings.seconds % timeUnits[(size_t) index].seconds) == 0) {
                timeUnit.setSelectedItemIndex(index, juce::dontSendNotification);
                timeValue.setText(juce::String(settings.seconds / timeUnits[(size_t) index].seconds), false);
                break;
            }
        }
    }

    destinationSelector.onChange = nameValue.onTextChange = [&] {
        setOkButton(destinationSelector.isValid());
    };
    destinationSelector.onChange();

    timeUnit.onChange = [&] {
        timeValue.setEnabled(timeUnit.getSelectedItemIndex() > 0);
        timeValue.applyColourToAllText(timeUnit.getSelectedItemIndex() > 0 ? findColour(juce::TextEditor::textColourId) : juce::Colour());
    };
    timeUnit.onChange();

    setSize(600, calculateHeight(3));
}

void DataLoggerSettingsDialog::resized() {
    Dialog::resized();
    auto bounds = getContentBounds();

    auto destinationRow = bounds.removeFromTop(UILayout::textComponentHeight);
    destinationLabel.setBounds(destinationRow.removeFromLeft(columnWidth));
    destinationSelector.setBounds(destinationRow);

    bounds.removeFromTop(Dialog::margin);

    auto nameRow = bounds.removeFromTop(UILayout::textComponentHeight);
    nameLabel.setBounds(nameRow.removeFromLeft(columnWidth));
    nameValue.setBounds(nameRow.removeFromLeft(2 * columnWidth + margin));

    bounds.removeFromTop(Dialog::margin);

    auto secondsRow = bounds.removeFromTop(UILayout::textComponentHeight);
    timeLabel.setBounds(secondsRow.removeFromLeft(columnWidth));
    timeValue.setBounds(secondsRow.removeFromLeft(columnWidth));
    secondsRow.removeFromLeft(margin);
    timeUnit.setBounds(secondsRow.removeFromLeft(columnWidth));
}

DataLoggerSettings DataLoggerSettingsDialog::getSettings() const {
    DataLoggerSettings settings;
    settings.destination = destinationSelector.getFiles()[0];
    settings.name = nameValue.getText().trim();
    settings.seconds = static_cast<std::uint32_t>(timeValue.getText().getDoubleValue() * timeUnits[(size_t) timeUnit.getSelectedItemIndex()].seconds);
    settings.save();

    return settings;
}

juce::String DataLoggerSettingsDialog::getName() const {
    const auto name = nameValue.getText().trim();
    return name.isNotEmpty() ? name : nameValue.getTextToShowWhenEmpty();
}
