#pragma once

#include <cstdint>//为了uint32_t
#include <cstddef>//size_t
#include <array>

#include "include/buttonPhase.h"
#include "include/buttonHandle.h"

struct ButtonPhaseConfig {
    ButtonHandle handle;
    bool enabled;//是否启用(变灰)
};


inline constexpr std::array<ButtonPhaseConfig, 1> kLobbyAll {{
    { ButtonHandle::LobbyStart, true }
}};

inline constexpr std::array<ButtonPhaseConfig, 3> kSelectAll {{
    { ButtonHandle::SelectLeft, false }, 
    { ButtonHandle::SelectMiddle, false }, 
    { ButtonHandle::SelectRight, true }
}};

inline constexpr std::array<ButtonPhaseConfig, 3> kPauseAll {{
    { ButtonHandle::PauseResume, true }, 
    { ButtonHandle::PauseRestart, true }, 
    { ButtonHandle::PauseBackLobby, true }
}};

inline constexpr std::array<ButtonPhaseConfig, 5> kPuGame {{
    { ButtonHandle::PuGameTest, true },
    { ButtonHandle::PuGameMyHp, false },
    { ButtonHandle::PuGameEnemyHp, false },
    { ButtonHandle::PuGameMyShield, false },
    { ButtonHandle::PuGameEnemyShield, false }
}};

inline constexpr std::array<ButtonPhaseConfig, 6> kPuGameActivePhase {{
    { ButtonHandle::PuGameTest, true }, 
    { ButtonHandle::PuGameConfirm, true },
    { ButtonHandle::PuGameMyHp, false },
    { ButtonHandle::PuGameEnemyHp, false },
    { ButtonHandle::PuGameMyShield, false },
    { ButtonHandle::PuGameEnemyShield, false }
}};

//按钮矩阵
struct ButtonPhaseRange {
    const ButtonPhaseConfig* data_ = nullptr;
    size_t count_  = 0;

    const size_t size() const { return count_ ; }

    //配合for循环使用
    const ButtonPhaseConfig* begin() const { return data_; }
    const ButtonPhaseConfig* end() const { return data_ + count_ ; }
    bool empty() const { return count_  == 0; }
};

//按钮对照表
inline constexpr std::array<ButtonPhaseRange, kButtonPhaseCount> kButtonPhaseTable {{
    {},                                          // null
    { kLobbyAll.data(),  kLobbyAll.size()  },  // LobbyAll
    { kSelectAll.data(), kSelectAll.size() },  // SelectAll
    { kPauseAll.data(),  kPauseAll.size()  },  // PauseAll
    { kPuGame.data(), kPuGame.size() },            // PuGame  ← 改这行
    { kPuGameActivePhase.data(), kPuGameActivePhase.size() }, // PuGameActivePhase
}};
