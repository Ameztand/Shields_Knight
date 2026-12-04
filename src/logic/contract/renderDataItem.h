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
    
    //二选一
    Box box_;
    Rect rect_;

    Vec2 offset_ = Vec2{};//仅实体，偏移量，用于渲染时调整位置//后面改为查表

    bool isHeld_ = false;//仅实体
    bool isDragged_ = false;//仅实体
    bool isClicked_ = false;//仅按钮
    bool isLongTimePressed_ = false;//仅按钮
    bool isHover_ = false;
    bool isLongTimeHover_ = false;

    int hp_ = 0;//仅玩家
    int shield_ = 0;//仅玩家


    explicit RenderDataItem(int enumKind, Box box)
        : type_(ItemType::Entity), enumKind_(enumKind), box_(box), rect_(Position{0, 0}, 0, 0) {
            rect_.width = (int)box.width;
            rect_.height = (int)box.height;
            rect_.pos = {(int)box.pos.x - rect_.width / 2, (int)box.pos.y - rect_.height / 2};
        }

    explicit RenderDataItem(int enumKind, Rect rect)
        : type_(ItemType::Button), enumKind_(enumKind), box_(Vec2{0.f, 0.f}, 0.f, 0.f), rect_(rect) {
            box_.width = (float)rect_.width;
            box_.width = (float)rect_.width;
            box_.height = (float)rect_.height;
            box_.pos = {(float)rect_.pos.x + rect_.width / 2, (float)rect_.pos.y + rect_.height / 2};
        }
};