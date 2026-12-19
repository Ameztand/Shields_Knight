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

uint32_t EntityStore::registerEntitys(const CardKind kind, const Vec2 pos, Section section, int atk, int cnt)
{
	//临时构造
	Entity e(++handle_, kind, pos, section, atk, cnt);
	//handle_++;

	int i = entitys_.size();
	entitys_.push_back(e);
	HandleToIndex_[e.status_.handle] = i;

	return e.status_.handle;
}

uint32_t EntityStore::registerEntitys(const PlayerKind kind, const Vec2 pos, Team team, int hpMax, float shieldMax, int speed)
{

	//临时构造
	Entity e(++handle_, kind, pos, team, hpMax, shieldMax, speed);

	int i = entitys_.size();
	entitys_.push_back(e);
	HandleToIndex_[e.status_.handle] = i;

	return e.status_.handle;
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
		const auto [it, ok] = HandleToIndex_.emplace(entitys_[k].status_.handle, k);
        if (!ok) std::cout << "BUG: duplicate handle " << entitys_[k].status_.handle << "\n";
		//不返回false，错误信息仅输出
	}
	return true;
}

const std::vector<Entity>& EntityStore::getAllEntitys() const
{
	return entitys_;
}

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

const Entity *EntityStore::getPlayer(const uint32_t playerHandle) const
{
	const Entity *e = getEntity(playerHandle);
	if(e == nullptr || e->status_.kind != EntityKind::Player) return nullptr;
    return e;
}

Entity *EntityStore::getPlayerRef(const uint32_t playerHandle)
{
    Entity *e = getEntityRef(playerHandle);
	if(e == nullptr || e->status_.kind != EntityKind::Player) return nullptr;
    return e;
}

const Entity *EntityStore::getCard(const uint32_t cardHandle) const
{
    const Entity *e = getEntity(cardHandle);
	if(e == nullptr || e->status_.kind != EntityKind::Card) return nullptr;
    return e;
}

Entity *EntityStore::getCardRef(const uint32_t cardHandle)
{
    Entity *e = getEntityRef(cardHandle);
	if(e == nullptr || e->status_.kind != EntityKind::Card) return nullptr;
    return e;
}

void EntityStore::initEntityStore()
{
	entitys_.clear();
	HandleToIndex_.clear();
	handle_ = 0;//handle清空
}
