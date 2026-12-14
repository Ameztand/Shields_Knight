#include "rule.h"

#include "battleContext.h"
#include "interactIntent.h"
#include "logic/entity/entityStore.h"

#include "logic/cardSettleRule/cardSettleRule.h"

#include "include/cardKind.h"

#include <iostream>

SettleHandler handleSettle(CardKind kind)
{
    switch (kind)
    {
    case CardKind::testAOneSkill:
        return settleAOneSkill;

    default:
        break;
    }
    return nullptr;
}

SettleResult settleAOneSkill(const Entity& card, const Entity& source, const Entity& target)
{
    std::cout << "settleAOneSkill" << std::endl;

    SettleResult res;

    //加载公式
    RuleResult ruleResult = handleRule(card);
    if (!ruleResult.ok()) { res.ok = false; return res; }

    //结算瞬间的受击方快照
    SettleView view;
    view.hpPct = static_cast<float>(target.hp_) / static_cast<float>(target.hpMax_);
    view.nowThreshold = target.negativeResistance_ + (target.isAttack_ ? 0.25f : 0.f);
    view.nowShield = target.shield_;

    // 计算分配比值
    float alloc = ruleResult.alloc(view);

    // 计算预期扣除血/灵伤害
    res.targetHpDelta = ruleResult.hp(card.atk_, alloc);
    res.targetShieldDelta = ruleResult.shield(view.nowThreshold, card.atk_, alloc);

    std::cout << "当前攻击力" << card.atk_ << "点" << std::endl;
    std::cout << "当前负抗性" << view.nowThreshold << std::endl;
    std::cout << "当前生命值/护盾值" << target.hp_ << "/" << target.shield_ << std::endl;
    std::cout << "扣除生命值/护盾值" << res.targetHpDelta << "/" << res.targetShieldDelta <<"点" << std::endl;
    


    res.ok = true;
    return res;
}
