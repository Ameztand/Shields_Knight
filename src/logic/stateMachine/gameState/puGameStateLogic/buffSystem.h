#pragma once

#include <vector>
#include <cstddef>//size_t
#include <cstdint>//uint32_t
#include <unordered_map>

#include "buffView.h"

struct BuffConfig{
    uint32_t handle;
    BuffType type;

    //生效的phase?
};

struct Buff{
    BuffConfig status;

    int level;//等级(部分buff有等级,部分没有没有等级，查表确定)
    int duration;//持续时间(单位:回合)
};


class BuffSystem{
private:
    uint32_t handle_;//只加不减
    std::vector<Buff> buffs_;
    std::unordered_map<uint32_t, int> buffHandleToIndex_;

    int getBuffIndex(uint32_t buffHandle) const;

    bool removeBuff(int index);
    bool updateBuff(int index);//单独更新
public:
    uint32_t appendBuff(BuffView view);
    bool removeBuff(uint32_t buffHandle);
    
    const Buff* getBuff(uint32_t buffHandle) const;
    bool updateBuff(uint32_t buffHandle);//单独更新
};
