#pragma once

#include <cstddef>   // size_t

enum class ButtonPhaseKind{
    LobbyAll,
    SelectAll,
    PauseAll,
    PuGameAll,
    PuGameActivePhase,
    COUNT
};

inline constexpr size_t kButtonPhaseKindCount = (size_t)ButtonPhaseKind::COUNT;
