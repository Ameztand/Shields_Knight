#include "gameState.h"

#include "input/msgData.h"
#include "logic/intendEvent.h"
#include "logic/contract/stateContext.h"

void Lobby::onEnter(StateContext& ctx)
{
    ctx.intend.resetTime = true;
}

void Lobby::onExit(StateContext& ctx)
{
    
}

void Lobby::onSuspend(StateContext& ctx)
{

}

void Lobby::onResume(StateContext& ctx)
{
}

void Lobby::tick(StateContext& ctx)
{
    //退出
    if (ctx.msgData.Esc == KeySta::Falling)
    {
        ctx.intend.popSta = true;
        return;
    }

    //更新按钮状态
    buttonInteract.tick(ctx.msgData, buttonStore, ctx.dt);

    //轮询判断
    switch (buttonInteract.result().click) 
    {
    case ButtonHandle::LobbyStart:  
        //选择难度
        ctx.intend.replaceSelect = true;  
        break;
    default: break;
    }
}

void Lobby::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::LobbyBackground;

    //添加按钮
    const auto& br = buttonInteract.result();
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        item.enabled_           = btc.enabled;
        item.isHover_           = (btc.btn.handle == br.hover);
        item.isClicked_         = (btc.btn.handle == br.press);
        item.isLongTimeHover_   = item.isHover_ && br.longHover;
        item.isLongTimePressed_ = item.isClicked_ && br.longPress;
        out.items_.push_back(item);
    }
}

GameStateKind Lobby::getID() const
{
    return ID;
}

void Select::onEnter(StateContext& ctx)
{
    //buttons.clear();
    //buttons.emplace_back(selectLeftButton, ButtonKind::selectLeftButton);
    //buttons.emplace_back(selectMiddleButton, ButtonKind::selectMiddleButton);
    //buttons.emplace_back(selectRightButton, ButtonKind::selectRightButton);
}

void Select::onExit(StateContext& ctx)
{
    //ctx.renderData.isSelect = false;
}

void Select::onSuspend(StateContext& ctx)
{
}

void Select::onResume(StateContext& ctx)
{
}

void Select::tick(StateContext& ctx)
{
    //退出
    if(ctx.msgData.Esc == KeySta::Falling){
        ctx.intend.replaceLobby = true;
        return;
    }

    //更新按钮状态
    buttonInteract.tick(ctx.msgData, buttonStore, ctx.dt);

    //轮询判断
    switch (buttonInteract.result().click) 
    {
    case ButtonHandle::SelectRight: 
        //进入PU
        ctx.intend.replacePuGame = true; 
        break;
    default: break;
    }
}

void Select::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::NullBackground;

    //添加按钮
    const auto& br = buttonInteract.result();
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        item.enabled_           = btc.enabled;
        item.isHover_           = (btc.btn.handle == br.hover);
        item.isClicked_         = (btc.btn.handle == br.press);
        item.isLongTimeHover_   = item.isHover_ && br.longHover;
        item.isLongTimePressed_ = item.isClicked_ && br.longPress;
        out.items_.push_back(item);
    }
}

GameStateKind Select::getID() const
{
    return ID;
}

void Pause::onEnter(StateContext& ctx)
{
    //buttons.clear();
    //buttons.emplace_back(pauseLeftButton, ButtonKind::pauseLeftButton);
    //buttons.emplace_back(pauseMiddleButton, ButtonKind::pauseMiddleButton);
    //buttons.emplace_back(pauseRightButton, ButtonKind::pauseRightButton);
}

void Pause::onExit(StateContext& ctx)
{
}

void Pause::onSuspend(StateContext& ctx)
{
}

void Pause::onResume(StateContext& ctx)
{
}

void Pause::tick(StateContext& ctx)
{
    //退出
    if(ctx.msgData.Esc == KeySta::Falling){
        ctx.intend.popSta = true;
        return;
    }

    //更新按钮状态
    buttonInteract.tick(ctx.msgData, buttonStore, ctx.dt);

    //轮询判断
    switch (buttonInteract.result().click) {
    case ButtonHandle::PauseResume:   
        //继续游戏
        ctx.intend.popSta = true; 
        break;

    case ButtonHandle::PauseRestart:  
        //重新开始
        ctx.intend.restartPuGame = true; 
        break;

    case ButtonHandle::PauseBackLobby: 
        //返回大厅
        ctx.intend.backLobby = true; 
        break;

    default: break;
    }
}

void Pause::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::Null;

    //添加按钮
    const auto& br = buttonInteract.result();
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        item.enabled_           = btc.enabled;
        item.isHover_           = (btc.btn.handle == br.hover);
        item.isClicked_         = (btc.btn.handle == br.press);
        item.isLongTimeHover_   = item.isHover_ && br.longHover;
        item.isLongTimePressed_ = item.isClicked_ && br.longPress;
        out.items_.push_back(item);
    }
}

GameStateKind Pause::getID() const
{
    return ID;
}
