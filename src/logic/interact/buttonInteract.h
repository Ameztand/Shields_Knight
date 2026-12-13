#pragma once

#include "include/buttonHandle.h"
#include "input/msgData.h"

class ButtonStore;

struct ButtonInteractResult {
    // 状态（每帧有效）
    ButtonHandle hover = ButtonHandle::Null;
    ButtonHandle press = ButtonHandle::Null;   // 下降沿锁定

    bool longHover = false;
    bool longPress = false;

    // 事件（仅一帧）
    ButtonHandle click = ButtonHandle::Null;
    // 仲裁
    bool consumed = false;// 本帧指针归 UI，世界不要处理
};

class ButtonInteract {
private:
    ButtonInteractResult result_;

    ButtonHandle hover_ = ButtonHandle::Null;
    ButtonHandle press_ = ButtonHandle::Null;

    float hoverTime_ = 0.f;
    float pressTime_ = 0.f;
public:
    void tick(const MsgData& msg, const ButtonStore& buttons, float dt);

    const ButtonInteractResult& result() const { return result_; }

    void reset();
};
