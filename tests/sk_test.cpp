// 只负责喂数据——模拟 10 轮「第一张手牌 → 左侧玩家」，观察 Battle 自己的打印。
// 没有断言、没有框架

#include <cstdint>
#include <iostream>

#include "logic/gameState/puGame/logic/battle/battle.h"
#include "logic/gameState/puGame/logic/battle/battleContext.h"
#include "logic/interact/puGameInteractIntent.h"

#include "logic/entity/entityStore.h"
#include "logic/buff/buffPool.h"

//#include "../src/logic/stateMachine/gameState/puGameStateLogic/BehaviorTree.h"

int main()
{
    // 先造世界
    BuffPool buffPool;
    EntityStore pool;//pool.initEntityStore();
    InteractIntent intent{};//构造的数据放这里
    //BattleContext ctx{intent, pool};
    BattleContext ctx{intent};
    Battle battle(pool, buffPool);
    battle.onEnter(ctx);

    // players_[0] = 左侧玩家 (400,400)；players_[1] = 右侧 (1520,400)
    const uint32_t ally = battle.getAllys()[0];
    const uint32_t enemy = battle.getEnemys()[0];

    const int bout = 25;//模拟15轮回合
    battle.isNoTUseAIBehaviorTree();//不使用ai行为树


    // 再喂数据：每回合 7 个 tick
    std::cout << "===== sk_test: start =====\n" << std::endl;
    for (int round = 1; round <= bout; ++round) {
        // 模拟主控玩家
        intent = {}; battle.tick(ctx);   // tick1 Setup：摸牌
        intent = {}; battle.tick(ctx);   // tick2 Start：手牌入列

        const uint32_t allyCard = battle.getActivingPlayerCards().front();   // 每回合的第一张手牌

        intent = {}; intent.click = true; intent.heldID = allyCard;
        battle.tick(ctx);                // tick3 Active：选中这张牌

        intent = {}; intent.click = true; intent.heldID = enemy;
        battle.tick(ctx);                // tick4 Active：选中右侧敌人

        intent = {}; intent.isUpdatePhase = true;
        battle.tick(ctx);                // tick5 Active：确认 → 进入 Settle

        intent = {}; battle.tick(ctx);   // tick6 Settle：结算
        intent = {}; battle.tick(ctx);   // tick7 End：收尾，回合数+1

        // 模拟ai
        intent = {}; battle.tick(ctx);   // tick1 Setup：摸牌
        intent = {}; battle.tick(ctx);   // tick2 Start：手牌入列

        const uint32_t enemyCard = battle.getActivingPlayerCards().front();   // 每回合的第一张手牌

        intent = {}; battle.setSelectedCardID(enemyCard);battle.setSelectedPlayerID(ally);
        battle.tick(ctx);                // tick3 Active：选中这张牌和选中左侧敌人

        intent = {}; intent.isUpdatePhase = true;
        battle.tick(ctx);                // tick4 Active：确认 → 进入 Settle

        intent = {}; battle.tick(ctx);   // tick5 Settle：结算
        intent = {}; battle.tick(ctx);   // tick6 End：收尾，回合数+1

        if(battle.isGameOver()) {
            battle.tick(ctx); 
            std::cout << "\n===== sk_test: end =====\n" << std::endl;
            std::cout << "在第" << round << "回合结束" << std::endl;
            break;
        }
    }
    return 0;
}