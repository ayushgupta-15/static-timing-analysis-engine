#include "circuit.h"

namespace sta {

Gate* Circuit::create_gate(const std::string& name, const std::string& type) {
    if (gate_map_.find(name) != gate_map_.end()) {
        return gate_map_[name];
    }
    gates_.push_back(std::make_unique<Gate>(name, type));
    Gate* gate = gates_.back().get();
    gate_map_[name] = gate;
    return gate;
}

Net* Circuit::create_net(const std::string& name) {
    if (net_map_.find(name) != net_map_.end()) {
        return net_map_[name];
    }
    nets_.push_back(std::make_unique<Net>(name));
    Net* net = nets_.back().get();
    net_map_[name] = net;
    return net;
}

Net* Circuit::get_net(const std::string& name) const {
    auto it = net_map_.find(name);
    return it != net_map_.end() ? it->second : nullptr;
}

void Circuit::add_primary_input(const std::string& name) {
    primary_inputs_.push_back(name);
    create_net(name);
}

void Circuit::add_primary_output(const std::string& name) {
    primary_outputs_.push_back(name);
    create_net(name);
}

} // namespace sta
