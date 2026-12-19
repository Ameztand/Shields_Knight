#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <queue>
#include <unordered_map>

#include "logic/buff/buffPool.h"//全部struct定义靠实体池带来

//buff没有belong，靠外界持有handle
struct BuffView{
    BuffKind kind;
    int level;//等级(部分buff有等级,部分没有没有等级，查表确定)
    int duration;//持续时间(单位:回合)
};

class BuffStore{
private:
    BuffPool& pool_;

    std::unordered_map<uint32_t, std::vector<uint32_t>> buffs_;//(全部玩家的)buff数组

public:
    //玩家持有引用，不提供实体池操作原子级操作
    bool addBuff(BuffView view, uint32_t targetPlayerHandle);
    bool removeBuff(uint32_t buffHandle, uint32_t targetPlayerHandle);

    const std::vector<uint32_t>& getBuffsList(uint32_t playerHandle) const;
    std::vector<uint32_t>* getBuffsListRef(uint32_t playerHandle);

    const Buff* getBuff(uint32_t buffHandle) const { return pool_.getBuff(buffHandle);}
    Buff* getBuffRef(uint32_t buffHandle) { return pool_.getBuffRef(buffHandle);}

    BuffState updateBuff(uint32_t buffHandle);

    BuffOverlay getOverlay(BuffKind kind);//后续改为查表

    bool overlayBuff(uint32_t beLeftBuffHandle, BuffView view, BuffOverlay overlay);

    explicit BuffStore(BuffPool& pool) : pool_(pool) {}
};
