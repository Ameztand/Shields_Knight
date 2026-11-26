#pragma once

#include <cstdint>//为了uint32_t
#include <vector>

#include "include/common.h"
#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"
#include "logic/contract/layerOut.h"

#include "include/cardKind.h"
#include "include/playerKind.h"

struct StateContext;
struct BattleContext;
struct Section;          // 这里只用到 const Section& 形参，不需要完整定义


class Battle {
private:
    Phase phase_ = Phase::Setup;
    uint32_t heldID_ = 0;
    uint32_t draggedID_ = 0;//拖动开始的选中
	Position draggedCentrePos_ = Epos;//拖动开始的锚点

    std::vector<uint32_t> cards_;//手牌数组
    std::vector<uint32_t> Player_;//玩家数组

    std::vector<uint32_t> cardBuffer_;//上限五
	

    void active(StateContext& stateCtx, BattleContext& battleCtx);

    Phase getPhase() const { return phase_; }
    void setPhase(Phase phase) { phase_ = phase; }
    void updatePhase() { phase_ = nextPhase(phase_); }

    void setHeldID(uint32_t id) { heldID_ = id; }
    void setDraggedID(uint32_t id) { draggedID_ = id; }
    void setDraggedCentrePos(Position pos) { draggedCentrePos_ = pos; }

    void addCard(BattleContext& battleCtx, uint32_t id);
    void removeCard(BattleContext& battleCtx, uint32_t id);
    void addPlayer(BattleContext& battleCtx, uint32_t id);
    void removePlayer(BattleContext& battleCtx, uint32_t id);

    Vec2 getCardBoxCentre() const;

    uint32_t spawnCard(BattleContext& battleCtx, CardKind kind, const Vec2& pos, const Section& section);
    uint32_t spawnPlayer(BattleContext& battleCtx, PlayerKind kind, const Vec2& pos, int hpMax, float shieldMax);
    

    void handleMsg(StateContext& stateCtx, BattleContext& battleCtx);

public:
    uint32_t getHeldID() const { return heldID_; }
    uint32_t getDraggedID() const { return draggedID_; }
    Position getDraggedCentrePos() const { return draggedCentrePos_; }

    const std::vector<uint32_t>& cards() const { return cards_; }
    uint32_t getCardCount() const { return cards_.size(); }
    uint32_t getCardID(uint32_t index) const { return cards_[index]; }

    void onEnter(StateContext& stateCtx, BattleContext& battleCtx);
    void onExit(StateContext& stateCtx, BattleContext& battleCtx);
    void tick(StateContext& stateCtx, BattleContext& battleCtx);
    void submitRender(BattleContext& battleCtx, LayerOut& out);
};