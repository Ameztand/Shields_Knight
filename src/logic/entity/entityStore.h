#pragma once

#include <cstdint>//为了uint32_t

#include "include/common.h"
#include "logic/entity/entity.h"



#include <queue>
#include <vector>
#include <unordered_map>

class EntityStore {
private:
    uint32_t handle_ = 0;//实体对象handle，只增不减

    std::vector<Entity> entitys_;//仅自己状态的实体
    //std::queue<int> freeList_;//空位
    std::unordered_map<uint32_t, int> HandleToIndex_;//handle 到 index 的映射表

    int findIndex(const uint32_t handle) const;

public:
    uint32_t registerEntitys(const CardKind kind, const Vec2 pos, Section section, 
                         int atk, int cnt);
    uint32_t registerEntitys(const PlayerKind kind, const Vec2 pos, Team team,
                         int hpMax, float shieldMax, int speed);
    bool deleteEntitys(const uint32_t handle);

    const std::vector<Entity>& getAllEntitys() const;
    const Entity* getEntity(const uint32_t handle) const;
    Entity* getEntityRef(const uint32_t handle);

    const Entity* getPlayer(const uint32_t playerHandle) const;
    Entity* getPlayerRef(const uint32_t playerHandle);

    const Entity* getCard(const uint32_t cardHandle) const;
    Entity* getCardRef(const uint32_t cardHandle);

    //单独设计两个数据结构表示卡牌/玩家的数据？
    //半讲：拆法三条路（tagged union / 继承+基类指针池 / 两张独立表），
    // 判据是"出现第三种实体"或"字段并集让空转变成 bug 源"。
    // 你现在 Entity 是并集（hp_/shield_ 只对玩家有意义、cardKind_/playerKind_ 二选一），
    // 还能忍；一旦再加两种实体，并集会开始撒谎。现在不急。

    void initEntityStore();
};
