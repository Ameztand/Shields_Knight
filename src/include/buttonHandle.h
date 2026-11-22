#pragma once

#include <cstddef>   // size_t

enum class ButtonHandle {
    Null,
    NullBackground,
    LobbyBackground, LobbyStart, 
    SelectLeft, SelectMiddle, SelectRight,
    PauseResume, PauseRestart, PauseBackLobby,
    PuGameTest,
    COUNT
};

inline constexpr size_t kButtonHandleCount = static_cast<size_t>(ButtonHandle::COUNT);