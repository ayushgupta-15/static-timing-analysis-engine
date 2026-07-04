#pragma once
#include <string>
#include <vector>
#include <memory>
#include "pin.h"

namespace sta {

class Gate {
public:
    Gate(const std::string& name, const std::string& type);

    const std::string& get_name() const { return name_; }
    const std::string& get_type() const { return type_; }

    void add_pin(std::unique_ptr<Pin> pin);
    const std::vector<std::unique_ptr<Pin>>& get_pins() const { return pins_; }

    Pin* get_pin(const std::string& pin_name) const;

private:
    std::string name_;
    std::string type_;
    std::vector<std::unique_ptr<Pin>> pins_;
};

} // namespace sta
