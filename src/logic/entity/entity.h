#pragma once

#include <cstdint>//为了uint32_t

#include "include/common.h"
#include "include/box.h"
#include "include/entityKind.h"
#include "include/cardKind.h"
#include "include/playerKind.h"

struct Section{
    int x = 0;
    int y = 0;
};

struct Entity {
    uint32_t handle_; // 0 = 无效,spawn 时分配，之后永不改//第三次了不要加const!!!!!
    EntityKind kind_ = EntityKind::Null;

    //二选一
    CardKind cardKind_ = CardKind::Null;
    PlayerKind playerKind_ = PlayerKind::Null;

    Box collisionBox_; // 碰撞箱是【派生的】，不存储其他

    //悬停
    //bool   isHovered = false;   // 派生：每帧由 updateHover 全量重算
    bool   isLongHover = false; // 派生
    double hoverTime = 0.0;     // 悬停计时用
    //挪成配置常量 kLongHoveeSec？
    double hoverThreshold = 1.0;//悬停阈值(单位不是毫秒！！！)

    //玩家数据
    int hp_ = 0;
    int hpMax_ = 10000;
    int shield_ = 0;
    float shieldMax_ = 0.8f;//根据最大生命值%计算

    //卡牌数据
    
    Section section ={0,0};//护盾区间
    int atk_ = 0;//攻击值
    int cnt_ = 0;//流转次数

    //void skill();改为指针函数

    
    

    explicit Entity(uint32_t handle, CardKind cardKind, Vec2 pos, float width, float height)
        : handle_(handle), kind_(EntityKind::Card), cardKind_(cardKind), collisionBox_{pos, width, height} {}
    
    explicit Entity(uint32_t handle, PlayerKind playerKind, Vec2 pos, float width, float height)
        : handle_(handle), kind_(EntityKind::Player), playerKind_(playerKind), collisionBox_{pos, width, height} {}
};