#include "gate.h"

namespace sta {

Gate::Gate(const std::string& name, const std::string& type)
    : name_(name), type_(type) {}

void Gate::add_pin(std::unique_ptr<Pin> pin) {
    pin->set_gate(this);
    pins_.push_back(std::move(pin));
}

Pin* Gate::get_pin(const std::string& pin_name) const {
    for (const auto& pin : pins_) {
        if (pin->get_name() == pin_name) {
            return pin.get();
        }
    }
    return nullptr;
}

} // namespace sta
