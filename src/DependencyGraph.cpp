#include "DependencyGraph.hpp"
#include <iostream>
Text label(const Node& n) { return n.first + "@" + n.second; }
Graph::Graph(const Config& c) : config(c) {
    enqueue({c.get("package"), c.get("version")});
    bfs();
}
bool Graph::excluded(const Node& n) const {
    auto filter = config.get("filter");
    return !filter.empty() && n.first.find(filter) != Text::npos;
}
void Graph::enqueue(const Node& n) {
    if (!excluded(n) && seen.insert(n).second) queue.push_back(n);
}
void Graph::bfs() {
    if (queue.empty()) return;
    auto n = queue.front();
    queue.pop_front();
    auto& children = edges[n];
    for (const auto& [name, version] : dependencies(config, n.first, n.second)) {
        Node child{name, version};
        if (excluded(child)) continue;
        children.push_back(child);
        enqueue(child);
    }
    bfs();
}
void Graph::print() const {
    for (const auto& [node, children] : edges) {
        std::cout << label(node) << ':';
        for (const auto& child : children) std::cout << ' ' << label(child);
        std::cout << '\n';
    }
}
