#include "interact.h"

#include "input/msgData.h"
#include "battleIntent.h"
#include "logic/entity/entityStore.h"
#include "logic/contract/interactContext.h"

namespace HitTest{
    bool contains(const Entity& e, const Vec2& p)
    {
        return p.x >= e.collisionBox_.left() && p.x < e.collisionBox_.right()
            && p.y >= e.collisionBox_.top() && p.y < e.collisionBox_.bottom();
    }

    // bool contains(const Entity& e, const Position& p)
    // {
    //     Vec2 pos{ static_cast<float>(p.x), static_cast<float>(p.y) };

    //     return contains(e, pos);
    // }
}

bool Interact::isCard(const EntityStore &pool, uint32_t id) const
{
    const Entity* e = pool.getEntity(id);
    return e && e->kind_ == EntityKind::Card;
}

uint32_t Interact::deriveRise(const EntityStore &pool) const
{
    if (draggedID_ != 0) return 0;                            // 拖动中不抬
    const uint32_t cand = (heldCardID_ != 0) ? heldCardID_ : hoverID_; // 持有优先于悬停
    return isCard(pool, cand) ? cand : 0;//由调用者保证e存在？
}

void Interact::tick(InteractContext &ctx)
{
    if(ctx.msgData.MousePos) 
    {
        enum class State {Normal, Dragging};

        //不用再加*提取，前面已经提取过了
        const Vec2 mouseVec2 = { static_cast<float>(ctx.msgData.MousePos->x), static_cast<float>(ctx.msgData.MousePos->y) };
        const EntityStore& pool = ctx.entityPool;//pool是const

        //松手更新状态
        if (ctx.msgData.MouseL == KeySta::Rising) { draggedID_ = 0; grabOffset_ = {0,0}; }

        State state = (draggedID_ != 0) ? State::Dragging : State::Normal;
        switch(state){
            case State::Normal:
            {
                //更新悬停实体
                uint32_t hit = 0;
                for(const auto& ety : pool.getAllEntitys()){
                    //只获取最上层实体
                    if (HitTest::contains(ety, mouseVec2)) hit = ety.handle_;
                }
                hoverID_ = hit;

                //更新拾取/点击选中
                if (ctx.msgData.MouseL == KeySta::Falling) {        // ← 门在"事件"上
                    heldCardID_ = (hit == heldCardID_ && isCard(pool, hit)) ? 0 : hit;
                    heldPlayerID_ = (hit == heldPlayerID_ && !isCard(pool, hit)) ? 0 : hit;
                    if (isCard(pool, hit)) {//仅拖动卡牌
                        draggedID_  = hit;
                        grabOffset_ = mouseVec2 - ctx.entityPool.getEntity(hit)->collisionBox_.pos;
                    }
                }

                break;
            }
            case State::Dragging:
            {
                // if (Entity* e = ctx.entityPool.getEntityRef(draggedID_)){
                //     e->collisionBox_.pos = mouseVec2 - grabOffset_;
                // }
                hoverID_ = draggedID_;//悬停锁死，拖拽独占

                break;
            }
            //没有default
        }

        //更新悬停状态//直接修改pool
        for(auto & ety : ctx.entityPool.getAllEntitys()){
            if(Entity* e = ctx.entityPool.getEntityRef(ety.handle_)){
                //更新悬停时间和是否长悬停
                if(e->handle_ == hoverID_)
                {
                    e->hoverTime += ctx.dt;
                    e->isLongHover = e->hoverTime >= e->hoverThreshold;
                }
                else{
                    e->hoverTime = 0.0;
                    e->isLongHover = false;
                }
            }
        }

        //更新悬停抬高(高亮)
        riseCardID_ = deriveRise(pool);
    }else{
        //resetAll
        hoverID_ = 0;
        riseCardID_ = heldCardID_;
        draggedID_ = 0;      // 出窗即收尾，避免"拖着牌出窗再进来又接上"
        grabOffset_ = {0,0};

        //更新悬停状态//直接修改pool
        for(auto & ety : ctx.entityPool.getAllEntitys()){
            if(Entity* e = ctx.entityPool.getEntityRef(ety.handle_)){
                e->hoverTime = 0.0;
                e->isLongHover = false;
            }
        }
    }
}

void Interact::submitBattleIntent(BattleIntent &out)
{
    //有悬停就一定有鼠标，有悬停才有后面的操作（后续要改？）
    out.hasMouse_ = hoverID_ != 0;
    out.hoverID_ = hoverID_;
    out.heldCardID_ = heldCardID_;
    out.heldPlayerID_ = heldPlayerID_;
    out.riseCardID_ = riseCardID_;
}
