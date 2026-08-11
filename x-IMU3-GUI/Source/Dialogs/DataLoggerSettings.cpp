#include "DataLoggerSettings.h"

void DataLoggerSettings::load() {
    const auto tree = juce::ValueTree::fromXml(getFile().loadFileAsString());

    destination = juce::File(tree.getProperty("destination", destination.getFullPathName()).toString());
    name = tree.getProperty("name", name).toString();
    seconds = static_cast<std::uint32_t>((int) tree.getProperty("seconds", (int) seconds));
}

void DataLoggerSettings::save() const {
    juce::ValueTree tree("DataLoggerSettings");
    tree.setProperty("destination", destination.getFullPathName(), nullptr);
    tree.setProperty("name", name, nullptr);
    tree.setProperty("seconds", (int) seconds, nullptr);

    std::ignore = getFile().create();
    std::ignore = getFile().replaceWithText(tree.toXmlString());
}

juce::File DataLoggerSettings::getFile() {
    return ApplicationSettings::getDirectory().getChildFile("Data Logger Settings.xml");
}
