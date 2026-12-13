#pragma once

#include "include/box.h"
#include "include/common.h"

enum class ItemType
{
    Button,
    Entity,
};

//类型，(int)Kind，碰撞箱
struct RenderDataItem
{
    //二选一
    ItemType type_;
    int enumKind_;//ButtonHandle或EntityKind，转义为int
    int enumSubKind_ = 0;//CardKind / PlayerKind，仅实体(EntityKind包含转椅类型数据)
    
    Box box_;
    Vec2 assetOffset_ = Vec2{};//仅实体，美术偏移量，用于渲染时调整位置//后面改为查表
    Vec2 boxOffset_ = Vec2{};//仅按钮（血条），改变按钮box大小的，慎用！//后面改成百分比？

    bool enabled_ = false;//仅按钮

    bool isHeld_ = false;//仅实体
    bool isDragged_ = false;//仅实体
    bool isClicked_ = false;//仅按钮
    bool isLongTimePressed_ = false;//仅按钮
    bool isHover_ = false;
    bool isLongTimeHover_ = false;

    int hp_ = 0;//仅玩家
    int shield_ = 0;//仅玩家


    explicit RenderDataItem(ItemType kind, int enumKind, Box box)
        : type_(kind), enumKind_(enumKind), box_(box) {}
};