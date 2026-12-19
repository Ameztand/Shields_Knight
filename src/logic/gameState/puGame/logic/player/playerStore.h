#pragma once

#include <cstdint>//为了uint32_t
#include <vector>

#include "logic/entity/entityStore.h"//全部struct定义靠实体池带来

struct PlayerView{
    PlayerKind kind;
    Vec2 center;
    int hpMax;
    float shieldMax;
    int speed;
    bool isAttack;
    float negativeResistance;
};

class PlayerStore{
private:
    EntityStore& pool_;

    std::vector<uint32_t> allys_;//玩家数组（上限三）
    std::vector<uint32_t> enemys_;//敌对目标数组（上限五）

public:
    //玩家持有引用，不提供实体池操作原子级操作
    uint32_t addPlayer(PlayerView view, Team team);
    bool removePlayer(uint32_t playerHandle);

    const Entity* getPlayer(uint32_t playerHandle) const;
    Entity* getPlayerRef(uint32_t playerHandle);

    const std::vector<uint32_t>& getAllys() const { return allys_; }
    const std::vector<uint32_t>& getEnemys() const { return enemys_; }

    Team getTeam(uint32_t playerHandle) const;

    explicit PlayerStore(EntityStore& pool) : pool_(pool) {}
};
