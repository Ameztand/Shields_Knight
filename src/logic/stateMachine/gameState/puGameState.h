#pragma once

#include "include/common.h"
#include "logic/entity/entityStore.h"
#include "logic/button/buttonStore.h"
#include "logic/stateMachine/IGameState.h"
#include "logic/stateMachine/gameState/puGameStateLogic/battle.h"
#include "logic/stateMachine/gameState/puGameStateLogic/interactIntent.h"
#include "logic/stateMachine/gameState/puGameStateLogic/interact.h"


#include <vector>

class PuGame :public IGameState {
private:
    static constexpr GameStateKind ID = GameStateKind::PuGame;//关键词问题？

    EntityStore entityPool;
    ButtonStore buttonStore{kButtonTable[static_cast<size_t>(ID)], ButtonPhase::PuGame};
    Interact interact;
    InteractIntent intent;
    Battle battle;

    void handleInput(StateContext& ctx, InteractResult& out);//会更新悬停所以不带const
    InteractIntent handleIntent(const InteractResult& ctx);
    void updateCardLocation(InteractResult& ctx);

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;//专门设计一个submitRenderResult？
    GameStateKind getID() const override;
};
