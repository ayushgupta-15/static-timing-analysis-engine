#pragma once
#include <vector>
#include <memory>
#include <string>
#include <unordered_map>
#include "node.h"
#include "edge.h"
#include "gate.h"

namespace sta {

class TimingGraph {
public:
    TimingGraph() = default;

    Node* create_node(const std::string& name, Node::Type type);
    Edge* create_edge(Node* from, Node* to, double delay = 0.0);
    Gate* create_gate(const std::string& name, const std::string& type);

    Node* get_node(const std::string& name) const;
    Gate* get_gate(const std::string& name) const;

    const std::vector<std::unique_ptr<Node>>& get_nodes() const { return nodes_; }
    const std::vector<std::unique_ptr<Edge>>& get_edges() const { return edges_; }
    const std::vector<std::unique_ptr<Gate>>& get_gates() const { return gates_; }

private:
    std::vector<std::unique_ptr<Node>> nodes_;
    std::vector<std::unique_ptr<Edge>> edges_;
    std::vector<std::unique_ptr<Gate>> gates_;
    
    std::unordered_map<std::string, Node*> node_map_;
    std::unordered_map<std::string, Gate*> gate_map_;
};

} // namespace sta
