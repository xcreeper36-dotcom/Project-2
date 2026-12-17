#include "DependencyFetcher.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cstdlib>
#include <filesystem>
#include <regex>
#include <array>
#include <algorithm>
constexpr unsigned versionParts = 3;
using Version = std::array<int, versionParts>;
static Version parseVersion(const Text& text) {
    Version v{};
    char dot;
    std::istringstream in(text);
    in >> v[0] >> dot >> v[1] >> dot >> v[2];
    return v;
}
static bool compatible(const Version& v, const Version& low, char mode) {
    constexpr int major = 0, minor = 1, patch = 2, zero = 0;
    if (v < low || v[major] != low[major]) return false;
    if (mode == '~') return v[minor] == low[minor];
    if (low[major] != zero) return true;
    return v[minor] == low[minor] && (low[minor] != zero || v[patch] == low[patch]);
}
static bool matches(const Text& value, const Text& range) {
    if (value == range || range == "*") return true;
    if (range.empty() || (range.front() != '^' && range.front() != '~')) return false;
    if (!std::regex_match(range.substr(1), std::regex(R"([0-9]+\.[0-9]+\.[0-9]+)"))) return false;
    return compatible(parseVersion(value), parseVersion(range.substr(1)), range.front());
}
static Text fetch(const Text& url) {
    std::filesystem::create_directories("build");
    const Text path = "build/registry-response.json";
    auto command = "curl -fsSL --max-time 30 -o " + quote(path) + " " + quote(url);
    if (std::system(command.c_str()) != EXIT_SUCCESS) throw std::runtime_error("Registry request failed");
    std::ifstream in(path);
    return Text(std::istreambuf_iterator<char>(in), {});
}
// Locate a JSON object member at its own nesting level; skip quoted strings.
static size_t stringEnd(const Text& s, size_t i) {
    for (++i; i < s.size(); ++i) {
        if (s[i] == '\\') ++i;
        else if (s[i] == '"') return i;
    }
    throw std::runtime_error("Invalid JSON string");
}
static size_t objectEnd(const Text& s, size_t i) {
    constexpr int balancedDepth = 0;
    int depth = balancedDepth;
    for (; i < s.size(); ++i) {
        if (s[i] == '"') i = stringEnd(s, i);
        else if (s[i] == '{') ++depth;
        else if (s[i] == '}' && --depth == balancedDepth) return i;
    }
    throw std::runtime_error("Invalid JSON object");
}
static Text objectValue(const Text& s, size_t end) {
    auto colon = s.find_first_not_of(" \r\n\t", end + 1);
    if (colon == Text::npos || s[colon] != ':') return {};
    auto start = s.find_first_not_of(" \r\n\t", colon + 1);
    if (start == Text::npos || s[start] != '{') return {};
    return s.substr(start, objectEnd(s, start) - start + 1);
}
static Text member(const Text& s, const Text& key) {
    constexpr int rootDepth = 1;
    int depth = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '{') ++depth;
        else if (s[i] == '}') --depth;
        else if (s[i] == '"') {
            auto end = stringEnd(s, i);
            if (depth == rootDepth && s.substr(i + 1, end - i - 1) == key) {
                auto value = objectValue(s, end);
                if (!value.empty()) return value;
            }
            i = end;
        }
    }
    return {};
}
static Text select(const Text& versions, const Text& range) {
    if (!member(versions, range).empty()) return range;
    std::regex pattern(R"rx("([0-9]+\.[0-9]+\.[0-9]+)"\s*:\s*\{)rx");
    Text best;
    for (std::sregex_iterator i(versions.begin(), versions.end(), pattern), end; i != end; ++i) {
        Text v = (*i)[1];
        if (matches(v, range) && (best.empty() || parseVersion(v) > parseVersion(best))) best = v;
    }
    if (best.empty()) throw std::runtime_error("Unsupported or unmatched version: " + range);
    return best;
}
static Fields npm(const Config& c, const Text& name, const Text& version) {
    auto base = c.get("repository");
    if (!base.ends_with('/')) base += '/';
    auto versions = member(fetch(base + name), "versions");
    auto release = member(versions, select(versions, version));
    auto deps = member(release, "dependencies");
    std::regex pair(R"rx("([^"\\]+)"\s*:\s*"([^"\\]+)")rx");
    Fields result;
    for (std::sregex_iterator i(deps.begin(), deps.end(), pair), end; i != end; ++i)
        result.emplace((*i)[1], (*i)[2]);
    return result;
}
static Fields local(const Config& c, const Text& name) {
    std::ifstream in(c.get("repository"));
    Text line;
    while (std::getline(in, line)) {
        auto colon = line.find(':');
        if (colon == Text::npos || trim(line.substr(0, colon)) != name) continue;
        std::istringstream children(line.substr(colon + 1));
        Fields result;
        Text child;
        while (children >> child) result.emplace(child, c.get("version"));
        return result;
    }
    throw std::runtime_error("Unknown test package: " + name);
}
Fields dependencies(const Config& c, const Text& name, const Text& version) {
    return c.test() ? local(c, name) : npm(c, name, version);
}
