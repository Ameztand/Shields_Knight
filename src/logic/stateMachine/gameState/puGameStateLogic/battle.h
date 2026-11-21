#pragma once

//#include "logic/dataStore.h"
//#include "logic/contract/stateContext.h"
//#include "logic/contract/renderDataPu.h"

class GameData;
struct StateContext;
struct BattleContext;
struct RenderDataPu;


class Battle {
private:
    void active(StateContext& stateCtx, BattleContext& battleCtx);
public:
    void onEnter(StateContext& stateCtx, BattleContext& battleCtx);
    void onExit(StateContext& stateCtx, BattleContext& battleCtx);
    void tick(StateContext& stateCtx, BattleContext& battleCtx);
    void submitRender(RenderDataPu& out);
};