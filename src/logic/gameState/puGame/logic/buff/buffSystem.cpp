#include "buffSystem.h"

#include <memory>
#include <iostream>

int BuffSystem::getBuffIndex(uint32_t buffHandle) const
{
    if (buffHandle <= 0) return -1;
    const auto& it = buffHandleToIndex_.find(buffHandle);
    if(it != buffHandleToIndex_.end()) return it->second;
    return -1;
}

bool BuffSystem::removeBuff(int index)
{
    if (index < 0) return false;

    buffs_.erase(buffs_.begin() + index);
    buffHandleToIndex_.clear();//清空映射表

    //重建映射表
    for (int i = 0; i < buffs_.size(); i++)
    {
        const auto [it, ok] = buffHandleToIndex_.emplace(buffs_[i].status.handle, i);
        if (!ok) {
            std::cout << "BUG: duplicate handle " << buffs_[i].status.handle << "\n";
            return false;
        }
    }

    return true;
}

BuffState BuffSystem::updateBuff(int index)
{
    if (index < 0) return BuffState::None;

    buffs_[index].duration--;
    if(buffs_[index].duration <= 0)
    {
        std::cout << "Buff " << buffs_[index].status.handle << " expired\n";
        return BuffState::Expired;//不再提供静默删除
        // bool isExpired = removeBuff(index);
        // return isExpired ? BuffState::Expired : BuffState::None;//移除成功，返回Expired，失败，返回None
    }

    return BuffState::Continue;
}

uint32_t BuffSystem::appendBuff(BuffView view)
{
    if(view.type == BuffType::None) return 0;

    Buff buff;
    handle_++;//先自增handle再赋值
    buff.status.handle = handle_; 
    buff.status.type = view.type;
    buff.level = view.level;
    buff.duration = view.duration;

    //暂时不检查是否可以叠加

    buffHandleToIndex_[buff.status.handle] = buffs_.size();
    buffs_.push_back(std::move(buff));
    
    return buff.status.handle;
}

bool BuffSystem::removeBuff(uint32_t buffHandle)
{
    int index = getBuffIndex(buffHandle);
    if(index < 0) return false;
    return removeBuff(index);
}

const Buff *BuffSystem::getBuff(uint32_t buffHandle) const
{
    int index = getBuffIndex(buffHandle);
    if (index < 0) return nullptr;

    return &buffs_[index];
}

BuffState BuffSystem::updateBuff(uint32_t buffHandle)
{
    int index = getBuffIndex(buffHandle);
    return updateBuff(index);
}

BuffOverlay BuffSystem::getOverlay(BuffType type) const
{
    //查表，现在先暂时写死
    if(type == BuffType::None) return BuffOverlay::Null;
    if(type == BuffType::AttackPower) return BuffOverlay::Independent;
    return BuffOverlay::Independent;
}

void BuffSystem::overlayBuff(uint32_t beLeftBuffHandle, BuffView view, BuffOverlay overlay)
{
    if(overlay == BuffOverlay::Null) return;

    switch(overlay)
    {
    case BuffOverlay::Duration:
    {
        //持续时间叠加
        int index = getBuffIndex(beLeftBuffHandle);
        if(index < 0) return;

        buffs_[index].duration += view.duration;
        break;
    }
    case BuffOverlay::Level:
    {
        //独立叠加
        int index = getBuffIndex(beLeftBuffHandle);
        if(index < 0) return;

        buffs_[index].level += view.level;
        break;
    }
    case BuffOverlay::Replace:
    {
        //替换
        int index = getBuffIndex(beLeftBuffHandle);
        if(index < 0) return;

        buffs_[index].duration = view.duration;
        buffs_[index].level = view.level;
        break;
    }
    default:
        break;
    }
}
