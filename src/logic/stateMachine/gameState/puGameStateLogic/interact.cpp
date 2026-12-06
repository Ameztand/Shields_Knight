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

void Interact::tick(InteractContext &ctx)
{
    if(ctx.msgData.MousePos) 
    {
        enum class State {Normal, Dragging};

        //不用再加*提取，前面已经提取过了
        const Vec2 mouseVec2 = { static_cast<float>(ctx.msgData.MousePos->x), static_cast<float>(ctx.msgData.MousePos->y) };
        const EntityStore& pool = ctx.entityPool;//pool是const

        //松手更新状态
        if (ctx.msgData.MouseL == KeySta::Rising) { draggedID_ = 0; heldID_ = 0; grabOffset_ = {0,0}; }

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
                    //heldID_ = (hit == heldID_) ? 0 : hit;//点击取消持有
                    heldID_ = hit;
                    if (isCard(pool, hit)) {//仅拖动卡牌
                        draggedID_  = hit;
                        grabOffset_ = mouseVec2 - ctx.entityPool.getEntity(hit)->collisionBox_.centre;
                    }
                }

                break;
            }
            case State::Dragging:
            {
                hoverID_ = draggedID_;//悬停锁死，拖拽独占
                heldID_ = draggedID_;//拖拽独占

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
        if (draggedID_ != 0){// 拖动中不抬
            riseCardID_ = 0;
        }else{
            // 持有优先于悬停
            //由调用者保证e存在？
            riseCardID_ = isCard(pool, heldID_)  ? heldID_
                        : isCard(pool, hoverID_) ? hoverID_ : 0;
        }               

        //更新按下状态
        pressedThisFrame_ = (ctx.msgData.MouseL == KeySta::Falling);
    }else{
        //resetAll

        //还是函数开始前先全部resetAll，没有鼠标什么也不干？
        pressedThisFrame_ = false;
        hoverID_ = 0;
        riseCardID_ = isCard(ctx.entityPool, heldID_) ? heldID_ : 0;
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
    out.pressedThisFrame_ = pressedThisFrame_;
    out.heldID_ = heldID_;
}
