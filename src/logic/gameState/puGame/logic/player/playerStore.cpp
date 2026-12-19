#include "playerStore.h"

#include <iostream>
#include <algorithm>

uint32_t PlayerStore::addPlayer(PlayerView view, Team team)
{
    const uint32_t handle = pool_.registerEntitys(view.kind, view.center, team, view.hpMax, view.shieldMax, view.speed);
    if(handle == 0) {
        //注册失败
        std::cout << "PlayerStore::addPlayer: registerEntitys failed" << std::endl;
        return 0;
    }
    Entity* e = pool_.getEntityRef(handle);
    e->hp_ = view.hpMax;
    e->shield_ = (int)(view.shieldMax * view.hpMax);
    e->isAttack_ = view.isAttack;
    e->negativeResistance_ = view.negativeResistance;
    e->speed_ = view.speed;

    //添加到玩家数组
    if(team == Team::Ally) {
        allys_.push_back(handle);
    } else {
        enemys_.push_back(handle);
    }

    return handle;
}

bool PlayerStore::removePlayer(uint32_t playerHandle)
{
    if(const Entity* e = pool_.getEntity(playerHandle)) {
        const Team tempTeam = e->team_;
        bool success = pool_.deleteEntitys(playerHandle);
        if(success) {
            //从玩家数组中移除
            if(tempTeam == Team::Ally){
                allys_.erase(std::remove(allys_.begin(), allys_.end(), playerHandle), allys_.end());
            }else{
                enemys_.erase(std::remove(enemys_.begin(), enemys_.end(), playerHandle), enemys_.end());
            }
        }else{
            std::cout << "PlayerStore::removePlayer: deleteEntitys failed" << std::endl;
        }
        return success;
    }else{
        std::cout << "PlayerStore::removePlayer: player not found" << std::endl;
    }

    return false;
}

const Entity *PlayerStore::getPlayer(uint32_t playerHandle) const
{
    if(const Entity* e = pool_.getPlayer(playerHandle)) {
        return e;
    } else {
        std::cout << "PlayerStore::getPlayer: player not found" << std::endl;
        return nullptr;
    }
}
Entity *PlayerStore::getPlayerRef(uint32_t playerHandle)
{
    if(Entity* e = pool_.getPlayerRef(playerHandle)) {
        return e;
    } else {
        std::cout << "PlayerStore::getPlayerRef: player not found" << std::endl;
        return nullptr;
    }
}

Team PlayerStore::getTeam(uint32_t playerHandle) const
{
    if(const Entity* e = pool_.getEntity(playerHandle)) {
        return e->team_;
    } else {
        std::cout << "PlayerStore::getTeam: player not found" << std::endl;
        return Team::None;
    }
}
