#include "pin.h"

namespace sta {

Pin::Pin(const std::string& name, Direction direction)
    : name_(name), direction_(direction) {}

} // namespace sta
