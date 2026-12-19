#include "puGameState.h"

#include <iostream>

#include "logic/intendEvent.h"
#include "input/msgData.h"

#include "logic/contract/stateContext.h"
#include "logic/contract/renderDataItem.h"
#include "logic/gameState/puGame/logic/battle/battleContext.h"

namespace HandleInput2 {
    bool EscPop(StateContext& ctx)
    {
        bool temp = (ctx.msgData.Esc == KeySta::Falling);
        ctx.intend.popSta = temp;
        return temp;
    }

    bool EscPuase(StateContext& ctx)
    {
        bool temp = (ctx.msgData.Esc == KeySta::Falling);
        ctx.intend.pushPause = temp;
        return temp;
    }
}
//目前这个HandleInput是直接复制粘贴，考虑提炼utils？

void PuGame::handleInput(StateContext &ctx)
{
    // 实体独占，按钮整体让位（不 hover、不 click、不消费）
    if (entityInteract.isDraggingEntity()) {
        buttonInteract.reset();
        entityInteract.tick(ctx.msgData, entityPool, ctx.dt);
        return;
    }

    // 实体没有消费，按钮消费
    buttonInteract.tick(ctx.msgData, buttonStore, ctx.dt);
    if (buttonInteract.result().consumed) {
        entityInteract.reset();
    }
    else{
        entityInteract.tick(ctx.msgData, entityPool, ctx.dt);
    }
}

void PuGame::handleIntent()
{
    intent = {};

    const auto& br = buttonInteract.result();
    const auto& er = entityInteract.getResult();

    //处理按钮点击
    switch(br.click)
    {
        case ButtonHandle::PuGameTest:    intent.isClickTESTButton = true; break;
        case ButtonHandle::PuGameConfirm: intent.isUpdatePhase     = true; break;
        default: break;
    }

    //处理实体点击/拖动
    switch(er.event)
    {
    case EntityInteractEvent::Click: 
        intent.click = true; 
        intent.heldID = er.pressID; 
        break;

    case EntityInteractEvent::Drag: 
        intent.drag = true; 
        intent.heldID = er.pressID; 
        break;

    case EntityInteractEvent::None: 
        break;
    default: break;
    }
}

void PuGame::updateCardLocation(StateContext& ctx)
{
    const std::vector<uint32_t>& cards = battle.getActivingPlayerCards();
    if(cards.empty())return;//没有手牌，无需更新//清理句柄?不要清理句柄

    const auto& er = entityInteract.getResult();

    const float startX = 184.f;//考虑进配置表
    const float startY = 1000.f;//考虑进配置表
    const float offset = 96.f;//考虑进配置表
    const float exOffset = 48.f;//考虑进配置表
    const float riseHigh = -36.f;//考虑进配置表

    float nowX = startX;

    //先计算需要被间距加大的牌的id
    uint32_t riseID = battle.getSelectedCardID();
    if(riseID == 0) riseID = er.pressID;//如果没有选中的牌，就用按下的牌（拖拽中拖拽ID=按下ID）
    if(riseID == 0) riseID = er.hoverID;//如果还是没有选中的牌，就用悬停的牌（拖拽中拖拽ID=悬停ID）
    
    //手牌位置更新
    int len = cards.size();
    for(int i = 0; i < len; i++){
        if(Entity* e = entityPool.getEntityRef(cards[i])){
            //被拖着的牌也要占位，为它空出位置
            bool hasOffset = riseID == cards[i];

            if(hasOffset && i != 0)nowX += exOffset;//第一张位置都是固定的，不用前置位移
            e->status_.box.centre.x = nowX;
            e->status_.box.centre.y = startY;
            if(hasOffset)e->status_.box.centre.y += riseHigh;//实体碰撞箱抬高
            nowX += offset;
            if(hasOffset)nowX += exOffset;//抬高卡牌间距加大
        }
    }

    //拖动中的牌位置更新
    //或者接受StateContext的msgData.MousePos?
    if (entityInteract.isDraggingEntity()) {          // 按下就抓、越阈值才动 → 点击不抖牌
        if (Entity* e = entityPool.getEntityRef(er.pressID)) {
            if (e->status_.kind == EntityKind::Card){
                if(ctx.msgData.MousePos){
                    const Vec2 mouseVec2{ (float)ctx.msgData.MousePos->x, (float)ctx.msgData.MousePos->y };
                    e->status_.box.centre = mouseVec2 - er.grabOffset;
                }
            }
        }
    }
}

void PuGame::onEnter(StateContext &ctx)
{
    //entityPool.initEntityStore();
    //buttonStore.initButtonStore();
    //BattleContext battleCtx{ intent, entityPool };
    BattleContext battleCtx{ intent };
    battle.onEnter(battleCtx);
}

void PuGame::onExit(StateContext& ctx)
{
    //测试
    //entityStore_.deleteEntitys(EntityKind::testEntity);
}

void PuGame::onSuspend(StateContext& ctx)
{
    //BattleContext battleCtx{ intent, entityPool }; 
    BattleContext battleCtx{ intent };
    battle.onSuspend(battleCtx);
}

void PuGame::onResume(StateContext& ctx)
{
    //清理拖动
    buttonInteract.reset(); 
    entityInteract.reset();

    //BattleContext battleCtx{ intent, entityPool }; 
    BattleContext battleCtx{ intent };
    battle.onResume(battleCtx);
}

void PuGame::tick(StateContext& ctx)
{
    //退出
    if(ctx.msgData.Esc == KeySta::Falling){
        ctx.intend.pushPause = true;
        return;
    }

    //处理输入，更新悬停，获取鼠标持有的item
    handleInput(ctx);
    handleIntent();//处理交互，翻译为意图

    //BattleContext battleCtx{ intent, entityPool };
    BattleContext battleCtx{ intent };
    battle.tick(battleCtx);

    //更新阶段,按钮可见性
    const Phase battlePhase = battle.getPhase();
    if(battlePhase == Phase::Active){//后面换状态机？
        buttonStore.setPhase(ButtonPhase::PuGameActivePhase);
    }else{
        buttonStore.setPhase(ButtonPhase::PuGame);
    }


    //更新卡片位置
    updateCardLocation(ctx);
}

void PuGame::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::NullBackground;

    const auto& br = buttonInteract.result();
    const auto& er = entityInteract.getResult();

    //构建实体渲染顺序
    std::vector<uint32_t> handles;
    for(auto& playerHandle : battle.getAllys())
    {
        handles.push_back(playerHandle);
    }
    for(auto& playerHandle : battle.getEnemys())
    {
        handles.push_back(playerHandle);
    }
    for(auto cardHandle : battle.getActivingPlayerCards())
    {
        handles.push_back(cardHandle);
    }

    //添加实体
    for (auto& handle : handles)
    {
        const Entity* e = entityPool.getEntity(handle);
        if(!e) continue;
        if(e->status_.kind == EntityKind::Card && !e->enabled_) continue;

        RenderDataItem item{ ItemType::Entity, (int)(e->status_.kind), e->status_.box };

        item.enumKind_ = (int)(e->status_.kind);
        item.enumSubKind_  = (e->status_.kind == EntityKind::Card)? (int)e->status_.cardKind: (int)e->status_.playerKind;

        //先计算需要被抬升的牌的id
        uint32_t riseID = battle.getSelectedCardID();
        if(riseID == 0) {
            if(er.event == EntityInteractEvent::Drag) {
                riseID = er.pressID;
            }else{
                riseID = er.hoverID;
            }
        }
        if(e->status_.handle == riseID) {
            //item.offset_ = {0.f, -80.f};//美术抬高
        }

        //后续由interact提供结构体？
        item.isHeld_ = (e->status_.handle == battle.getSelectedCardID() || e->status_.handle == battle.getSelectedPlayerID());
        item.isDragged_ = (e->status_.handle == er.pressID && entityInteract.isDraggingEntity());
        //视觉上悬停，包括按下时
        item.isHover_ = (e->status_.handle == er.hoverID) || (e->status_.handle == er.pressID && er.pressID != 0);

        //长悬停，被抬高过滤
        bool heldFree = (e->status_.kind == EntityKind::Card) ? battle.getSelectedCardID() == 0 : battle.getSelectedPlayerID() == 0;
        item.isLongTimeHover_ = item.isHover_ && er.longHover && (heldFree ? true : item.isHeld_);

        item.hp_ = e->hp_;
        item.shield_ = e->shield_;
        
        out.items_.push_back(item);
    }

    //添加按钮
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };

        //血条调整(血条没有绑定到实体，先默认第一个为My)
        if(btc.btn.handle == ButtonHandle::PuGameMyHp){
            float HpOffset = 0.f;
            if(const Entity* e = entityPool.getEntity(battle.getAllys()[0]))
            {
                HpOffset = 1.f - static_cast<float>(e->hp_) / static_cast<float>(e->hpMax_);
            }
            item.boxOffset_ = {-500.f * HpOffset, 0.f};
        }
        if(btc.btn.handle == ButtonHandle::PuGameEnemyHp){
            float HpOffset = 0.f;
            if(const Entity* e = entityPool.getEntity(battle.getEnemys()[0]))
            {
                HpOffset = 1.f - static_cast<float>(e->hp_) / static_cast<float>(e->hpMax_);
            }
            item.boxOffset_ = {-500.f * HpOffset, 0.f};
        }

        //灵条调整(灵条没有绑定到实体，先默认第一个为My)
        if(btc.btn.handle == ButtonHandle::PuGameMyShield){
            float ShieldOffset = 0.f;
            if(const Entity* e = entityPool.getEntity(battle.getAllys()[0]))
            {
                ShieldOffset = 1.f - static_cast<float>(e->shield_) / static_cast<float>(e->shieldMax_ * e->hpMax_);
            }
            item.boxOffset_ = {-400.f * ShieldOffset, 0.f};
        }
        if(btc.btn.handle == ButtonHandle::PuGameEnemyShield){
            float ShieldOffset = 0.f;
            if(const Entity* e = entityPool.getEntity(battle.getEnemys()[0]))
            {
                ShieldOffset = 1.f - static_cast<float>(e->shield_) / static_cast<float>(e->shieldMax_ * e->hpMax_);
            }
            item.boxOffset_ = {-400.f * ShieldOffset, 0.f};
        }

        item.enabled_ = btc.enabled;
        item.isHover_ = (btc.btn.handle == br.hover);
        item.isClicked_ = (btc.btn.handle == br.press);
        item.isLongTimeHover_ = item.isHover_ && br.longHover;//长悬停，被抬高过滤？
        item.isLongTimePressed_= item.isClicked_ && br.longPress;
        out.items_.push_back(item);
    }

    //回合数（后续由battle提供）
    out.bout_ = 0;
}

GameStateKind PuGame::getID() const
{
    return ID;
}
