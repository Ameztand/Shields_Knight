#pragma once

#include <vector>
#include <cstdint>//uint32_t
#include <cstddef>//size_t

class PlayerStore;

struct TurnStep {
    uint32_t activingPlayerID = 0; // 本轮行动玩家id
    bool jumpingSettle = false;    // 是否跳过结算
    bool jumpingActive = false;     //是否跳过行动
    bool jumpingStart = false;     // 是否跳过摸牌
    bool isFirst = false;          // 是否是本轮第一个行动
};

class TurnScheduler{
private:
    uint32_t diffculty_ = 0;             //当前难度（1-3）
    uint32_t bout_ = 0;                  //当前回合数

    int index_ = -1;                     //索引（速度降序）
    
    std::vector<TurnStep> roundOrder_;   // 本轮行动序列（速度降序）
    void createRoundOrder(const PlayerStore& playerStore);//创建行动序列
public:
    const TurnStep& updateTurnScheduler(const PlayerStore& playerStore);//推进一格子，返回当前行动玩家id
    const TurnStep& getActivingTurnStep() const { return roundOrder_[index_]; }//返回当前行动玩家id

    void addPlayer(uint32_t playerHandle);//添加玩家(立即行动，在游标下一格添加)

    int getBout() const { return bout_; }//返回当前回合数

    void setup(const PlayerStore& playerStore , uint32_t diffculty);//相当于OnEnter
};
