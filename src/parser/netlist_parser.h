#pragma once
#include <string>
#include <memory>
#include "core/circuit.h"

namespace sta {

class NetlistParser {
public:
    static std::unique_ptr<Circuit> parse(const std::string& filepath);
};

} // namespace sta
