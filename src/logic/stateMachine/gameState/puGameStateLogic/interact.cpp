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

void Interact::clearEntityState(InteractContext &ctx)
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

void Interact::accountDrag(InteractContext &ctx)
{
    //先结算位移距离，再清空脏数据
    // 没抓到东西 = 没拖动
    if (const Entity* e = ctx.entityPool.getEntity(heldID_)){
        dragOffset_ = e->collisionBox_.centre - dragStart_;
    }
    else{
        dragOffset_ = {0,0};          
    }

    dragStart_ = {0,0};

    // 保留 heldID_：这是"这一次按压的目标"，本帧 getResult() 还要用
    // heldID_ = 0; 
    // hoverID_ = 0;
    isDragging_ = false;
    grabOffset_ = {0,0}; 
}

void Interact::updateHoverAndPick(InteractContext &ctx)
{
    //点击选择和拖动
    uint32_t hit = 0;
    for(const auto& ety : ctx.entityPool.getAllEntitys()){
        if (ety.collisionBox_.contains(mouseVec2_)) hit = ety.handle_;
    }

    //更新悬停实体
    hoverID_ = hit;

    //更新拾取/点击选中
    if (ctx.msgData.MouseL == KeySta::Falling) {        // ← 门在"事件"上
        heldID_ = hit;
        clickStart_ = mouseVec2_;
        dragOffset_ ={0,0};//清理脏数据
        if (isCard(ctx.entityPool, hit)) {//仅拖动卡牌
            isDragging_ = true;
            dragStart_ = ctx.entityPool.getEntity(hit)->collisionBox_.centre;
            grabOffset_ = mouseVec2_ - dragStart_;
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

void Interact::tick(InteractContext &ctx)
{
    //先判断是否有鼠标位置
    if(!ctx.msgData.MousePos.has_value()){
        focusLost(ctx);
        return;
    }

    //先更新按钮悬停和点击
    buttonHandle_ = ButtonHandle::Null;
    
    if(isDragging_) ctx.buttonStore.clearButtonAllHover();//拖拽状态下，清空按钮悬停
    else buttonHandle_ = ctx.buttonStore.tick(ctx.msgData, ctx.dt);//内部处理没有鼠标坐标问题

    //如果被按钮消费，早退
    if(buttonHandle_ != ButtonHandle::Null) { clearEntityState(ctx); return; }

    //不要再加*提取，在这里提取
    mouseVec2_ = { static_cast<float>(ctx.msgData.MousePos->x), static_cast<float>(ctx.msgData.MousePos->y) };

    //松手更新状态
    if (ctx.msgData.MouseL == KeySta::Rising) accountDrag(ctx);

    //更新实体点击拖拽状态
    if(isDragging_) dragOffset_ = mouseVec2_ - dragStart_;
    else updateHoverAndPick(ctx);

    //申请结算
    accountInteract_ = (ctx.msgData.MouseL == KeySta::Rising);
}

void Interact::focusLost(InteractContext &ctx)
{
    ctx.buttonStore.clearButtonAllHover();//拖拽状态下，清空按钮悬停
    buttonHandle_ = ButtonHandle::Null;

    if(isDragging_) accountDrag(ctx);
    else clearEntityState(ctx);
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
    temp.dragDistanceSq = dragOffset_.x * dragOffset_.x + dragOffset_.y * dragOffset_.y;//计算拖动距离

    temp.accountInteract = accountInteract_;

    return temp;
}
