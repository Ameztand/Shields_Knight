#pragma once

#include <cstddef>   // size_t

enum class BackgroundHandle {
    Null,
    NullBackground,
    LobbyBackground,
    COUNT
};

inline constexpr size_t kBackgroundHandleCount = static_cast<size_t>(BackgroundHandle::COUNT);