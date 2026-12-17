#include "Visualize.hpp"
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <stdexcept>
void visualize(const Graph& graph, const Text& output) {
    auto path = std::filesystem::path(output);
    if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path());
    auto dot = path.replace_extension(".dot").generic_string();
    std::ofstream out(dot);
    if (!out) throw std::runtime_error("Cannot write DOT");
    out << "digraph dependencies {\n";
    for (const auto& [node, children] : graph.edges) {
        out << quote(label(node)) << ";\n";
        for (const auto& child : children)
            out << quote(label(node)) << " -> " << quote(label(child)) << ";\n";
    }
    out << "}\n";
    out.close();
    auto command = "dot -Tpng " + quote(dot) + " -o " + quote(output);
    if (std::system(command.c_str()) != EXIT_SUCCESS) throw std::runtime_error("Graphviz failed");
}
