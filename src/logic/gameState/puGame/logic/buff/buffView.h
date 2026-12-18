#pragma once

#include <cstddef>//size_t

enum class BuffType{
    None,
    SpeedPower,
    AttackPower,
    COUNT
};

inline constexpr size_t kBuffTypeCount = (size_t)BuffType::COUNT;

//buff没有belong，靠外界持有handle
struct BuffView{
    BuffType type;
    int level;//等级(部分buff有等级,部分没有没有等级，查表确定)
    int duration;//持续时间(单位:回合)
};
