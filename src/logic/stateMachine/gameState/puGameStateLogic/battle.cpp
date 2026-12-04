#include "battle.h"

#include <iostream>
#include <cmath>
#include <algorithm>//upper_bound, find

#include "logic/contract/battleContext.h"

#include "logic/entity/entityStore.h"
#include "logic/button/button.h"
#include "input/msgData.h"

#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"//?
#include "logic/stateMachine/gameState/puGameStateLogic/battleIntent.h"


void Battle::addCard(BattleContext &ctx, uint32_t id)
{
    // 按 section 升序（先 x 后 y）；相等键由 upper_bound 插到已有相等元素之后
    auto sectionLess = [&](uint32_t a, uint32_t b) {
        const Section& sa = ctx.entityPool.getEntityRef(a)->section;
        const Section& sb = ctx.entityPool.getEntityRef(b)->section;
        return sa.x != sb.x ? sa.x < sb.x : sa.y < sb.y;
    };
    cards_.insert(std::upper_bound(cards_.begin(), cards_.end(), id, sectionLess), id);
}

void Battle::addCardFormBuffer(BattleContext &ctx)
{
    for(auto& card : cardBuffer_)
    {
        //不该改归并，就这样
        addCard(ctx, card);
    }
    //清空缓冲区（就是在这里清理！）
    cardBuffer_.clear();
}

void Battle::removeCard(BattleContext &ctx, uint32_t id)
{
    auto it = std::find(cards_.begin(), cards_.end(), id);
    if (it != cards_.end()) cards_.erase(it);   // ← 这行 if 是必须的，为什么？
}

void Battle::addPlayer(BattleContext &ctx, uint32_t id)
{
    players_.push_back(id);
}

void Battle::removePlayer(BattleContext &ctx, uint32_t id)
{
}

void Battle::reflowHandCard(BattleContext &ctx) const
{
    float lastX = 184.f;
    bool prevIsHeld = false;
    for(const auto& card : cards_){
        if(Entity* e = ctx.entityPool.getEntityRef(card)){
            if(cards_[0] == card){
                e->collisionBox_.pos.x = lastX;//考虑进配置表
                e->collisionBox_.pos.y = 1000.f;//临时调整y轴
                prevIsHeld = cursorRefs_.highHoverCardID_ == card;
                continue;
            }

            if(cursorRefs_.highHoverCardID_ == card){
                e->collisionBox_.pos.x = lastX + 144.f;//考虑进配置表
                prevIsHeld = true;
            }
            else if(prevIsHeld){
                e->collisionBox_.pos.x = lastX + 144.f;//考虑进配置表
                prevIsHeld = false;
            }
            else{
                e->collisionBox_.pos.x = lastX + 96.f;//考虑进配置表
            }
            //e->collisionBox_.pos.x = lastX + 96.f;//考虑进配置表
            e->collisionBox_.pos.y = 1000.f;//临时调整y轴
            lastX = e->collisionBox_.pos.x;
        }
    }
}

void Battle::applyDragOffset(BattleContext &ctx)
{
    //处理拖动偏移
    if(cursorRefs_.draggedID_ != 0 && cursorRefs_.draggedCentrePos_.has_value())
    {
        if(Entity* e = ctx.entityPool.getEntityRef(cursorRefs_.draggedID_)){
            e->collisionBox_.pos.x += cursorRefs_.draggedOffset_.x;
            e->collisionBox_.pos.y += cursorRefs_.draggedOffset_.y;
        }
    }
}

uint32_t Battle::spawnCard(BattleContext &ctx, CardKind kind, const Vec2& pos, const Section& section)
{
    const uint32_t handle = ctx.entityPool.registerEntitys(kind, pos, 225.f, 400.f);
    Entity* e = ctx.entityPool.getEntityRef(handle);
    e->section = section;
    e->atk_    = 100;
    return handle;
}

uint32_t Battle::spawnPlayer(BattleContext &ctx, PlayerKind kind, const Vec2& pos, int hpMax, float shieldMax)
{
    const uint32_t handle = ctx.entityPool.registerEntitys(kind, pos, 225.f, 400.f);
    Entity* e = ctx.entityPool.getEntityRef(handle);
    e->hpMax_ = hpMax;
    e->shieldMax_ = shieldMax;
    e->hp_ = hpMax;
    e->shield_ = (int)(shieldMax * hpMax);
    return handle;
}

void Battle::endDrag(BattleContext &ctx)
    {
        //松开拖动
        if(Entity* e = ctx.entityPool.getEntityRef(cursorRefs_.draggedID_)){
            if(e->kind_ == EntityKind::Card) 
            {
                reflowHandCard(ctx);//处理x轴
                //处理y轴
                //float y = cursorRefs_.draggedID_== cursorRefs_.heldID_? 1000.f : 1080.f;
                //e->collisionBox_.pos.y = y;

                //或者使用draggedStartPos_？
            }
        }
        
        cursorRefs_.draggedCentrePos_ = std::nullopt;
        cursorRefs_.draggedOffset_ = {0,0};
        cursorRefs_.draggedStartPos_ = std::nullopt;
        cursorRefs_.draggedID_ = 0;
    };

void Battle::handleMsg(BattleContext &ctx)
{
    EntityStore& pool = ctx.entityPool;
    const uint32_t hit = ctx.intent.hitCardID_;

    if (!ctx.intent.hasMouse_) 
    {
        cursorRefs_.hoverID_ = 0;
        endDrag(ctx);                       // 出窗/黑边/失焦
    }
    else
    {
        //处理拖动
        if (ctx.intent.fallingMouse)
        {
            cursorRefs_.heldID_ = hit;//选择最后一个实体
            cursorRefs_.draggedID_ = hit;//标记拖动最后一个实体//临时禁掉拖动
            if(hit != 0)
            {
                cursorRefs_.draggedStartPos_ = ctx.intent.mousePos;//设置拖动开始位置
                cursorRefs_.draggedCentrePos_ = ctx.intent.mousePos;//设置拖动中心坐标
                cursorRefs_.draggedOffset_    = {0,0};
            }
        }   
        else if (ctx.intent.pressMouse && cursorRefs_.draggedID_ != 0) {
            if (cursorRefs_.draggedID_ != 0 && cursorRefs_.draggedCentrePos_.has_value()) {
                if (const Entity* e = pool.getEntity(cursorRefs_.draggedID_)) {
                    Position offset = cursorRefs_.draggedCentrePos_.value();
                    offset.x = ctx.intent.mousePos.x - offset.x;
                    offset.y = ctx.intent.mousePos.y - offset.y;
                    cursorRefs_.draggedOffset_ = offset;
                }
            }
            cursorRefs_.draggedCentrePos_ = ctx.intent.mousePos;      // ← 移出内层 if：每帧都要记锚点
        }
        else if (ctx.intent.raiseMouse) {
            endDrag(ctx);
        }

        //更新悬停实体
        cursorRefs_.hoverID_ = ctx.intent.hasMouse_ ? hit : 0;
        //统一更新悬停状态
        for(auto & ety : pool.getAllEntitys()){
            if(Entity* e = pool.getEntityRef(ety.handle_)){
                //更新悬停时间和是否长悬停
                if(e->handle_ == cursorRefs_.hoverID_)
                {
                    e->hoverTime += ctx.intent.dt;
                    e->isLongHover = e->hoverTime >= e->hoverThreshold;
                }
                else{
                    e->hoverTime = 0.0;
                    e->isLongHover = false;
                }
            }
        }

        //更新悬停抬高（不应该放这里？）
        cursorRefs_.highHoverCardID_ = hit;
        if(cursorRefs_.heldID_ != 0 && pool.getEntity(cursorRefs_.heldID_)->kind_ == EntityKind::Card) 
        {
            cursorRefs_.highHoverCardID_ = cursorRefs_.heldID_;
        }
        if(cursorRefs_.highHoverCardID_ == cursorRefs_.draggedID_) 
        {
            cursorRefs_.highHoverCardID_ = 0;
        }
    }
}


void Battle::handlePhase(BattleContext &ctx)
{
    switch (phase_) {
    case Phase::Setup:  phaseSetup(ctx);  break;
    case Phase::Start:  phaseStart(ctx);  break;
    case Phase::Active: phaseActive(ctx); break;
    case Phase::End:    phaseEnd(ctx);    break;
    case Phase::Settle: phaseSettle(ctx); break;
    default:break;
    }
}

void Battle::phaseSetup(BattleContext &ctx)
{
    //选牌阶段？
    for(int i = 0; i < 1; i++)//临时把发5张牌改成发一张模拟选牌
    {
        uint32_t handle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,40});//设置护盾区间
        cardBuffer_.push_back(handle);
    }
    

    updatePhase();//应该压入队列，而不是直接切换
}

void Battle::phaseStart(BattleContext &ctx)
{
    std::cout << "start" << std::endl;

    //添加手牌
    addCardFormBuffer(ctx);
    reflowHandCard(ctx);
    
    updatePhase();
}

void Battle::phaseActive(BattleContext &ctx)
{
        //按钮判断
    if(ctx.intent.isClickTESTButton_){
        //std::cout << "dt = " << stateCtx.dt << "\n" << "now phase = " << (int)(getPhase()) << std::endl;
        std::cout << "EntityHandles:\n[ " ;
        int cnt = 0;
        for(const auto& ety : ctx.entityPool.getAllEntitys()){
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
            std::cout << ctx.entityPool.getEntityRef(card)->handle_ << " ";
            cnt++;
            if(cnt >= 10){
                cnt = 0;
                std::cout <<"]\n[ ";
            }
        }
        std::cout << "]" << std::endl;
    }

    if(ctx.intent.isUpdatePhase_) 
    {
        if(cursorRefs_.heldID_ == 0) updatePhase();
        if(const Entity* e = ctx.entityPool.getEntity(cursorRefs_.heldID_)){
            //暂时仅允许不持有，或者持有卡牌才能切换状态
            if(e->kind_ == EntityKind::Card) updatePhase();
        }
    }
}

void Battle::phaseEnd(BattleContext &ctx)
{
    std::cout << "end" << std::endl;
    updatePhase();
}

void Battle::phaseSettle(BattleContext& ctx)
{
    std::cout << "settle" << "\n" << std::endl;
    const uint32_t held = cursorRefs_.heldID_;
    //清理拖动
    if(held == cursorRefs_.draggedID_) cursorRefs_.draggedID_ = 0;
    cursorRefs_.draggedCentrePos_ = std::nullopt;
    //清理手牌引用
    if(const Entity* e = ctx.entityPool.getEntity(held))
    {
        if(e->kind_ == EntityKind::Card)
        {
            removeCard(ctx, held);
            //清理实体
            ctx.entityPool.deleteEntitys(held);
            //清理选中
            cursorRefs_.heldID_ = 0;
        }
    }
    
    //更新状态机
    updatePhase();
}

const std::optional<Position> Battle::getDragedCardBoxPos() const
{
    return cursorRefs_.draggedCentrePos_;
}

void Battle::onEnter(BattleContext &ctx)
{
    *this = Battle{};//?

    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        uint32_t handle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,40});//设置护盾区间
        addCard(ctx, handle);
    }

    uint32_t handle = spawnPlayer(ctx, PlayerKind::testPlayer, {400.f, 400.f}, 10000, 0.8f);//设置生命值为100,护盾最大值为100
    addPlayer(ctx, handle);

    phase_ = Phase::Setup;
}

void Battle::onExit(BattleContext &ctx)
{
}

void Battle::onSuspend(BattleContext &ctx)
{
    //endDrag(battleCtx);
}

void Battle::onResume(BattleContext &ctx)
{
    endDrag(ctx);
}

void Battle::tick(BattleContext &ctx)
{
    //处理消息
    handleMsg(ctx);

    //模拟流转
    //临时搭建而不是队列
    handlePhase(ctx);

    //处理拖动偏移
    applyDragOffset(ctx);

    reflowHandCard(ctx);//为了悬停处理手牌数组位置变化，临时放在这里每帧重建，后续再优化



    //tick时直接把submitRender提交给pugame？
    
}

void Battle::submitRender(BattleContext& ctx, LayerOut &out)
{
    //添加实体
    for (auto& ety : ctx.entityPool.getAllEntitys())
    {
        RenderDataItem item{ (int)(ety.kind_), ety.collisionBox_ };

        item.enumKind_ = (int)ety.kind_;
        item.enumSubKind_  = (ety.kind_ == EntityKind::Card)? (int)ety.cardKind_: (int)ety.playerKind_;

        if(ety.handle_ == cursorRefs_.highHoverCardID_) item.offset_ = {0.f, -80.f};

        item.isHeld_ = (ety.handle_ == cursorRefs_.heldID_);
        item.isDragged_ = (ety.handle_ == cursorRefs_.draggedID_);
        item.isHover_ = (ety.handle_ == cursorRefs_.hoverID_);
        item.isLongTimeHover_ = ety.isLongHover;
        item.hp_ = ety.hp_;
        item.shield_ = ety.shield_;
        //item.asset_;
        out.items_.push_back(item);
    }

    


    out.bout_ = 0;
}
