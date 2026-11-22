#pragma once

#include "include/gameStateKind.h"
#include "include/config/buttonTable.h"
#include "input/msgData.h"
#include "logic/button/button.h"


#include <array>
#include <vector>

class ButtonStore{
private:
    std::array<std::vector<Button>, kStateCount> buttonList;//全部按钮

public:
    void registerButtons(const GameStateKind nowSta);

    void deleteButtons(const GameStateKind nowSta);

    const std::array<std::vector<Button>, kStateCount>& commitButtons();

    void tick(const GameStateKind nowSta, const MsgData& msgData, const float dt);

    void initButtonStore();
};