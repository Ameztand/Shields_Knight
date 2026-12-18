#pragma once

#include "include/buffKind.h"

struct BuffConfig{
    uint32_t handle;
    BuffKind kind;

    //生效的phase?
};

struct Buff{
    BuffConfig status;

    int level;//等级(部分buff有等级,部分没有没有等级，查表确定)
    int duration;//持续时间(单位:回合)

    explicit Buff(uint32_t handle, BuffKind kind, int level, int duration) 
        : status{handle, kind}, 
        level(level), 
        duration(duration) 
    {}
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
