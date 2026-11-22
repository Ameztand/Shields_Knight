#pragma once

#include <cstdint>//为了uint32_t
#include <cstddef>//为了size_t
#include <array>//为了kAssetTable数组

#include "include/buttonHandle.h"
#include "include/view/fit.h"    // FitPolicy考虑分离？
#include "include/config/colorTable.h"

// 一件美术资源的全部说明。path == nullptr 表示"没有美术，画纯色"。
struct AssetSpec {
    const char* path   = nullptr; //美术路径
    FitPolicy   policy = FitPolicy::Contain;
    uint32_t    rgb    = colorOf(ColorKey::Green);  // 回退色，沿用 sf::Color::Green
    float       extraScale = 1.f;   // 视觉放大：只影响绘制，不影响命中
};

inline constexpr std::array<AssetSpec, kButtonHandleCount> kAssetTable {{
    {}, //Null
    { "./pic/background_null.png", FitPolicy::Contain, colorOf(ColorKey::White) }, //NullBackground

    { "./pic/background.png",      FitPolicy::Contain, colorOf(ColorKey::White) }, //LobbyBackground 
    { "./pic/LobbyStartButton.png", FitPolicy::Contain, colorOf(ColorKey::Green), 1.3f },//LobbyStart//1.3仅图像放大

    {}, {}, {}, // SelectLeft, SelectMiddle, SelectRight,
    {}, {}, {}, // PauseResume, PauseRestart, PauseBackLobby,
    {} // PuGameTest,

    // Null,
    // NullBackground,
    // LobbyBackground, LobbyStart, 
    // SelectLeft, SelectMiddle, SelectRight,
    // PauseResume, PauseRestart, PauseBackLobby,
    // PuGameTest,
    // COUNT
}};

inline const AssetSpec& assetOf(ButtonHandle handle) {
    return kAssetTable[static_cast<size_t>(handle)];
}
