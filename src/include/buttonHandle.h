#pragma once

#include <cstddef>   // size_t

enum class ButtonHandle {
    Null,
    LobbyStart, 
    SelectLeft, SelectMiddle, SelectRight,
    PauseResume, PauseRestart, PauseBackLobby,
    PuGameTest, PuGameConfirm,
    PuGameMyHp, PuGameEnemyHp,PuGameMyShield,PuGameEnemyShield,
    COUNT
};

inline constexpr size_t kButtonHandleCount = static_cast<size_t>(ButtonHandle::COUNT);