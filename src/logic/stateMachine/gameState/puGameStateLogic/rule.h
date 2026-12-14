#pragma once

struct BattleContext;
struct Entity;

enum class CardKind;

// 公式化结算结果，后续再加
struct SettleResult {
    int targetHpDelta = 0;    // 目标生命变化（负=扣血）
    int targetShieldDelta = 0;
    // int sourceHpDelta = 0; // 反伤类预留
    bool ok = false;
};

//用 Entity& 而不是 Entity*,是否安全由调用者判断
using SettleHandler = SettleResult (*)(const Entity& card, const Entity& source, const Entity& target);

//总入口
SettleHandler handleSettle(CardKind kind);


SettleResult settleAOneSkill(const Entity& card, const Entity& source, const Entity& target);
