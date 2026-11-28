#pragma once

#include <cstdint>//为了uint32_t

#include "include/common.h"
#include "include/buttonHandle.h"
#include "include/gameStateKind.h"
#include "include/config/rectTable.h"

#include <cstddef>//size_t
#include <array>

struct ButtonConfig {
    //不再const
    Rect area;
    ButtonHandle handle;
};

struct ButtonStatus{

    ButtonConfig config;
};

//inline constexpr ButtonConfig lobbystartButton {lobbystartButton, ButtonHandle::LobbyStart};

//配置单状态按钮数组
inline constexpr std::array<ButtonConfig, 1> kLobbyButtons {{ 
    { lobbystartButton , ButtonHandle::LobbyStart }
}};
inline constexpr std::array<ButtonConfig, 3> kSelectButtons {{ 
    { selectLeftButton ,ButtonHandle::SelectLeft },
    { selectMiddleButton, ButtonHandle::SelectMiddle }, 
    { selectRightButton, ButtonHandle::SelectRight } 
}};
inline constexpr std::array<ButtonConfig, 3> kPauseButtons {{ 
    { pauseLeftButton, ButtonHandle::PauseResume },
    { pauseMiddleButton, ButtonHandle::PauseRestart }, 
    { pauseRightButton, ButtonHandle::PauseBackLobby }
}};
inline constexpr std::array<ButtonConfig, 1> kPuGameButtons{ {
    { puGameTestButton, ButtonHandle::PuGameTest }
} };

//按钮矩阵
struct ButtonRange {
    const ButtonConfig* data_ = nullptr;
    size_t count_  = 0;

    const size_t size() const { return count_ ; }

    //配合for循环使用
    const ButtonConfig* begin() const { return data_; }
    const ButtonConfig* end() const { return data_ + count_ ; }
    bool empty() const { return count_  == 0; }
};

//按钮对照表
inline constexpr std::array<ButtonRange, kStateCount> kButtonTable {{
    {},                                          // null
    { kLobbyButtons.data(),  kLobbyButtons.size()  },  // Lobby
    { kSelectButtons.data(), kSelectButtons.size() },  // Select
    { kPauseButtons.data(),  kPauseButtons.size()  },  // Pause
    { kPuGameButtons.data(), kPuGameButtons.size() },            // PuGame  ← 改这行
}};
