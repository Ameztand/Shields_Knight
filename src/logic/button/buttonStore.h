#pragma once

#include "include/gameStateKind.h"
#include "include/config/buttonTable.h"
#include "include/config/buttonPhaseTable.h"
#include "input/msgData.h"
#include "logic/button/button.h"


#include <array>
#include <vector>

struct ButtonEnabled
{
    const Button& btn;
    bool enabled;
};


class ButtonStore{
private:
    std::array<std::vector<Button>, kStateCount> buttonList;//全部按钮

    void OnEnter();//入场全注册

    void registerButtons(const GameStateKind nowSta);
    void deleteButtons(const GameStateKind nowSta);//仅保留，不再使用

public:
    ButtonStore() {OnEnter();}

    const std::array<std::vector<Button>, kStateCount>& commitButtons();
    std::vector<Button> getButtonListState(const GameStateKind nowSta, const ButtonPhase phase) const;
    std::vector<ButtonEnabled> getButtonListRender(const GameStateKind nowSta, const ButtonPhase phase) const;

    void tick(const GameStateKind nowSta, const MsgData& msgData, const float dt);

    void initButtonStore();
};