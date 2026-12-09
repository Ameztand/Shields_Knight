#include "assetCache.h"

#include <iostream>

void AssetCache::loadInto(Slot& slot, const AssetSpec& spec)
{
    if (!spec.path) return; // 为空，没有美术：静默，走纯色

    auto tex = std::make_unique<sf::Texture>();
    if (!tex->loadFromFile(spec.path) || tex->getSize().x == 0u) {
        slot.warned = true;
        std::cerr << "[asset] missing: " << spec.path << " -> solid fallback\n"; //cerr 的内容哪怕程序秒崩也能看到。
        return;
    }
    slot.tex = std::move(tex);
}

void AssetCache::loadAll()
{
    for (size_t i = 0; i < kButtonHandleCount; ++i)
    {
        loadInto(normalButtons_[i], assetOf(static_cast<ButtonHandle>(i), true));
        loadInto(garyButtons_[i], assetOf(static_cast<ButtonHandle>(i), false));
    }

    for (size_t i = 0; i < kBackgroundHandleCount; i++)
    {
        loadInto(backgrounds_[i], assetOf(static_cast<BackgroundHandle>(i)));
    }

    for (size_t i = 0; i < kCardKindCount; ++i)
    {
        loadInto(cards_[i], assetOf(static_cast<CardKind>(i)));
    }
    
    for (size_t i = 0; i < kPlayerKindCount; i++)
    {
        loadInto(players_[i], assetOf(static_cast<PlayerKind>(i)));
    }
    
}

const sf::Texture* AssetCache::textureOf(ButtonHandle handle , bool enabled) const
{
    return enabled ? normalButtons_[static_cast<size_t>(handle)].tex.get() : garyButtons_[static_cast<size_t>(handle)].tex.get();
}

const sf::Texture* AssetCache::textureOf(BackgroundHandle handle) const
{
    return backgrounds_[static_cast<size_t>(handle)].tex.get();
}

const sf::Texture* AssetCache::textureOf(CardKind kind) const
{
    return cards_[static_cast<size_t>(kind)].tex.get();
}

const sf::Texture* AssetCache::textureOf(PlayerKind kind) const
{
    return players_[static_cast<size_t>(kind)].tex.get();
}

// void checkButtonTables() {
//     for (size_t i = 1; i < kButtonHandleCount; ++i)
//         if (boxOf((ButtonHandle)i).width <= 0.f)
//             std::cout << "missing button box: handle " << i << "\n";
//     for (auto& range : kButtonPhaseTable)
//         for (auto h : range)
//             if ((size_t)h >= kButtonHandleCount) std::cout << "bad handle in phase table\n";
// }
