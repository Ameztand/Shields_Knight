#pragma once

#include <cstddef>   // size_t

enum class ButtonPhase{
    Null,
    LobbyAll,
    SelectAll,
    PauseAll,
    PuGame,//临时占位
    PuGameActivePhase,
    COUNT
};

inline constexpr size_t kButtonPhaseCount = (size_t)ButtonPhase::COUNT;
