#include "entityInteract.h"

#include "logic/entity/entityStore.h"

void EntityInteract::updateResult(const EntityStore &pool)
{
    result_.hoverID = lastHoverID_;
    result_.pressID = pressID_;

    if(const Entity* e = pool.getEntity(lastHoverID_)) {
        result_.longHover = (hoverTime_ >= e->status_.hoverThreshold);
    }
    if(const Entity* e = pool.getEntity(pressID_)) {
        result_.longTimePress = (pressTime_ >= e->status_.pressThreshold);//长按，超过时间阈值
    }

    result_.longDistancePress = (dragDistanceSp_ > 36.f);//长按，超过距离阈值

    result_.event = event_;//持续事件（默认none, Click仅一帧，Drag为持续事件）

    result_.grabOffset = grabOffset_; // 抓取差
}

void EntityInteract::tick(const MsgData &msg, const EntityStore &pool, float dt)
{
    //if (!pressing) { reset(); updateResult(pool); return; }   // 帧首无条件清场
    
    //没有鼠标位置，直接早退
    if (!msg.MousePos) { 
        reset();
        updateResult(pool);
        return; 
    }

    const Vec2 mouseVec2{ (float)msg.MousePos->x, (float)msg.MousePos->y };

    //预选实体
    uint32_t hit = 0;
    for (const auto& ety : pool.getAllEntitys()){
        if (ety.status_.box.contains(mouseVec2) && ety.enabled_) hit = ety.status_.handle;
    }

    //更新点击和拖拽状态
    switch(msg.MouseL){
    case KeySta::Falling:
        //设置点击实体
        pressID_ = hit;//锁定实体
        startPressVec2_ = mouseVec2;//记录按下那一瞬间的鼠标位置

        //清空悬停
        lastHoverID_ = 0;
        hoverTime_ = 0.f;

        //如果点击了实体，设置点击/拖动前置位置
        if(pressID_ != 0) { 
            if(const Entity* e = pool.getEntity(pressID_)) {// 这里不过滤实体类型
                startPressBoxCentre_ = e->status_.box.centre;
                grabOffset_ = mouseVec2 - startPressBoxCentre_;
            }
        }
        
        break;

    case KeySta::DownS: case KeySta::DownL:
        //更新长按状态
        if (pressID_ != 0 && hit == pressID_) {
            pressTime_ += dt;
            dragOffset_ = mouseVec2 - startPressVec2_;//与实体无关
        }else{//离开实体后中断长按状态
            pressTime_ = 0.f;
            dragOffset_ = {0,0};   
        }

        //更新移动距离，如果超过阈值，设置为拖动
        dragDistanceSp_ = dragOffset_.x * dragOffset_.x + dragOffset_.y * dragOffset_.y;
        //只要超过阈值，就设置为拖动，哪怕回去也不设置为点击状态
        if(dragDistanceSp_ > 36.f) event_ = EntityInteractEvent::Drag;

        break;

    case KeySta::Rising:
        //本帧继续更新长按状态
        if (pressID_ != 0 && hit == pressID_) {
            pressTime_ += dt;
            dragOffset_ = mouseVec2 - startPressVec2_;//与实体无关
        }else{//离开实体后中断长按状态
            pressTime_ = 0.f;
            dragOffset_ = {0,0};   
        }
        //本帧继续更新移动距离
        dragDistanceSp_ = dragOffset_.x * dragOffset_.x + dragOffset_.y * dragOffset_.y;
        //if(dragDistanceSp_ > 36.f) event_ = EntityInteractEvent::Drag;//不更新拖动状态

        //结算状态
        if(event_ == EntityInteractEvent::None) {
            event_ = EntityInteractEvent::Click;//不拖动就结算为点击
        }

        break;

    case KeySta::Null:
        //清理脏数据
        pressID_ = 0; 
        pressTime_ = 0.f; 
        startPressBoxCentre_ = dragOffset_ = grabOffset_  = {0,0};
        dragDistanceSp_ = 0.f;
        event_ = EntityInteractEvent::None;


        //更新悬停
        if (hit != lastHoverID_) hoverTime_ = 0.f;// 目标变了才清零
        if (hit != 0) hoverTime_ += dt;
        lastHoverID_ = hit;
        break;
    }

    updateResult(pool);
}

void EntityInteract::reset()
{
    lastHoverID_ = pressID_ = 0; 
    hoverTime_ = pressTime_ = 0.f; 
    startPressBoxCentre_ = dragOffset_ = grabOffset_  = {0,0};
    dragDistanceSp_ = 0.f;
    event_ = EntityInteractEvent::None;

    result_ = {};//在这里清理？
}
