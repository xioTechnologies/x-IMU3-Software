#include "DataLoggerSettings.h"

void DataLoggerSettings::load() {
    const auto tree = juce::ValueTree::fromXml(file.loadFileAsString());

    destination = juce::File(tree.getProperty("destination", destination.getFullPathName()).toString());
    name = tree.getProperty("name", name).toString();
    seconds = static_cast<std::uint32_t>((int) tree["seconds"]);
}

void DataLoggerSettings::save() const {
    juce::ValueTree tree("DataLoggerSettings");
    tree.setProperty("destination", destination.getFullPathName(), nullptr);
    tree.setProperty("name", name, nullptr);
    tree.setProperty("seconds", (int) seconds, nullptr);

    std::ignore = file.create();
    std::ignore = file.replaceWithText(tree.toXmlString());
}
