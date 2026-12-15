#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <queue>
#include <optional>

#include "include/common.h"
#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"
#include "logic/contract/layerOut.h"

#include "include/cardKind.h"
#include "include/playerKind.h"

struct BattleContext;
struct Section;          // 这里只用到 const Section& 形参，不需要完整定义

enum class Team;

class Battle {
private:
    size_t diffculty_ = 0;
    uint32_t bout_ = 0;
    Phase phase_ = Phase::Setup;
    std::vector<uint32_t> roundOrder_;   // 本轮行动序列（速度降序）
    size_t   roundIndex_ = 0;            // 本轮走到第几个玩家


    uint32_t selectedCardID_  = 0;
    uint32_t selectedPlayerID_ = 0;

    std::queue<uint32_t> cardBuffer_;//上限五
    std::vector<uint32_t> cards_;//手牌数组
    std::vector<uint32_t> players_;//玩家数组
    std::vector<uint32_t> enemys_;//敌对目标数组

	

    void handleInput(BattleContext& ctx);

    void updatePhase() { phase_ = nextPhase(phase_); }

    void addCard(BattleContext& ctx, uint32_t id);
    void addCardFormBuffer(BattleContext& ctx);//废弃
    void removeCard(BattleContext& ctx, uint32_t id);
    void addPlayer(BattleContext& ctx, uint32_t id, Team team);
    void removePlayer(BattleContext& ctx, uint32_t id);

    uint32_t spawnCard(BattleContext& ctx, const CardKind kind, const Vec2 pos, 
                    Section section, int atk, int cnt);
    uint32_t spawnPlayer(BattleContext& ctx, const PlayerKind kind, const Vec2 pos, 
                    Team team, int hpMax, float shieldMax, int speed, bool isAttack, float negativeResistance);


    void updateRoundOrder(BattleContext& ctx);


    
    //tick内状态机
    void handlePhase(BattleContext& ctx);
    //tick内状态机流转
    void phaseSetup(BattleContext& ctx);
    void phaseStart(BattleContext& ctx);
    void phaseActive(BattleContext& ctx);
    void phaseSettle(BattleContext& ctx);
    void phaseEnd(BattleContext& ctx);

    //结算效果
    void settleACard(BattleContext& ctx);

public:
    //提供buttonPhase的接口
    void onEnter(BattleContext& ctx);
    void onExit(BattleContext& ctx);
    void onSuspend(BattleContext& ctx);
    void onResume(BattleContext& ctx);

    void tick(BattleContext& ctx);

    Phase getPhase() const { return phase_; }
    
    const std::vector<uint32_t>& getCards() const { return cards_; }
    const std::vector<uint32_t>& getPlayers() const { return players_; }
    const std::vector<uint32_t>& getEnemys() const { return enemys_; }
    uint32_t getSelectedCardID() const { return selectedCardID_; }
    uint32_t getSelectedPlayerID() const { return selectedPlayerID_; }

    //获取回合数？
};