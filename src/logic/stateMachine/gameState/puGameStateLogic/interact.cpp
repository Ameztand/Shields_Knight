#include "interact.h"

#include "input/msgData.h"
#include "logic/entity/entityStore.h"
#include "logic/button/buttonStore.h"
#include "interactContext.h"

ButtonHandle Interact::updateButtonHit(InteractContext &ctx)
{
    ButtonHandle hit = ButtonHandle::Null;
    for(const auto& btc : ctx.buttonStore.getButtonList()){
        if(btc.enabled && btc.btn.area.contains(mouseVec2_)) {
            hit = btc.btn.handle;
        }
    }
    return hit;
}

uint32_t Interact::updateEntityHit(InteractContext &ctx)
{
    uint32_t hit = 0;
    for(const auto& ety : ctx.entityPool.getAllEntitys()){
        if (ety.status_.box.contains(mouseVec2_)) hit = ety.status_.handle;
    }
    return hit;
}

void Interact::updateHover(InteractContext &ctx)
{
    if(hitButtonHandle_ != ButtonHandle::Null) {
        //悬停按钮
        if(const Button* btn = ctx.buttonStore.getButton(hitButtonHandle_))
        {
            //如果上一个悬停按钮和hit按钮不同
            if(lastHoverButtonHandle_ != hitButtonHandle_) hoverButtonTime_ = 0.0f;

            //更新时间
            hoverButtonTime_ += ctx.dt;
            isLongHover_ = hoverButtonTime_ >= btn->hoverThreshold;

            //更新状态
            isHover_ = true;
            lastHoverButtonHandle_ = hoverButtonHandle_;
            hoverButtonHandle_ = hitButtonHandle_;
        }else{
            isHover_ = false;
        }
        hoverEntityID_ = 0;
        hoverEntityTime_ = 0.0f;
    }
    else{
        //悬停实体
        if(const Entity* e = ctx.entityPool.getEntity(hitEntityID_))
        {
            //如果上一个悬停实体和hit实体不同
            if(lastHoverEntityID_ != hitEntityID_) hoverEntityTime_ = 0.0f;
            
            //更新时间
            hoverEntityTime_ += ctx.dt;
            isLongHover_ = hoverEntityTime_ >= e->status_.hoverThreshold;

            //更新状态
            isHover_ = true;
            lastHoverEntityID_ = hoverEntityID_;
            hoverEntityID_ = hitEntityID_;
        }else{
            isHover_ = false;
        }
        hoverButtonHandle_ = ButtonHandle::Null;
        hoverButtonTime_ = 0.0f;
    }
}

void Interact::tick(InteractContext &ctx)
{
    clickButtonHandle_ = ButtonHandle::Null;

    //先判断是否有鼠标位置
    if(!ctx.msgData.MousePos.has_value()){
        focusLost(ctx);
        return;
    }
    mouseVec2_ = { static_cast<float>(ctx.msgData.MousePos->x), static_cast<float>(ctx.msgData.MousePos->y) };

    //鼠标预选
    hitButtonHandle_ = ButtonHandle::Null;
    hitEntityID_ = 0;
    hitButtonHandle_ = updateButtonHit(ctx);
    if(hitButtonHandle_ == ButtonHandle::Null) hitEntityID_ = updateEntityHit(ctx);

    //输入状态机
    switch (ctx.msgData.MouseL)
    {
    case KeySta::Falling:{
        clickButtonHandle_ = hitButtonHandle_;
        //先处理按钮点击//仅记录不触发！！
        heldButtonHandle_ = hitButtonHandle_;
        heldEntityID_ = hitEntityID_;

        dragStart_ = {0,0};
        dragOffset_ = {0,0};
        grabOffset_ = {0,0};

        //选中实体
        if(heldEntityID_ != 0) { 
            // 这里不过滤实体类型
            if(const Entity* e = ctx.entityPool.getEntity(heldEntityID_)) {
                dragStart_ = e->status_.box.centre;
                grabOffset_ = mouseVec2_ - dragStart_;
            }
        }

        isPress_ = false;//按下这一帧还不算拖
        break;
    }
    case KeySta::DownS:case KeySta::DownL:
        //持续更新位移距离
        if (const Entity* e = ctx.entityPool.getEntity(heldEntityID_)){
            dragOffset_ = e->status_.box.centre - dragStart_;
        }
        else{
            dragOffset_ = {0,0};          
        }

        //updatePress(ctx);
        isPress_ = (heldEntityID_ != 0); 
        break;

    case KeySta::Rising:
        //为什么下降沿不行？
        //buttonHandle_ = ctx.buttonStore.tick(ctx.msgData, ctx.dt);//内部处理没有鼠标坐标问题

        if (const Entity* e = ctx.entityPool.getEntity(heldEntityID_)){
            dragOffset_ = e->status_.box.centre - dragStart_;
        }
        else{
            dragOffset_ = {0,0};          
        }

        dragStart_ = {0,0};
        grabOffset_ = {0,0}; 

        isPress_ = false;
        break;
    
    case KeySta::Null:
        heldEntityID_ = 0;//清理脏数据，而不是在Rising清理
        heldButtonHandle_ = ButtonHandle::Null;

        updateHover(ctx);//更新悬停
        isPress_ = false;
        break;
    }

    //申请结算
    accountInteract_ = (ctx.msgData.MouseL == KeySta::Rising);
}

void Interact::focusLost(InteractContext &ctx)
{
    heldButtonHandle_ = ButtonHandle::Null;
    hoverButtonHandle_ = ButtonHandle::Null;
    clickButtonHandle_ = ButtonHandle::Null;

    heldEntityID_ = 0;
    hoverEntityID_ = 0;

    accountInteract_ = false;//结算交互？

    dragStart_ = {0,0};
    dragOffset_ = {0,0};   
    grabOffset_ = {0,0}; 

    isPress_ = false;//是否正在点击/拖动
    isLongPress_ = false;//是否长点击
    isHover_ = false;//是否悬停
    isLongHover_ = false;//是否长悬停
    hoverButtonTime_ = 0.0f;//悬停按钮时间
    pressButtonTime_ = 0.0f;//长悬停按钮时间
    hoverEntityTime_ = 0.0f;//悬停实体时间
    pressEntityTime_ = 0.0f;//长悬停实体时间
}



InteractResult Interact::getResult() const
{
    InteractResult temp;

    temp.heldButtonHandle = heldButtonHandle_;
    temp.hoverButtonHandle = hoverButtonHandle_;
    temp.clickButtonHandle = clickButtonHandle_;
    temp.heldEntityID = heldEntityID_;
    temp.hoverEntityID = hoverEntityID_;

    temp.isPress = isPress_;
    temp.isLongPress = isLongPress_;
    temp.isHover = isHover_;
    temp.isLongHover = isLongHover_;

    temp.mouseVec2 = mouseVec2_;
    temp.grabOffset = grabOffset_;
    temp.dragDistanceSq = dragOffset_.x * dragOffset_.x + dragOffset_.y * dragOffset_.y;//计算拖动距离

    temp.accountInteract = accountInteract_;

    return temp;
}
