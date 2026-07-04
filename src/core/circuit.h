#pragma once
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include "gate.h"
#include "pin.h"

namespace sta {

class Net {
public:
    Net(const std::string& name) : name_(name) {}
    const std::string& get_name() const { return name_; }

    void add_pin(Pin* pin) { pins_.push_back(pin); }
    const std::vector<Pin*>& get_pins() const { return pins_; }

private:
    std::string name_;
    std::vector<Pin*> pins_;
};

class Circuit {
public:
    Circuit() = default;

    Gate* create_gate(const std::string& name, const std::string& type);
    Net* create_net(const std::string& name);
    Net* get_net(const std::string& name) const;

    void add_primary_input(const std::string& name);
    void add_primary_output(const std::string& name);

    const std::vector<std::string>& get_primary_inputs() const { return primary_inputs_; }
    const std::vector<std::string>& get_primary_outputs() const { return primary_outputs_; }
    const std::vector<std::unique_ptr<Gate>>& get_gates() const { return gates_; }
    const std::vector<std::unique_ptr<Net>>& get_nets() const { return nets_; }

private:
    std::vector<std::unique_ptr<Gate>> gates_;
    std::vector<std::unique_ptr<Net>> nets_;
    std::unordered_map<std::string, Net*> net_map_;
    std::unordered_map<std::string, Gate*> gate_map_;
    std::vector<std::string> primary_inputs_;
    std::vector<std::string> primary_outputs_;
};

} // namespace sta
