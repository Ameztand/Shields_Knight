#include "buttonStore.h"

namespace HitTest{
    bool contains(const Box& button, const Position& p)
    {
        return p.x >= button.left() && p.x < button.right()
            && p.y >= button.top() && p.y < button.bottom();
    }
}

void ButtonStore::registerButtons(const GameStateKind nowSta){
    size_t sta = (size_t)nowSta;
    auto& vec = buttonList[sta];
    //vec.clear();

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

void ButtonStore::tick(const GameStateKind nowSta, const MsgData& msgData, const float dt){
    //轮询判断(只检查栈顶状态)
    size_t sta = (size_t)nowSta;
    auto& vec = buttonList[sta];
    const std::optional<Position>& mouse = msgData.MousePos;
    for (auto& btn : vec) {
        //检查悬停
        bool tempHoveredSta = false;
        if(mouse) {
            tempHoveredSta = HitTest::contains(btn.status.area, *mouse);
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
    registerButtons(GameStateKind::Lobby);
}
