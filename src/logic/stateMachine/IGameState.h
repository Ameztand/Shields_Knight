#pragma once

#include <vector>

#include "include/gameStateKind.h"
#include "logic/contract/layerOut.h"
#include "include/buttonPhase.h"
//#include "logic/contract/renderDataPu.h"
//#include "logic/contract/stateContext.h"//临时引用

struct StateContext;

//========== 状态机 ==========
class IGameState {
public:
    virtual ~IGameState() = default;

    virtual void onEnter(StateContext& ctx) = 0;
    virtual void onExit(StateContext& ctx) = 0;
    virtual void onSuspend(StateContext& ctx) = 0;
    virtual void onResume(StateContext& ctx) = 0;

    virtual void tick(StateContext& ctx) = 0;
    virtual void submitRender(LayerOut& out) = 0;

    virtual GameStateKind getID() const = 0;
    virtual ButtonPhase getButtonPhase() const = 0;
};
