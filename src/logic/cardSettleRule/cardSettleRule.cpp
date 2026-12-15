#include "cardSettleRule.h"

#include "logic/entity/entityStore.h"

#include <cmath>

// constexpr float kThresholdAttack  = 1.25f;   // 默认 125%
// constexpr float kThresholdDefense = 1.00f;   // 防御态 100%

namespace{
    float allocDefault(const SettleView& targetAttribute)
    {
        if (targetAttribute.isBreak) {
            return 0.5f / (targetAttribute.nowThreshold + 0.25f);//视为0血//破韧视为+125%负抗性
        }else{
            return (0.5f + targetAttribute.hpPct * 0.5f) / targetAttribute.nowThreshold;
        }
    }

    int hpDamageDefault(SettleView view, int atk, float alloc)
    {
        if(!view.isAttack && view.isBreak) {
            //防御态额外减伤
            float resistance = alloc;
            resistance += (view.originalShieldMax * 0.8f * 0.25f);
            if(resistance > 0.5f) resistance = 0.5f;//最大减伤50%
            return std::lround((1.f - resistance) * atk);
        }

        //攻击态正常减,或者没有破韧的防御态
        return std::lround((1.f - alloc) * atk);
    }

    int shieldDamageDefault(SettleView view, int atk, float alloc)
    {
        if(view.isBreak) return 0;//破韧瞬间不结算
        return std::lround(alloc / view.nowThreshold * atk);
    }
}

RuleResult handleRule(const Entity& card)
{
    RuleResult result;

    result.alloc  = allocDefault;
    result.hp     = hpDamageDefault;
    result.shield = shieldDamageDefault;

    return result;
}
