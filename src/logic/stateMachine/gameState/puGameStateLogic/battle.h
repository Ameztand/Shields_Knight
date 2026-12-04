#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <optional>

#include "include/common.h"
#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"
#include "logic/contract/layerOut.h"

#include "include/cardKind.h"
#include "include/playerKind.h"

struct BattleContext;
struct Section;          // 这里只用到 const Section& 形参，不需要完整定义

struct CursorRefs{
    uint32_t heldID_ = 0;
    uint32_t hoverID_ = 0;
    uint32_t draggedID_ = 0;

    uint32_t highHoverCardID_ = 0;//高悬停牌ID//临时借用

	std::optional<Position> draggedCentrePos_ = std::nullopt;//拖动开始的锚点
    std::optional<Position> draggedStartPos_ = std::nullopt;//开始的位置
    Position draggedOffset_ = {0,0};//拖动偏移微元
};


class Battle {
private:
    Phase phase_ = Phase::Setup;
    CursorRefs cursorRefs_;

    std::vector<uint32_t> cards_;//手牌数组
    std::vector<uint32_t> players_;//玩家数组

    std::vector<uint32_t> cardBuffer_;//上限五
	

    void updatePhase() { phase_ = nextPhase(phase_); }

    void addCard(BattleContext& ctx, uint32_t id);
    void addCardFormBuffer(BattleContext& ctx);
    void removeCard(BattleContext& ctx, uint32_t id);
    void addPlayer(BattleContext& ctx, uint32_t id);
    void removePlayer(BattleContext& ctx, uint32_t id);

    void reflowHandCard(BattleContext& ctx) const;
    void applyDragOffset(BattleContext& ctx);

    uint32_t spawnCard(BattleContext& ctx, CardKind kind, const Vec2& pos, const Section& section);
    uint32_t spawnPlayer(BattleContext& ctx, PlayerKind kind, const Vec2& pos, int hpMax, float shieldMax);

    //松开拖动
    void endDrag(BattleContext& ctx);
    
    //tick前处理消息
    void handleMsg(BattleContext& ctx);
    //tick内状态机
    void handlePhase(BattleContext& ctx);
    //tick内状态机流转
    void phaseSetup(BattleContext& ctx);
    void phaseStart(BattleContext& ctx);
    void phaseActive(BattleContext& ctx);
    void phaseEnd(BattleContext& ctx);
    void phaseSettle(BattleContext& ctx);
    

public:
    const std::optional<Position> getDragedCardBoxPos() const;//哈？Position?

    //提供buttonPhase的接口
    void onEnter(BattleContext& ctx);
    void onExit(BattleContext& ctx);
    void onSuspend(BattleContext& ctx);
    void onResume(BattleContext& ctx);

    void tick(BattleContext& ctx);
    void submitRender(BattleContext& ctx, LayerOut& out);
};