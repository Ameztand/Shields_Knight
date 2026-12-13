#pragma once

#include "include/common.h"
#include "input/msgData.h"

#include <cstdint> // uint32_t

class EntityStore;

enum class EntityInteractEvent{
    None,
    Click,
    Drag
};

struct EntityInteractResult
{
    // 状态（每帧有效）
    uint32_t hoverID = 0;
    uint32_t pressID = 0; // 下降沿锁定

    bool longHover = false;
    bool longTimePress = false;//长按，超过时间阈值
    bool longDistancePress = false;//长按，超过距离阈值

    //持续事件（默认none, Click仅一帧，Drag为持续事件）
    EntityInteractEvent event = EntityInteractEvent::None;

    Vec2 grabOffset = {0, 0}; // 抓取差，在抓取那一刻计算实体中心和鼠标位置的差值
};

class EntityInteract
{
private:
    EntityInteractResult result_;

    EntityInteractEvent event_ = EntityInteractEvent::None;

    uint32_t lastHoverID_ = 0;
    uint32_t pressID_ = 0;

    float hoverTime_ = 0.f;
    float pressTime_ = 0.f;

    //拖动交互
    Vec2 startPressVec2_ = {0,0};//按下那一瞬间的鼠标位置
    Vec2 startPressBoxCentre_ = {0,0};//按下那一瞬间的实体中心位置
    Vec2 dragOffset_ = {0,0};//拖动差，鼠标从开始按下到当前帧的差值
    Vec2 grabOffset_  = {0,0};//抓取差，在按下那一刻计算实体中心和鼠标位置的差值

    float dragDistanceSp_ = 0.f;//拖动距离平方，用于判断是否超过阈值，避免重复计算

    void updateResult(const EntityStore &pool);

   public:
    void tick(const MsgData &msg, const EntityStore &pool, float dt);

    const EntityInteractResult& getResult() const { return result_; }

    bool isDraggingEntity() const { return event_ == EntityInteractEvent::Drag; }

    void reset();
};