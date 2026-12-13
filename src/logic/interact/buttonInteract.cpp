#include "buttonInteract.h"

#include "logic/button/buttonStore.h"

void ButtonInteract::tick(const MsgData &msg, const ButtonStore &buttons, float dt)
{
    result_ = {};// 每帧重建
    const bool hadPress = (press_ != ButtonHandle::Null);

    //没有鼠标位置，直接早退
    if (!msg.MousePos) { 
        hover_ = press_ = ButtonHandle::Null; 
        hoverTime_ = pressTime_ = 0.f; 
        return; 
    }

    const Vec2 mouseVec2{ (float)msg.MousePos->x, (float)msg.MousePos->y };

    //预选按钮
    ButtonHandle hit = ButtonHandle::Null;
    for (const auto& btn : buttons.getAllButtons()){
        if (buttons.isEnabled(btn.handle) && btn.area.contains(mouseVec2)) hit = btn.handle;
    }

    //更新悬停状态
    if (hit != hover_) hoverTime_ = 0.f;// 目标变了才清零
    hover_ = hit;
    result_.hover = hit;//直接写入result
    if (hit != ButtonHandle::Null) {
        hoverTime_ += dt;
        if (const Button* b = buttons.getButton(hit)) result_.longHover = hoverTime_ >= b->hoverThreshold;
    }

    //更新点击状态
    switch (msg.MouseL) {
    case KeySta::Falling: 
        press_ = hit; 
        pressTime_ = 0.f;
        break;

    case KeySta::DownS: case KeySta::DownL:
        //更新悬停长按状态
        if (press_ != ButtonHandle::Null) {
            pressTime_ += dt;
            if (const Button* b = buttons.getButton(press_)) {
                result_.longPress = pressTime_ >= b->pressThreshold;
            }
        }
        break;
    case KeySta::Rising:
        result_.click = (hit == press_) ? hit : ButtonHandle::Null; //上升沿结算,移出则取消

        press_ = ButtonHandle::Null; 
        pressTime_ = 0.f; 
        break;

    default: break;
    }

    result_.press = press_;
    result_.consumed = (result_.hover != ButtonHandle::Null) || hadPress || (press_ != ButtonHandle::Null);
}

void ButtonInteract::reset()
{
    result_ = {};
    hover_ = ButtonHandle::Null;
    press_ = ButtonHandle::Null;
    hoverTime_ = 0.f;
    pressTime_ = 0.f;
}
