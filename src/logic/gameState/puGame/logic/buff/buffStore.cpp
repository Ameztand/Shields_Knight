#include "buffStore.h"

#include <algorithm>//为了find
#include <iostream>

namespace {
    // 全局唯一“空buff”数组
    const std::vector<uint32_t> kEmptyBuffs{};
}

bool BuffStore::addBuff(BuffView view, uint32_t targetPlayerHandle)
{
    const uint32_t handle = pool_.registerBuff(view.kind, view.level, view.duration);
    if(handle == 0) {
        //注册失败
        std::cout << "BuffStore::addBuff: registerBuff failed" << std::endl;
        return false;
    }

    //查找buff数组
    auto& buffs = buffs_[targetPlayerHandle];// 不存在就自动默认构造，一步到位
    buffs.push_back(handle);

    return true;
}

bool BuffStore::removeBuff(uint32_t buffHandle, uint32_t targetPlayerHandle)
{
    //注销实体
    bool isSuccess = pool_.deleteBuff(buffHandle);
    if(!isSuccess) {
        std::cout << "BuffStore::removeBuff: deleteBuff failed" << std::endl;
        return false;
    }

    //从buff数组中移除（清理玩家持有引用）
    auto it = buffs_.find(targetPlayerHandle);
    if(it == buffs_.end()) {
        //buff未注册
        std::cout << "BuffStore::removeBuff: buff not registered" << std::endl;
        return false;
    }
    auto& buffs = it->second;

    auto buffIt = std::find(buffs.begin(), buffs.end(), buffHandle);
    if (buffIt != buffs.end()) buffs.erase(buffIt);

    return true;
}

const std::vector<uint32_t> &BuffStore::getBuffsRef(uint32_t playerHandle) const
{
    if(playerHandle <= 0 ) return kEmptyBuffs;
    auto it = buffs_.find(playerHandle);
    if(it != buffs_.end()) {
        return it->second;
    }
    return kEmptyBuffs;
}

std::vector<uint32_t> *BuffStore::getBuffsMut(uint32_t playerHandle)
{
    if(playerHandle <= 0 ) return nullptr;
    auto it = buffs_.find(playerHandle);
    if(it != buffs_.end()) {
        return &it->second;
    }
    return nullptr;
}
