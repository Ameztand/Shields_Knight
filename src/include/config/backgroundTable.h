#pragma once

#include <cstdint>//为了uint32_t

#include "include/common.h"
#include "include/backgroundHandle.h"
#include "include/config/rectTable.h"

#include <cstddef>//size_t
#include <array>

struct BackgroundConfig {
    //不再const
    Rect area;
    BackgroundHandle handle;
};

//配置背景数组
inline constexpr std::array<BackgroundConfig, 1> kNullBackgrounds {{ 
    { nullBackground , BackgroundHandle::NullBackground },
}};
inline constexpr std::array<BackgroundConfig, 1> kLobbyBackgrounds {{ 
    { lobbyBackground, BackgroundHandle::LobbyBackground },
}};


//按钮矩阵
struct BackgroundRange {
    const BackgroundConfig* data_ = nullptr;
    size_t count_  = 0;

    const size_t size() const { return count_ ; }

    //配合for循环使用
    const BackgroundConfig* begin() const { return data_; }
    const BackgroundConfig* end() const { return data_ + count_ ; }
    bool empty() const { return count_  == 0; }
};

//按钮对照表
inline constexpr std::array<BackgroundRange, kBackgroundHandleCount> kBackgroundTable {{
    {},                                          // null
    { kNullBackgrounds.data(),  kNullBackgrounds.size()  },  // NullBackground
    { kLobbyBackgrounds.data(), kLobbyBackgrounds.size() }  // LobbyBackground
}};