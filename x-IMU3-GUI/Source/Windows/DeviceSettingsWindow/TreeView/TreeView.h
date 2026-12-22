#pragma once

#include "../SettingsSchema.h"
#include <functional>
#include "GroupItem.h"
#include <juce_gui_basics/juce_gui_basics.h>

class TreeView : public juce::TreeView {
public:
    TreeView(std::unique_ptr<SettingsSchema::Group> rootGroup_, const std::function<void(SettingsSchema::Setting &setting, const std::string &command)> &write, std::function<bool()> hideUnusedSettings)
        : rootGroup(std::move(rootGroup_)),
          rootGroupItem(*rootGroup, write, hideUnusedSettings) {
        setRootItem(&rootGroupItem);
        setRootItemVisible(false);
    }

    ~TreeView() override {
        setRootItem(nullptr);
    }

    const std::vector<SettingsSchema::Setting *> &getSettings() const {
        return settings;
    }

    void refresh() {
        rootGroupItem.refresh();
        rootGroupItem.treeHasChanged();
    }

    void expandOrCollapseAll(const bool expand) {
        rootGroupItem.expandOrCollapseAll(expand);
    }

private:
    std::unique_ptr<SettingsSchema::Group> rootGroup;
    const std::vector<SettingsSchema::Setting *> settings = std::invoke([&] {
        std::vector<SettingsSchema::Setting *> settings_;
        for (auto *const item: rootGroup->flatten()) {
            if (auto *const setting = dynamic_cast<SettingsSchema::Setting *>(item)) {
                settings_.push_back(setting);
            }
        }
        return settings_;
    });
    GroupItem rootGroupItem;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TreeView)
};
