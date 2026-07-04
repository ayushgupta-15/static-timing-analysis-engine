#include "arrival_time.h"
#include <algorithm>

namespace sta {

void ArrivalTimePropagation::propagate(const std::vector<Node*>& topo_order) {
    for (Node* node : topo_order) {
        if (node->get_type() == Node::Type::PORT || node->get_type() == Node::Type::VIRTUAL_PI) {
            if (node->get_arrival_time() == -std::numeric_limits<double>::infinity()) {
                if (node->get_incoming_edges().empty()) {
                    node->set_arrival_time(0.0);
                }
            }
        }

        if (!node->get_incoming_edges().empty()) {
            double max_at = -std::numeric_limits<double>::infinity();
            for (Edge* edge : node->get_incoming_edges()) {
                Node* pred = edge->get_from();
                double arrival = pred->get_arrival_time() + edge->get_delay();
                if (arrival > max_at) {
                    max_at = arrival;
                }
            }
            node->set_arrival_time(max_at);
        }
    }
}

} // namespace sta
