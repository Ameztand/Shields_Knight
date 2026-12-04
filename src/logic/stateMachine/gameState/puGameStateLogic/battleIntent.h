#pragma once

#include <cstdint>//为了uint32_t
#include "include/common.h"

struct BattleIntent {
    bool isClickTESTButton_ = false;
    bool isUpdatePhase_ = false;

    bool hasMouse_ = false;
    uint32_t hitCardID_ = 0;//被选中（不是持有），最上层实体

    //临时
    Position mousePos = {0,0};
    bool fallingMouse = false;
    bool pressMouse = false;//长按
    bool raiseMouse = false;
    float dt = 0.0f;
};