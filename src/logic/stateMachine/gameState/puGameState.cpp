#include "puGameState.h"

#include <iostream>

#include "logic/intendEvent.h"
#include "input/msgData.h"

#include "logic/contract/stateContext.h"
#include "logic/contract/renderDataItem.h"
#include "logic/stateMachine/gameState/puGameStateLogic/interactContext.h"
#include "logic/stateMachine/gameState/puGameStateLogic/battleContext.h"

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

void PuGame::handleInput(StateContext &ctx, InteractResult &out)
{
    InteractContext interactCtx{ ctx.msgData, entityPool, buttonStore, ctx.dt };
    interact.tick(interactCtx);

    out = interact.getResult();
}

InteractIntent PuGame::handleIntent(const InteractResult &ctx)
{
    InteractIntent in;

    //处理按钮点击
    switch(ctx.clickButtonHandle)
    {
        case ButtonHandle::PuGameTest: in.isClickTESTButton = true; break;
        case ButtonHandle::PuGameConfirm: in.isUpdatePhase = true; break;
        default: break;
    }

    //处理结算事件
    if(ctx.accountInteract) {
        // std::cout << "rel=" << ctx.accountInteract << " d2=" << ctx.dragDistanceSq
        //       << " held=" << ctx.heldID << std::endl;
        //处理按钮点击
        //为什么不能下降沿处理
        // switch(ctx.buttonHandle)
        // {
        //     case ButtonHandle::PuGameTest: in.isClickTESTButton = true; break;
        //     case ButtonHandle::PuGameConfirm: in.isUpdatePhase = true; break;
        //     default: break;
        // }
        
        //按钮没有点击，才处理实体
        if(ctx.heldButtonHandle == ButtonHandle::Null)
        {
            //处理持有
            in.heldID = ctx.heldEntityID;//处理持有
            //当前为拖动/点击状态
            if(ctx.dragDistanceSq > 36.f){//进配置表？
                in.drag = true;
            }
            else {
                in.click = true;
            }
        }
        
    }
    return in;
}

void PuGame::updateCardLocation(InteractResult &ctx)
{
    const std::vector<uint32_t>& cards = battle.getCards();
    if(cards.empty())return;//没有手牌，无需更新//清理句柄?不要清理句柄

    const float startX = 184.f;//考虑进配置表
    const float startY = 1000.f;//考虑进配置表
    const float offset = 96.f;//考虑进配置表
    const float riseOffset = 48.f;//考虑进配置表
    float nowX = startX;

    //先计算需要被间距加大的牌的id
    uint32_t riseID = battle.getSelectedCardID();
    if(riseID == 0) riseID = ctx.hoverEntityID;//如果没有选中的牌，就用悬停的牌（拖拽中拖拽ID=悬停ID）
    
    //手牌位置更新
    int len = cards.size();
    for(int i = 0; i < len; i++){
        if(Entity* e = entityPool.getEntityRef(cards[i])){
            //被拖着的牌也要占位，为它空出位置
            bool hasOffset = riseID == cards[i];

            if(hasOffset && i != 0)nowX += riseOffset;//第一张位置都是固定的，不用前置位移
            e->status_.box.centre.x = nowX;
            e->status_.box.centre.y = startY;
            nowX += offset;
            if(hasOffset)nowX += riseOffset;//抬高卡牌间距加大
        }
    }

    //拖动中的牌位置更新
    //或者接受StateContext的msgData.MousePos?
    if (ctx.isPress && ctx.heldEntityID != 0) {
        if (Entity* e = entityPool.getEntityRef(ctx.heldEntityID)) {
            if(e->status_.kind == EntityKind::Card) {
                e->status_.box.centre = ctx.mouseVec2 - ctx.grabOffset;
            }
        }
    }
}

void PuGame::onEnter(StateContext &ctx)
{
    //entityPool.initEntityStore();
    //buttonStore.initButtonStore();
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
    //清理拖动
    InteractContext interactCtx{ ctx.msgData, entityPool, buttonStore, ctx.dt };
    interact.focusLost(interactCtx);

    BattleContext battleCtx{ intent, entityPool }; 
    battle.onResume(battleCtx);
}

void PuGame::tick(StateContext& ctx)
{
    //退出
    if (HandleInput2::EscPuase(ctx))return;

    //处理输入，更新悬停，获取鼠标持有的item
    InteractResult interactResult; 
    handleInput(ctx, interactResult);
    intent = handleIntent(interactResult);//处理交互，翻译为意图
    
    BattleContext battleCtx{ intent, entityPool };
    battle.tick(battleCtx);

    //更新阶段,按钮可见性
    const Phase battlePhase = battle.getPhase();
    if(battlePhase == Phase::Active){//后面换状态机？
        buttonStore.setPhase(ButtonPhase::PuGameActivePhase);
    }else{
        buttonStore.setPhase(ButtonPhase::PuGame);
    }


    //更新卡片位置
    updateCardLocation(interactResult);
}

void PuGame::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::NullBackground;

    //构建实体渲染顺序
    std::vector<uint32_t> handles;
    for(auto& playerHandle : battle.getPlayers())
    {
        handles.push_back(playerHandle);
    }
    for(auto& cardHandle : battle.getCards())
    {
        handles.push_back(cardHandle);
    }

    InteractResult interactResult = interact.getResult();

    //添加实体
    for (auto& handle : handles)
    {
        const Entity* e = entityPool.getEntity(handle);
        if(!e) continue;

        RenderDataItem item{ ItemType::Entity, (int)(e->status_.kind), e->status_.box };

        item.enumKind_ = (int)(e->status_.kind);
        item.enumSubKind_  = (e->status_.kind == EntityKind::Card)? (int)e->status_.cardKind: (int)e->status_.playerKind;

        //先计算需要被抬升的牌的id
        uint32_t riseID = battle.getSelectedCardID();
        if(riseID == 0) riseID = interactResult.hoverEntityID;
        if(e->status_.handle == riseID) item.offset_ = {0.f, -80.f};

        //后续由interact提供结构体？
        item.isHeld_ = (e->status_.handle == battle.getSelectedCardID() || e->status_.handle == battle.getSelectedPlayerID());
        item.isDragged_ = (e->status_.handle == interactResult.heldEntityID && intent.drag);
        item.isHover_ = (e->status_.handle == interactResult.hoverEntityID);

        item.isLongTimeHover_ = (e->status_.handle == interactResult.hoverEntityID && interactResult.isLongHover);//长悬停，被抬高过滤？
        item.hp_ = e->hp_;
        item.shield_ = e->shield_;
        
        out.items_.push_back(item);
    }

    //添加按钮
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        item.enabled_ = btc.enabled;
        item.isHover_ = (btc.btn.handle == interactResult.hoverButtonHandle && interactResult.isHover);
        //item.isClicked_ = (btc.btn.handle == interactResult.heldButtonHandle && interactResult.isPress_);
        item.isLongTimeHover_ = (btc.btn.handle == interactResult.hoverButtonHandle && interactResult.isLongHover);//长悬停，被抬高过滤？
        out.items_.push_back(item);
    }

    //回合数（后续由battle提供）
    out.bout_ = 0;
}

GameStateKind PuGame::getID() const
{
    return ID;
}
