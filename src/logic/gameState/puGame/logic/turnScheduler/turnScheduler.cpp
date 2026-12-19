#include "turnScheduler.h"

#include "logic/gameState/puGame/logic/player/playerStore.h"

#include <iostream>
#include <algorithm>

namespace{
    TurnStep kEmptyTurnStep_ = {};
}

void TurnScheduler::createRoundOrder(const PlayerStore &playerStore)
{
    roundOrder_.clear();

    for(uint32_t player : playerStore.getAllys()){
        const Entity* p = playerStore.getPlayer(player);
        if(p && p->isAlive_){
            roundOrder_.push_back(TurnStep{player, false, false});
        }else{
            //玩家不存在
            std::cout << "角色" << player << "不存在/已死亡" << std::endl;
        }
    }

    for(uint32_t enemy : playerStore.getEnemys()){
        const Entity* p = playerStore.getPlayer(enemy);
        if(p && p->isAlive_){
            roundOrder_.push_back(TurnStep{enemy, false, false});
        }else{
            //敌人不存在
            std::cout << "角色" << enemy << "不存在/已死亡" << std::endl;
        }
    }

    //[TODO]排序有待优化
    std::sort(roundOrder_.begin(), roundOrder_.end(), [&](const TurnStep& a, const TurnStep& b) {
        //速度相同，按 总速度排序（enemyAllSpeed和playerAllSpeed）
        const Entity* ea = playerStore.getPlayer(a.activingPlayerID);
        const Entity* eb = playerStore.getPlayer(b.activingPlayerID);

        if (!ea || !eb) return false;// 防御：空指针

        // 速度降序
        if (ea->speed_ != eb->speed_) return ea->speed_ > eb->speed_;

        //速度相同，按难度分（难度越高，敌人越先行动）
        // return (diffculty_ > 1 && ea->team_ == Team::Enemy);

        // 同速：只有阵营不同才分先后（敌人优先），同阵营视为相等
        if (diffculty_ > 1 && ea->team_ != eb->team_) return ea->team_ == Team::Enemy;
        return false;
    });
}

const TurnStep& TurnScheduler::updateTurnScheduler(const PlayerStore &playerStore)
{
    if(bout_ == 0) {
        std::cout << "TurnScheduler::updateTurnScheduler: 未初始化" << std::endl;
        return kEmptyTurnStep_;
    }

    index_++;
    if(index_ >= roundOrder_.size()){
        createRoundOrder(playerStore);
        roundOrder_[0].isFirst = true;
        index_ = 0;
        bout_++;
    }

    //检查跳过情况
    if(const Entity* e = playerStore.getPlayer(roundOrder_[index_].activingPlayerID)){
        if(e->isBreak_){
            roundOrder_[index_].jumpingSettle = true;
            roundOrder_[index_].jumpingActive = true;
            roundOrder_[index_].jumpingStart = true;
        }
        if(!e->isAlive_){
            roundOrder_[index_].jumpingSettle = true;
            roundOrder_[index_].jumpingActive = true;
            roundOrder_[index_].jumpingStart = true;
        }
    }

    return roundOrder_[index_];
}

void TurnScheduler::addPlayer(uint32_t playerHandle)
{
    if(roundOrder_.empty()) {
        std::cout << "[TurnScheduler::addPlayer] BUG: roundOrder_ is empty" << std::endl;
        return;
    }
    
    roundOrder_.insert(roundOrder_.begin() + index_ + 1, TurnStep{playerHandle, false, false});
}

void TurnScheduler::setup(const PlayerStore &playerStore , uint32_t diffculty)
{
    diffculty_ = diffculty;

    createRoundOrder(playerStore);//仅创建行动序列，不更新游标和行动玩家id
    roundOrder_[0].isFirst = true;
    index_ = -1;//初始化索引为-1，第一次调用updateTurnScheduler时会自动增加到0
    bout_ = 1;//初始化回合数为1
}
