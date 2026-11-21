#pragma once

#include <cstddef>   // size_t

enum class Phase {
    Setup,
    Start,
    Active,
    End,
    Settle,
    COUNT//阶段数量
};

inline constexpr size_t kPhaseCount= static_cast<size_t>(Phase::COUNT);

inline constexpr Phase nextPhase(Phase phase)
{
    size_t phaseIndex = static_cast<size_t>(phase) + 1;
    if (phaseIndex >= kPhaseCount) phaseIndex = 0;
    return static_cast<Phase>(phaseIndex);
}
