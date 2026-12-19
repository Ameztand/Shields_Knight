#pragma once

#include <cstdint>//为了uint32_t
#include <vector>
#include <queue>
#include <unordered_map>

#include "logic/entity/entityStore.h"//全部struct定义靠实体池带来

struct CardView{
    CardKind kind;
    Vec2 center;
    Section section;
    int atk;
    int cnt;
    bool enabled;
};

class CardStore{
private:
    EntityStore& pool_;

    //下标0-2为玩家，3-7为敌对目标
    std::queue<uint32_t> cardBuffer_;//手牌缓冲，上限五
    std::unordered_map<uint32_t, std::vector<uint32_t>> cards_;//(全部玩家的)手牌数组

    //std::vector<uint32_t>* getIndex(uint32_t playerHandle);
    bool deleteCardFromPool(uint32_t cardHandle);
public:
    //玩家持有引用，不提供实体池操作原子级操作
    bool registerCardToBuffer(CardView view);
    bool deleteCardFromBuffer();

    bool addCard(uint32_t targetPlayerHandle);
    bool removeCard(uint32_t cardHandle, uint32_t targetPlayerHandle);

    const std::vector<uint32_t>& getCardsList(uint32_t playerHandle) const;
    std::vector<uint32_t>* getCardsListRef(uint32_t playerHandle);

    const Entity* getCard(uint32_t cardHandle) const { return pool_.getCard(cardHandle); }
    Entity* getCardRef(uint32_t cardHandle) { return pool_.getCardRef(cardHandle); }
    
    explicit CardStore(EntityStore& pool) : pool_(pool) {}
};
