#pragma once

#include <cstdint>//为了uint32_t
#include "include/common.h"

struct BattleIntent {
    bool isClickTESTButton_ = false;
    bool isUpdatePhase_ = false;

    bool pressedThisFrame_  = false;   // ← 边沿：这一帧发生了按下
    uint32_t heldID_ = 0;//鼠标按下那一帧持有的id，松手就归零
};