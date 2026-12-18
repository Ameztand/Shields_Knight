#pragma once

#include <vector>
#include <cstdint>//uint32_t
#include <unordered_map>

#include "buff.h"


class BuffPool{
private:
    uint32_t handle_ = 0;//只加不减

    std::vector<Buff> buffs_;
    std::unordered_map<uint32_t, int> HandleToIndex_;//handle到buffs_的索引映射

    int findIndex(const uint32_t handle) const;
public:
    uint32_t registerBuff(const BuffKind kind, int level, int duration);
    bool deleteBuff(const uint32_t handle);

    const std::vector<Buff>& getAllBuffs() const { return buffs_; }
    const Buff* getBuff(const uint32_t handle) const;
    Buff* getBuffRef(const uint32_t handle);

    void initBuffStore();
};
