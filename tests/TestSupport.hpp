#pragma once
#include "../src/Application.hpp"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace testing {
inline const std::filesystem::path folder = "build/test-data";
struct Result {
    int status;
    std::string output;
    std::string error;
};

class Capture {
    std::ostream& stream;
    std::ostringstream buffer;
    std::streambuf* previous;
    std::ios::fmtflags flags;
    char fill;
public:
    explicit Capture(std::ostream& output)
        : stream(output), previous(output.rdbuf(buffer.rdbuf())), flags(output.flags()), fill(output.fill()) {}
    ~Capture() {
        stream.rdbuf(previous);
        stream.flags(flags);
        stream.fill(fill);
    }
    std::string text() const { return buffer.str(); }
};

inline Result launch(std::vector<std::string> arguments) {
    arguments.insert(arguments.begin(), "program");
    std::vector<char*> argv;
    for (auto& arg : arguments) argv.push_back(arg.data());
    Capture output(std::cout);
    Capture error(std::cerr);
    const auto status = application(static_cast<int>(argv.size()), argv.data());
    return {status, output.text(), error.text()};
}

inline void require(bool valid, const std::string& message) {
    if (!valid) throw std::runtime_error(message);
}

inline void contains(const Result& result, const std::string& value) {
    require(result.output.find(value) != std::string::npos, "Missing output: " + value + "\n" + result.output);
}

inline void succeeded(const Result& result) {
    require(result.status == EXIT_SUCCESS, "Expected success: " + result.error);
}

inline void failed(const Result& result) {
    require(result.status != EXIT_SUCCESS, "Expected failure");
    require(!result.error.empty(), "Missing error message");
}

inline void save(const std::filesystem::path& path, const std::string& text) {
    std::ofstream file(path, std::ios::binary);
    file.write(text.data(), static_cast<std::streamsize>(text.size()));
    require(bool(file), "Cannot write test file");
}

inline std::string load(const std::filesystem::path& path, std::ios::openmode mode = std::ios::binary) {
    std::ifstream file(path, mode);
    require(bool(file), "Cannot read: " + path.string());
    return {std::istreambuf_iterator<char>(file), {}};
}

inline void run(void (*test)(), const char* name) {
    test();
    std::cout << "PASS " << name << '\n';
}
}
