#pragma once

#include "logic/gameState/puGame/logic/buff/buffView.h"

#include <cstdint>
#include <vector>

struct BattleContext;
struct Entity;

class BuffSystem;

enum class CardKind;

struct WantToAddBuff{
    BuffView buffview;//需要添加的新buff
    uint32_t buffBelong = 0;//新buff所属实体handle
};

// 公式化结算结果，后续再加
struct SettleResult {
    int targetHpDelta = 0;    // 目标生命变化（负=扣血）
    int targetShieldDelta = 0;

    std::vector<WantToAddBuff> wantToAddBuffs;//需要添加的新buff
    std::vector<uint32_t> wantToUpdateBuffs;//需要更新的buff，后续走消息队列?

    // int sourceHpDelta = 0; // 反伤类预留
    bool ok = false;
};

struct SettleHandlerContext{
    //用 Entity& 而不是 Entity*,是否安全由调用者判断
    const Entity& card;
    const Entity& sourcePlayer;
    const Entity& targetPlayer;
    const std::vector<uint32_t>& sourcePlayerBuff;
    const std::vector<uint32_t>& targetPlayerBuff;
    const BuffSystem& buffSystem;
};


using SettleHandler = SettleResult (*)(const SettleHandlerContext& ctx);

//总入口
SettleHandler handleSettle(CardKind kind);


SettleResult settlePureDamage(const SettleHandlerContext& ctx);


