#include "puGameState.h"

#include <iostream>
#include "logic/button/button.h"
#include "logic/contract/battleContext.h"
#include "logic/intendEvent.h"
#include "input/msgData.h"
#include "logic/contract/stateContext.h"
#include "logic/contract/renderDataItem.h"

// #include "include/config/buttonTable.h"

namespace HitTest{
    bool contains(const Entity& e, const Position& p)
    {
        Vec2 pos{ static_cast<float>(p.x), static_cast<float>(p.y) };

        return pos.x >= e.collisionBox_.left() && pos.x < e.collisionBox_.right()
            && pos.y >= e.collisionBox_.top() && pos.y < e.collisionBox_.bottom();
    }
}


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
        if (!btn.isClicked) continue;
        switch (btn.status.handle) 
        {
        case ButtonHandle::PuGameTest: intent.isClickTESTButton_ = true; break;
        default: break;
        }
    }

    //更新阶段//临时，后续融入btn.status.handle
    if(ctx.msgData.Alt == KeySta::Falling) 
    {
        intent.isUpdatePhase_ = true;
    }

    if(ctx.msgData.MousePos) 
    {
        Position mousePos{ ctx.msgData.MousePos->x, ctx.msgData.MousePos->y };//不用再加*提取，前面已经提取过了

        intent.hasMouse_ = true;

        //点击卡片
        uint32_t hitCardID_ = 0;
        for(const auto& ety : entityPool.getAllEntitys()){
            //只获取最上层实体
            if (HitTest::contains(ety, mousePos)) hitCardID_ = ety.handle_;
        }
        intent.hitCardID_ = hitCardID_;


    }else{
        intent.hasMouse_ = false;
        intent.isUpdatePhase_ = false;
        intent.hitCardID_ = 0;
    }
}

void PuGame::updateDragCard(StateContext &ctx)
{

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

    //更新拖动卡片
    updateDragCard(ctx);
}

void PuGame::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();

    BattleContext battleCtx{ intent, entityPool };
    battle.submitRender(battleCtx, out);

    out.Background_ = BackgroundHandle::NullBackground;
}

GameStateKind PuGame::getID() const
{
    return ID;
}
