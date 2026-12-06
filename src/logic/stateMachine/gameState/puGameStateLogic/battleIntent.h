#pragma once

#include <cstdint>//为了uint32_t
#include "include/common.h"

struct BattleIntent {
    bool isClickTESTButton_ = false;
    bool isUpdatePhase_ = false;

    bool hasMouse_ = false;
    uint32_t heldCardID_ = 0;
    uint32_t heldPlayerID_ = 0;
    uint32_t hoverID_ = 0;
    uint32_t riseCardID_ = 0;//抬高卡牌ID
};