#pragma once

#include "include/gameStateKind.h"
#include "include/config/buttonTable.h"
#include "include/config/buttonPhaseTable.h"
// #include "input/msgData.h"


#include <array>
#include <vector>
//#include <cstdint>//size_t

struct ButtonEnabled
{
    const Button& btn;
    bool enabled;
};


class ButtonStore{
private:
    const ButtonRange table_;

    ButtonPhase phase_;//初始值问题，建表...

    std::vector<Button> buttonList;//该状态全部按钮
    std::array<bool, kButtonHandleCount> enabledMap_;//每次更新phase_时，更新enabledMap_

public:
    explicit ButtonStore(ButtonRange table, ButtonPhase phase) : table_(table) { initButtonStore(); setPhase(phase); }

    std::vector<ButtonEnabled> getButtonList() const;
    const std::vector<Button>& getAllButtons() const{ return buttonList; }
    const Button* getButton(ButtonHandle handle) const;

    void setPhase(ButtonPhase phase);
    bool isEnabled(ButtonHandle handle) const;

    void initButtonStore();
};
