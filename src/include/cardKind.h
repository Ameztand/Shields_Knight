#pragma once

#include <cstddef>//size_t

enum class CardKind
{
    Null,
    testAOneSkill,
    testATwoSkill,
    testAThreeSkill,
    testBOneSkill,
    COUNT
};

inline constexpr size_t kCardKindCount = (size_t)CardKind::COUNT;
