#include "buttonStore.h"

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
    const std::optional<Position>& mouse = msgData.MousePos;
    for (auto& btn : buttonList) {
        //灰色不启用（后续改哈希？）
        bool enabled = false;
        for(auto& phase : kButtonPhaseTable[(size_t)phase_]){
            if(phase.handle == btn.status.handle) enabled = phase.enabled;
        }
        if(!enabled)
        {
            btn.isHovered = false;
            btn.isLongHover = false;
            btn.hoverTime = 0;
            continue;
        }

        //检查悬停
        bool tempHoveredSta = false;
        if(mouse) {
            Vec2 mouseVec2{ static_cast<float>((*mouse).x), static_cast<float>((*mouse).y) };
            tempHoveredSta = btn.status.area.contains(mouseVec2);
        }

        btn.isHovered = tempHoveredSta;
        if(tempHoveredSta){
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

void ButtonStore::initButtonStore()
{
    buttonList.clear();
    buttonList.reserve(table_.size());
    for (const auto& btn : table_){
        buttonList.emplace_back(btn);
    }
}
