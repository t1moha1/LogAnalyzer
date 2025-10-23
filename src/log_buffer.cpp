#include "../include/log_buffer.h"

#include <filesystem>
#include <fstream>
#include <ios>
#include <system_error>

bool LogBuffer::load(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return false;
    }

    std::error_code error_code;
    const auto size = std::filesystem::file_size(path, error_code);
    if (error_code) {
        return false;
    }

    blob_.resize(size);
    file.read(blob_.data(), static_cast<std::streamsize>(size));
    if (!file) {
        return false;
    }

    



    return true;
}