#pragma once

#include <cstdint>//为了uint32_t
#include "include/common.h"

struct InteractIntent {
    bool isClickTESTButton = false;
    bool isUpdatePhase = false;

    bool click = false;
    bool drag = false;
    uint32_t heldID = 0;//鼠标按下那一帧持有的id，松手就归零
};