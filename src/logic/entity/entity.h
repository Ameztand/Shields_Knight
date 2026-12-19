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
    uint32_t handle = 0; // 0 = 无效,spawn 时分配，之后永不改//第三次了不要加const!!!!!
    EntityKind kind = EntityKind::Null;

    //二选一
    CardKind cardKind = CardKind::Null;
    PlayerKind playerKind = PlayerKind::Null;

    Box box; // 碰撞箱是【派生的】，不存储其他

    float hoverThreshold = 3.0f; // 长悬停时间阈值（秒）
    float pressThreshold = 1.5f; // 长按时间阈值（秒）
};

enum class Team { None, Ally, Enemy };

struct Entity {
    EntityStatus status_;

    bool isAlive_ = true;//是否存活（这个表示血条是否空了）
    bool enabled_ = true;//是否启用(包括是否被交互，是否渲染)


    //玩家数据
    Team team_ = Team::Ally;
    int hp_ = 10000;
    int hpMax_ = 10000;
    int shield_ = 0;
    float shieldMax_ = 0.8f;//根据最大生命值%计算

    bool isAttack_ = true;//是否攻击态
    float negativeResistance_ = 1.0f; //负抗性//原始值为1.f,isAttack_的负抗性额外计算

    bool isBreak_ = false;//是否被破韧
    int breakCnt_ = 0;//破韧僵直剩余回合

    int speed_ = 100;//速度

    //卡牌数据
    
    Section section_ = {0,0};//护盾区间
    int atk_ = 2000;//攻击值
    int cnt_ = 0;//流转次数



    explicit Entity(uint32_t handle, CardKind cardKind, Vec2 centerPos,
                    Section section, int atk, int cnt)
    : status_{ handle, EntityKind::Card, cardKind, PlayerKind::Null, 
               Box(centerPos, 300.f, 400.f), 3.0f, 1.5f },
      section_(section),
      atk_(atk),
      cnt_(cnt)
    {}
    
    explicit Entity(uint32_t handle, PlayerKind playerKind, Vec2 centerPos,
                Team team, int hpMax, float shieldMax, int speed)
    : status_{ handle, EntityKind::Player, CardKind::Null, playerKind,
               Box(centerPos, 450.f, 600.f), 3.0f, 1.5f },
      team_(team),
      hp_(hpMax),
      hpMax_(hpMax),
      shield_(static_cast<int>(hpMax * shieldMax)),
      shieldMax_(shieldMax),
      speed_(speed)
    {}
};
