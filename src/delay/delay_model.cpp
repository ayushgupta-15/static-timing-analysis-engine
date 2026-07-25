#include "delay_model.h"

namespace sta {

double FixedDelayModel::get_delay(const std::string& /*gate_type*/, const std::string& /*from_pin*/, const std::string& /*to_pin*/) const {
    return default_delay_;
}

void LookupDelayModel::add_gate_delay(const std::string& gate_type, double delay) {
    delays_[gate_type] = delay;
}

double LookupDelayModel::get_delay(const std::string& gate_type, const std::string& /*from_pin*/, const std::string& /*to_pin*/) const {
    auto it = delays_.find(gate_type);
    if (it != delays_.end()) {
        return it->second;
    }
    throw std::runtime_error("No delay defined in technology library for gate type: " + gate_type);
}

double SlewDelayModel::get_delay(const std::string& /*gate_type*/, const std::string& /*from_pin*/, const std::string& /*to_pin*/) const {
    // Future work
    return 0.0;
}

} // namespace sta
