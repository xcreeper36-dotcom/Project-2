#include "Order.hpp"
#include <iostream>
#include <stdexcept>
class Order {
    const Edges& edges;
    std::set<Node> active, done;
    std::vector<Node> result;
    void visit(const Node& node) {
        if (done.contains(node)) return;
        if (!active.insert(node).second) throw std::runtime_error("Cycle: no topological order");
        for (const auto& child : edges.at(node)) visit(child);
        active.erase(node);
        done.insert(node);
        result.push_back(node);
    }
public:
    explicit Order(const Edges& e) : edges(e) {}
    void print() {
        for (const auto& [node, children] : edges) visit(node);
        for (const auto& node : result) std::cout << label(node) << '\n';
    }
};
void printOrder(const Graph& graph) { Order(graph.edges).print(); }
