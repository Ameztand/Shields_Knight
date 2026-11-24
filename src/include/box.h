#pragma once

#include "common.h"

struct Box{
    Vec2 pos;//中心坐标
    float width;
    float height;

    Box fitSize(float extraScale) const { return Box(pos, width * extraScale, height * extraScale); }

    float left()    const { return pos.x - width * 0.5f; }
    float top()     const { return pos.y - height * 0.5f; }
    float right()   const { return pos.x + width * 0.5f; }
    float bottom()  const { return pos.y + height * 0.5f; }

    float leftFor(float extraScale) const { return pos.x - width * 0.5f * extraScale; }
    float topFor (float extraScale) const { return pos.y - height * 0.5f * extraScale; }

    explicit Box(Vec2 pos, float width, float height) : pos(pos), width(width), height(height) {}
};