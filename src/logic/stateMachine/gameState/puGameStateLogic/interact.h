#pragma once

#include "include/common.h"
#include "include/buttonHandle.h"


#include <cstdint>//为了uint32_t
#include <optional>

struct InteractContext;
class EntityStore;

struct InteractResult {
    //按钮
    ButtonHandle heldButtonHandle = ButtonHandle::Null;//当前被点击的按钮句柄
    ButtonHandle hoverButtonHandle = ButtonHandle::Null;//悬停按钮句柄
    ButtonHandle clickButtonHandle = ButtonHandle::Null;

    //实体
    uint32_t heldEntityID = 0;//鼠标按下那一帧持有的id
    uint32_t hoverEntityID = 0;//悬停实体ID//这里表示鼠标悬停在对象上，不代表要渲染悬停效果

    //交互状态
    bool isPress = false;//是否正在点击/拖动
    bool isLongPress = false;//是否长点击
    bool isHover = false;//是否悬停
    bool isLongHover = false;//是否长悬停

    Vec2 mouseVec2 = {0,0};//鼠标位置(计算拖动要用)
    Vec2 grabOffset  = {0,0};
    
    float dragDistanceSq = 0.0f;//拖动距离

    bool accountInteract = false;//是否结算交互
};

class Interact {
private:
    //按钮
    ButtonHandle hitButtonHandle_ = ButtonHandle::Null;//当前悬停按钮句柄
    ButtonHandle heldButtonHandle_ = ButtonHandle::Null;//当前被点击的按钮句柄
    ButtonHandle hoverButtonHandle_ = ButtonHandle::Null;//悬停按钮句柄
    ButtonHandle clickButtonHandle_ = ButtonHandle::Null;

    //实体
    uint32_t hitEntityID_ = 0;//当前悬停实体ID
    uint32_t heldEntityID_ = 0;//鼠标按下那一帧持有的id
    uint32_t hoverEntityID_ = 0;//悬停实体ID//这里表示鼠标悬停在对象上，不代表要渲染悬停效果

    //交互状态
    bool isPress_ = false;//是否正在点击/拖动
    bool isLongPress_ = false;//是否长点击
    bool isHover_ = false;//是否悬停
    bool isLongHover_ = false;//是否长悬停
    float hoverButtonTime_ = 0.0f;//悬停按钮时间
    float pressButtonTime_ = 0.0f;//长悬停按钮时间
    float hoverEntityTime_ = 0.0f;//悬停实体时间
    float pressEntityTime_ = 0.0f;//长悬停实体时间

    //上一个悬停/按压对象
    ButtonHandle lastHoverButtonHandle_ = ButtonHandle::Null;//上一个悬停按钮句柄
    ButtonHandle lastHeldButtonHandle_ = ButtonHandle::Null;//上一个被点击的按钮句柄
    uint32_t lastHoverEntityID_ = 0;//上一个悬停实体ID
    uint32_t lastHeldEntityID_ = 0;//上一个被点击的实体ID

    //拖动交互
    Vec2 mouseVec2_ = {0,0};//鼠标位置(计算拖动要用)
    Vec2 dragStart_ = {0,0};//拖动开始的位置
    Vec2 dragOffset_ = {0,0};//拖动差
    Vec2 grabOffset_  = {0,0};//抓取差，在抓取那一刻计算实体中心和鼠标位置的差值

    bool accountInteract_ = false;//是否结算交互


    ButtonHandle updateButtonHit(InteractContext &ctx);
    uint32_t updateEntityHit(InteractContext &ctx);
    void updateHover(InteractContext &ctx);
public:
    void tick(InteractContext &ctx);

    void focusLost(InteractContext &ctx);

    InteractResult getResult() const;
};