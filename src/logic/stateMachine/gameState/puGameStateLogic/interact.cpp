#include "interact.h"

#include "input/msgData.h"
#include "logic/entity/entityStore.h"
#include "logic/button/buttonStore.h"
#include "logic/contract/interactContext.h"

bool Interact::isCard(const EntityStore &pool, uint32_t id) const
{
    const Entity* e = pool.getEntity(id);
    return e && e->kind_ == EntityKind::Card;
}

void Interact::tick(InteractContext &ctx)
{
    EntityStore& entityPool = ctx.entityPool;
    ButtonStore& buttonStore = ctx.buttonStore;

    //先更新按钮悬停和点击
    buttonHandle_ = buttonStore.tick(ctx.msgData, ctx.dt);//拖拽状态不更新？或者全清？
    //if(!isDragging_)只有在不是拖拽状态下，允许执行点击按钮操作
    //还是不用过滤？因为buttonHandle_只能在下降沿被触发赋值，否则都是null
    //暂时放这里
    // if(!isDragging_){
    //     switch (buttonHandle_) {
    //     case ButtonHandle::PuGameTest: intent.isClickTESTButton_ = true; break;
    //     case ButtonHandle::PuGameConfirm: intent.isUpdatePhase_ = true; break;
    //     default: break;
    //     }
    // }

    //更新实体状态
    if(buttonHandle_ != ButtonHandle::Null || !ctx.msgData.MousePos.has_value()) 
    {
        //按钮已经消费，或者没有鼠标
        heldID_ = 0;
        hoverID_ = 0;
        isDragging_ = false;
        mouseVec2_ = {0,0};
        grabOffset_ = {0,0};
        accountInteract_ = false;

        //清空实体悬停状态
        for(auto & ety : ctx.entityPool.getAllEntitys()){
            if(Entity* e = ctx.entityPool.getEntityRef(ety.handle_)){
                e->hoverTime = 0.0;
                e->isLongHover = false;
            }
        }
    }
    else{
        //不要再加*提取，在这里提取
        mouseVec2_ = { static_cast<float>(ctx.msgData.MousePos->x), static_cast<float>(ctx.msgData.MousePos->y) };

        //松手更新状态
        if (ctx.msgData.MouseL == KeySta::Rising) { 
            heldID_ = 0; 
            isDragging_ = false;
            grabOffset_ = {0,0}; 
        }

        //更新拖拽状态
        if(isDragging_)
        {
            //拖拽中，不更新悬停实体
            hoverID_ = heldID_;//悬停锁死，拖拽独占
            //或者，其实已经不需要这部分了？被拖着什么都不更新（不进分支就好）
        }
        else{
            //点击选择和拖动
            uint32_t hit = 0;
            for(const auto& ety : entityPool.getAllEntitys()){
                if (ety.collisionBox_.contains(mouseVec2_)) hit = ety.handle_;
            }

            //更新悬停实体
            hoverID_ = hit;

            //更新拾取/点击选中
            if (ctx.msgData.MouseL == KeySta::Falling) {        // ← 门在"事件"上
                heldID_ = hit;
                if (isCard(entityPool, hit)) {//仅拖动卡牌
                    isDragging_ = true;
                    grabOffset_ = mouseVec2_ - ctx.entityPool.getEntity(hit)->collisionBox_.centre;
                }
            }

            //更新实体悬停状态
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
        }            

        //更新按下状态
        accountInteract_ = (ctx.msgData.MouseL == KeySta::Falling);//展示还不能换Rising
    }
}

InteractResult Interact::getResult() const
{
    InteractResult temp;

    temp.buttonHandle = buttonHandle_;

    temp.heldID = heldID_;
    temp.hoverID = hoverID_;

    temp.isDragging = isDragging_;
    temp.mouseVec2 = mouseVec2_;
    temp.grabOffset = grabOffset_;

    temp.accountInteract = accountInteract_;

    return temp;
}
