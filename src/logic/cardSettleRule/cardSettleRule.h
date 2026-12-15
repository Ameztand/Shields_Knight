#pragma once

struct Entity;

// 结算瞬间的受击方快照：调用者建一次，公式只读它
struct SettleView {
    float hpPct             = 0.f;    // hp_ / hpMax_
    float nowThreshold      = 1.25f;  // 负抗性(已经计算防御态buff等，但是没计算破韧负抗性)
    float originalShieldMax = 0.8f;   // 未衰减最大灵量
    int   nowShield         = 0;      // 当前灵 

    bool  isBreak      = false;  // 是否破韧
    bool  isAttack     = false;  // 是否攻击态
};

// 分配方式：只算"比值"，不碰血/灵
using AllocFn  = float (*)(const SettleView& target);

// 伤害公式：吃原始伤害 + 已固化的分配比值 以及防御态的额外减伤
using DamageFn = int (*)(SettleView view, int atk, float alloc);

// 公式化结算结果，后续再加
struct RuleResult {
    AllocFn        alloc  = nullptr;   // 分配方式
    DamageFn       hp     = nullptr;   // 血伤害公式
    DamageFn       shield = nullptr;   // 灵伤害公式

    // 不用 bool 字段，用派生判断：漏填一个地址就自动失效，不会"看起来 ok"
    bool ok() const noexcept { return alloc && hp && shield; }
};

// 总入口
RuleResult handleRule(const Entity& card);
