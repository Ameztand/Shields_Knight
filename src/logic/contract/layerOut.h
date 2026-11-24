#pragma once

#include "renderDataItem.h"
#include "include/buttonHandle.h"
#include "include/backgroundHandle.h"

#include <vector>

struct LayerOut
{
    int enumLayerID_ = 0;
    std::vector<RenderDataItem> items_;
    BackgroundHandle Background_ = BackgroundHandle::Null;

    int bout_ = 0;
    //std::optional<int>???
};
