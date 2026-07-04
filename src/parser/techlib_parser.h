#pragma once
#include <string>
#include <memory>
#include "delay/delay_model.h"

namespace sta {

class TechLibParser {
public:
    static std::unique_ptr<LookupDelayModel> parse(const std::string& filepath);
};

} // namespace sta
