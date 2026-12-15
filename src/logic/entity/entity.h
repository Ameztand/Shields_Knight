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

struct EntityStatus{
    uint32_t handle; // 0 = 无效,spawn 时分配，之后永不改//第三次了不要加const!!!!!
    EntityKind kind = EntityKind::Null;

    //二选一
    CardKind cardKind = CardKind::Null;
    PlayerKind playerKind = PlayerKind::Null;

    Box box; // 碰撞箱是【派生的】，不存储其他

    float hoverThreshold = 3.0f; // 长悬停时间阈值（秒）
    float pressThreshold = 1.5f; // 长按时间阈值（秒）
};

struct Entity {
    EntityStatus status_;


    //玩家数据
    int hp_ = 10000;
    int hpMax_ = 10000;
    int shield_ = 0;
    float shieldMax_ = 0.8f;//根据最大生命值%计算

    bool isAttack_ = true;//是否攻击态
    float negativeResistance_ = 1.0f; //负抗性//原始值为1.f,isAttack_的负抗性额外计算

    bool isBreak_ = false;//是否被破韧
    int breakCnt_ = 0;//破韧僵直剩余回合

    //卡牌数据
    
    Section section ={0,0};//护盾区间
    int atk_ = 2000;//攻击值
    int cnt_ = 0;//流转次数

    //void skill();改为指针函数

    
    

    explicit Entity(uint32_t handle, CardKind cardKind, Vec2 pos, float width, float height, float hoverThreshold = 3.0f, float pressThreshold = 1.5f)
        : status_( {handle, EntityKind::Card, cardKind, PlayerKind::Null, Box(pos, width, height), hoverThreshold, pressThreshold}) {}
    
    explicit Entity(uint32_t handle, PlayerKind playerKind, Vec2 pos, float width, float height, bool isAttack = true, float negativeResistance = 1.0f, float hoverThreshold = 3.0f, float pressThreshold = 1.5f)
        : isAttack_(isAttack), 
        negativeResistance_(negativeResistance),
        status_( {handle, EntityKind::Player, CardKind::Null, playerKind, Box(pos, width, height), hoverThreshold, pressThreshold}) {}
};