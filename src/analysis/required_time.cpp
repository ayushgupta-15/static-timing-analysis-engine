#include "required_time.h"
#include <algorithm>
#include <cmath>

namespace sta {

void RequiredTimePropagation::propagate(const std::vector<Node*>& topo_order, double clock_period) {
    for (auto it = topo_order.rbegin(); it != topo_order.rend(); ++it) {
        Node* node = *it;
        
        if (node->get_type() == Node::Type::PORT || node->get_type() == Node::Type::VIRTUAL_PO) {
            if (node->get_required_time() == std::numeric_limits<double>::infinity()) {
                if (node->get_outgoing_edges().empty()) {
                    node->set_required_time(clock_period);
                }
            }
        }

        if (!node->get_outgoing_edges().empty()) {
            double min_rt = std::numeric_limits<double>::infinity();
            for (Edge* edge : node->get_outgoing_edges()) {
                Node* succ = edge->get_to();
                double rt = succ->get_required_time() - edge->get_delay();
                if (rt < min_rt) {
                    min_rt = rt;
                }
            }
            node->set_required_time(min_rt);
        }
    }
}

std::vector<Node*> RequiredTimePropagation::extract_critical_path(const TimingGraph* tg) {
    std::vector<Node*> path;
    
    Node* min_slack_node = nullptr;
    double min_slack = std::numeric_limits<double>::infinity();
    
    for (const auto& node_ptr : tg->get_nodes()) {
        Node* node = node_ptr.get();
        if (node->get_type() == Node::Type::PORT || node->get_type() == Node::Type::VIRTUAL_PO) {
            if (node->get_outgoing_edges().empty() && node->get_slack() < min_slack) {
                min_slack = node->get_slack();
                min_slack_node = node;
            }
        }
    }

    if (!min_slack_node) return path;

    Node* curr = min_slack_node;
    while (curr) {
        path.push_back(curr);
        
        Node* next_curr = nullptr;
        for (Edge* edge : curr->get_incoming_edges()) {
            Node* pred = edge->get_from();
            if (std::abs(pred->get_arrival_time() + edge->get_delay() - curr->get_arrival_time()) < 1e-6) {
                next_curr = pred;
                break;
            }
        }
        curr = next_curr;
    }
    
    std::reverse(path.begin(), path.end());
    return path;
}

} // namespace sta
