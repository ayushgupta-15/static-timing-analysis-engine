#pragma once
#include <string>

namespace sta {

class Gate;
class Node;
class Net;

class Pin {
public:
    enum class Direction {
        INPUT,
        OUTPUT,
        INOUT,
        UNKNOWN
    };

    Pin(const std::string& name, Direction direction);

    const std::string& get_name() const { return name_; }
    Direction get_direction() const { return direction_; }

    void set_gate(Gate* gate) { gate_ = gate; }
    Gate* get_gate() const { return gate_; }

    void set_node(Node* node) { node_ = node; }
    Node* get_node() const { return node_; }

    void set_net(Net* net) { net_ = net; }
    Net* get_net() const { return net_; }

private:
    std::string name_;
    Direction direction_;
    Gate* gate_{nullptr};
    Node* node_{nullptr};
    Net* net_{nullptr};
};

} // namespace sta
