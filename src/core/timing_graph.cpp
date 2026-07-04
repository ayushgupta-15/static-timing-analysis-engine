#include "timing_graph.h"

namespace sta {

Node* TimingGraph::create_node(const std::string& name, Node::Type type) {
    if (node_map_.find(name) != node_map_.end()) {
        return node_map_[name];
    }
    
    nodes_.push_back(std::make_unique<Node>(name, type));
    Node* node = nodes_.back().get();
    node_map_[name] = node;
    return node;
}

Edge* TimingGraph::create_edge(Node* from, Node* to, double delay) {
    edges_.push_back(std::make_unique<Edge>(from, to, delay));
    Edge* edge = edges_.back().get();
    from->add_outgoing_edge(edge);
    to->add_incoming_edge(edge);
    return edge;
}

Gate* TimingGraph::create_gate(const std::string& name, const std::string& type) {
    if (gate_map_.find(name) != gate_map_.end()) {
        return gate_map_[name];
    }

    gates_.push_back(std::make_unique<Gate>(name, type));
    Gate* gate = gates_.back().get();
    gate_map_[name] = gate;
    return gate;
}

Node* TimingGraph::get_node(const std::string& name) const {
    auto it = node_map_.find(name);
    return it != node_map_.end() ? it->second : nullptr;
}

Gate* TimingGraph::get_gate(const std::string& name) const {
    auto it = gate_map_.find(name);
    return it != gate_map_.end() ? it->second : nullptr;
}

} // namespace sta
