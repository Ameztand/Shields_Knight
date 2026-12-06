#pragma once

#include "include/common.h"


#include <cstdint>//为了uint32_t
#include <optional>

struct InteractContext;
struct BattleIntent;
class EntityStore;

class Interact {
private:
    uint32_t heldCardID_ = 0;
    uint32_t heldPlayerID_ = 0;
    uint32_t hoverID_ = 0;//悬停实体ID//这里表示鼠标悬停在对象上，不代表要渲染悬停效果
    uint32_t draggedID_ = 0;

    uint32_t riseCardID_ = 0;//抬高卡牌ID

    Vec2 grabOffset_  = {0,0};//抓取差，在抓取那一刻计算实体中心和鼠标位置的差值


    bool isCard(const EntityStore& pool, uint32_t id) const;
    uint32_t deriveRise(const EntityStore& pool) const;
public:
    void tick(InteractContext &ctx);
    void submitBattleIntent(BattleIntent& out);

    uint32_t getDraggedID() { return draggedID_; }
    uint32_t getRiseCardID() { return riseCardID_; }
    Vec2 getGrabOffset() { return grabOffset_; }
};