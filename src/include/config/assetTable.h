#pragma once

#include <cstdint>//为了uint32_t
#include <cstddef>//为了size_t
#include <array>//为了kAssetTable数组

#include "include/buttonHandle.h"
#include "include/backgroundHandle.h"
#include "include/view/fit.h"    // FitPolicy考虑分离？
#include "include/config/colorTable.h"
#include "include/cardKind.h"
#include "include/playerKind.h"

// 一件美术资源的全部说明。path == nullptr 表示"没有美术，画纯色"。
struct AssetSpec {
    const char* path   = nullptr; //美术路径
    FitPolicy   policy = FitPolicy::Contain;
    uint32_t    rgb    = colorOf(ColorKey::Green);  // 回退色，沿用 sf::Color::Green
    float       extraScale = 1.f;   // 视觉放大：只影响绘制，不影响命中
};

// 按钮美术资源表
inline constexpr std::array<AssetSpec, kButtonHandleCount> kAssetNormalButtonTable {{
    {}, //Null
    { "./pic/LobbyStartButton.png", FitPolicy::Contain, colorOf(ColorKey::Green), 1.3f },//LobbyStart//1.3仅图像放大

    { {}, FitPolicy::Contain, colorOf(ColorKey::Green)}, // SelectLeft
    { {}, FitPolicy::Contain, colorOf(ColorKey::Green)}, // SelectMiddle, 
    { {}, FitPolicy::Contain, colorOf(ColorKey::Green)}, // SelectRight,
    {}, // PauseResume
    {}, // PauseRestart
    {}, // PauseBackLobby
    {}, // PuGameTest, 
    { {}, FitPolicy::Contain, colorOf(ColorKey::Green)},// PuGameConfirm
    { {}, FitPolicy::Contain, colorOf(ColorKey::Red)},// PuGameMyHp
    { {}, FitPolicy::Contain, colorOf(ColorKey::Red)},// PuGameEnemyHp
    { {}, FitPolicy::Contain, colorOf(ColorKey::Celadon)},// PuGameMyShield
    { {}, FitPolicy::Contain, colorOf(ColorKey::Celadon)}// PuGameEnemyShield


    // Null,
    // LobbyStart, 
    // SelectLeft, SelectMiddle, SelectRight,
    // PauseResume, PauseRestart, PauseBackLobby,
    // PuGameTest,
}};

// 按钮美术资源表
inline constexpr std::array<AssetSpec, kButtonHandleCount> kAssetGaryButtonTable {{
    {}, //Null
    { "./pic/LobbyStartButton.png", FitPolicy::Contain, colorOf(ColorKey::Gray), 1.3f },//LobbyStart//1.3仅图像放大

    { {}, FitPolicy::Contain, colorOf(ColorKey::Gray)}, // SelectLeft
    { {}, FitPolicy::Contain, colorOf(ColorKey::Gray)}, // SelectMiddle, 
    { {}, FitPolicy::Contain, colorOf(ColorKey::Gray)}, // SelectRight,
    {}, // PauseResume
    {}, // PauseRestart
    {}, // PauseBackLobby
    {}, // PuGameTest, 
    { {}, FitPolicy::Contain, colorOf(ColorKey::Gray)},// PuGameConfirm
    { {}, FitPolicy::Contain, colorOf(ColorKey::Red)},// PuGameMyHp
    { {}, FitPolicy::Contain, colorOf(ColorKey::Red)},// PuGameEnemyHp
    { {}, FitPolicy::Contain, colorOf(ColorKey::Celadon)},// PuGameMyShield
    { {}, FitPolicy::Contain, colorOf(ColorKey::Celadon)}// PuGameEnemyShield



    // Null,
    // LobbyStart, 
    // SelectLeft, SelectMiddle, SelectRight,
    // PauseResume, PauseRestart, PauseBackLobby,
    // PuGameTest,
}};

// 背景美术资源表
inline constexpr std::array<AssetSpec, kBackgroundHandleCount> kAssetBackgroundTable {{
    {}, //Null
    { "./pic/background_null.png", FitPolicy::Contain, colorOf(ColorKey::White) }, //NullBackground

    { "./pic/background.png",      FitPolicy::Contain, colorOf(ColorKey::White) }, //LobbyBackground 

    // Null,
    // NullBackground,
    // LobbyBackground
}};

// 卡片美术资源表
inline constexpr std::array<AssetSpec, kCardKindCount> kAssetCardTable {{
    {}, //Null
    { "./pic/Evil.png", FitPolicy::Stretch, colorOf(ColorKey::Red) },//testAOneSkill
    { "./pic/Sword&Flower.png", FitPolicy::Stretch, colorOf(ColorKey::Red) },//Sword
}};

// 玩家美术资源表
inline constexpr std::array<AssetSpec, kPlayerKindCount> kAssetPlayerTable {{
    {}, //Null
    { "./pic/knight.png", FitPolicy::Stretch, colorOf(ColorKey::Red) },//Knight
    { "./pic/Priest.png", FitPolicy::Stretch, colorOf(ColorKey::Red) },//Priest
    { "./pic/testPlayer.png", FitPolicy::Stretch, colorOf(ColorKey::Red) },//Steward

}};


inline const AssetSpec& assetOf(ButtonHandle handle , bool enabled) {
    return enabled ? kAssetNormalButtonTable[static_cast<size_t>(handle)] : kAssetGaryButtonTable[static_cast<size_t>(handle)];
}

inline const AssetSpec& assetOf(BackgroundHandle handle) {
    return kAssetBackgroundTable[static_cast<size_t>(handle)];
}

inline const AssetSpec& assetOf(CardKind handle) {
    return kAssetCardTable[static_cast<size_t>(handle)];
}

inline const AssetSpec& assetOf(PlayerKind handle) {
    return kAssetPlayerTable[static_cast<size_t>(handle)];
}
