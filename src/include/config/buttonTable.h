#pragma once

#include <cstdint>//为了uint32_t

#include "include/common.h"
#include "include/buttonHandle.h"
#include "include/gameStateKind.h"
#include "include/config/rectTable.h"

#include <cstddef>//size_t
#include <array>

struct Button {
    Box area;//按钮区域
    ButtonHandle handle;//按钮句柄
    float hoverThreshold = 1.0f; // 长悬停时间阈值（秒）
    float pressThreshold = 1.5f; // 长按时间阈值（秒）
};

//配置单状态按钮数组
inline constexpr std::array<Button, 1> kLobbyButtons {{ 
    { lobbystartButton , ButtonHandle::LobbyStart }
}};
inline constexpr std::array<Button, 3> kSelectButtons {{ 
    { selectLeftButton ,ButtonHandle::SelectLeft },
    { selectMiddleButton, ButtonHandle::SelectMiddle }, 
    { selectRightButton, ButtonHandle::SelectRight } 
}};
inline constexpr std::array<Button, 3> kPauseButtons {{ 
    { pauseLeftButton, ButtonHandle::PauseResume },
    { pauseMiddleButton, ButtonHandle::PauseRestart }, 
    { pauseRightButton, ButtonHandle::PauseBackLobby }
}};
inline constexpr std::array<Button, 6> kPuGameButtons{ {
    { puGameTestButton, ButtonHandle::PuGameTest },
    { puGameConfirmButton, ButtonHandle::PuGameConfirm },
    { puGameMyHp, ButtonHandle::PuGameMyHp },
    { puGameEnemyHp, ButtonHandle::PuGameEnemyHp },
    { puGameMyShield, ButtonHandle::PuGameMyShield },
    { puGameEnemyShield, ButtonHandle::PuGameEnemyShield }
} };

//按钮矩阵
struct ButtonRange {
    const Button* data_ = nullptr;
    size_t count_  = 0;

    const size_t size() const { return count_ ; }

    //配合for循环使用
    const Button* begin() const { return data_; }
    const Button* end() const { return data_ + count_ ; }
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
