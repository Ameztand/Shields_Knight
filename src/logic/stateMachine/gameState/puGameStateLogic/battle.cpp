#include "battle.h"

#include <iostream>
#include <cmath>
#include <algorithm>//upper_bound, find

#include "battleContext.h"

#include "rule.h"

#include "logic/entity/entityStore.h"
#include "input/msgData.h"

#include "logic/stateMachine/gameState/puGameStateLogic/phase.h"//?
#include "logic/stateMachine/gameState/puGameStateLogic/interactIntent.h"

void Battle::handleInput(BattleContext &ctx)
{
    //后面在修改，或者废弃拖动
    if(ctx.intent.click){
        //点击选中牌或玩家
        if(const Entity* e = ctx.entityPool.getEntity(ctx.intent.heldID)){
            if(e->status_.kind == EntityKind::Card){
                //选中牌
                selectedCardID_ = (selectedCardID_ == e->status_.handle) ? 0 : e->status_.handle;
            }else if(e->status_.kind == EntityKind::Player){
                //选中玩家
                selectedPlayerID_ = (selectedPlayerID_ == e->status_.handle) ? 0 : e->status_.handle;
            }
        }else{
            //选中空白
            selectedCardID_ = 0;
            selectedPlayerID_ = 0;
        }
    }
    //拖动只应影响位置，选中只由 click 决定？
    if(ctx.intent.drag){
        //拖动选中牌或玩家
        if(const Entity* e = ctx.entityPool.getEntity(ctx.intent.heldID)){
            if(e->status_.kind == EntityKind::Card){
                //选中牌
                selectedCardID_ = e->status_.handle;
            }else if(e->status_.kind == EntityKind::Player){
                //选中玩家
                selectedPlayerID_ = e->status_.handle;
            }
        }
    }
}

void Battle::addCard(BattleContext &ctx, uint32_t id)
{
    // 按 section 升序（先 x 后 y）；相等键由 upper_bound 插到已有相等元素之后
    auto sectionLess = [&](uint32_t a, uint32_t b) {
        const Section& sa = ctx.entityPool.getEntityRef(a)->section_;
        const Section& sb = ctx.entityPool.getEntityRef(b)->section_;
        return sa.x != sb.x ? sa.x < sb.x : sa.y < sb.y;
    };
    cards_.insert(std::upper_bound(cards_.begin(), cards_.end(), id, sectionLess), id);
}

void Battle::addCardFormBuffer(BattleContext &ctx)
{
    // for(auto& card : cardBuffer_)
    // {
    //     //不该改归并，就这样
    //     addCard(ctx, card);
    // }
    // //清空缓冲区（就是在这里清理！）//在这清个蛋！！！！
    // cardBuffer_.clear();
}

void Battle::removeCard(BattleContext &ctx, uint32_t id)
{
    auto it = std::find(cards_.begin(), cards_.end(), id);
    if (it != cards_.end()) cards_.erase(it);   // ← 这行 if 是必须的，为什么？
}

void Battle::addPlayer(BattleContext &ctx, uint32_t id, Team team)
{
    if(team == Team::Ally){
        players_.push_back(id);
    }else{
        enemys_.push_back(id);
    }
}

void Battle::removePlayer(BattleContext &ctx, uint32_t id)
{
}

uint32_t Battle::spawnCard(BattleContext &ctx, const CardKind kind, const Vec2 pos, Section section, int atk, int cnt)
{
    const uint32_t handle = ctx.entityPool.registerEntitys(kind, pos, section, atk, cnt);
    Entity* e = ctx.entityPool.getEntityRef(handle);
    return handle;
}

uint32_t Battle::spawnPlayer(BattleContext &ctx, const PlayerKind kind, const Vec2 pos, Team team, int hpMax, float shieldMax, int speed, bool isAttack, float negativeResistance)
{
    const uint32_t handle = ctx.entityPool.registerEntitys(kind, pos, team, hpMax, shieldMax, speed);
    Entity* e = ctx.entityPool.getEntityRef(handle);
    e->hp_ = hpMax;
    e->shield_ = (int)(shieldMax * hpMax);
    e->isAttack_ = isAttack;
    e->negativeResistance_ = negativeResistance;
    e->speed_ = speed;
    return handle;
}

void Battle::updateRoundOrder(BattleContext &ctx)
{
    roundOrder_.clear();

    for(uint32_t player : players_){
        if(const Entity* e = ctx.entityPool.getEntity(player)){
            roundOrder_.push_back(player);
        }else{
            //玩家不存在
            std::cout << "玩家" << player << "不存在" << std::endl;
        }
    }

    for(uint32_t enemy : enemys_){
        if(const Entity* e = ctx.entityPool.getEntity(enemy)){
            roundOrder_.push_back(enemy);
        }else{
            //敌人不存在
            std::cout << "敌人" << enemy << "不存在" << std::endl;
        }
    }

    std::sort(roundOrder_.begin(), roundOrder_.end(), [&](uint32_t a, uint32_t b) {
        //速度相同，按 总速度排序（enemyAllSpeed和playerAllSpeed）
        const Entity* ea = ctx.entityPool.getEntityRef(a);
        const Entity* eb = ctx.entityPool.getEntityRef(b);

        // 速度降序
        if (ea->speed_ != eb->speed_) return ea->speed_ > eb->speed_;

        //速度相同，按难度分（难度越高，敌人越先行动）
        return (diffculty_ > 1 && ea->team_ == Team::Enemy);
    });

    roundIndex_ = 0;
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
    //根据速度排序
    roundIndex_ ++;
    if(roundIndex_ >= roundOrder_.size()){
        updateRoundOrder(ctx);

        bout_ ++;

        std::cout << "===== 第" << bout_ << "回合 =====" << std::endl;
    }


    std::cout << "===== 角色" << roundOrder_[roundIndex_] << "行动 =====" << std::endl;
    

    //摸牌阶段
    const int maxCardNum = 12;//后续进配置表
    const int nowDrawnNum = 2;//取值范围为2-5
    if(cards_.size() < maxCardNum){
        for(int i = 0; i < nowDrawnNum; i++)
        {
            uint32_t handle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9);//设置护盾区间
            cardBuffer_.push(handle);
        }
    }
    

    updatePhase();//应该压入队列，而不是直接切换
}

void Battle::phaseStart(BattleContext &ctx)
{
    std::cout << "start" << std::endl;

    //选牌阶段(目前是添加手牌)
    const int maxCardNum = 12;//后续进配置表

    //添加手牌（临时按照多出的销毁）
    //const int len = cardBuffer_.size();//这个不进缓冲区捏~
    while(cards_.size() < maxCardNum && !cardBuffer_.empty()){
        addCard(ctx, cardBuffer_.front());
        cardBuffer_.pop();
    }
    //cardBuffer_.clear();//不可以直接清！
    while(!cardBuffer_.empty()){
        ctx.entityPool.deleteEntitys(cardBuffer_.front());
        cardBuffer_.pop();
    }


    //添加手牌
    //addCardFormBuffer(ctx);
    
    updatePhase();
}

void Battle::phaseActive(BattleContext &ctx)
{
    //检查按钮判断
    if(ctx.intent.isClickTESTButton){
        //std::cout << "dt = " << stateCtx.dt << "\n" << "now phase = " << (int)(getPhase()) << std::endl;
        std::cout << "== 调试 ==" << std::endl;
        std::cout << "  EntityHandles:\n[ " ;
        int cnt = 0;
        for(const auto& ety : ctx.entityPool.getAllEntitys()){
            std::cout << ety.status_.handle << " ";
            cnt++;
            if(cnt >= 10){
                cnt = 0;
                std::cout <<"]\n    [ ";
            }
        }
        std::cout << "]" << std::endl;
            
        std::cout << "  CardHandles:\n[ " ;
        cnt = 0;
        for(const auto& card : cards_){
            std::cout << ctx.entityPool.getEntityRef(card)->status_.handle << " ";
            cnt++;
            if(cnt >= 10){
                cnt = 0;
                std::cout <<"]\n    [ ";
            }
        }
        std::cout << "]\n" << std::endl;
    }

    if(ctx.intent.isUpdatePhase) {
        const bool okCard = (ctx.entityPool.getEntity(selectedCardID_) != nullptr);
        const bool okPlayer = (ctx.entityPool.getEntity(selectedPlayerID_) != nullptr);
        if (okCard && okPlayer) updatePhase();
        else std::cout << "[phaseActive] 需要先选中一张牌和一个玩家" << std::endl;
    }
}

void Battle::phaseSettle(BattleContext &ctx)
{
    std::cout << "settle" << std::endl;
    //结算效果
    settleACard(ctx);

    updatePhase();
}

void Battle::phaseEnd(BattleContext& ctx)
{
    std::cout << "end" << "\n" << std::endl;
    const uint32_t held = selectedCardID_;

    //清理手牌引用
    if(const Entity* e = ctx.entityPool.getEntity(held))
    {
        if(e->status_.kind == EntityKind::Card)
        {
            removeCard(ctx, held);
            //清理实体
            ctx.entityPool.deleteEntitys(held);
            //清理选中
            selectedCardID_ = 0;
        }
    }

    //增加回合数
    //bout_++;
    
    //更新状态机
    updatePhase();
}

void Battle::settleACard(BattleContext &ctx)
{
    //靠调用方检查（后续调用方还要检查是否符合区间？）
    const Entity& card = *ctx.entityPool.getEntity(selectedCardID_);
    const Entity& source = *ctx.entityPool.getEntity(selectedPlayerID_);//临时占位
    const Entity& target = *ctx.entityPool.getEntity(selectedPlayerID_);
    
    SettleHandler handler = handleSettle(card.status_.cardKind);
    if (!handler) return;// 未注册 kind 的兜底

    SettleResult res = handler(card, source, target);
    if (!res.ok) return; // 结算失败(结算失败不清理持卡牌和玩家引用？)

    //更新
    if(Entity* e = ctx.entityPool.getEntityRef(selectedPlayerID_))
    {
        e->hp_ -= res.targetHpDelta;
        if(e->hp_ <= 0) e->hp_ = 0;//生命值不能小于0（设置死亡？）


        if(e->isBreak_) {
            e->breakCnt_--;
            if(e->breakCnt_ <= 0) {
                e->isBreak_ = false;
                std::cout << "-本回合结束后僵直恢复" << std::endl;
                e->shieldMax_ = e->shieldMax_ * 0.8f;
                e->shield_ = std::lround(e->shieldMax_ * e->hpMax_);//护盾值恢复
            }
        }else{
            e->shield_ -= res.targetShieldDelta;//没破韧才能结算
        }


        if(e->shield_ <= 0 && !e->isBreak_) {//破韧瞬间
            e->isBreak_ = true;
            e->breakCnt_ = 1;
            e->shield_ = 0;//护盾值不能小于0
            std::cout << "-本次攻击为破韧瞬间" << std::endl;
        }

        std::cout << "-最终生命值/护盾值:" << e->hp_ << "/" << e->shield_ << std::endl;

        if(e->isBreak_)std::cout << "-剩余僵直回合数:" << e->breakCnt_ << std::endl;
        

        selectedCardID_  = 0;
        selectedPlayerID_ = 0;
    }
}

void Battle::onEnter(BattleContext &ctx)
{
    *this = Battle{};//?

    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        uint32_t handle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000,9);//设置护盾区间
        addCard(ctx, handle);
    }

    uint32_t handle = spawnPlayer(ctx, PlayerKind::Knight, {400.f, 400.f}, Team::Ally, 10000, 0.8f, 150, false, 1.0f);//设置生命值为100,护盾最大值为100
    addPlayer(ctx, handle, Team::Ally);
    handle = spawnPlayer(ctx, PlayerKind::Knight, {1520.f, 400.f}, Team::Enemy, 10000, 0.8f, 100, true, 1.0f);//设置生命值为100,护盾最大值为100
    addPlayer(ctx, handle, Team::Enemy);

    roundIndex_ = roundOrder_.size();//设置魔数触发状态机自己重排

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
    handleInput(ctx);
    //模拟流转
    //临时搭建而不是队列
    handlePhase(ctx);
}
