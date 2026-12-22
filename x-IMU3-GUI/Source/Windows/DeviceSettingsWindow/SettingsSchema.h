#pragma once

#include <juce_data_structures/juce_data_structures.h>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>
#include "Ximu3.hpp"

namespace SettingsSchema {
    class Setting;

    class Item {
    public:
        Item(const std::string &name);

        Item(const juce::ValueTree &tree);

        virtual ~Item() = default;

        virtual std::optional<std::string> getError() const = 0;

        std::string name{};
        std::string dependsOnKey{};
        std::vector<std::string> dependsOnValues{};
        Setting *dependsOn = nullptr;
    };

    class Setting : public Item {
    public:
        enum class Type {
            string,
            number,
            boolean,
            enumeration,
            raw,
        };

        enum class Status {
            unknown,
            confirmed,
            noResponse,
            errorResponse,
            invalidResponse,
        };

        std::string key{};
        Type type{};
        std::vector<std::pair<int, std::string> > enumeration{};
        bool readOnly{};

        std::string value{};
        std::string error{};
        Status status = Status::unknown;

        std::string emptyString{};

        Setting(const juce::ValueTree &tree);

        Setting(const std::string &key_, const Type type_);

        std::optional<std::string> getError() const override;

        void clear();

        std::string getReadCommand() const;

        std::string getWriteCommand(const std::string &value_) const;

        void receive(const std::optional<ximu3::CommandMessage> &response);

        std::string getStringValue() const;
    };

    class Group : public Item {
    public:
        bool expand{};

        std::vector<std::unique_ptr<Item> > items{};

        Group(const juce::ValueTree &tree);

        Group(std::vector<std::unique_ptr<Item> > settings);

        std::optional<std::string> getError() const override;

        std::vector<Item *> flatten() const;

        Setting *find(const std::string &key) const;
    };

    std::unique_ptr<Group> loadSchema(const juce::ValueTree &tree);

    std::unique_ptr<Group> loadSchema(std::shared_ptr<ximu3::Connection>);
}
