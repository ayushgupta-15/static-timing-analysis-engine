#include "techlib_parser.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace sta {

std::unique_ptr<LookupDelayModel> TechLibParser::parse(const std::string& filepath) {
    auto model = std::make_unique<LookupDelayModel>();
    
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open techlib file: " << filepath << std::endl;
        return model;
    }

    try {
        json j;
        file >> j;
        
        for (auto& [gate_type, properties] : j.items()) {
            if (properties.contains("delay")) {
                model->add_gate_delay(gate_type, properties["delay"].get<double>());
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error parsing techlib JSON: " << e.what() << std::endl;
    }
    
    return model;
}

} // namespace sta
