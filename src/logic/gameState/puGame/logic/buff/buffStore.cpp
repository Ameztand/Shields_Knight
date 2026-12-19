#include "buffStore.h"

#include <algorithm>//为了find
#include <iostream>

namespace {
    // 全局唯一“空buff”数组
    const std::vector<uint32_t> kEmptyBuffs{};
}

bool BuffStore::addBuff(BuffView view, uint32_t targetPlayerHandle)
{
    if (view.kind == BuffKind::None) return false;

    //查找已存在buff
    uint32_t existingBuffHandle = 0;
    for (uint32_t buffHandle : getBuffsList(targetPlayerHandle)) {
        const Buff* buff = pool_.getBuff(buffHandle);
        if (!buff) continue;

        if (buff->status.kind == view.kind) {
            existingBuffHandle = buffHandle;
            break;//找到已存在buff，跳出循环
        }
    }

    //如果已存在buff，且overlay不是独立，就叠加
    if (existingBuffHandle != 0) {
        BuffOverlay overlay = getOverlay(view.kind);
        if (overlay != BuffOverlay::Independent && overlay != BuffOverlay::Null) {
            overlayBuff(existingBuffHandle, view, overlay);
            std::cout << "BuffStore::addBuff: overlayBuff " << existingBuffHandle << " success" << std::endl;
            return true;
        }
    }

    //如果不存在buff，或者存在但是overlay是独立，就注册新buff
    const uint32_t handle = pool_.registerBuff(view.kind, view.level, view.duration);
    if(handle == 0) {
        //注册失败
        std::cout << "BuffStore::addBuff: registerBuff failed" << std::endl;
        return false;
    }

    //添加到buff数组
    auto& buffs = buffs_[targetPlayerHandle];// 不存在就自动默认构造，一步到位
    buffs.push_back(handle);
    std::cout << "BuffStore::addBuff: addBuff " << handle << " success" << std::endl;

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

const std::vector<uint32_t> &BuffStore::getBuffsList(uint32_t playerHandle) const
{
    if(playerHandle <= 0 ) return kEmptyBuffs;
    auto it = buffs_.find(playerHandle);
    if(it != buffs_.end()) {
        return it->second;
    }
    return kEmptyBuffs;
}

std::vector<uint32_t> *BuffStore::getBuffsListRef(uint32_t playerHandle)
{
    if(playerHandle <= 0 ) return nullptr;
    auto it = buffs_.find(playerHandle);
    if(it != buffs_.end()) {
        return &it->second;
    }
    return nullptr;
}

BuffState BuffStore::updateBuff(uint32_t buffHandle)
{
    Buff* buff = pool_.getBuffRef(buffHandle);
    if (!buff) return BuffState::None;

    buff->duration--;
    if (buff->duration <= 0) {
        std::cout << "Buff " << buff->status.handle << " expired\n";
        return BuffState::Expired;
    }

    return BuffState::Continue;
}

BuffOverlay BuffStore::getOverlay(BuffKind kind)
{
    if(kind == BuffKind::None) return BuffOverlay::Null;
    if(kind == BuffKind::AttackPower) return BuffOverlay::Independent;
    return BuffOverlay::Independent;
}

bool BuffStore::overlayBuff(uint32_t beLeftBuffHandle, BuffView view, BuffOverlay overlay)
{
    if(overlay == BuffOverlay::Null) return false;

    Buff* buff = pool_.getBuffRef(beLeftBuffHandle);
    if(!buff) {
        std::cout << "BuffStore::overlayBuff: buff not found" << std::endl;
        return false;
    }

    switch(overlay)
    {
    case BuffOverlay::Duration:
        buff->duration += view.duration;
        break;

    case BuffOverlay::Level:
        buff->level += view.level;
        break;

    case BuffOverlay::Replace:
        buff->duration = view.duration;
        buff->level = view.level;
        break;

    default:
        return false;
    }
    return true;
}
