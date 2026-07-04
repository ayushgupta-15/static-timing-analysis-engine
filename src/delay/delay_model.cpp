#include "delay_model.h"

namespace sta {

double FixedDelayModel::get_delay(const std::string& /*gate_type*/, const std::string& /*from_pin*/, const std::string& /*to_pin*/) const {
    return default_delay_;
}

double LookupDelayModel::get_delay(const std::string& /*gate_type*/, const std::string& /*from_pin*/, const std::string& /*to_pin*/) const {
    // To be implemented in P2 (Technology Library)
    return 0.0;
}

double SlewDelayModel::get_delay(const std::string& /*gate_type*/, const std::string& /*from_pin*/, const std::string& /*to_pin*/) const {
    // Future work
    return 0.0;
}

} // namespace sta
