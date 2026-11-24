#pragma once

#include "include/common.h"
#include "include/gameStateKind.h"
#include "include/backgroundHandle.h"
#include "logic/contract/renderDataItem.h"


#include <vector>


struct RenderData{
    std::vector<GameStateKind> state_;//当前状态//压缩为cnt？
    std::vector<std::vector<RenderDataItem>> item_;//全部实体

    bool debugPanel_ = false;

    int bout_ = 0;
    BackgroundHandle Background_ = BackgroundHandle::Null;
};
