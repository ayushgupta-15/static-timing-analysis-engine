#pragma once

namespace sta {

class Node;

class Edge {
public:
    Edge(Node* from, Node* to, double delay = 0.0);

    Node* get_from() const { return from_; }
    Node* get_to() const { return to_; }
    
    double get_delay() const { return delay_; }
    void set_delay(double delay) { delay_ = delay; }

private:
    Node* from_;
    Node* to_;
    double delay_;
};

} // namespace sta
