#pragma once

#include <nlohmann/json.hpp>
#include <filesystem>

namespace metagame {

// Reads a JSON file from disk. Throws std::runtime_error if the file cannot be opened.
[[nodiscard]] nlohmann::json readJsonFile(const std::filesystem::path& path);

// Writes a JSON value to disk with 2-space indentation. 
// Throws std::runtime_error if the file cannot be opened.
void writeJsonFile(const nlohmann::json& j, const std::filesystem::path& path);

} // namespace metagame