#pragma once

#include <cstddef>   // size_t

enum class ButtonKind {
    Null,
    Background,
    NormalUIButton,
    Role,
    Skill,
    BUFF,
    COUNT //哨兵
};

inline constexpr size_t kButtonKindCount = static_cast<size_t>(ButtonKind::COUNT);