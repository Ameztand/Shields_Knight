#pragma once
#include <array>

// 二维向量：位置、速度、方向共用。float 精度，用于会动的东西。
struct Vec2 {
    float x = 0.f;
    float y = 0.f;
    Vec2 operator+(Vec2 o) const { return {x + o.x, y + o.y}; }
    Vec2 operator-(Vec2 o) const { return {x - o.x, y - o.y}; }
    Vec2 operator*(float s) const { return {x * s, y * s}; }
};

// ========== 坐标 ==========
struct Position {
    int x = 0;
    int y = 0;

    // 成员函数形式重载 ==
    constexpr bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    constexpr bool operator!=(const Position& other) const {
        return !(*this == other);
    }

    // Position operator+(Position o) const { return {x + o.x, y + o.y}; }
    // Position operator-(Position o) const { return {x - o.x, y - o.y}; }
};