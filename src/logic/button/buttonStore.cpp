#include "buttonStore.h"

void ButtonStore::OnEnter()
{
    // registerButtons(GameStateKind::Lobby);
    // registerButtons(GameStateKind::Select);
    // registerButtons(GameStateKind::Pause);
    // registerButtons(GameStateKind::PuGame);
    for(int i = 1; i < kStateCount; i++){//跳过null
        registerButtons((GameStateKind)i);
    }
}

void ButtonStore::registerButtons(const GameStateKind nowSta)
{
    size_t sta = (size_t)nowSta;
    auto& vec = buttonList[sta];

    vec.reserve(kButtonTable[sta].size());
    for (const auto& btn : kButtonTable[sta]){
        vec.emplace_back(btn);
    }
}

void ButtonStore::deleteButtons(const GameStateKind nowSta)
{
    buttonList[(size_t)nowSta].clear();
}

const std::array<std::vector<Button>, kStateCount> &ButtonStore::commitButtons()
{
    return buttonList;
}

std::vector<Button> ButtonStore::getButtonListState(const GameStateKind nowSta, const ButtonPhase phase) const
{
    std::vector<Button> res;
    for(auto& btn : buttonList[(size_t)nowSta]){
        for(auto& phase : kButtonPhaseTable[(size_t)phase]){
            if(phase.handle == btn.status.handle && phase.enabled){
                res.emplace_back(btn);
                break;
            }
        }
    }
    return res;
}

std::vector<ButtonEnabled> ButtonStore::getButtonListRender(const GameStateKind nowSta, const ButtonPhase phase) const
{
    std::vector<ButtonEnabled> res;
    for(auto& btn : buttonList[(size_t)nowSta]){
        for(auto& phase : kButtonPhaseTable[(size_t)phase]){
            if(phase.handle == btn.status.handle){//美术表连enabled一起压入给渲染？还是渲染查表？
                res.push_back(ButtonEnabled{btn, phase.enabled});
                break;
            }
        }
    }
    return res;
}

void ButtonStore::tick(const GameStateKind nowSta, const MsgData& msgData, const float dt){
    //轮询判断(只检查栈顶状态)
    size_t sta = (size_t)nowSta;
    auto& vec = buttonList[sta];
    const std::optional<Position>& mouse = msgData.MousePos;
    for (auto& btn : vec) {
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
    }
}

void ButtonStore::initButtonStore()
{
    buttonList.fill({});//或者buttonList = {}；？
    OnEnter();
}
