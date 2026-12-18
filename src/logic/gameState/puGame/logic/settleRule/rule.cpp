#include "rule.h"

#include "logic/gameState/puGame/logic/battle/battleContext.h"
#include "logic/interact/puGameInteractIntent.h"
#include "logic/entity/entityStore.h"

#include "logic/cardSettleRule/cardSettleRule.h"

#include "logic/gameState/puGame/logic/buff/buffSystem.h"

#include "include/cardKind.h"



#include <iostream>
#include <cmath>

SettleHandler handleSettle(CardKind kind)
{
    switch (kind)
    {
    case CardKind::testAOneSkill:
        return settlePureDamage;

    default:
        break;
    }
    return nullptr;
}

SettleResult settlePureDamage(const SettleHandlerContext& ctx)
{
    std::cout << "settleAOneSkill" << std::endl;

    SettleResult res;

    //加载公式
    RuleResult ruleResult = handleRule(ctx.card);
    if (!ruleResult.ok()) { res.ok = false; return res; }

    //结算瞬间的受击方快照
    SettleView view;
    view.hpPct = static_cast<float>(ctx.targetPlayer.hp_) / static_cast<float>(ctx.targetPlayer.hpMax_);
    view.nowThreshold = ctx.targetPlayer.negativeResistance_ + (ctx.targetPlayer.isAttack_ ? 0.25f : 0.f);
    view.originalShieldMax = ctx.targetPlayer.shieldMax_;//未衰减最大灵量
    view.nowShield = ctx.targetPlayer.shield_;
    view.isBreak = ctx.targetPlayer.isBreak_;//是否破韧
    view.isAttack = ctx.targetPlayer.isAttack_;//是否攻击态

    std::cout << "-受击Handle:" << ctx.targetPlayer.status_.handle << std::endl;
    std::cout << "-当前负抗性:" << view.nowThreshold << std::endl;
    

    // 计算分配比值
    float alloc = ruleResult.alloc(view);

    //计算buff后的攻击力
    int atk = ctx.card.atk_;
    for(auto buffHandle : ctx.sourcePlayerBuff){
        if(const Buff* buff = ctx.buffSystem.getBuff(buffHandle)){
            if(buff->status.type == BuffType::AttackPower){
                atk += buff->level * 1000;
                res.wantToUpdateBuffs.push_back(buff->status.handle);
                std::cout << "-buff生效，攻击力增加：" << buff->level * 1000 << "点" << std::endl;
            }
        }
    }



    // 计算预期扣除血/灵伤害
    res.targetHpDelta = ruleResult.hp(view, atk, alloc);
    res.targetShieldDelta = ruleResult.shield(view, atk, alloc);

    std::cout << "-原始分配比值:" << (100 - std::lround(alloc * 100)) << " / " << std::lround(alloc * 100) << std::endl;

    std::cout << "-当前卡牌攻击力:" << atk << "点" << std::endl;
    std::cout << "-当前生命值/护盾值:" << ctx.targetPlayer.hp_ << "/" << ctx.targetPlayer.shield_ << std::endl;
    std::cout << "-扣除生命值/护盾值:" << res.targetHpDelta << "/" << res.targetShieldDelta << std::endl;
    
    //后结算buff类型(后续查表)
    res.wantToAddBuffs.push_back({BuffView{BuffType::AttackPower, 1, 3}, ctx.sourcePlayer.status_.handle});

    res.ok = true;
    return res;
}
