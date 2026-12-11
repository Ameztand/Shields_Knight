#include "interact.h"

#include "input/msgData.h"
#include "logic/entity/entityStore.h"
#include "logic/button/buttonStore.h"
#include "interactContext.h"

// bool Interact::isCard(const EntityStore &pool, uint32_t id) const
// {
//     const Entity* e = pool.getEntity(id);
//     return e && e->kind_ == EntityKind::Card;
// }

void Interact::tick(InteractContext &ctx)
{
    //先判断是否有鼠标位置
    if(!ctx.msgData.MousePos.has_value()){
        focusLost(ctx);
        return;
    }
    buttonHandle_ = ButtonHandle::Null;
    mouseVec2_ = { static_cast<float>(ctx.msgData.MousePos->x), static_cast<float>(ctx.msgData.MousePos->y) };

    //鼠标预选实体（不代表已经held上）
    uint32_t hit = 0;
    for(const auto& ety : ctx.entityPool.getAllEntitys()){
        if (ety.collisionBox_.contains(mouseVec2_)) hit = ety.handle_;
    }

    //输入状态机
    switch (ctx.msgData.MouseL)
    {
    case KeySta::Falling:{
        //先处理按钮点击//仅记录不触发！！
        buttonHandle_ = ctx.buttonStore.tick(ctx.msgData, ctx.dt);//内部处理没有鼠标坐标问题

        clickStart_ = mouseVec2_;
        dragStart_ = {0,0};
        dragOffset_ = {0,0};
        grabOffset_ = {0,0};

        //选中实体
        if(buttonHandle_ != ButtonHandle::Null) { 
            heldID_ = 0;
        }
        else{
            heldID_ = hit;
            // 这里不过滤实体类型
            if(const Entity* e = ctx.entityPool.getEntity(hit)) {
                dragStart_ = e->collisionBox_.centre;
                grabOffset_ = mouseVec2_ - dragStart_;
            }
            
        }
        break;
    }
    case KeySta::DownS:case KeySta::DownL:
        //持续更新位移距离
        if (const Entity* e = ctx.entityPool.getEntity(heldID_)){
            dragOffset_ = e->collisionBox_.centre - dragStart_;
        }
        else{
            dragOffset_ = {0,0};          
        }
        break;

    case KeySta::Rising:
        //为什么下降沿不行？
        //buttonHandle_ = ctx.buttonStore.tick(ctx.msgData, ctx.dt);//内部处理没有鼠标坐标问题

        if (const Entity* e = ctx.entityPool.getEntity(heldID_)){
            dragOffset_ = e->collisionBox_.centre - dragStart_;
        }
        else{
            dragOffset_ = {0,0};          
        }

        dragStart_ = {0,0};
        grabOffset_ = {0,0}; 

        break;
    
    case KeySta::Null:
        heldID_ = 0;//清理脏数据，而不是在Rising清理
        hoverID_ = hit;//更新悬停实体

        //更新按钮悬停（清理脏点击数据）
        buttonHandle_ = ctx.buttonStore.tick(ctx.msgData, ctx.dt);//内部处理没有鼠标坐标问题

        //怎么分辨在按钮悬停，不再悬停实体？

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
        break;
    }

    //申请结算
    accountInteract_ = (ctx.msgData.MouseL == KeySta::Rising);
    press_ = (ctx.msgData.MouseL == KeySta::DownL || ctx.msgData.MouseL == KeySta::DownS);
}

void Interact::focusLost(InteractContext &ctx)
{
    heldID_ = 0;
    hoverID_ = 0;

    accountInteract_ = false;//结算交互？

    dragStart_ = {0,0};
    dragOffset_ = {0,0};   
    grabOffset_ = {0,0}; 

    //清空按钮悬停
    ctx.buttonStore.clearButtonAllHover();
    buttonHandle_ = ButtonHandle::Null;

    //清空实体悬停状态
    for(auto & ety : ctx.entityPool.getAllEntitys()){
        if(Entity* e = ctx.entityPool.getEntityRef(ety.handle_)){
            e->hoverTime = 0.0;
            e->isLongHover = false;
        }
    }
}



InteractResult Interact::getResult() const
{
    InteractResult temp;

    temp.buttonHandle = buttonHandle_;

    temp.heldID = heldID_;
    temp.hoverID = hoverID_;

    temp.press = press_;
    temp.mouseVec2 = mouseVec2_;
    temp.grabOffset = grabOffset_;
    temp.dragDistanceSq = dragOffset_.x * dragOffset_.x + dragOffset_.y * dragOffset_.y;//计算拖动距离

    temp.accountInteract = accountInteract_;

    return temp;
}
