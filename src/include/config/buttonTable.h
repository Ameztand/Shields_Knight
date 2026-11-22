#pragma once

#include <cstdint>//为了uint32_t

#include "include/common.h"
#include "include/buttonKind.h"
#include "include/buttonHandle.h"
#include "include/gameStateKind.h"
#include "include/config/buttonTableRect.h"




#include <cstddef>//size_t
#include <array>

struct ButtonConfig {
    //不再const
    Rect area;
    ButtonKind kind;
    ButtonHandle handle;

//     explicit ButtonConfig(Rect area, ButtonKind kind)
//         : area(area), kind(kind) {}
   };

//配置单状态按钮数组
inline constexpr std::array<ButtonConfig, 2> kLobbyButtons {{ 
    { lobbyBackground, ButtonKind::Background, ButtonHandle::LobbyBackground },
    { lobbystartButton , ButtonKind::NormalUIButton, ButtonHandle::LobbyStart }
}};
inline constexpr std::array<ButtonConfig, 4> kSelectButtons {{ 
    { nullBackground , ButtonKind::Background, ButtonHandle::NullBackground },
    { selectLeftButton ,ButtonKind::NormalUIButton, ButtonHandle::SelectLeft },
    { selectMiddleButton, ButtonKind::NormalUIButton, ButtonHandle::SelectMiddle }, 
    { selectRightButton, ButtonKind::NormalUIButton, ButtonHandle::SelectRight } 
}};
inline constexpr std::array<ButtonConfig, 3> kPauseButtons {{ 
    //{ nullBackground , ButtonKind::Background, ButtonHandle::NullBackground },
    { pauseLeftButton, ButtonKind::NormalUIButton, ButtonHandle::PauseResume },
    { pauseMiddleButton, ButtonKind::NormalUIButton, ButtonHandle::PauseRestart }, 
    { pauseRightButton, ButtonKind::NormalUIButton, ButtonHandle::PauseBackLobby }
}};
inline constexpr std::array<ButtonConfig, 2> kPuGameButtons{ {
    { nullBackground , ButtonKind::Background, ButtonHandle::NullBackground },
    { puGameTestButton, ButtonKind::NormalUIButton, ButtonHandle::PuGameTest }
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
