#pragma once

#include <cstdint>
#include <vector>



class BehaviorTree{
private:
    bool isRunning_ = true;

public:
    uint32_t test(const std::vector<uint32_t>& handles);

    bool isEnabled() const { return isRunning_; }

    void stop() { isRunning_ = false; }
};
