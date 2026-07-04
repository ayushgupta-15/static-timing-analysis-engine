#include "timing_graph_builder.h"

namespace sta {

std::unique_ptr<TimingGraph> TimingGraphBuilder::build(const Circuit* circuit, const DelayModel* delay_model) {
    auto tg = std::make_unique<TimingGraph>();

    // Create ports
    for (const auto& pi : circuit->get_primary_inputs()) {
        tg->create_node(pi, Node::Type::PORT);
    }
    for (const auto& po : circuit->get_primary_outputs()) {
        tg->create_node(po, Node::Type::PORT);
    }

    // Create Pin nodes and internal arcs
    for (const auto& gate : circuit->get_gates()) {
        bool is_dff = (gate->get_type() == "DFF");
        
        std::vector<Node*> in_nodes;
        std::vector<Node*> out_nodes;

        for (const auto& pin : gate->get_pins()) {
            Node::Type type = Node::Type::PIN;
            if (is_dff) {
                if (pin->get_name().find("CLK") != std::string::npos) {
                    type = Node::Type::PIN;
                } else if (pin->get_name().find("D") != std::string::npos) {
                    type = Node::Type::VIRTUAL_PO;
                } else if (pin->get_name().find("Q") != std::string::npos) {
                    type = Node::Type::VIRTUAL_PI;
                }
            }
            Node* node = tg->create_node(pin->get_name(), type);
            pin->set_node(node);
            
            if (pin->get_direction() == Pin::Direction::INPUT) {
                in_nodes.push_back(node);
            } else {
                out_nodes.push_back(node);
            }
        }

        // Add internal timing arcs for combinational gates
        if (!is_dff) {
            for (Node* in_node : in_nodes) {
                for (Node* out_node : out_nodes) {
                    double delay = delay_model ? delay_model->get_delay(gate->get_type(), in_node->get_name(), out_node->get_name()) : 0.0;
                    tg->create_edge(in_node, out_node, delay);
                }
            }
        }
    }

    // Create net arcs (delay = 0.0 for now)
    for (const auto& net : circuit->get_nets()) {
        std::vector<Node*> sources;
        std::vector<Node*> sinks;

        Node* port_node = tg->get_node(net->get_name());
        if (port_node) {
            bool is_pi = false;
            for (const auto& pi : circuit->get_primary_inputs()) {
                if (pi == net->get_name()) is_pi = true;
            }
            if (is_pi) {
                sources.push_back(port_node);
            } else {
                sinks.push_back(port_node);
            }
        }

        for (Pin* pin : net->get_pins()) {
            Node* node = pin->get_node();
            if (pin->get_direction() == Pin::Direction::OUTPUT) {
                sources.push_back(node);
            } else {
                sinks.push_back(node);
            }
        }

        for (Node* src : sources) {
            for (Node* sink : sinks) {
                tg->create_edge(src, sink, 0.0);
            }
        }
    }

    return tg;
}

} // namespace sta
