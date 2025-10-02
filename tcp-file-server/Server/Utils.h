#pragma once
#include <string>
#include <vector>

namespace FileUtils {
    bool file_exists(const std::string& filename);
    std::vector<char> file_read(const std::string& filename);
    void file_write(const std::string& filename, const std::vector<char>& data);
}