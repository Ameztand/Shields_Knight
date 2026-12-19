#include "cardStore.h"

#include <algorithm>//为了find
#include <iostream>

namespace {
    // 全局唯一“空手牌”
    const std::vector<uint32_t> kEmptyCards{};
}

// std::vector<uint32_t>* CardStore::getIndex(uint32_t playerHandle)
// {
//     auto it = cards_.find(playerHandle);
//     if(it != cards_.end()) {
//         return &it->second;
//     }
//     else {
//         return nullptr;
//     }
// }

bool CardStore::deleteCardFromPool(uint32_t cardHandle)
{
    //注销实体
    bool isSuccess = pool_.deleteEntitys(cardHandle);
    if(!isSuccess) {
        //注销失败
        std::cout << "CardStore::removeCard: deleteEntitys failed" << std::endl;
        return false;
    }

    return true;
}

bool CardStore::registerCardToBuffer(CardView view)
{
    //注册实体
    const uint32_t cardHandle = pool_.registerEntitys(view.kind, view.center, view.section, view.atk, view.cnt);
    if(cardHandle == 0) {
        //注册失败
        std::cout << "CardStore::addCard: registerEntitys failed" << std::endl;
        return false;
    }
    Entity* e = pool_.getEntityRef(cardHandle);
    e->enabled_ = view.enabled;

    //添加到缓冲区
    cardBuffer_.push(cardHandle);
    
    return true;
}

bool CardStore::deleteCardFromBuffer()
{
    while(!cardBuffer_.empty()) {
        uint32_t cardHandle = cardBuffer_.front();
        cardBuffer_.pop();
        bool isSuccess = deleteCardFromPool(cardHandle);
        if(!isSuccess) return false;
    }

    return true;
}

bool CardStore::addCard(uint32_t targetPlayerHandle)
{
    //检查玩家是否存在
    if(targetPlayerHandle <= 0 ) return false;

    //查找手牌数组
    auto& cards = cards_[targetPlayerHandle];// 不存在就自动默认构造，一步到位

    //根据section排序
    auto sectionLess = [&](uint32_t a, uint32_t b) {
        const Section& sa = pool_.getEntityRef(a)->section_;
        const Section& sb = pool_.getEntityRef(b)->section_;
        return sa.x != sb.x ? sa.x < sb.x : sa.y < sb.y;
    };

    //添加手牌（临时按照多出的销毁）
    const int maxCardNum = 12;//后续进配置表
    while(cards.size() < maxCardNum && !cardBuffer_.empty()){
        cards.insert(std::upper_bound(cards.begin(), cards.end(), cardBuffer_.front(), sectionLess), cardBuffer_.front());
        cardBuffer_.pop();
    }
    deleteCardFromBuffer();//销毁多出的卡牌，包括实体和缓冲区

    return true;
}

bool CardStore::removeCard(uint32_t cardHandle, uint32_t targetPlayerHandle)
{
    //注销实体
    bool isSuccess = deleteCardFromPool(cardHandle);
    if(!isSuccess) return false;

    //从手牌数组中移除（清理玩家持有引用）
    auto it = cards_.find(targetPlayerHandle);
    if(it == cards_.end()) {
        //玩家未注册
        std::cout << "CardStore::removeCard: player not registered" << std::endl;
        return false;
    }
    auto& cards = it->second;

    auto cardIt = std::find(cards.begin(), cards.end(), cardHandle);
    if (cardIt != cards.end()) cards.erase(cardIt);

    return true;
}

const std::vector<uint32_t>& CardStore::getCardsList(uint32_t playerHandle) const
{
    if(playerHandle <= 0 ) return kEmptyCards;
    auto it = cards_.find(playerHandle);
    if(it != cards_.end()) {
        return it->second;
    }
    return kEmptyCards;
}

std::vector<uint32_t> *CardStore::getCardsListRef(uint32_t playerHandle)
{
    if(playerHandle <= 0 ) return nullptr;
    auto it = cards_.find(playerHandle);
    if(it != cards_.end()) {
        return &it->second;
    }
    return nullptr;
}
