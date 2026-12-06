#pragma once

#include <optional>

#include "include/common.h"
#include "include/gameStateKind.h"
#include "include/backgroundHandle.h"
#include "logic/contract/renderDataItem.h"


#include <vector>


struct RenderData{
    std::vector<GameStateKind> state_;//当前状态//压缩为cnt？
    std::vector<std::vector<RenderDataItem>> item_;//全部实体

    int bout_ = 0;
    BackgroundHandle Background_ = BackgroundHandle::Null;

    bool debugPanel_ = false;

    //临时调试：本帧鼠标设计坐标（鼠标不在设计区内时为空）
    std::optional<Position> mousePos_ = std::nullopt;
};
