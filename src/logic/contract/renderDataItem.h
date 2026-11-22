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
    
    //二选一
    Box box_;
    Rect rect_;

    bool isHeld_ = false;//仅实体
    bool isDragged_ = false;//仅实体
    bool isClicked_ = false;//仅按钮
    bool isLongTimePressed_ = false;//仅按钮
    bool isHover_ = false;
    bool isLongTimeHover_ = false;

    int hp_ = 0;//仅玩家
    int shield_ = 0;//仅玩家

    char* asset_ = nullptr;//美术接口？

    explicit RenderDataItem(int enumKind, Box box)
        : type_(ItemType::Entity), enumKind_(enumKind), box_(box), rect_(Position{0, 0}, 0, 0) {}

    explicit RenderDataItem(int enumKind, Rect rect)
        : type_(ItemType::Button), enumKind_(enumKind), box_(Vec2{}, 0.f, 0.f), rect_(rect) {}
};