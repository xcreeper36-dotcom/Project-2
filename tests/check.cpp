#include "TestSupport.hpp"

namespace {
using namespace testing;

Result graph(const std::string& name, const std::string& stage) {
    return launch({"examples/" + name + ".csv", stage});
}

void testConfig() {
    const auto result = graph("diamond", "1");
    succeeded(result);
    contains(result, "package=A");
    contains(result, "version=1.0.0");
    contains(result, "test=true");
}

void testInvalidConfig() {
    save(folder / "bad.csv", "package,A\npackage,B\n");
    failed(launch({(folder / "bad.csv").generic_string(), "1"}));
    failed(launch({"examples/diamond.csv", "99"}));
    failed(launch({}));
}

}

int main() {
    try {
        std::filesystem::create_directories(testing::folder);
        testing::run(testConfig, "config");
        testing::run(testInvalidConfig, "invalid config");
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
