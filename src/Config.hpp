#pragma once
#include <string>
#include <map>
using Text = std::string;
using Fields = std::map<Text, Text>;
struct Config {
    Fields values;
    Text get(const Text& key) const { return values.at(key); }
    bool test() const { return get("test") == "true"; }
    static Config read(const Text& path);
    void print() const;
};
Text trim(const Text& text);
Text quote(const Text& text);
