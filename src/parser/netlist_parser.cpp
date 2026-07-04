#include "netlist_parser.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace sta {

std::unique_ptr<Circuit> NetlistParser::parse(const std::string& filepath) {
    auto circuit = std::make_unique<Circuit>();
    
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open netlist file: " << filepath << std::endl;
        return circuit;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string token;
        iss >> token;
        if (token.empty()) continue;

        if (token == "INPUT") {
            std::string net_name;
            iss >> net_name;
            circuit->add_primary_input(net_name);
        } else if (token == "OUTPUT") {
            std::string net_name;
            iss >> net_name;
            circuit->add_primary_output(net_name);
        } else {
            std::string gate_type = token;
            std::string inst_name;
            iss >> inst_name;
            
            Gate* gate = circuit->create_gate(inst_name, gate_type);
            
            std::vector<std::string> net_names;
            std::string net_name;
            while (iss >> net_name) {
                net_names.push_back(net_name);
            }

            for (size_t i = 0; i < net_names.size(); ++i) {
                Pin::Direction dir = (i == net_names.size() - 1) ? Pin::Direction::OUTPUT : Pin::Direction::INPUT;
                
                // Name pins somewhat sensibly (e.g., A, B for inputs, Y or Q for output)
                std::string pin_name;
                if (dir == Pin::Direction::OUTPUT) {
                    pin_name = (gate_type == "DFF") ? "Q" : "Y";
                } else {
                    if (gate_type == "DFF") {
                        pin_name = (i == 0) ? "CLK" : "D";
                    } else {
                        pin_name = std::string(1, 'A' + i);
                    }
                }

                auto pin = std::make_unique<Pin>(inst_name + ":" + pin_name, dir);
                
                Net* net = circuit->create_net(net_names[i]);
                net->add_pin(pin.get());
                pin->set_net(net);
                
                gate->add_pin(std::move(pin));
            }
        }
    }
    return circuit;
}

} // namespace sta
