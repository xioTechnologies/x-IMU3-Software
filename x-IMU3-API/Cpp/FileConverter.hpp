#pragma once

#include "../C/Ximu3.h"
#include "Helpers.hpp"
#include <string>

namespace ximu3 {
    class FileConverter {
    public:
        FileConverter(const std::string &destination, const std::string &name, const std::vector<std::string> &filePaths) {
            const auto charPtrVector = Helpers::toCharPtrVector(filePaths);
            wrapped = XIMU3_file_converter_new(destination.c_str(), name.c_str(), charPtrVector.data(), (uint32_t) charPtrVector.size());
        }

        ~FileConverter() {
            XIMU3_file_converter_free(wrapped);
        }

        XIMU3_Result getResult() {
            return XIMU3_file_converter_get_result(wrapped);
        }

        XIMU3_FileConverterProgress getProgress() {
            return XIMU3_file_converter_get_progress(wrapped);
        }

        static XIMU3_Result convert(const std::string &destination, const std::string &name, const std::vector<std::string> &filePaths) {
            const auto charPtrVector = Helpers::toCharPtrVector(filePaths);
            return XIMU3_file_converter_convert(destination.c_str(), name.c_str(), charPtrVector.data(), (uint32_t) charPtrVector.size());
        }

    private:
        XIMU3_FileConverter *wrapped;
    };
} // namespace ximu3
