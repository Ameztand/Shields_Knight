#include "battle.h"

#include <iostream>
#include <cmath>
#include <memory>
#include <algorithm>//upper_bound, find

#include "battleContext.h"




//#include "input/msgData.h"
#include "logic/interact/puGameInteractIntent.h"

void Battle::handleInput(BattleContext &ctx)
{
    //后面在修改，或者废弃拖动
    if(ctx.intent.click){
        //点击选中牌或玩家
        if(const Entity* e = playerStore_.getPlayer(ctx.intent.heldID)){
            //选中玩家
            selectedPlayerID_ = (selectedPlayerID_ == e->status_.handle) ? 0 : e->status_.handle;
        }else if(const Entity* e = cardStore_.getCard(ctx.intent.heldID)){
            //选中牌
            selectedCardID_ = (selectedCardID_ == e->status_.handle) ? 0 : e->status_.handle;
        }else{
            //选中空白
            selectedCardID_ = 0;
            selectedPlayerID_ = 0;
        }
    }
    //拖动只应影响位置，选中只由 click 决定？
    if(ctx.intent.drag){
        //拖动选中牌或玩家
        if(const Entity* e = playerStore_.getPlayer(ctx.intent.heldID)){
            //选中玩家
            selectedPlayerID_ = e->status_.handle;
        }else if(const Entity* e = cardStore_.getCard(ctx.intent.heldID)){
            //选中牌
            selectedCardID_ = e->status_.handle;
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
    //根据速度排序
    const TurnStep& turnStep = turnScheduler_.updateTurnScheduler(playerStore_);

    if(turnStep.isFirst) std::cout << "===== 第" << turnScheduler_.getBout() << "回合 =====\n" << std::endl;

    std::cout << "===== 角色" << turnStep.activingPlayerID << "行动 =====" << std::endl;

    //本轮是玩家，把手牌显示
    if(isAllyActiving() && !turnStep.jumpingStart){//临时
        for(auto& card : getActivingPlayerCards()){
            if(Entity* e = cardStore_.getCardRef(card)){
                e->enabled_ = true;
            }else{
                std::cout << "[phaseSetup]:手牌" << card << "不存在" << std::endl;
            }
        }
    }
    

    //摸牌阶段
    const int maxCardNum = 12;//后续进配置表
    const int nowDrawnNum = 1;//取值范围为2-5//临时设置1
    if(getActivingPlayerCards().size() < maxCardNum){
        for(int i = 0; i < nowDrawnNum; i++)
        {
            //不是玩家，把手牌隐藏
            CardView view = {CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9, isAllyActiving()};
            cardStore_.registerCardToBuffer(view);
        }
    }

    updatePhase();//应该压入队列，而不是直接切换
}

void Battle::phaseStart(BattleContext &ctx)
{
    std::cout << "start" << std::endl;

    //检查是否跳过摸牌
    const TurnStep& turnStep = turnScheduler_.getActivingTurnStep();
    if(turnStep.jumpingStart){
        //跳过摸牌步骤
        cardStore_.deleteCardFromBuffer();//删除缓冲区所有牌
        updatePhase();
        return;
    }

    //选牌阶段(目前是添加手牌)
    //添加手牌（临时按照多出的销毁）
    cardStore_.addCard(getActivingPlayerID());
    
    updatePhase();
}

void Battle::phaseActive(BattleContext &ctx)
{
    //检查按钮判断
    if(ctx.intent.isClickTESTButton) printState(ctx);

    const TurnStep& turnStep = turnScheduler_.getActivingTurnStep();
    if(turnStep.jumpingActive){
        //跳过行动步骤
        updatePhase();
        return;
    }

    //临时ai行动
    if(!isAllyActiving() && bt.isEnabled()){
        selectedPlayerID_ = playerStore_.getAllys().front();
        selectedCardID_ = bt.test(getActivingPlayerCards());
        updatePhase();
    }

    //正常更新行动
    if(ctx.intent.isUpdatePhase) {
        const bool okCard = (cardStore_.getCardRef(selectedCardID_) != nullptr);
        const bool okPlayer = (playerStore_.getPlayerRef(selectedPlayerID_) != nullptr);
        if (okCard && okPlayer) updatePhase();
        else std::cout << "[phaseActive] 需要先选中一张牌和一个玩家" << std::endl;
    }

}

void Battle::phaseSettle(BattleContext &ctx)
{
    std::cout << "settle" << std::endl;

    const TurnStep& turnStep = turnScheduler_.getActivingTurnStep();
    if(turnStep.jumpingSettle){
        //跳过结算步骤
        updatePhase();
        return;
    }

    //结算效果
    settleACard(ctx);

    updatePhase();
}

void Battle::phaseEnd(BattleContext& ctx)
{
    std::cout << "end" << "\n" << std::endl;
    const uint32_t held = selectedCardID_;

    //清理手牌引用
    if(const Entity* e = cardStore_.getCard(held))
    {
        if(e->status_.kind == EntityKind::Card)
        {
            //清理手牌（自动清理实体）
            cardStore_.removeCard(held, getActivingPlayerID());
            selectedCardID_ = 0;
        }
    }

    //处理破韧
    if(Entity* e = playerStore_.getPlayerRef(getActivingPlayerID())){
        if(e->isBreak_) {
            if(e->breakCnt_ <= 0) {
                e->isBreak_ = false;
                e->shieldMax_ = e->shieldMax_ * 0.8f;
                e->shield_ = std::lround(e->shieldMax_ * e->hpMax_);//护盾值恢复
                std::cout << "-角色" << e->status_.handle << "僵直恢复" << std::endl;
            }else{
                std::cout << "-破韧僵直跳过本回合" << std::endl;
                std::cout << "-剩余僵直回合数:" << e->breakCnt_ << std::endl;
                e->breakCnt_--;
            }
        }
    }


    //更新常态buff
    std::vector<uint32_t> expiredBuffs;
    for(auto& buffHandle : getActivingPlayerBuffs()){
        if(buffHandle != 0) {
            BuffState state = buffStore_.updateBuff(buffHandle);
            if(state == BuffState::None) {
                std::cout << "[settleACard]: 更新buff" << buffHandle << "失败" << std::endl;
            }
            if(state == BuffState::Expired) {
                std::cout << "[settleACard_updateBuff]: buff" << buffHandle << "过期" << std::endl;
                expiredBuffs.push_back(buffHandle);
                //removeBuff(buffHandle, getActivingPlayerID());
            }
        }
    }
    for(auto& buffHandle : expiredBuffs){
        buffStore_.removeBuff(buffHandle, getActivingPlayerID());
        std::cout << "[settleACard_removeBuff]: buff" << buffHandle << "已移除" << std::endl;
    }

    //更新buff
    if(!events_.empty()){
        auto& event = events_.front();
            if(Entity* e = playerStore_.getPlayerRef(getActivingPlayerID())){
            //结算buff(先清理再添加)
            // for(auto& buffHandle : event.wantToUpdateBuffs){
            //     if(buffHandle != 0) {
            //         bool ok = buffSystem_.updateBuff(buffHandle);
            //         if(!ok) std::cout << "[settleACard]: 更新buff" << buffHandle << "失败" << std::endl;
            //     }
            // }
            // for(auto& buff : event.wantToAddBuffs){
            //     addBuff(buff.buffview, buff.buffBelong);
            // }
        }
        events_.erase(events_.begin());
    }
    

    //判断是否死亡
    if(Entity* e = playerStore_.getPlayerRef(getActivingPlayerID())){
        if(e->hp_ <= 0) e->isAlive_ = false;
    }
    
    //判断是否游戏结束
    bool gameOver = true;
    for(auto& playerID : playerStore_.getAllys()){
        if(Entity* e = playerStore_.getPlayerRef(playerID)){
            if(e->isAlive_) { gameOver = false; break; }
        }
    }
    bool gameVictory = true;
    for(auto& playerID : playerStore_.getEnemys()){
        if(Entity* e = playerStore_.getPlayerRef(playerID)){
            if(e->isAlive_) { gameVictory = false; break; }
        }
    }
    if(gameVictory || gameOver) {
        gameOver_ = true;
        gameVictory_ = gameVictory ? Team::Ally : Team::Enemy;
    }


    //本轮不是玩家，把手牌隐藏
    if(isAllyActiving()){
        for(auto& card : getActivingPlayerCards()){
            if(Entity* e = cardStore_.getCardRef(card)){
                e->enabled_ = false;
            }else{
                std::cout << "[phaseEnd]:手牌" << card << "不存在" << std::endl;
            }
        }
    }

    //printState(ctx);

    selectedCardID_  = 0;
    selectedPlayerID_ = 0;

    
    //更新状态机
    updatePhase();
}

void Battle::settleACard(BattleContext &ctx)
{
    //靠调用方检查（后续调用方还要检查是否符合区间？）
    const Entity& card = *cardStore_.getCard(selectedCardID_);
    const Entity& source = *playerStore_.getPlayer(getActivingPlayerID());
    const Entity& target = *playerStore_.getPlayer(selectedPlayerID_);
    
    SettleHandler handler = handleSettle(card.status_.cardKind);
    if (!handler) return;// 未注册 kind 的兜底

    SettleHandlerContext settleCtx ={card, source, target, buffStore_};
    SettleResult res = handler(settleCtx);
    if (!res.ok) return; // 结算失败(结算失败不清理持卡牌和玩家引用？)

    //更新
    if(Entity* e = playerStore_.getPlayerRef(selectedPlayerID_))
    {
        e->hp_ -= res.targetHpDelta;
        if(e->hp_ <= 0) {
            e->hp_ = 0;//生命值不能小于0（设置死亡？）
            e->isAlive_ = false;
            }
        if(!e->isBreak_) e->shield_ -= res.targetShieldDelta;//没破韧才能结算

        if(e->shield_ <= 0 && !e->isBreak_) {//破韧瞬间
            e->isBreak_ = true;
            e->breakCnt_ = 1;
            e->shield_ = 0;
            std::cout << "受击角色" << e->status_.handle << "在本回合为破韧瞬间" << std::endl;  
        }

        //添加事件(更新buff)
        //events_.push_back(Event{source.status_.handle, std::move(res.wantToAddBuffs), std::move(res.wantToUpdateBuffs)});

        for(auto& buff : res.wantToAddBuffs){
            buffStore_.addBuff(buff.buffview, buff.buffBelong);
        }

        std::cout << "-最终生命值/护盾值:" << e->hp_ << "/" << e->shield_ << std::endl;
    }
}

void Battle::onEnter(BattleContext &ctx)
{
    //*this = Battle(ctx.entityPool);//?

    PlayerView view = {PlayerKind::Knight, {300.f, 400.f}, 10000, 0.8f, 150, false, 1.0f};
    uint32_t playerHandle = playerStore_.addPlayer(view, Team::Ally);//设置生命值为100,护盾最大值为100
    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        CardView view = {CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9, true};
        cardStore_.registerCardToBuffer(view);
    }
    cardStore_.addCard(playerHandle);


    view = {PlayerKind::Priest, {1620.f, 400.f}, 10000, 0.8f, 100, true, 1.0f};
    playerHandle = playerStore_.addPlayer(view, Team::Enemy);//设置生命值为100,护盾最大值为100
    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        CardView view = {CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9, false};
        cardStore_.registerCardToBuffer(view);
    }
    cardStore_.addCard(playerHandle);

    //设置回合调度器
    turnScheduler_.setup(playerStore_, diffculty_);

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
    if(gameOver_) {
        std::cout << "[phaseEnd]:游戏结束，" << (gameVictory_ == Team::Ally ? "盟友" : "敌人") << "胜利" << std::endl;
        return;
    }

    //处理交互(选择实体)
    handleInput(ctx);
    //模拟流转
    //临时搭建而不是队列
    handlePhase(ctx);
}

void Battle::printState(BattleContext &ctx)
{
    //std::cout << "dt = " << stateCtx.dt << "\n" << "now phase = " << (int)(getPhase()) << std::endl;
    std::cout << "== 调试 ==" << std::endl;

    std::cout << "AllyHandles:\n[ " ;
    int cnt = 0;
    for(const auto& ally : playerStore_.getAllys()){
        if(playerStore_.getPlayer(ally) == nullptr) continue;
        std::cout << playerStore_.getPlayer(ally)->status_.handle << " ";
        cnt++;
        if(cnt >= 10){
            cnt = 0;
            std::cout <<"]\n[ ";
        }
    }
    std::cout << "]" << std::endl;

    std::cout << "EnemyHandles:\n[ " ;
    cnt = 0;
    for(const auto& enemy : playerStore_.getEnemys()){
        if(playerStore_.getPlayer(enemy) == nullptr) continue;
        std::cout << playerStore_.getPlayer(enemy)->status_.handle << " ";
        cnt++;
        if(cnt >= 10){
            cnt = 0;
            std::cout <<"]\n[ ";
        }
    }
    std::cout << "]" << std::endl;
            
    std::cout << "ActivingPlayerCardHandles:\n[ " ;
    cnt = 0;
    for(const auto& card : getActivingPlayerCards()){
        if(cardStore_.getCard(card) == nullptr) continue;
        std::cout << cardStore_.getCard(card)->status_.handle << " ";
        cnt++;
        if(cnt >= 10){
            cnt = 0;
            std::cout <<"]\n[ ";
        }
    }
    std::cout << "]" << std::endl;

    std::cout << "ActivingPlayerBuffHandles:\n[ " ;
    cnt = 0;
    for(const auto& buff : buffStore_.getBuffsList(getActivingPlayerID())){
        if(buffStore_.getBuff(buff) == nullptr) continue;
        std::cout << buffStore_.getBuff(buff)->status.handle << " ";
        cnt++;
        if(cnt >= 10){
            cnt = 0;
            std::cout <<"]\n[ ";
        }
    }
    std::cout << "]\n" << std::endl;
}
