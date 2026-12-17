#pragma once
#include "DependencyFetcher.hpp"
#include <vector>
#include <deque>
#include <set>
using Node = std::pair<Text, Text>;
using Edges = std::map<Node, std::vector<Node>>;
class Graph {
    Config config;
    std::deque<Node> queue;
    std::set<Node> seen;
    void enqueue(const Node& node);
    void bfs();
    bool excluded(const Node& node) const;
public:
    Edges edges;
    explicit Graph(const Config& c);
    void print() const;
};
Text label(const Node& node);
