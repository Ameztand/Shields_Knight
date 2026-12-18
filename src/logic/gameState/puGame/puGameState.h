#pragma once

#include "include/common.h"

#include "logic/entity/entityStore.h"
#include "logic/button/buttonStore.h"
#include "logic/buff/buffPool.h"

#include "logic/stateMachine/IGameState.h"
#include "logic/gameState/puGame/logic/battle/battle.h"
#include "logic/interact/puGameInteractIntent.h"

#include "logic/interact/buttonInteract.h"
#include "logic/interact/entityInteract.h"


#include <vector>

class PuGame :public IGameState {
private:
    static constexpr GameStateKind ID = GameStateKind::PuGame;//关键词问题？

    BuffPool buffPool;
    EntityStore entityPool;
    ButtonStore buttonStore{kButtonTable[static_cast<size_t>(ID)], ButtonPhase::PuGame};

    ButtonInteract buttonInteract;
    EntityInteract entityInteract;
    InteractIntent intent;

    Battle battle{entityPool, buffPool};

    void handleInput(StateContext& ctx);//会更新悬停所以不带const
    void handleIntent();
    void updateCardLocation(StateContext& ctx);

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;//专门设计一个submitRenderResult？
    GameStateKind getID() const override;
};
