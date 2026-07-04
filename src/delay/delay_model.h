#pragma once
#include <string>
#include <stdexcept>
#include <unordered_map>

namespace sta {

class DelayModel {
public:
    virtual ~DelayModel() = default;
    
    // Abstract method to get delay across a gate from an input pin to an output pin
    virtual double get_delay(const std::string& gate_type, const std::string& from_pin, const std::string& to_pin) const = 0;
};

class FixedDelayModel : public DelayModel {
public:
    FixedDelayModel(double default_delay = 0.0) : default_delay_(default_delay) {}
    
    double get_delay(const std::string& gate_type, const std::string& from_pin, const std::string& to_pin) const override;

private:
    double default_delay_;
};

class LookupDelayModel : public DelayModel {
public:
    void add_gate_delay(const std::string& gate_type, double delay);
    double get_delay(const std::string& gate_type, const std::string& from_pin, const std::string& to_pin) const override;

private:
    std::unordered_map<std::string, double> delays_;
};

class SlewDelayModel : public DelayModel {
public:
    double get_delay(const std::string& gate_type, const std::string& from_pin, const std::string& to_pin) const override;
};

} // namespace sta
