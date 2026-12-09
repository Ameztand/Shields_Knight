#pragma once

#include "include/common.h"
#include "logic/stateMachine/IGameState.h"
#include "logic/entity/entityStore.h"
#include "logic/stateMachine/gameState/puGameStateLogic/battle.h"
#include "logic/stateMachine/gameState/puGameStateLogic/battleIntent.h"
#include "logic/stateMachine/gameState/puGameStateLogic/interact.h"

#include <vector>

class PuGame :public IGameState {
private:
    ButtonPhase buttonPhase_ = ButtonPhase::PuGame;

    static constexpr GameStateKind ID = GameStateKind::PuGame;//关键词问题？

    EntityStore entityPool;
    BattleIntent intent;
    Interact interact;
    Battle battle;

    void handleInput(StateContext& ctx);
    void updateCardLocation(StateContext& ctx);

public:

    //const std::vector<Entity>& getEntitys() const;//临时直接返回

    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
    ButtonPhase getButtonPhase() const override;
};
