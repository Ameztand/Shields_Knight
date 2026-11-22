#include "puGameState.h"

#include <iostream>
#include "logic/button/button.h"
#include "logic/contract/battleContext.h"
#include "logic/intendEvent.h"
#include "input/msgData.h"
#include "logic/contract/stateContext.h"
#include "logic/contract/renderDataPu.h"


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

void PuGame::onEnter(StateContext& ctx)
{
    entityPool.initEntityStore();
    //entityPool.registerEntitys(EntityKind::testEntity);
    BattleContext battleCtx{ entityPool };
    battle.onEnter(ctx, battleCtx);
}

void PuGame::onExit(StateContext& ctx)
{
    //测试
    //entityStore_.deleteEntitys(EntityKind::testEntity);
}

void PuGame::onSuspend(StateContext& ctx)
{

}

void PuGame::onResume(StateContext& ctx)
{

}

void PuGame::tick(StateContext& ctx)
{
    //退出
    if (HandleInput2::EscPuase(ctx))return;

    BattleContext battleCtx{ entityPool };
    battle.tick(ctx, battleCtx);
}

void PuGame::submitRender(RenderDataPu& out)
{
    //还没跳过墓碑
    out.entitys_ = entityPool.getAllEntitys();
    out.selectedID_ = battle.getHeldID();
    //out.selectedHoverID_ = gameData_.getHoverID();
    //if (gameData_.getHoverID() != 0) out.loogTimeHover_ = entityStore_.getEntity(gameData_.getHoverID()).isLongHover;
}

GameStateKind PuGame::getID() const
{
    return ID;
}
