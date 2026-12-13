#pragma once

#include "common.h"

struct Box{
    Vec2 centre;//中心坐标
    float width;
    float height;

    constexpr Box(Vec2 centre, float width, float height) : centre(centre), width(width), height(height) {}

    constexpr float left()    const { return centre.x - width * 0.5f; }
    constexpr float top()     const { return centre.y - height * 0.5f; }
    constexpr float right()   const { return centre.x + width * 0.5f; }
    constexpr float bottom()  const { return centre.y + height * 0.5f; }

    constexpr bool contains(const Vec2& p) const {
        return p.x >= left() && p.x < right() && p.y >= top() && p.y < bottom();
    }

    float leftFor(float extraScale) const { return centre.x - width * 0.5f * extraScale; }
    float topFor (float extraScale) const { return centre.y - height * 0.5f * extraScale; }

    //仅调整长宽，不改变中心
    Box fitShape(Vec2 offset) const { return Box(centre , width + offset.x, height + offset.y); }
    //仅调整中心，不改变长宽
    Box fitCentre(Vec2 offset) const { return Box(centre + offset, width, height); }

    Box fitSize(float extraScale) const { return Box(centre, width * extraScale, height * extraScale); }

    constexpr bool operator==(const Box& o) const {
        return left() == o.left() && top() == o.top() && width == o.width && height == o.height;
    }
    constexpr bool operator!=(const Box& o) const { return !(*this == o); }
};
