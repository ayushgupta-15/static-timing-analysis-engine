#include "node.h"
#include "edge.h"

namespace sta {

Node::Node(const std::string& name, Type type) : name_(name), type_(type) {}

void Node::add_incoming_edge(Edge* edge) {
    incoming_edges_.push_back(edge);
}

void Node::add_outgoing_edge(Edge* edge) {
    outgoing_edges_.push_back(edge);
}

} // namespace sta
