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

void testGraph() {
    const auto result = graph("diamond", "3");
    succeeded(result);
    contains(result, "A@1.0.0: B@1.0.0 C@1.0.0");
    contains(result, "B@1.0.0: D@1.0.0");
    contains(result, "C@1.0.0: D@1.0.0");
    contains(result, "D@1.0.0:");
}

void testCycleGraph() {
    const auto result = graph("cycle", "3");
    succeeded(result);
    contains(result, "C@1.0.0: A@1.0.0");
    const auto filtered = load("examples/diamond.csv", std::ios::in) + " ";
    const auto pos = filtered.find("filter,");
    require(pos != std::string::npos, "Missing filter");
    auto config = filtered.substr(0, pos) + "filter,B\n";
    save(folder / "filtered.csv", config);
    const auto filteredGraph = launch({(folder / "filtered.csv").generic_string(), "3"});
    succeeded(filteredGraph);
    require(filteredGraph.output.find("B@1.0.0") == std::string::npos, "Filter not applied");
}

void testOrder() {
    const auto result = graph("diamond", "4");
    succeeded(result);
    contains(result, "D@1.0.0");
    contains(result, "A@1.0.0");
    require(result.output.find("D@1.0.0") < result.output.find("A@1.0.0"), "Dependency order is wrong");
    const auto chain = graph("chain", "4");
    succeeded(chain);
    require(chain.output == "C@1.0.0\nB@1.0.0\nA@1.0.0\n", "Chain order is wrong");
}

void testCycleOrder() {
    const auto result = graph("cycle", "4");
    failed(result);
    require(result.error.find("Cycle") != std::string::npos, "Cycle was not reported");
}

void testVisualizations() {
    const std::string pngSignature = "\x89PNG\r\n\x1a\n";
    for (const auto* name : {"chain", "diamond", "cycle"}) {
        const auto base = std::string("build/") + name;
        std::filesystem::remove(base + ".png");
        std::filesystem::remove(base + ".dot");
        succeeded(graph(name, "5"));
        require(load(base + ".png").starts_with(pngSignature), "Invalid PNG");
        require(load(base + ".dot").find("digraph dependencies") != std::string::npos, "Missing DOT");
    }
}

}

int main() {
    try {
        std::filesystem::create_directories(testing::folder);
        testing::run(testConfig, "config");
        testing::run(testInvalidConfig, "invalid config");
        testing::run(testDependencies, "direct dependencies");
        testing::run(testGraph, "graph");
        testing::run(testCycleGraph, "cycle and filter");
        testing::run(testOrder, "order");
        testing::run(testCycleOrder, "cycle rejection");
        testing::run(testVisualizations, "DOT and PNG");
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
