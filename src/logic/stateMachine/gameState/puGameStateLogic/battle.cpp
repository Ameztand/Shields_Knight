#include "battle.h"

#include <iostream>
#include <cmath>
#include <algorithm>//upper_bound, find

#include "logic/contract/stateContext.h"
#include "logic/contract/battleContext.h"

#include "logic/entity/entityStore.h"
#include "logic/button/button.h"
#include "input/msgData.h"

#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"//?

namespace HitTest {
    // 底：点 + 中心 + 尺寸
    bool contains(const Vec2& p, const Vec2& center, float w, float h)
    {
        const float halfW = w * 0.5f;
        const float halfH = h * 0.5f;
        return p.x >= center.x - halfW && p.x < center.x + halfW
            && p.y >= center.y - halfH && p.y < center.y + halfH;
    }

    // 实体：用 Entity 自己的派生边界，别在这里重算一遍
    bool contains(const Entity& e, const Vec2& p)
    {
        return p.x >= e.collisionBox_.left() && p.x < e.collisionBox_.right()
            && p.y >= e.collisionBox_.top() && p.y < e.collisionBox_.bottom();
    }

    // 鼠标：设计坐标的 int → float 是精确的（int 转 float 不丢位），所以这里可以放心转
    bool contains(const Entity& e, const Position& p)
    {
        return contains(e, Vec2{ static_cast<float>(p.x), static_cast<float>(p.y) });
    }

} // namespace HitTest

void Battle::active(StateContext &stateCtx, BattleContext &battleCtx)
{
    //按钮判断
    for (const auto& btn : stateCtx.buttonList) {          // ← 用新路径
        if (!btn.isClicked) continue;
        switch (btn.status.handle) {
        case ButtonHandle::PuGameTest:
        {
            //std::cout << "dt = " << stateCtx.dt << "\n" << "now phase = " << (int)(getPhase()) << std::endl;
            std::cout << "EntityHandles:\n[ " ;
            int cnt = 0;
            for(const auto& ety : battleCtx.entityPool.getAllEntitys()){
                std::cout << ety.handle_ << " ";
                cnt++;
                if(cnt >= 10){
                    cnt = 0;
                    std::cout <<"]\n[ ";
                }
            }
            std::cout << "]" << std::endl;
            
            std::cout << "CardHandles:\n[ " ;
            cnt = 0;
            for(const auto& card : cards_){
                std::cout << battleCtx.entityPool.getEntityRef(card)->handle_ << " ";
                cnt++;
                if(cnt >= 10){
                    cnt = 0;
                    std::cout <<"]\n[ ";
                }
            }
            std::cout << "]" << std::endl;

            break;
        }
        default: break;
        }
    }
}

void Battle::addCard(BattleContext& battleCtx, uint32_t id)
{
    // 按 section 升序（先 x 后 y）；相等键由 upper_bound 插到已有相等元素之后
    auto sectionLess = [&](uint32_t a, uint32_t b) {
        const Section& sa = battleCtx.entityPool.getEntityRef(a)->section;
        const Section& sb = battleCtx.entityPool.getEntityRef(b)->section;
        return sa.x != sb.x ? sa.x < sb.x : sa.y < sb.y;
    };
    cards_.insert(std::upper_bound(cards_.begin(), cards_.end(), id, sectionLess), id);
}

void Battle::removeCard(BattleContext& battleCtx, uint32_t id)
{
    auto it = std::find(cards_.begin(), cards_.end(), id);
    if (it != cards_.end()) cards_.erase(it);   // ← 这行 if 是必须的，你把它删了
}

void Battle::addPlayer(BattleContext& battleCtx, uint32_t id)
{
    Player_.push_back(id);
}

void Battle::removePlayer(BattleContext& battleCtx, uint32_t id)
{
}

Vec2 Battle::getCardBoxCentre() const
{
    const Vec2 defaultBoxCentre = {184,972};//考虑进配置表
    const float dx = 96.f;

    Vec2 temp = {defaultBoxCentre.x + dx * cards_.size(), defaultBoxCentre.y};

    return temp;
}

uint32_t Battle::spawnCard(BattleContext& battleCtx, CardKind kind, const Vec2& pos, const Section& section)
{
    const uint32_t handle = battleCtx.entityPool.registerEntitys(kind, pos, 225.f, 400.f);
    Entity* e = battleCtx.entityPool.getEntityRef(handle);
    e->section = section;
    e->atk_    = 100;
    return handle;
}

uint32_t Battle::spawnPlayer(BattleContext& battleCtx, PlayerKind kind, const Vec2& pos, int hpMax, float shieldMax)
{
    const uint32_t handle = battleCtx.entityPool.registerEntitys(kind, pos, 225.f, 400.f);
    Entity* e = battleCtx.entityPool.getEntityRef(handle);
    e->hpMax_ = hpMax;
    e->shieldMax_ = shieldMax;
    e->hp_ = hpMax;
    e->shield_ = (int)(shieldMax * hpMax);
    return handle;
}

void Battle::handleMsg(StateContext &stateCtx, BattleContext &battleCtx)
{
    const MsgData& msgData = stateCtx.msgData;
    EntityStore& pool = battleCtx.entityPool;

    //获取重叠实体
    std::vector<uint32_t> overEntitys;
    if(msgData.MousePos != Epos)
    {
        for(const auto& ety : pool.getAllEntitys()){
            if (HitTest::contains(ety, msgData.MousePos)) overEntitys.push_back(ety.handle_);
        }
    }

    auto isInOverEntitys =[&](uint32_t handle){
        for(const auto& ety : overEntitys){
            if(ety == handle) return true;
        }
        return false;
    };

    if (stateCtx.msgData.MouseL == KeySta::Falling)
    {
        const uint32_t hit = overEntitys.empty() ? 0 : overEntitys.back();
        setHeldID(hit);//选择最后一个实体
        //setDraggedID(hit);//标记拖动最后一个实体//临时禁掉拖动
        setDraggedCentrePos(hit ? msgData.MousePos : Epos);//设置拖动中心坐标
    }
    else if (MsgData::held(msgData.MouseL) && msgData.MousePos != Epos) {
        if (getDraggedID() != 0 && getDraggedCentrePos() != Epos) {
            if (Entity* e = pool.getEntityRef(getDraggedID())) {
                e->collisionBox_.pos.x += msgData.MousePos.x - getDraggedCentrePos().x;
                e->collisionBox_.pos.y += msgData.MousePos.y - getDraggedCentrePos().y;
            }
        }
        setDraggedCentrePos(msgData.MousePos);      // ← 移出内层 if：每帧都要记锚点
    }
    else if (msgData.MouseL == KeySta::Rising || msgData.MousePos == Epos) {
        //松开拖动
        setDraggedCentrePos(Epos);
        setDraggedID(0);
    }

    //悬停实体
    if(!MsgData::held(msgData.MouseL) && msgData.MousePos != Epos)
    {
        //怎么设定只悬停最上面那张？先打bool后统一写入？
        uint32_t hoverID = 0;
        for (const auto& ety : cards_) {
            if(const Entity* e = pool.getEntity(ety)) {
                if (isInOverEntitys(e->handle_)) hoverID = e->handle_;
            }
        }
        if(getHeldID() != 0)hoverID = getHeldID();//选择覆写悬停
        //还要处理点击选择的卡牌取消选择

        //统一更新悬停状态（不是一张）
        for(auto & ety : pool.getAllEntitys()){
            if (isInOverEntitys(ety.handle_)) {
                pool.updateHover(ety.handle_, stateCtx.dt);
            }else{
                pool.clearHover(ety.handle_);
            }
        }

        //覆写
        for (auto& ety : cards_) {
            if(Entity* e = pool.getEntityRef(ety)) {
                if (hoverID == e->handle_) 
                {
                    e->collisionBox_.pos.y = 1000.f;
                }
                else 
                {
                    //还要处理卡牌悬停两边要移动一些凸显悬停
                    e->collisionBox_.pos.y = 1080.f;
                    //临时覆写
                    e->isHovered = false;
                    e->isLongHover = false;
                }
            }
        }
    }
}

void Battle::onEnter(StateContext &stateCtx, BattleContext &battleCtx)
{
    *this = Battle{};//?

    setPhase(Phase::Setup);
    for(int i=0; i<4; i++){
        uint32_t handle = spawnCard(battleCtx, CardKind::testAOneSkill, getCardBoxCentre(), {0,40});//设置护盾区间
        addCard(battleCtx, handle);
    }

    uint32_t handle = spawnPlayer(battleCtx, PlayerKind::testPlayer, {400.f, 400.f}, 10000, 0.8f);//设置生命值为100,护盾最大值为100
    addPlayer(battleCtx, handle);

    updatePhase();//直接进入start,防止多发牌
}

void Battle::onExit(StateContext& stateCtx, BattleContext &battleCtx)
{
}

void Battle::tick(StateContext &stateCtx, BattleContext &battleCtx)
{
    //处理消息
    handleMsg(stateCtx, battleCtx);

    //模拟流转
    //临时搭建而不是队列
    switch (getPhase()) {
    case Phase::Setup:
        {
        uint32_t handle = spawnCard(battleCtx, CardKind::testAOneSkill, getCardBoxCentre(), {0,40});//设置护盾区间
        addCard(battleCtx, handle);
        updatePhase();//应该压入队列，而不是直接切换
        break;
        }
    case Phase::Start:
        std::cout << "start" << std::endl;
        updatePhase();
        break;
    case Phase::Active:
        {
            active(stateCtx, battleCtx);
            if(stateCtx.msgData.Alt == KeySta::Falling) updatePhase();
        }
        break;
    case Phase::End:
        std::cout << "end" << std::endl;
        updatePhase();
        break;
    case Phase::Settle:
        {
            std::cout << "settle" << "\n" << std::endl;
            
            //清理引用
            if(getHeldID() == getDraggedID())setDraggedID(0);
            setDraggedCentrePos(Epos);
            removeCard(battleCtx, getHeldID());
            setHeldID(0);
            battleCtx.entityPool.deleteEntitys(getHeldID());
            updatePhase();
        }
        break;
    default:break;
    }


    
}

void Battle::submitRender(BattleContext& battleCtx, LayerOut &out)
{
    //添加实体
    for (auto& ety : battleCtx.entityPool.getAllEntitys())
    {
        RenderDataItem item{ (int)(ety.kind_), ety.collisionBox_ };

        item.enumKind_ = (int)ety.kind_;
        item.enumSubKind_  = (ety.kind_ == EntityKind::Card)? (int)ety.cardKind_: (int)ety.playerKind_;

        item.isHeld_ = (ety.handle_ == getHeldID());
        item.isDragged_ = (ety.handle_ == getDraggedID());
        item.isHover_ = ety.isHovered;
        item.isLongTimeHover_ = ety.isLongHover;
        item.hp_ = ety.hp_;
        item.shield_ = ety.shield_;
        //item.asset_;
        out.items_.push_back(item);
    }

    


    out.bout_ = 0;
}
