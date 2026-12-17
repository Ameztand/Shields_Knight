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

bool BuffSystem::updateBuff(int index)
{
    if (index < 0) return false;

    buffs_[index].duration--;
    if(buffs_[index].duration <= 0)
    {
        return removeBuff(index);
    }

    return true;
}

uint32_t BuffSystem::appendBuff(BuffView view)
{
    if(view.type == BuffType::None) return 0;

    Buff buff;
    buff.status.handle = handle_; handle_++;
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
    return removeBuff(index);
}

const Buff *BuffSystem::getBuff(uint32_t buffHandle) const
{
    int index = getBuffIndex(buffHandle);
    if (index < 0) return nullptr;

    return &buffs_[index];
}

bool BuffSystem::updateBuff(uint32_t buffHandle)
{
    int index = getBuffIndex(buffHandle);
    return updateBuff(index);
}
