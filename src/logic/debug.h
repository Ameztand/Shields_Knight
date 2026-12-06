#pragma once

#include "input/msgData.h"

// 虚拟按键双缓存（临时调试用；恢复自 V0.1.0 的 logic/dataStore.h:DoubleBool）
//   - 点按：翻转锁存 latch_
//   - 长按：清掉锁存，但按住期间恒为真 → 只有松手才灭，所以不频闪
//   - 结果 res_ = latch_ || 按住中
// 注意 Rising 那一帧 KeySta 仍非 Null，所以松手当帧还亮，下一帧才灭。
struct DoubleBool {
    bool latch_ = false;
    bool res_   = false;

    void update(const KeySta out)
    {
        if (out == KeySta::Falling) latch_ = !latch_;   // 点一下：切换
        if (out == KeySta::DownL)   latch_ = false;     // 长按：丢掉锁存，交给"按住中"
        res_ = latch_ || (out != KeySta::Null);         // 按住期间恒真
    }

    bool get() const { return res_; }
};