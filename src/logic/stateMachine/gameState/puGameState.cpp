#include "puGameState.h"

#include <iostream>
#include "logic/button/button.h"
#include "logic/contract/battleContext.h"
#include "logic/intendEvent.h"
#include "input/msgData.h"
#include "logic/contract/interactContext.h"
#include "logic/contract/stateContext.h"
#include "logic/contract/renderDataItem.h"

//#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"//?

// #include "include/config/buttonTable.h"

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

//const std::vector<Entity>& PuGame::getEntitys() const
//{
//    return entityStore_.commitEntitys();
//}

void PuGame::handleInput(StateContext &ctx)
{
    intent = {};//清空意图，避免重复处理

    //按钮判断
    for (const auto& btn : ctx.buttonList) {
        //if (!btn.isClicked) continue;
        switch (btn.status.handle) 
        {
        case ButtonHandle::PuGameTest: intent.isClickTESTButton_ = btn.isClicked; break;
        case ButtonHandle::PuGameConfirm: intent.isUpdatePhase_ = btn.isClicked; break;
        default: break;
        }
    }

    //更新阶段//临时，后续融入btn.status.handle
    // if(ctx.msgData.Alt == KeySta::Falling) 
    // {
    //     intent.isUpdatePhase_ = true;
    // }else{
    //     intent.isUpdatePhase_ = false;
    // }

    //临时加入
    InteractContext interactCtx{ ctx.msgData, entityPool, ctx.dt };
    interact.tick(interactCtx);

    interact.submitBattleIntent(intent);
}

void PuGame::updateCardLocation(StateContext &ctx)
{
    const std::vector<uint32_t>& cards = battle.getCards();
    if(cards.empty())return;//没有手牌，无需更新//清理句柄？

    const float startX = 184.f;//考虑进配置表
    const float startY = 1000.f;//考虑进配置表
    const float offset = 96.f;//考虑进配置表
    const float riseOffset = 48.f;//考虑进配置表
    float nowX = startX;
    
    //手牌
    int len = cards.size();
    for(int i = 0; i < len; i++){
        if(Entity* e = entityPool.getEntityRef(cards[i])){
            //因为DraggedID锁定hover为0，只能用RiseCardID
            //被拖着的牌也要占位，为它空出位置
            // rise 与 dragged 在几何上等价：拖动期间 rise 被清零，用 dragged 补上，
            // 保证"悬停→按下"这一帧槽位宽度不变（去掉 || 会让后面的牌跳 96px）
            bool hasOffset = interact.getRiseCardID() == cards[i] || e->handle_ == interact.getDraggedID();

            if(hasOffset && i != 0)nowX += riseOffset;//第一张位置都是固定的，不用前置位移
            e->collisionBox_.centre.x = nowX;
            e->collisionBox_.centre.y = startY;
            nowX += offset;
            if(hasOffset)nowX += riseOffset;//抬高卡牌间距加大
        }
    }

    //拖动
    if (interact.getDraggedID() != 0 && ctx.msgData.MousePos) {
        if (Entity* e = entityPool.getEntityRef(interact.getDraggedID())) {
            e->collisionBox_.centre.x = ctx.msgData.MousePos->x - interact.getGrabOffset().x;
            e->collisionBox_.centre.y = ctx.msgData.MousePos->y - interact.getGrabOffset().y;
        }
    }
}

void PuGame::onEnter(StateContext &ctx)
{
    entityPool.initEntityStore();
    //entityPool.registerEntitys(EntityKind::testEntity);
    BattleContext battleCtx{ intent, entityPool };
    battle.onEnter(battleCtx);
}

void PuGame::onExit(StateContext& ctx)
{
    //测试
    //entityStore_.deleteEntitys(EntityKind::testEntity);
}

void PuGame::onSuspend(StateContext& ctx)
{
    BattleContext battleCtx{ intent, entityPool }; 
    battle.onSuspend(battleCtx);
}

void PuGame::onResume(StateContext& ctx)
{
    BattleContext battleCtx{ intent, entityPool }; 
    battle.onResume(battleCtx);
}

void PuGame::tick(StateContext& ctx)
{
    //退出
    if (HandleInput2::EscPuase(ctx))return;

    //处理输入
    handleInput(ctx);

    BattleContext battleCtx{ intent, entityPool };
    battle.tick(battleCtx);

    //更新阶段,按钮可见性
    const Phase battlePhase = battle.getPhase();
    if(battlePhase == Phase::Active){//后面换状态机？
        buttonPhase_ = ButtonPhase::PuGameActivePhase;
    }else{
        buttonPhase_ = ButtonPhase::PuGame;
    }


    //更新卡片位置
    updateCardLocation(ctx);
}

void PuGame::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::NullBackground;

    //构建渲染顺序
    std::vector<uint32_t> handles;
    for(auto& playerHandle : battle.getPlayers())
    {
        handles.push_back(playerHandle);
    }
    for(auto& cardHandle : battle.getCards())
    {
        handles.push_back(cardHandle);
    }

    //添加实体
    for (auto& handle : handles)
    {
        const Entity* e = entityPool.getEntity(handle);
        if(!e) continue;

        RenderDataItem item{ ItemType::Entity, (int)(e->kind_), e->collisionBox_ };

        item.enumKind_ = (int)(e->kind_);
        item.enumSubKind_  = (e->kind_ == EntityKind::Card)? (int)e->cardKind_: (int)e->playerKind_;

        //临时兼容，后续单独更新RiseCardID？
        if(e->handle_ == interact.getRiseCardID() || e->handle_ == battle.getSelectedCardID()) item.offset_ = {0.f, -80.f};

        //后续由interact提供结构体？
        item.isHeld_ = (e->handle_ == battle.getSelectedCardID() || e->handle_ == battle.getSelectedPlayerID());
        item.isDragged_ = (e->handle_ == interact.getDraggedID());
        item.isHover_ = (e->handle_ == interact.getHoverID());

        item.isLongTimeHover_ = e->isLongHover;
        item.hp_ = e->hp_;
        item.shield_ = e->shield_;
        
        out.items_.push_back(item);
    }

    

    //回合数（后续由battle提供）
    out.bout_ = 0;
}

GameStateKind PuGame::getID() const
{
    return ID;
}

ButtonPhase PuGame::getButtonPhase() const
{
    return buttonPhase_;
}
