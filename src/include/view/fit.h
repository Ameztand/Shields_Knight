#pragma once

#include <SFML/System/Vector2.hpp>

#include "include/common.h"        // Rect,Vec2
#include "include/box.h"        // Box

// ===== 缩放策略 =====
enum class FitPolicy {
    Cover,      // 等比铺满：填满目标，超出部分溢出
    Contain,    // 等比装入：整张塞进去，不足处留白居中
    Stretch,    // 直接拉伸到目标尺寸（不保比例，仅当比例本就一致时才等价）
};


struct FitResult {
    sf::Vector2f scale = { 1.0f, 1.0f };
    sf::Vector2f pos   = { 0.0f, 0.0f };
};

namespace{
    // 主实现：只认（图像尺寸，目标中心，目标宽高），全是 float
    inline FitResult computeFitImpl(const sf::Vector2f imgSize, const Vec2 centre,      // 中心，不是左上角
                                    const sf::Vector2f targetSize, const FitPolicy policy, const float extraScale)
    {
        FitResult res;
        if (imgSize.x <= 0.f || imgSize.y <= 0.f || targetSize.x <= 0.f || targetSize.y <= 0.f) return res;

        const float kx = targetSize.x / imgSize.x;
        const float ky = targetSize.y / imgSize.y;
        switch (policy) {
            case FitPolicy::Cover:   { const float k = (kx > ky) ? kx : ky; res.scale = {k, k}; break; }
            case FitPolicy::Contain: { const float k = (kx < ky) ? kx : ky; res.scale = {k, k}; break; }
            case FitPolicy::Stretch:   res.scale = {kx, ky}; break;
        }// ← 不写 default：将来加策略时编译器会提醒你漏了分支

        const sf::Vector2f size{ imgSize.x * res.scale.x, imgSize.y * res.scale.y };
        const sf::Vector2f s   { size.x * extraScale, size.y * extraScale };
        
        return { { res.scale.x * extraScale, res.scale.y * extraScale },
                 { centre.x - s.x * 0.5f, centre.y - s.y * 0.5f } };
    }
}

// Box：pos 就是中心，原样给
inline FitResult computeFit(const sf::Vector2f imgSize, const Box& targetBox,
                            const FitPolicy policy, const float extraScale = 1.f)
{
    return computeFitImpl(imgSize, targetBox.pos, { targetBox.width, targetBox.height }, policy, extraScale);
}

// Rect：pos 是左上角，先换算成中心
inline FitResult computeFit(const sf::Vector2f imgSize, const Rect& targetRect,
                            const FitPolicy policy, const float extraScale = 1.f)
{
    const sf::Vector2f size{ static_cast<float>(targetRect.width), static_cast<float>(targetRect.height) };
    return computeFitImpl(imgSize,
                          { static_cast<float>(targetRect.pos.x) + size.x * 0.5f,
                            static_cast<float>(targetRect.pos.y) + size.y * 0.5f },
                          size, policy, extraScale);
}