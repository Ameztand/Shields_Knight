#pragma once

#include "include/gameStateKind.h"
#include "include/config/buttonTable.h"
#include "include/config/buttonPhaseTable.h"
#include "input/msgData.h"
#include "logic/button/button.h"


//#include <array>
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
    std::vector<Button> buttonList;//该状态全部按钮

    ButtonPhase phase_;//初始值问题，建表...

public:
    explicit ButtonStore(ButtonRange table, ButtonPhase phase) : table_(table), phase_(phase) {initButtonStore();}

    std::vector<ButtonEnabled> getButtonList() const;

    //更新按钮状态（包括悬停）
    //返回点击的被点击按钮句柄
    ButtonHandle tick(const MsgData& msgData, const float dt);

    void setPhase(ButtonPhase phase){phase_ = phase;}//或者提供updata方法封装逻辑？

    void initButtonStore();
};
