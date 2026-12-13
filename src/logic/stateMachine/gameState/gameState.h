#pragma once

#include "include/common.h"
#include "logic/button/buttonStore.h"
#include "logic/stateMachine/IGameState.h"

#include "logic/interact/buttonInteract.h"



#include <vector>

//大厅
class Lobby :public IGameState {
private:
    const GameStateKind ID= GameStateKind::Lobby;

    ButtonStore buttonStore{kButtonTable[static_cast<size_t>(ID)], ButtonPhase::LobbyAll};\

    ButtonInteract buttonInteract;

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
};

//选择难度
class Select :public IGameState {
private:
    const GameStateKind ID = GameStateKind::Select;

    ButtonStore buttonStore{kButtonTable[static_cast<size_t>(ID)], ButtonPhase::SelectAll};

    ButtonInteract buttonInteract;

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
};

//暂停
class Pause :public IGameState {
private:
    const GameStateKind ID = GameStateKind::Pause;

    ButtonStore buttonStore{kButtonTable[static_cast<size_t>(ID)], ButtonPhase::PauseAll};

    ButtonInteract buttonInteract;
    
public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
};


