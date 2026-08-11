#include "CustomLookAndFeel.h"
#include "DataLoggerSettingsDialog.h"

DataLoggerSettingsDialog::DataLoggerSettingsDialog() : Dialog(BinaryData::settings_svg, "Data Logger Settings", "Start", "Cancel", &defaultsButton, iconButtonWidth) {
    addAndMakeVisible(destinationLabel);
    addAndMakeVisible(destinationSelector);
    addAndMakeVisible(nameLabel);
    addAndMakeVisible(nameValue);
    addAndMakeVisible(timeLabel);
    addAndMakeVisible(timeValue);
    addAndMakeVisible(timeUnit);
    addAndMakeVisible(defaultsButton);

    nameValue.setDefaultText("Log " + juce::Time::getCurrentTime().formatted("%Y-%m-%d %H-%M-%S"));

    for (const auto &unit: timeUnits) {
        timeUnit.addItem(unit.name, timeUnit.getNumItems() + 1);
    }

    destinationSelector.onChange = nameValue.onTextChange = [&] {
        setOkButton(destinationSelector.isValid());
    };

    timeUnit.onChange = [&] {
        timeValue.setEnabled(timeUnit.getSelectedItemIndex() > 0);
        timeValue.applyColourToAllText(timeUnit.getSelectedItemIndex() > 0 ? findColour(juce::TextEditor::textColourId) : juce::Colour());
    };

    defaultsButton.onClick = [&] {
        std::ignore = DataLoggerSettings::getFile().deleteFile();
        load();
    };

    setOkButton(false);
    load();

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

    if (settings.name.isEmpty()) {
        settings.name = nameValue.getTextToShowWhenEmpty();
    }

    return settings;
}

void DataLoggerSettingsDialog::load() {
    DataLoggerSettings settings;
    settings.load();

    std::ignore = settings.destination.createDirectory();
    destinationSelector.setFiles({settings.destination});

    nameValue.setText(settings.name);

    if (settings.seconds == 0) {
        timeUnit.setSelectedItemIndex(0);
        timeValue.setText("10");
        return;
    }

    for (int index = 1; index < (int) timeUnits.size(); index++) {
        if ((settings.seconds % timeUnits[(size_t) index].seconds) == 0) {
            timeUnit.setSelectedItemIndex(index);
            timeValue.setText(juce::String(settings.seconds / timeUnits[(size_t) index].seconds));
            break;
        }
    }
}
