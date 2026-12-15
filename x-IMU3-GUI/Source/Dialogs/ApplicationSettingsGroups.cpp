#include "ApplicationSettings.h"
#include "ApplicationSettingsGroups.h"

ApplicationSettingsGroup::ApplicationSettingsGroup(const juce::String &name, const int numberOfRows) : juce::GroupComponent("", name) {
    setSize(0, topExtraMargin + verticalMargin * 2 + numberOfRows * UILayout::textComponentHeight + (numberOfRows - 1) * rowMargin);
}

juce::Rectangle<int> ApplicationSettingsGroup::getContentBounds() const {
    return getLocalBounds().reduced(10, verticalMargin).withTrimmedTop(topExtraMargin);
}

FindConnectionsGroup::FindConnectionsGroup() : ApplicationSettingsGroup("Find Connections", 3) {
    addAndMakeVisible(showOnStartupToggle);
    addAndMakeVisible(usbToggle);
    addAndMakeVisible(serialToggle);
    addAndMakeVisible(tcpToggle);
    addAndMakeVisible(udpToggle);
    addAndMakeVisible(bluetoothToggle);
    addAndMakeVisible(muxToggle);

    showOnStartupToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.showOnStartup = showOnStartupToggle.getToggleState();
    };

    usbToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.usb = usbToggle.getToggleState();
    };

    serialToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.serial = serialToggle.getToggleState();
    };

    tcpToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.tcp = tcpToggle.getToggleState();
    };

    udpToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.udp = udpToggle.getToggleState();
    };

    bluetoothToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.bluetooth = bluetoothToggle.getToggleState();
    };

    muxToggle.onClick = [this] {
        ApplicationSettings::getSingleton().findConnections.mux = muxToggle.getToggleState();
    };

    showOnStartupToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.showOnStartup, juce::dontSendNotification);
    usbToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.usb, juce::dontSendNotification);
    serialToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.serial, juce::dontSendNotification);
    tcpToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.tcp, juce::dontSendNotification);
    udpToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.udp, juce::dontSendNotification);
    bluetoothToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.bluetooth, juce::dontSendNotification);
    muxToggle.setToggleState(ApplicationSettings::getSingleton().findConnections.mux, juce::dontSendNotification);
}

void FindConnectionsGroup::resized() {
    auto bounds = getContentBounds();

    showOnStartupToggle.setBounds(bounds.removeFromTop(UILayout::textComponentHeight));
    bounds.removeFromTop(rowMargin);

    muxToggle.setBounds(bounds.removeFromBottom(UILayout::textComponentHeight));
    bounds.removeFromBottom(rowMargin);

    static constexpr int toggleWidth = 80;
    usbToggle.setBounds(bounds.removeFromLeft(toggleWidth));
    serialToggle.setBounds(bounds.removeFromLeft(toggleWidth));
    tcpToggle.setBounds(bounds.removeFromLeft(toggleWidth));
    udpToggle.setBounds(bounds.removeFromLeft(toggleWidth));
    bluetoothToggle.setBounds(bounds);
}

CommandsGroup::CommandsGroup() : ApplicationSettingsGroup("Commands", 5) {
    addAndMakeVisible(retriesLabel);
    addAndMakeVisible(retriesValue);
    addAndMakeVisible(timeoutLabel);
    addAndMakeVisible(timeoutValue);
    addAndMakeVisible(sendInParallelToggle);
    addAndMakeVisible(allowEarlyCompletionToggle);
    addAndMakeVisible(closeWhenCompleteToggle);

    retriesValue.onTextChange = [this] {
        ApplicationSettings::getSingleton().commands.retries = (uint32_t) retriesValue.getText().getIntValue();
    };

    timeoutValue.onTextChange = [this] {
        ApplicationSettings::getSingleton().commands.timeout = (uint32_t) timeoutValue.getText().getIntValue();
    };

    sendInParallelToggle.onClick = [this] {
        ApplicationSettings::getSingleton().commands.sendInParallel = sendInParallelToggle.getToggleState();
    };

    allowEarlyCompletionToggle.onClick = [this] {
        ApplicationSettings::getSingleton().commands.allowEarlyCompletion = allowEarlyCompletionToggle.getToggleState();
    };

    closeWhenCompleteToggle.onClick = [this] {
        ApplicationSettings::getSingleton().commands.closeWhenComplete = closeWhenCompleteToggle.getToggleState();
    };

    retriesValue.setText(juce::String(ApplicationSettings::getSingleton().commands.retries.get()), juce::dontSendNotification);
    timeoutValue.setText(juce::String(ApplicationSettings::getSingleton().commands.timeout.get()), juce::dontSendNotification);
    sendInParallelToggle.setToggleState(ApplicationSettings::getSingleton().commands.sendInParallel, juce::dontSendNotification);
    allowEarlyCompletionToggle.setToggleState(ApplicationSettings::getSingleton().commands.allowEarlyCompletion, juce::dontSendNotification);
    closeWhenCompleteToggle.setToggleState(ApplicationSettings::getSingleton().commands.closeWhenComplete, juce::dontSendNotification);
}

void CommandsGroup::resized() {
    auto bounds = getContentBounds();

    const auto setTextSettingBounds = [&](SimpleLabel &label, CustomTextEditor &value) {
        auto row = bounds.removeFromTop(UILayout::textComponentHeight).withTrimmedLeft(6); // align with toggle checkbox, from CustomToggleButtonLookAndFeel
        label.setBounds(row.removeFromLeft(100));
        row.removeFromLeft(15);
        value.setBounds(row.removeFromLeft(100));
        bounds.removeFromTop(rowMargin);
    };

    setTextSettingBounds(retriesLabel, retriesValue);
    setTextSettingBounds(timeoutLabel, timeoutValue);

    sendInParallelToggle.setBounds(bounds.removeFromTop(UILayout::textComponentHeight));
    bounds.removeFromTop(rowMargin);

    allowEarlyCompletionToggle.setBounds(bounds.removeFromTop(UILayout::textComponentHeight));
    bounds.removeFromTop(rowMargin);

    closeWhenCompleteToggle.setBounds(bounds.removeFromTop(UILayout::textComponentHeight));
}

DataLoggerAndFileConverterGroup::DataLoggerAndFileConverterGroup() : ApplicationSettingsGroup("Data Logger and File Converter", 1) {
    addAndMakeVisible(openDirectoryWhenCompleteToggle);

    openDirectoryWhenCompleteToggle.onClick = [this] {
        ApplicationSettings::getSingleton().dataLoggerAndFileConverter.openDirectoryWhenComplete = openDirectoryWhenCompleteToggle.getToggleState();
    };

    openDirectoryWhenCompleteToggle.setToggleState(ApplicationSettings::getSingleton().dataLoggerAndFileConverter.openDirectoryWhenComplete, juce::dontSendNotification);
}

void DataLoggerAndFileConverterGroup::resized() {
    openDirectoryWhenCompleteToggle.setBounds(getContentBounds().removeFromTop(UILayout::textComponentHeight));
}
