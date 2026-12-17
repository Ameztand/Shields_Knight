#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <array>
#include <queue>
#include <optional>

#include "BehaviorTree.h"
#include "buffSystem.h"

#include "rule.h"//为了WantToAddBuff

#include "include/common.h"
#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"
#include "logic/contract/layerOut.h"

#include "include/cardKind.h"
#include "include/playerKind.h"

#include "logic/entity/entityStore.h"//为了Team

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
    BuffSystem buffSystem_;//buff系统

    // 本轮行动序列（速度降序）
    std::vector<uint32_t> roundOrder_;   // 本轮行动序列（速度降序）
    size_t   roundIndex_ = 0;            // 本轮走到第几个玩家
    uint32_t activingAllyID_ = 0;        // 本轮行动玩家id，如果不是玩家是敌人就设置零


    uint32_t selectedCardID_  = 0;
    uint32_t selectedPlayerID_ = 0;

    std::vector<uint32_t> allys_;//玩家数组（上限三）
    std::vector<uint32_t> enemys_;//敌对目标数组（上限五）

    std::queue<uint32_t> cardBuffer_;//上限五
    //下标0-2为玩家，3-7为敌对目标
    std::array<std::vector<uint32_t>, 8> cards_;//手牌数组
    std::array<std::vector<uint32_t>, 8> buffs_;//buff数组


    std::vector<Event> events_;//事件数组

	

    void handleInput(BattleContext& ctx);

    void updatePhase() { phase_ = nextPhase(phase_); }
    void setPhase(Phase phase) { phase_ = phase; }

    //获取角色索引
    int getPlayerIndex(uint32_t playerHandle) const;

    void addCard(BattleContext& ctx, uint32_t cardHandle, uint32_t targetPlayerHandle);
    void removeCard(BattleContext& ctx, uint32_t cardHandle, uint32_t targetPlayerHandle);
    void addPlayer(BattleContext& ctx, uint32_t id, Team team);
    void removePlayer(BattleContext& ctx, uint32_t id);

    uint32_t spawnCard(BattleContext& ctx, const CardKind kind, const Vec2 pos, 
                    Section section, int atk, int cnt, bool enabled);
    uint32_t spawnPlayer(BattleContext& ctx, const PlayerKind kind, const Vec2 pos, 
                    Team team, int hpMax, float shieldMax, int speed, bool isAttack, float negativeResistance);

    void addBuff(BattleContext& ctx, BuffView buffView, uint32_t targetPlayerHandle);
    void removeBuff(BattleContext& ctx, uint32_t buffHandle, uint32_t targetPlayerHandle);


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
    
    const std::vector<uint32_t>& getActivingPlayerCards() const;
    const std::vector<uint32_t>& getAllys() const { return allys_; }
    const std::vector<uint32_t>& getEnemys() const { return enemys_; }

    uint32_t getSelectedCardID() const { return selectedCardID_; }
    uint32_t getSelectedPlayerID() const { return selectedPlayerID_; }

    uint32_t getActivingPlayerID() const { return roundOrder_[roundIndex_]; }//获取当前行动角色ID
    bool isAllyActiving() const { return activingAllyID_ != 0; }

    const std::vector<uint32_t>& getBuffs(uint32_t playerHandle) const;
    void addBuff(BuffView buffView, uint32_t targetPlayerHandle);

    void isNoTUseAIBehaviorTree() { bt.stop(); }
    void setSelectedCardID(uint32_t cardID) { selectedCardID_ = cardID; }//警告！仅tests使用
    void setSelectedPlayerID(uint32_t playerID) { selectedPlayerID_ = playerID; }//警告！仅tests使用
    void printState(BattleContext& ctx);

    //获取回合数？
};