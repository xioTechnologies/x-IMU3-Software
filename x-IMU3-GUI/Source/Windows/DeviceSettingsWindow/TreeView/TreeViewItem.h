#pragma once

#include "../SettingsSchema.h"
#include <algorithm>
#include <functional>
#include "SettingItemComponent.h"

class TreeViewItem : public juce::TreeViewItem {
public:
    TreeViewItem(const SettingsSchema::Item &item_, std::function<bool()> hideUnusedSettings_)
        : item(item_),
          hideUnusedSettings(hideUnusedSettings_) {
    }

    int getItemHeight() const override {
        if (const auto *const parent = getParentItem(); parent != nullptr && parent->getItemHeight() == 0) {
            return 0;
        }

        if (unused && hideUnusedSettings()) {
            return 0;
        }

        return UILayout::textComponentHeight + SettingItemComponent::rowMargin;
    }

    bool canBeSelected() const override {
        return false; // fix return key expanding/collapsing groups
    }

    virtual void refresh() {
        if (item.getError().has_value()) {
            unused = false;
            return;
        }

        std::vector<const SettingsSchema::Item *> dependencies;
        for (const SettingsSchema::Item *current = &item; current->dependsOn != nullptr; current = current->dependsOn) {
            if (std::find(dependencies.begin(), dependencies.end(), current) != dependencies.end()) {
                break;
            }
            dependencies.push_back(current);
        }

        if (std::any_of(dependencies.begin(), dependencies.end(), [](const auto *dependency) {
            return dependency->dependsOn->status != SettingsSchema::Setting::Status::confirmed;
        })) {
            return;
        }

        unused = std::any_of(dependencies.begin(), dependencies.end(), [](const auto *dependency) {
            const auto &values = dependency->dependsOnValues;
            return std::find(values.begin(), values.end(), dependency->dependsOn->value) == values.end();
        });
    }

private:
    const SettingsSchema::Item &item;
    std::function<bool()> hideUnusedSettings;
    bool unused = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TreeViewItem)
};
