#include "buttonStore.h"

ButtonHandle ButtonStore::updateHoverAndClick(const MsgData &msgData, const float dt)
{
    ButtonHandle res = ButtonHandle::Null;
    //由调用者确保鼠标坐标有效
    const Vec2 mouseVec2 = { static_cast<float>(msgData.MousePos->x), 
                             static_cast<float>(msgData.MousePos->y) };

    //遍历更新所有按钮
    for (auto& btn : buttonList) {
        //灰色不启用
        if(!isEnabled(btn.status.handle))
        {
            btn.isHovered = false;
            btn.isLongHover = false;
            btn.hoverTime = 0;
            continue;
        }

        //检查悬停
        btn.isHovered = btn.status.area.contains(mouseVec2);
        if(btn.isHovered){
            btn.hoverTime += dt;
            btn.isLongHover = (btn.hoverTime > btn.hoverThreshold);
        }else{
            btn.isLongHover = false;
            btn.hoverTime = 0;
        }

        //检查按下
        btn.isClicked = btn.isHovered && (msgData.MouseL == KeySta::Falling);
        if(btn.isClicked) res = btn.status.handle;
    }
    return res;
}

std::vector<ButtonEnabled> ButtonStore::getButtonList() const
{
    std::vector<ButtonEnabled> res;
    for(auto& btn : buttonList){
        for(auto& phase : kButtonPhaseTable[(size_t)phase_]){
            if(phase.handle == btn.status.handle){//美术表连enabled一起压入给渲染？还是渲染查表？
                res.push_back(ButtonEnabled{btn, phase.enabled});
                break;
            }
        }
    }
    return res;
}

ButtonHandle ButtonStore::tick(const MsgData& msgData, const float dt){
    ButtonHandle res = ButtonHandle::Null;
    
    if(msgData.MousePos.has_value()){
        res = updateHoverAndClick(msgData, dt);
    }else{
        clearButtonAllHover();
    }
    return res;
}

void ButtonStore::clearButtonAllHover()
{
    for(auto& btn : buttonList){
        btn.isHovered = false;
        btn.isLongHover = false;
        btn.hoverTime = 0;
    }
}

void ButtonStore::clearButtonHover(Button& btn)
{
    //不检查是否启用，是否存在
    btn.isHovered = false;
    btn.isLongHover = false;
    btn.hoverTime = 0;
}

void ButtonStore::setPhase(ButtonPhase phase)
{
    phase_ = phase;
    enabledMap_.clear();
    for(auto& btn : buttonList){
        for(auto& phase : kButtonPhaseTable[(size_t)phase]){
            if(phase.handle == btn.status.handle) enabledMap_.insert(phase.handle);
        }
    }
}

void ButtonStore::initButtonStore()
{
    buttonList.clear();
    buttonList.reserve(table_.size());
    for (const auto& btn : table_){
        buttonList.emplace_back(btn);
    }
}
