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

void testDependencies() {
    const auto result = graph("diamond", "2");
    succeeded(result);
    contains(result, "B@1.0.0");
    contains(result, "C@1.0.0");
    require(result.output.find("D@1.0.0") == std::string::npos, "Not a direct dependency");
    const auto chain = graph("chain", "2");
    succeeded(chain);
    contains(chain, "B@1.0.0");
}

}

int main() {
    try {
        std::filesystem::create_directories(testing::folder);
        testing::run(testConfig, "config");
        testing::run(testInvalidConfig, "invalid config");
        testing::run(testDependencies, "direct dependencies");
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
