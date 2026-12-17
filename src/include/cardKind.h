#pragma once

#include <cstddef>//size_t

enum class CardKind
{
    Null,
    testAOneSkill,
    Sword,
    COUNT
};

inline constexpr size_t kCardKindCount = (size_t)CardKind::COUNT;
