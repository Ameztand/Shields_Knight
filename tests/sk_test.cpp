// 只负责喂数据——模拟 10 轮「第一张手牌 → 左侧玩家」，观察 Battle 自己的打印。
// 没有断言、没有框架

#include <cstdint>
#include <iostream>

#include "logic/stateMachine/gameState/puGameStateLogic/battle.h"
#include "logic/stateMachine/gameState/puGameStateLogic/battleContext.h"
#include "logic/stateMachine/gameState/puGameStateLogic/interactIntent.h"
#include "logic/entity/entityStore.h"

//#include "../src/logic/stateMachine/gameState/puGameStateLogic/BehaviorTree.h"

int main()
{
    // 先造世界
    EntityStore pool;//pool.initEntityStore();
    InteractIntent intent{};//构造的数据放这里
    BattleContext ctx{intent, pool};
    Battle battle;
    battle.onEnter(ctx);

    // players_[0] = 左侧玩家 (400,400)；players_[1] = 右侧 (1520,400)
    const uint32_t ally = battle.getAllys()[0];
    const uint32_t enemy = battle.getEnemys()[0];

    const int bout = 15;//模拟15轮回合

    const int len = bout * (battle.getAllys().size() + battle.getEnemys().size());

    // 再喂数据：每回合 7 个 tick
    std::cout << "===== sk_test: start =====\n" << std::endl;
    for (int round = 1; round <= len; ++round) {
        // 左侧玩家
        intent = {}; battle.tick(ctx);   // tick1 Setup：摸牌
        intent = {}; battle.tick(ctx);   // tick2 Start：手牌入列

        const uint32_t card = battle.getActivingPlayerCards().front();   // 每回合的第一张手牌

        intent = {}; intent.click = true; intent.heldID = card;
        battle.tick(ctx);                // tick3 Active：选中这张牌

        intent = {}; intent.click = true; intent.heldID = enemy;//ai行为树自动覆盖
        battle.tick(ctx);                // tick4 Active：选中右侧玩家

        intent = {}; intent.isUpdatePhase = true;
        battle.tick(ctx);                // tick5 Active：确认 → 进入 Settle

        intent = {}; battle.tick(ctx);   // tick6 Settle：结算
        intent = {}; battle.tick(ctx);   // tick7 End：收尾，回合数+1
    }
    return 0;
}