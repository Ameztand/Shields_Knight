#pragma once

#include "include/gameStateKind.h"
#include "include/config/buttonTable.h"
#include "include/config/buttonPhaseTable.h"
#include "input/msgData.h"
#include "logic/button/button.h"


//#include <array>
#include <vector>
#include <set>
//#include <cstdint>//size_t

struct ButtonEnabled
{
    const Button& btn;
    bool enabled;
};


class ButtonStore{
private:
    const ButtonRange table_;
    std::vector<Button> buttonList;//该状态全部按钮

    ButtonPhase phase_;//初始值问题，建表...

    //建立按钮和phase的enabled哈希表？
    std::set<ButtonHandle> enabledMap_;//每次更新phase_时，更新enabledMap_

    ButtonHandle updateHoverAndClick(const MsgData& msgData, const float dt);

public:
    explicit ButtonStore(ButtonRange table, ButtonPhase phase) : table_(table) { initButtonStore(); setPhase(phase); }

    std::vector<ButtonEnabled> getButtonList() const;

    //更新按钮状态（包括悬停）
    //返回点击的被点击按钮句柄
    ButtonHandle tick(const MsgData& msgData, const float dt);
    void clearButtonAllHover();
    void clearButtonHover(Button& btn);//不推荐

    void setPhase(ButtonPhase phase);
    bool isEnabled(ButtonHandle handle) const{ return enabledMap_.find(handle) != enabledMap_.end(); }

    void initButtonStore();
};
