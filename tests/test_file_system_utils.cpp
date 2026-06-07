#include <catch2/catch_test_macros.hpp>
#include "FileSystemUtils.h"
#include <nlohmann/json.hpp>
#include <filesystem>

using namespace metagame;

TEST_CASE("writeJsonFile creates a file with correct content", "[FileSystemUtils]") {
    const auto path = std::filesystem::temp_directory_path() / "test_write.json";

    nlohmann::json j = { {"key", "value"}, {"number", 42} };
    writeJsonFile(j, path);

    REQUIRE(std::filesystem::exists(path));

    auto loaded = readJsonFile(path);
    REQUIRE(loaded["key"]    == "value");
    REQUIRE(loaded["number"] == 42);

    std::filesystem::remove(path);
}

TEST_CASE("readJsonFile throws on missing file", "[FileSystemUtils]") {
    const auto path = std::filesystem::temp_directory_path() / "nonexistent.json";
    REQUIRE_THROWS_AS(readJsonFile(path), std::runtime_error);
}

TEST_CASE("writeJsonFile throws on invalid path", "[FileSystemUtils]") {
    const auto path = std::filesystem::path("Z:/invalid/path/that/does/not/exist.json");
    nlohmann::json j = { {"key", "value"} };
    REQUIRE_THROWS_AS(writeJsonFile(j, path), std::runtime_error);
}

TEST_CASE("writeJsonFile and readJsonFile round-trip preserves JSON", "[FileSystemUtils]") {
    const auto path = std::filesystem::temp_directory_path() / "test_roundtrip.json";

    nlohmann::json original = {
        {"string", "hello"},
        {"number", 123},
        {"array",  {1, 2, 3}},
        {"nested", {{"a", true}}}
    };

    writeJsonFile(original, path);
    auto reloaded = readJsonFile(path);

    REQUIRE(reloaded == original);

    std::filesystem::remove(path);
}