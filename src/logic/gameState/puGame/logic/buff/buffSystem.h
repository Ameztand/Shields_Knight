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

enum class BuffOverlay{
    Null,
    Independent,//独立
    Level,//叠加等级不加时间
    Duration,//叠加时间不加等级
    Replace,//替换（覆盖旧的）
    // SelectUp,//等级和时间都取大值
    // SelectDown,//等级和时间都取小值
    COUNT
};

enum class BuffState{
    None,//没找到buff
    Continue,//持续
    Expired,//刚过期
    COUNT
};


class BuffSystem{
private:
    uint32_t handle_;//只加不减
    std::vector<Buff> buffs_;
    std::unordered_map<uint32_t, int> buffHandleToIndex_;

    int getBuffIndex(uint32_t buffHandle) const;

    bool removeBuff(int index);
    BuffState updateBuff(int index);//单独更新
public:
    uint32_t appendBuff(BuffView view);
    bool removeBuff(uint32_t buffHandle);
    
    const Buff* getBuff(uint32_t buffHandle) const;
    BuffState updateBuff(uint32_t buffHandle);//单独更新

    BuffOverlay getOverlay(BuffType type) const;
    void overlayBuff(uint32_t beLeftBuffHandle, BuffView view, BuffOverlay overlay);
};
