#include "topo_sort.h"
#include <unordered_map>
#include <queue>

namespace sta {

std::vector<Node*> TopoSort::sort(const TimingGraph* tg) {
    std::vector<Node*> order;
    std::unordered_map<Node*, int> in_degree;
    std::queue<Node*> q;

    for (const auto& node_ptr : tg->get_nodes()) {
        Node* node = node_ptr.get();
        int degree = node->get_incoming_edges().size();
        in_degree[node] = degree;
        if (degree == 0) {
            q.push(node);
        }
    }

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();
        order.push_back(curr);

        for (Edge* edge : curr->get_outgoing_edges()) {
            Node* next = edge->get_to();
            in_degree[next]--;
            if (in_degree[next] == 0) {
                q.push(next);
            }
        }
    }

    if (order.size() != tg->get_nodes().size()) {
        return {}; // Cycle detected
    }

    return order;
}

} // namespace sta
