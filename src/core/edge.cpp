#include "edge.h"

namespace sta {

Edge::Edge(Node* from, Node* to, double delay)
    : from_(from), to_(to), delay_(delay) {}

} // namespace sta
