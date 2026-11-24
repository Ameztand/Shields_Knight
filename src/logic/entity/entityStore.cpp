#include "entityStore.h"

#include <iostream>

//#include "include/box.h"

int EntityStore::findIndex(const uint32_t handle) const
{
	if (handle <= 0) return -1;
	auto it = HandleToIndex_.find(handle);
	if (it != HandleToIndex_.end()) return it->second;
	return -1;
}

// Entity* EntityStore::getEntity(const uint32_t handle) const{
// 	if (handle <= 0)return nullptr;
// 	int i = findIndex(handle);
// 	return (i != -1) ? &entitys_[i] : nullptr;
// }

uint32_t EntityStore::registerEntitys(const CardKind kind, const Vec2 pos, const float w, const float h)
{
	//entitys_.clear();

	//临时构造
	Entity e(++handle_, kind, pos, w, h);
	//handle_++;

	int i = entitys_.size();
	entitys_.push_back(e);
	//if (freeList_.empty()) entitys_.push_back(e);
	//else { i = freeList_.front(); freeList_.pop(); entitys_[i] = e; }
	HandleToIndex_[e.handle_] = i;

	return e.handle_;
}

uint32_t EntityStore::registerEntitys(const PlayerKind kind, const Vec2 pos, const float w, const float h)
{
	//entitys_.clear();

	//临时构造
	Entity e(++handle_, kind, pos, w, h);
	//handle_++;

	int i = entitys_.size();
	entitys_.push_back(e);
	//if (freeList_.empty()) entitys_.push_back(e);
	//else { i = freeList_.front(); freeList_.pop(); entitys_[i] = e; }
	HandleToIndex_[e.handle_] = i;

	return e.handle_;
}

bool EntityStore::deleteEntitys(const uint32_t handle)
{
	const int i = findIndex(handle);
    if (i == -1) return false;
	entitys_.erase(entitys_.begin() + i);//删除索引为0+i的元素，entitys_[i] 返回的是 Entity&（元素本身），类型对不上
	HandleToIndex_.clear();//保留桶，HandleToIndex_ = {}会释放旧桶

	for (int k = 0; k < (int)entitys_.size(); ++k)
	{
		//HandleToIndex_[entitys_[k].handle_] = k;
		const auto [it, ok] = HandleToIndex_.emplace(entitys_[k].handle_, k);
        if (!ok) std::cout << "BUG: duplicate handle " << entitys_[k].handle_ << "\n";
		//不返回false，错误信息仅输出
	}
	return true;
}

const std::vector<Entity>& EntityStore::getAllEntitys() const
{
	return entitys_;
}

// const Entity& EntityStore::getEntity(const uint32_t handle) const
// {
// 	if (handle == 0)return Eentity;
// 	auto it = HandleToIndex_.find(handle);
// 	if (it != HandleToIndex_.end())
// 	{
// 		int i = it->second;
// 		return entitys_[i];
// 	}
// 	return Eentity;
// }

const Entity *EntityStore::getEntity(const uint32_t handle) const
{
	//if (handle <= 0)return nullptr;//有findIndex兜底
	int i = findIndex(handle);
	if (i != -1) return &entitys_[i];
    return nullptr;
}

Entity *EntityStore::getEntityRef(const uint32_t handle)
{
    int i = findIndex(handle);
	if (i != -1) return &entitys_[i];
    return nullptr;
}

void EntityStore::updateHover(const uint32_t handle, const double dt)
{
	int i = findIndex(handle);
	if (i != -1)
	{
		//不判断是否为墓碑
		entitys_[i].hoverTime += dt;
		entitys_[i].isHovered = entitys_[i].hoverTime > 0;
		entitys_[i].isLongHover = entitys_[i].hoverTime > entitys_[i].hoverThreshold;
	}
}

void EntityStore::clearHover(const uint32_t handle)
{
	int i = findIndex(handle);
	if (i != -1)
	{
		//不判断是否为墓碑
		entitys_[i].hoverTime = 0;
		entitys_[i].isHovered = entitys_[i].isLongHover = false;
	}
}

void EntityStore::clearAllHover()
{
	for (auto& ety : entitys_) {
		ety.hoverTime = 0;
		ety.isHovered = ety.isLongHover = false;
	}
}

void EntityStore::initEntityStore()
{
	//？？？
	entitys_.clear();
	//while (!freeList_.empty())freeList_.pop();
	HandleToIndex_.clear();
	handle_ = 0;//handle清空
}
