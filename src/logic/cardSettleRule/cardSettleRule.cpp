#include "cardSettleRule.h"

#include "include/cardKind.h"
#include "logic/entity/entityStore.h"

#include <cmath>

// constexpr float kThresholdAttack  = 1.25f;   // 默认 125%
// constexpr float kThresholdDefense = 1.00f;   // 防御态 100%

namespace{
    float allocDefault(const SettleView& targetAttribute)
    {
        if (targetAttribute.nowShield <= 0) {
            return 0.5f / targetAttribute.nowThreshold;//视为0血
        }else{
            return (0.5f + targetAttribute.hpPct * 0.5f) / targetAttribute.nowThreshold;
        }
    }

    int hpDamageDefault(int atk, float alloc)
    {
        return std::lround((1.f - alloc) * atk);
    }

    int shieldDamageDefault(float nowThreshold, int atk, float alloc)
    {
        return std::lround(alloc / nowThreshold * atk);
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
