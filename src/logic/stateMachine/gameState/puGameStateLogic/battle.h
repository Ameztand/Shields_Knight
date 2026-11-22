#pragma once

#include <cstdint>//为了uint32_t
#include <vector>

#include "include/common.h"
#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"
#include "logic/contract/renderDataItem.h"

struct StateContext;
struct BattleContext;


class Battle {
private:
    Phase phase_ = Phase::Setup;
    uint32_t heldID_ = 0;
    uint32_t draggedID_ = 0;//拖动开始的选中
	Position draggedCentrePos_ = Epos;//拖动开始的锚点

    std::vector<uint32_t> cards_;//手牌数组
	

    void active(StateContext& stateCtx, BattleContext& battleCtx);

    Phase getPhase() const { return phase_; }
    void setPhase(Phase phase) { phase_ = phase; }
    void updatePhase() { phase_ = nextPhase(phase_); }

    void setHeldID(uint32_t id) { heldID_ = id; }
    void setDraggedID(uint32_t id) { draggedID_ = id; }
    void setDraggedCentrePos(Position pos) { draggedCentrePos_ = pos; }

    void addCard(uint32_t id) { cards_.push_back(id); }
    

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
    void submitRender(StateContext& stateCtx, BattleContext& battleCtx, std::vector<RenderDataItem>& out);
};