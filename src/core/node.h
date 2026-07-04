#pragma once
#include <string>
#include <vector>
#include <limits>

namespace sta {

class Edge;

class Node {
public:
    enum class Type {
        PIN,
        PORT,
        VIRTUAL_PI, // Virtual Primary Input (e.g., FF Q)
        VIRTUAL_PO  // Virtual Primary Output (e.g., FF D)
    };

    Node(const std::string& name, Type type);

    const std::string& get_name() const { return name_; }
    Type get_type() const { return type_; }

    void add_incoming_edge(Edge* edge);
    void add_outgoing_edge(Edge* edge);

    const std::vector<Edge*>& get_incoming_edges() const { return incoming_edges_; }
    const std::vector<Edge*>& get_outgoing_edges() const { return outgoing_edges_; }

    void set_arrival_time(double at) { arrival_time_ = at; }
    double get_arrival_time() const { return arrival_time_; }

    void set_required_time(double rt) { required_time_ = rt; }
    double get_required_time() const { return required_time_; }

    double get_slack() const { return required_time_ - arrival_time_; }

private:
    std::string name_;
    Type type_;
    std::vector<Edge*> incoming_edges_;
    std::vector<Edge*> outgoing_edges_;

    double arrival_time_{ -std::numeric_limits<double>::infinity() };
    double required_time_{ std::numeric_limits<double>::infinity() };
};

} // namespace sta
