#pragma once

#include "include/common.h"
#include "logic/stateMachine/IGameState.h"


#include <vector>

//大厅
class Lobby :public IGameState {
private:
    ButtonPhase buttonPhase_ = ButtonPhase::LobbyAll;
    const GameStateKind ID= GameStateKind::Lobby;
    //ButtonPtr buttons;

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
    ButtonPhase getButtonPhase() const override;
};

//选择难度
class Select :public IGameState {
private:
    ButtonPhase buttonPhase_ = ButtonPhase::SelectAll;

    const GameStateKind ID = GameStateKind::Select;
    //ButtonPtr buttons;

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
    ButtonPhase getButtonPhase() const override;
};

//暂停
class Pause :public IGameState {
private:
    ButtonPhase buttonPhase_ = ButtonPhase::PauseAll;

    const GameStateKind ID = GameStateKind::Pause;
    //ButtonPtr buttons;

public:
    void onEnter(StateContext& ctx)override;
    void onExit(StateContext& ctx) override;
    void onSuspend(StateContext& ctx) override;
    void onResume(StateContext& ctx) override;
    void tick(StateContext& ctx)override;
    void submitRender(LayerOut& out) override;
    GameStateKind getID() const override;
    ButtonPhase getButtonPhase() const override;
};


