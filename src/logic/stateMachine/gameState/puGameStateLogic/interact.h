#pragma once

#include "include/common.h"
#include "include/buttonHandle.h"


#include <cstdint>//为了uint32_t
#include <optional>

struct InteractContext;
class EntityStore;

struct InteractResult {
    ButtonHandle buttonHandle = ButtonHandle::Null;

    uint32_t heldID = 0;//鼠标按下那一帧持有的id
    uint32_t hoverID = 0;//悬停实体ID//这里表示鼠标悬停在对象上，不代表要渲染悬停效果

    bool isDragging = false;//是否正在拖动实体
    Vec2 mouseVec2 = {0,0};//鼠标位置(计算拖动要用)
    Vec2 grabOffset  = {0,0};
    float dragDistanceSq = 0.0f;//拖动距离

    bool accountInteract = false;//是否结算交互
};

class Interact {
private:
    ButtonHandle buttonHandle_ = ButtonHandle::Null;//当前被点击的按钮句柄

    uint32_t heldID_ = 0;//鼠标按下那一帧持有的id
    uint32_t hoverID_ = 0;//悬停实体ID//这里表示鼠标悬停在对象上，不代表要渲染悬停效果

    bool isDragging_ = false;//是否正在拖动实体
    Vec2 mouseVec2_ = {0,0};//鼠标位置(计算拖动要用)
    Vec2 clickStart_ = {0,0};//点击开始的位置
    Vec2 dragStart_ = {0,0};//拖动开始的位置
    Vec2 dragOffset_ = {0,0};//拖动差
    Vec2 grabOffset_  = {0,0};//抓取差，在抓取那一刻计算实体中心和鼠标位置的差值

    bool accountInteract_ = false;//是否结算交互

    bool isCard(const EntityStore& pool, uint32_t id) const;

    void clearEntityState(InteractContext &ctx);
    void accountDrag(InteractContext &ctx);
    void updateHoverAndPick(InteractContext &ctx);
public:
    void tick(InteractContext &ctx);

    void focusLost(InteractContext &ctx);

    InteractResult getResult() const;
};