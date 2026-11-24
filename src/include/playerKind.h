#pragma once

#include <cstddef>//size_t
enum class PlayerKind
{
    Null,
    testPlayer,
    testEnemy,
    COUNT
};

inline constexpr size_t kPlayerKindCount = (size_t)PlayerKind::COUNT;
