#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <array>
#include <queue>
#include <optional>

#include "logic/behaviorTree/puGameBehaviorTree.h"

#include "include/cardKind.h"
#include "include/playerKind.h"

#include "include/common.h"
#include "phase.h"
#include "logic/contract/layerOut.h"

#include "logic/gameState/puGame/logic/player/playerStore.h"
#include "logic/gameState/puGame/logic/card/cardStore.h"
#include "logic/gameState/puGame/logic/buff/buffStore.h"
#include "logic/gameState/puGame/logic/settleRule/rule.h"//为了WantToAddBuff

struct BattleContext;
struct Section;          // 这里只用到 const Section& 形参，不需要完整定义

struct Event {
    uint32_t FromPlayerHandle;//事件发起玩家handle

    //临时
    std::vector<WantToAddBuff> wantToAddBuffs;//需要添加的新buff
    std::vector<uint32_t> wantToUpdateBuffs;//需要更新的buff，后续走消息队列?
};

class Battle {
private:
    size_t diffculty_ = 0;
    uint32_t bout_ = 0;
    Phase phase_ = Phase::Setup;

    bool gameOver_ = false;
    Team gameVictory_ = Team::Ally;

    BehaviorTree bt;//临时ai行动树

    PlayerStore playerStore_;//玩家实体系统
    CardStore cardStore_;////手牌系统
    BuffStore buffStore_;//buff系统
    

    // 本轮行动序列（速度降序）
    std::vector<uint32_t> roundOrder_;   // 本轮行动序列（速度降序）
    size_t   roundIndex_ = 0;            // 本轮走到第几个玩家
    uint32_t activingAllyID_ = 0;        // 本轮行动玩家id，如果不是玩家是敌人就设置零


    uint32_t selectedCardID_  = 0;
    uint32_t selectedPlayerID_ = 0;

    std::array<std::vector<uint32_t>, 8> buffs_;//buff数组


    std::vector<Event> events_;//事件数组

	

    void handleInput(BattleContext& ctx);

    void updatePhase() { phase_ = nextPhase(phase_); }
    void setPhase(Phase phase) { phase_ = phase; }

    void handleRoundOrder(BattleContext& ctx);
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

    uint32_t getSelectedCardID() const { return selectedCardID_; }
    uint32_t getSelectedPlayerID() const { return selectedPlayerID_; }
    
    const std::vector<uint32_t>& getAllys() const { return playerStore_.getAllys(); }
    const std::vector<uint32_t>& getEnemys() const { return playerStore_.getEnemys(); }

    const std::vector<uint32_t>& getActivingPlayerCards() const { return cardStore_.getCardsRef(getActivingPlayerID()); }
    const std::vector<uint32_t>& getActivingPlayerBuffs() const { return buffStore_.getBuffsRef(getActivingPlayerID()); }

    uint32_t getActivingPlayerID() const { return roundOrder_[roundIndex_]; }//获取当前行动角色ID
    bool isAllyActiving() const { return activingAllyID_ != 0; }

    void isNoTUseAIBehaviorTree() { bt.stop(); }
    // void setSelectedCardID(uint32_t cardID) { selectedCardID_ = cardID; }//警告！仅tests使用
    // void setSelectedPlayerID(uint32_t playerID) { selectedPlayerID_ = playerID; }//警告！仅tests使用
    void printState(BattleContext& ctx);

    //获取回合数？
    int getBout() const { return bout_; }


    explicit Battle(EntityStore& entityStore, BuffPool& buffPool) 
        : cardStore_(entityStore), 
        playerStore_(entityStore), 
        buffStore_(buffPool) 
    {}
};