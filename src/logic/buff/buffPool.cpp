#include "buffPool.h"

#include <memory>
#include <iostream>
#include <utility>

int BuffPool::findIndex(const uint32_t handle) const
{
    if (handle <= 0) return -1;
	auto it = HandleToIndex_.find(handle);
	if (it != HandleToIndex_.end()) return it->second;
	return -1;
}

uint32_t BuffPool::registerBuff(const BuffKind kind, int level, int duration)
{
    //临时构造
	Buff b(++handle_, kind, level, duration);
	//handle_++;

	int i = buffs_.size();
	buffs_.push_back(b);
	HandleToIndex_[b.status.handle] = i;

	return b.status.handle;
}

bool BuffPool::deleteBuff(const uint32_t handle)
{
    const int i = findIndex(handle);
    if (i == -1) return false;

    const uint32_t movedHandle = buffs_.back().status.handle;

	std::swap(buffs_[i], buffs_.back());
	buffs_.pop_back();
	HandleToIndex_.erase(handle);

    //如果被删除的buff不是最后一个要更新
    if (movedHandle != handle) {
        HandleToIndex_[movedHandle] = i;
    }

	return true;
}

const Buff *BuffPool::getBuff(const uint32_t handle) const
{
    int i = findIndex(handle);
	if (i != -1) return &buffs_[i];
    return nullptr;
}

Buff *BuffPool::getBuffRef(const uint32_t handle)
{
    int i = findIndex(handle);
	if (i != -1) return &buffs_[i];
    return nullptr;
}

void BuffPool::initBuffStore()
{
    buffs_.clear();
	HandleToIndex_.clear();
	handle_ = 0;//handle清空
}
