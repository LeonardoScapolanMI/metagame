#include "FileSystemUtils.h"
#include <fstream>
#include <stdexcept>

namespace metagame {

nlohmann::json readJsonFile(const std::filesystem::path& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Cannot open file for reading: " + path.string());
    nlohmann::json j;
    in >> j;
    return j;
}

void writeJsonFile(const nlohmann::json& j, const std::filesystem::path& path) {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Cannot open file for writing: " + path.string());
    out << j.dump(2);
}

} // namespace metagame