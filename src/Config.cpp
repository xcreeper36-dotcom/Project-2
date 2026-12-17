#include "Config.hpp"
#include <fstream>
#include <iostream>
#include <regex>
#include <filesystem>
#include <stdexcept>
Text trim(const Text& text) {
    auto first = text.find_first_not_of(" \t\r\n");
    if (first == Text::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t\r\n") - first + 1);
}
Text quote(const Text& text) {
    if (text.find_first_of("\"'`$%&|<>!\\\r\n") != Text::npos)
        throw std::runtime_error("Unsafe command argument");
    return "\"" + text + "\"";
}
static void require(bool valid, const Text& key) {
    if (!valid) throw std::runtime_error("Invalid " + key);
}
static void validate(const Config& c) {
    require(c.get("test") == "true" || c.get("test") == "false", "test");
    auto pattern = c.test() ? "[A-Z]+" : "(@[a-z0-9._-]+/)?[a-z0-9._-]+";
    require(std::regex_match(c.get("package"), std::regex(pattern)), "package");
    require(std::regex_match(c.get("version"), std::regex(R"([0-9]+\.[0-9]+\.[0-9]+)")), "version");
    require(c.get("output").ends_with(".png") && c.get("output") != ".png", "output");
    require(c.get("filter").find_first_of("\r\n\t") == Text::npos, "filter");
    auto repo = c.get("repository");
    if (c.test()) require(std::filesystem::is_regular_file(repo), "repository");
    else require(std::regex_match(repo, std::regex(R"(https?://[A-Za-z0-9.:-]+(/[A-Za-z0-9._/-]*)?)")),
                 "repository");
    quote(c.get("output"));
}
Config Config::read(const Text& path) {
    std::ifstream in(path);
    require(bool(in), "config path");
    Config c;
    Text line;
    while (std::getline(in, line)) {
        if (trim(line).empty()) continue;
        auto comma = line.find(',');
        require(comma != Text::npos, "CSV row");
        require(c.values.emplace(trim(line.substr(0, comma)), trim(line.substr(comma + 1))).second, "key");
    }
    const Fields keys = {{"package", ""}, {"repository", ""}, {"test", ""},
                         {"version", ""}, {"output", ""}, {"filter", ""}};
    require(c.values.size() == keys.size(), "key count");
    for (const auto& [key, value] : keys) require(c.values.contains(key), key);
    validate(c);
    return c;
}
void Config::print() const {
    for (const auto& [key, value] : values) std::cout << key << '=' << value << '\n';
}
