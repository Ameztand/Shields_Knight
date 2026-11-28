#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <optional>

#include "include/common.h"
#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"
#include "logic/contract/layerOut.h"

#include "include/cardKind.h"
#include "include/playerKind.h"

struct StateContext;
struct BattleContext;
struct Section;          // 这里只用到 const Section& 形参，不需要完整定义

struct CursorRefs{
    uint32_t heldID_ = 0;
    uint32_t hoverID_ = 0;
    uint32_t draggedID_ = 0;

	std::optional<Position> draggedCentrePos_ = std::nullopt;//拖动开始的锚点
    std::optional<Position> draggedStartPos_ = std::nullopt;//开始的位置
    Position draggedOffset_ = {0,0};//拖动偏移微元
};


class Battle {
private:
    Phase phase_ = Phase::Setup;
    CursorRefs cursorRefs_;
    bool clearDragged_ = false;//拖动松开那一帧模拟命令

    std::vector<uint32_t> cards_;//手牌数组
    std::vector<uint32_t> players_;//玩家数组

    std::vector<uint32_t> cardBuffer_;//上限五
	

    void updatePhase() { phase_ = nextPhase(phase_); }

    void addCard(BattleContext& battleCtx, uint32_t id);
    void addCardFormBuffer(BattleContext& battleCtx);
    void removeCard(BattleContext& battleCtx, uint32_t id);
    void addPlayer(BattleContext& battleCtx, uint32_t id);
    void removePlayer(BattleContext& battleCtx, uint32_t id);

    void reflowHandCard(BattleContext& battleCtx) const;
    void applyDragOffset(BattleContext& battleCtx);

    uint32_t spawnCard(BattleContext& battleCtx, CardKind kind, const Vec2& pos, const Section& section);
    uint32_t spawnPlayer(BattleContext& battleCtx, PlayerKind kind, const Vec2& pos, int hpMax, float shieldMax);

    //松开拖动
    void endDrag(BattleContext& battleCtx);
    
    //tick前处理消息
    void handleMsg(StateContext& stateCtx, BattleContext& battleCtx);
    //tick内状态机
    void handlePhase(StateContext& stateCtx, BattleContext& battleCtx);//能不能优化掉stateCtx,不进入状态机
    //tick内状态机流转
    void phaseSetup(BattleContext& battleCtx);
    void phaseStart(BattleContext& battleCtx);
    void phaseActive(StateContext& stateCtx, BattleContext& battleCtx);
    void phaseEnd(BattleContext& battleCtx);
    void phaseSettle(BattleContext& battleCtx);
    

public:
    //提供buttonPhase的接口
    void onEnter(StateContext& stateCtx, BattleContext& battleCtx);
    void onExit(StateContext& stateCtx, BattleContext& battleCtx);
    void onSuspend(StateContext& stateCtx, BattleContext& battleCtx);
    void onResume(StateContext& stateCtx, BattleContext& battleCtx);

    void tick(StateContext& stateCtx, BattleContext& battleCtx);
    void submitRender(BattleContext& battleCtx, LayerOut& out);
};