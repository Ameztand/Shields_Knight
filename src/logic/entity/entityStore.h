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
    uint32_t registerEntitys(const CardKind kind, const Vec2 pos = {100.f, 100.f}, const float w = 200.f, const float h = 100.f);
    uint32_t registerEntitys(const PlayerKind kind, const Vec2 pos = {100.f, 100.f}, const float w = 200.f, const float h = 100.f);
    bool deleteEntitys(const uint32_t handle);

    const std::vector<Entity>& getAllEntitys() const;
    const Entity* getEntity(const uint32_t handle) const;
    Entity* getEntityRef(const uint32_t handle);

    void updateHover(const uint32_t handle, const double dt);
    void clearHover(const uint32_t handle);
    void clearAllHover();

    void initEntityStore();
};
