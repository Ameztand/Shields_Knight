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
        updatePhase();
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
    const uint32_t held = selectedCardID_;
    //清理拖动
    //if(held == ctx.intent.draggedID_) ctx.intent.draggedID_ = 0;
    //ctx.intent.draggedCentrePos_ = std::nullopt;
    //清理手牌引用
    if(const Entity* e = ctx.entityPool.getEntity(held))
    {
        if(e->kind_ == EntityKind::Card)
        {
            removeCard(ctx, held);
            //清理实体
            ctx.entityPool.deleteEntitys(held);
            //清理选中
            selectedCardID_ = 0;
        }
    }
    
    //更新状态机
    updatePhase();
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
    
}

void Battle::onResume(BattleContext &ctx)
{

}

void Battle::tick(BattleContext &ctx)
{
    //处理交互(选择实体)
    if(ctx.intent.pressedThisFrame_){
        if(const Entity* e = ctx.entityPool.getEntity(ctx.intent.heldID_)){
            if(e->kind_ == EntityKind::Card){
                //选中牌
                selectedCardID_ = selectedCardID_ == e->handle_ ? 0 : e->handle_;
            }else if(e->kind_ == EntityKind::Player){
                //选中玩家
                selectedPlayerID_ = selectedPlayerID_ == e->handle_ ? 0 : e->handle_;
            }
        }else{
            //取消选中，卡牌支持空白清空，玩家不行
            selectedCardID_ = 0;
            // selectedPlayerID_ = 0;
        }
    }else{
        //拖动锁
        if(const Entity* e = ctx.entityPool.getEntity(ctx.intent.heldID_)){
            if(e->kind_ == EntityKind::Card){
                //选中牌
                selectedCardID_ = e->handle_;
            }else if(e->kind_ == EntityKind::Player){
                //选中玩家
                selectedPlayerID_ = e->handle_;
            }
        }
    }
    
    

    //模拟流转
    //临时搭建而不是队列
    handlePhase(ctx);
}
