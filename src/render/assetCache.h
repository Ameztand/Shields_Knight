#pragma once

#include <array>
#include <memory>

#include <SFML/Graphics/Texture.hpp>

#include "include/buttonHandle.h"
#include "include/config/backgroundTable.h"
#include "include/config/assetTable.h"

class AssetCache {
private:
    struct Slot {
        std::unique_ptr<sf::Texture> tex;      // 空 = 没有/加载失败
        bool warned = false;
    };
    static void loadInto(Slot& slot, const AssetSpec& spec);

    std::array<Slot, kButtonHandleCount> normalButtons_{};
    std::array<Slot, kButtonHandleCount> garyButtons_{};
    std::array<Slot, kBackgroundHandleCount> backgrounds_{};
    std::array<Slot, kCardKindCount>   cards_{};
    std::array<Slot, kPlayerKindCount> players_{};
public:
    void loadAll();// 只在 Renderer::onEnter 调一次

    const sf::Texture* textureOf(ButtonHandle handle , bool enabled) const;
    const sf::Texture* textureOf(BackgroundHandle handle) const;
    const sf::Texture* textureOf(CardKind kind) const;
    const sf::Texture* textureOf(PlayerKind kind) const;
};