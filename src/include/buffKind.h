#pragma once

#include <cstddef>//size_t

enum class BuffKind{
    None,
    SpeedPower,
    AttackPower,
    COUNT
};

inline constexpr size_t kBuffKindCount = (size_t)BuffKind::COUNT;
