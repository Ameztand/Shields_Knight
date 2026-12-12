#include "gameState.h"

#include "input/msgData.h"
#include "logic/intendEvent.h"
#include "logic/contract/stateContext.h"



namespace HandleInput{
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
    if (HandleInput::EscPop(ctx))return;

    //轮询判断
    ButtonHandle hit = ButtonHandle::Null;
    if (ctx.msgData.MousePos) {
        const Vec2 p{ (float)ctx.msgData.MousePos->x, (float)ctx.msgData.MousePos->y };
        for (const auto& btc : buttonStore.getButtonList())
        {
            if (btc.enabled && btc.btn.area.contains(p)) hit = btc.btn.handle;
        }
    }

    hoverBtn_ = hit;
    if (ctx.msgData.MouseL == KeySta::Falling && hit != ButtonHandle::Null)
    {
        ButtonHandle handle = hit;
        switch (handle) {
            case ButtonHandle::LobbyStart:
                //选择难度
                ctx.intend.replaceSelect = true;
                break;
            default: break;
        }
    }
}

void Lobby::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::LobbyBackground;

    //添加按钮
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        item.enabled_ = btc.enabled;
        //临时处理
        item.isHover_ = (btc.btn.handle == hoverBtn_);
        //item.isClicked_ = btc.btn.isClicked;
        item.isLongTimeHover_ = false;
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
    ctx.intend.replaceLobby = ctx.msgData.Esc == KeySta::Falling;

    //轮询判断
    ButtonHandle hit = ButtonHandle::Null;
    if (ctx.msgData.MousePos) {
        const Vec2 p{ (float)ctx.msgData.MousePos->x, (float)ctx.msgData.MousePos->y };
        for (const auto& btc : buttonStore.getButtonList())
        {
            if (btc.enabled && btc.btn.area.contains(p)) hit = btc.btn.handle;
        }
    }

    hoverBtn_ = hit;
    if (ctx.msgData.MouseL == KeySta::Falling && hit != ButtonHandle::Null)
    {
        ButtonHandle handle = hit;
        switch (handle) {
            case ButtonHandle::SelectRight:
                //进入PU
                ctx.intend.replacePuGame = true;
                break;
            default: break;
        }
    }
}

void Select::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::NullBackground;

    //添加按钮
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        //临时处理
        item.enabled_ = btc.enabled;
        item.isHover_ = (btc.btn.handle == hoverBtn_);
        // item.isClicked_ = btc.btn.isClicked;
        item.isLongTimeHover_ = false;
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
    if (HandleInput::EscPop(ctx))return;

    //轮询判断
    ButtonHandle hit = ButtonHandle::Null;
    if (ctx.msgData.MousePos) {
        const Vec2 p{ (float)ctx.msgData.MousePos->x, (float)ctx.msgData.MousePos->y };
        for (const auto& btc : buttonStore.getButtonList())
        {
            if (btc.enabled && btc.btn.area.contains(p)) hit = btc.btn.handle;
        }
    }
    hoverBtn_ = hit;
    if (ctx.msgData.MouseL == KeySta::Falling && hit != ButtonHandle::Null)
    {
        ButtonHandle handle = hit;
        switch (handle) {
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
}

void Pause::submitRender(LayerOut& out)
{
    out.enumLayerID_ = (int)getID();
    out.Background_ = BackgroundHandle::Null;

    //添加按钮
    for (const auto& btc : buttonStore.getButtonList()) {
        RenderDataItem item{ ItemType::Button, (int)btc.btn.handle, btc.btn.area };
        //临时处理
        item.enabled_ = btc.enabled;
        item.isHover_ = (btc.btn.handle == hoverBtn_);
        //item.isClicked_ = btc.btn.isClicked;
        item.isLongTimeHover_ = false;
        out.items_.push_back(item);
    }
}

GameStateKind Pause::getID() const
{
    return ID;
}
