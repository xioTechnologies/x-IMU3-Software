#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "Widgets/CustomTextEditor.h"
#include "Widgets/CustomToggleButton.h"
#include "Widgets/SimpleLabel.h"

class ApplicationSettingsGroup : public juce::GroupComponent {
public:
    ApplicationSettingsGroup(const juce::String &name, const int numberOfRows);

    juce::Rectangle<int> getContentBounds() const;

protected:
    static constexpr int rowMargin = 7;

private:
    static constexpr int verticalMargin = 15;
    static constexpr int topExtraMargin = 7;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ApplicationSettingsGroup)
};

class FindConnectionsGroup : public ApplicationSettingsGroup {
public:
    FindConnectionsGroup();

    void resized() override;

private:
    CustomToggleButton showOnStartupToggle{"Show on Startup"};
    CustomToggleButton usbToggle{"USB"};
    CustomToggleButton serialToggle{"Serial"};
    CustomToggleButton tcpToggle{"TCP"};
    CustomToggleButton udpToggle{"UDP"};
    CustomToggleButton bluetoothToggle{"Bluetooth"};
    CustomToggleButton muxToggle{"Mux"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FindConnectionsGroup)
};

class CommandsGroup : public ApplicationSettingsGroup {
public:
    CommandsGroup();

    void resized() override;

private:
    SimpleLabel retriesLabel{"Retries"};
    CustomTextEditor retriesValue;

    SimpleLabel timeoutLabel{"Timeout (ms)"};
    CustomTextEditor timeoutValue;

    CustomToggleButton sendInParallelToggle{"Send in Parallel"};
    CustomToggleButton allowEarlyCompletionToggle{"Allow Early Completion"};
    CustomToggleButton closeWhenCompleteToggle{"Close When Complete"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CommandsGroup)
};

class DataLoggerAndFileConverterGroup : public ApplicationSettingsGroup {
public:
    DataLoggerAndFileConverterGroup();

    void resized() override;

private:
    CustomToggleButton openDirectoryWhenCompleteToggle{"Open Directory When Complete"};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DataLoggerAndFileConverterGroup)
};
