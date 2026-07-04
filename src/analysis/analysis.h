#pragma once

namespace sta {

class Analysis {
public:
    virtual ~Analysis() = default;
    virtual void run() = 0;
};

} // namespace sta
