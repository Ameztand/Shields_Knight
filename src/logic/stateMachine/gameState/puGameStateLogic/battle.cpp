#include "battle.h"

#include <iostream>
#include <cmath>
#include <memory>
#include <algorithm>//upper_bound, find

#include "battleContext.h"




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

int Battle::getPlayerIndex(uint32_t playerHandle) const
{
    for(size_t i = 0; i < allys_.size(); i++){
        if(allys_[i] == playerHandle){
            return i;
        }
    }
    for (size_t i = 0; i < enemys_.size(); i++){
        if(enemys_[i] == playerHandle){
            return i + 3;
        }
    }
    return -1;
}

void Battle::addCard(BattleContext &ctx, uint32_t cardHandle, uint32_t targetPlayerHandle)
{
    int playerIndex = getPlayerIndex(targetPlayerHandle);
    if(playerIndex == -1) return;

    auto& cards = cards_[playerIndex];

    // 按 section 升序（先 x 后 y）；相等键由 upper_bound 插到已有相等元素之后
    auto sectionLess = [&](uint32_t a, uint32_t b) {
        const Section& sa = ctx.entityPool.getEntityRef(a)->section_;
        const Section& sb = ctx.entityPool.getEntityRef(b)->section_;
        return sa.x != sb.x ? sa.x < sb.x : sa.y < sb.y;
    };
    cards.insert(std::upper_bound(cards.begin(), cards.end(), cardHandle, sectionLess), cardHandle);
}

void Battle::removeCard(BattleContext &ctx, uint32_t cardHandle, uint32_t targetPlayerHandle)
{
    int playerIndex = getPlayerIndex(targetPlayerHandle);
    if(playerIndex == -1) return;

    auto& cards = cards_[playerIndex];
    
    auto it = std::find(cards.begin(), cards.end(), cardHandle);
    if (it != cards.end()) cards.erase(it);
}

void Battle::addPlayer(BattleContext &ctx, uint32_t id, Team team)
{
    if(team == Team::Ally){
        allys_.push_back(id);
    }else{
        enemys_.push_back(id);
    }
}

void Battle::removePlayer(BattleContext &ctx, uint32_t id)
{
}

uint32_t Battle::spawnCard(BattleContext &ctx, const CardKind kind, const Vec2 pos, Section section, int atk, int cnt, bool enabled)
{
    const uint32_t handle = ctx.entityPool.registerEntitys(kind, pos, section, atk, cnt);
    Entity* e = ctx.entityPool.getEntityRef(handle);
    e->enabled_ = enabled;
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

void Battle::addBuff(BuffView buffView, uint32_t targetPlayerHandle)
{
    int playerIndex = getPlayerIndex(targetPlayerHandle);
    if(playerIndex == -1) return;

    //先查重
    uint32_t existingBuffHandle = 0;
    for(auto& buffHandle : getBuffs(targetPlayerHandle)){
        if(const Buff* buff = buffSystem_.getBuff(buffHandle)){
            if(buff->status.type == buffView.type) {
                existingBuffHandle = buffHandle;
                std::cout << "[addBuff]: 找到相同类型buff" << buffHandle << std::endl;
                break;//找到相同类型buff马上退出
            }
        }
    }

    auto addBuff = [&](uint32_t buffHandle, uint32_t targetPlayerHandle){
        int index = getPlayerIndex(targetPlayerHandle);
        if(index < 0)std::cout << "[addBuff]: index:" << index << std::endl;
        buffs_[index].push_back(buffHandle);
    };


    //检查是否叠加类型
    BuffOverlay overlay = buffSystem_.getOverlay(buffView.type);
    if(existingBuffHandle != 0) {
        if(overlay != BuffOverlay::Independent && overlay != BuffOverlay::Null){
            buffSystem_.overlayBuff(existingBuffHandle, buffView, overlay);
            std::cout << "[addBuff]: 叠加类型 " << (int)overlay << std::endl;
            return;
        }
    }

    //独立
    uint32_t buffHandle = buffSystem_.appendBuff(buffView);
    addBuff(buffHandle, targetPlayerHandle);
    std::cout << "[addBuff]: 添加独立类型buff " << buffHandle << std::endl;
}

void Battle::removeBuff(uint32_t buffHandle, uint32_t targetPlayerHandle)
{
    int playerIndex = getPlayerIndex(targetPlayerHandle);
    if(playerIndex == -1) return;

    bool success = buffSystem_.removeBuff(buffHandle);
    auto& buffs = buffs_[playerIndex];
    if(success){
        auto it = std::find(buffs.begin(), buffs.end(), buffHandle);
        if (it != buffs.end()) buffs.erase(it);
    }else{
        std::cout << "BUG: buffHandle " << buffHandle << " 不存在" << std::endl;
    }
}

void Battle::handleRoundOrder(BattleContext &ctx)
{
    //判断是否需要更新
    //很脆弱，依靠外界维持，如果有反击导致双死肯可能有时序问题
    roundIndex_ ++;
    while(roundOrder_.size() > roundIndex_){
        if(const Entity* e = ctx.entityPool.getEntity(getActivingPlayerID())){
            if(e->isAlive_) break;
        }
        std::cout << "玩家" << getActivingPlayerID() << "死亡,剔除" << std::endl;
        roundIndex_ ++;
    }
    if(roundOrder_.size() <= roundIndex_){
        //已经到底
        updateRoundOrder(ctx);
    }

    activingAllyID_ = 0;
    const uint32_t playerHandle = roundOrder_[roundIndex_];
    if(const Entity* e = ctx.entityPool.getEntity(playerHandle)){//不检查？靠外界？
        if(e->team_ == Team::Ally) activingAllyID_ = playerHandle;
    }
}

void Battle::updateRoundOrder(BattleContext &ctx)
{
    roundOrder_.clear();

    for(uint32_t player : allys_){
        if(const Entity* e = ctx.entityPool.getEntity(player)){
            if(e->isAlive_) {
                roundOrder_.push_back(player);
            }
        }else{
            //玩家不存在
            std::cout << "玩家" << player << "不存在" << std::endl;
        }
    }

    for(uint32_t enemy : enemys_){
        if(const Entity* e = ctx.entityPool.getEntity(enemy)){
            if(e->isAlive_) {
                roundOrder_.push_back(enemy);
            }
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
    activingAllyID_ = 0;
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
    handleRoundOrder(ctx);

    if(roundIndex_ == 0){
        bout_ ++;
        std::cout << "===== 第" << bout_ << "回合 =====\n" << std::endl;
    }


    std::cout << "===== 角色" << roundOrder_[roundIndex_] << "行动 =====" << std::endl;

    //本轮是玩家，把手牌显示
    if(isAllyActiving()){
        for(auto& card : getActivingPlayerCards()){
            if(Entity* e = ctx.entityPool.getEntityRef(card)){
                e->enabled_ = true;
            }else{
                std::cout << "[phaseSetup]:手牌" << card << "不存在" << std::endl;
            }
        }
    }
    

    //摸牌阶段
    const int maxCardNum = 12;//后续进配置表
    const int nowDrawnNum = 2;//取值范围为2-5
    if(getActivingPlayerCards().size() < maxCardNum){
        for(int i = 0; i < nowDrawnNum; i++)
        {
            //不是玩家，把手牌隐藏
            uint32_t handle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9, isAllyActiving());//设置护盾区间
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
    while(getActivingPlayerCards().size() < maxCardNum && !cardBuffer_.empty()){
        addCard(ctx, cardBuffer_.front(), roundOrder_[roundIndex_]);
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
    if(ctx.intent.isClickTESTButton) printState(ctx);

    //处理破韧
    if(Entity* e = ctx.entityPool.getEntityRef(getActivingPlayerID())){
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
            updatePhase();//跳过结算步骤
            updatePhase();
            return;
        }
    }

    //临时ai行动
    if(!isAllyActiving() && bt.isEnabled()){
        selectedPlayerID_ = allys_.front();
        selectedCardID_ = bt.test(getActivingPlayerCards());
        updatePhase();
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
            removeCard(ctx, held, roundOrder_[roundIndex_]);
            //清理实体
            ctx.entityPool.deleteEntitys(held);
            //清理引用
            //removeCard(ctx, held, roundOrder_[roundIndex_]);
            //清理选中
            selectedCardID_ = 0;
        }
    }

    //更新常态buff
    std::vector<uint32_t> expiredBuffs;
    for(auto& buffHandle : getActivingPlayerBuffs()){
        if(buffHandle != 0) {
            BuffState state = buffSystem_.updateBuff(buffHandle);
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
        removeBuff(buffHandle, getActivingPlayerID());
        std::cout << "[settleACard_removeBuff]: buff" << buffHandle << "已移除" << std::endl;
    }

    //更新buff
    if(!events_.empty()){
        auto& event = events_.front();
            if(Entity* e = ctx.entityPool.getEntityRef(getActivingPlayerID())){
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
    if(Entity* e = ctx.entityPool.getEntityRef(getActivingPlayerID())){
        if(e->hp_ <= 0) e->isAlive_ = false;
    }
    
    //判断是否游戏结束
    bool gameOver = true;
    for(auto& playerID : allys_){
        if(Entity* e = ctx.entityPool.getEntityRef(playerID)){
            if(e->isAlive_) { gameOver = false; break; }
        }
    }
    bool gameVictory = true;
    for(auto& playerID : enemys_){
        if(Entity* e = ctx.entityPool.getEntityRef(playerID)){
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
            if(Entity* e = ctx.entityPool.getEntityRef(card)){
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
    const Entity& card = *ctx.entityPool.getEntity(selectedCardID_);
    const Entity& source = *ctx.entityPool.getEntity(getActivingPlayerID());
    const Entity& target = *ctx.entityPool.getEntity(selectedPlayerID_);
    
    SettleHandler handler = handleSettle(card.status_.cardKind);
    if (!handler) return;// 未注册 kind 的兜底

    SettleHandlerContext settleCtx ={card, source, target, getBuffs(source.status_.handle), getBuffs(target.status_.handle), buffSystem_};
    SettleResult res = handler(settleCtx);
    if (!res.ok) return; // 结算失败(结算失败不清理持卡牌和玩家引用？)

    //更新
    if(Entity* e = ctx.entityPool.getEntityRef(selectedPlayerID_))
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
            addBuff(buff.buffview, buff.buffBelong);
        }

        std::cout << "-最终生命值/护盾值:" << e->hp_ << "/" << e->shield_ << std::endl;
    }
}

void Battle::onEnter(BattleContext &ctx)
{
    *this = Battle{};//?

    uint32_t playerHandle = spawnPlayer(ctx, PlayerKind::Knight, {300.f, 400.f}, Team::Ally, 10000, 0.8f, 150, false, 1.0f);//设置生命值为100,护盾最大值为100
    addPlayer(ctx, playerHandle, Team::Ally);
    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        uint32_t cardHandle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9, true);//设置护盾区间
        addCard(ctx, cardHandle ,playerHandle);
    }


    playerHandle = spawnPlayer(ctx, PlayerKind::Priest, {1620.f, 400.f}, Team::Enemy, 10000, 0.8f, 100, true, 1.0f);//设置生命值为100,护盾最大值为100
    addPlayer(ctx, playerHandle, Team::Enemy);
    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        uint32_t cardHandle = spawnCard(ctx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,20}, 2000, 9, false);//设置护盾区间
        addCard(ctx, cardHandle, playerHandle);
    }

    //updateRoundOrder(ctx);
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

const std::vector<uint32_t> &Battle::getActivingPlayerCards() const
{
    //由其他地方保证玩家索引有效！删除玩家函数保证更新行动条索引
    int index = getPlayerIndex(getActivingPlayerID());
    if(index < 0)std::cout << "[ActivingPlayerCards]: index:" << index << std::endl;
    return cards_[index];
}

const std::vector<uint32_t> &Battle::getBuffs(uint32_t playerHandle) const
{
    int index = getPlayerIndex(playerHandle);
    if(index < 0)std::cout << "[getBuffs]: index:" << index << std::endl;
    return buffs_[index];
}

std::vector<uint32_t> &Battle::getActivingPlayerBuffs()
{
    int index = getPlayerIndex(getActivingPlayerID());
    if(index < 0)std::cout << "[getActivingPlayerBuffs]: index:" << index << std::endl;
    return buffs_[index];
}

void Battle::printState(BattleContext &ctx)
{
    //std::cout << "dt = " << stateCtx.dt << "\n" << "now phase = " << (int)(getPhase()) << std::endl;
    std::cout << "== 调试 ==" << std::endl;
    std::cout << "EntityHandles:\n[ " ;
    int cnt = 0;
    for(const auto& ety : ctx.entityPool.getAllEntitys()){
        std::cout << ety.status_.handle << " ";
        cnt++;
        if(cnt >= 10){
            cnt = 0;
            std::cout <<"]\n[ ";
        }
    }
    std::cout << "]" << std::endl;
            
    std::cout << "CardHandles:\n[ " ;
    cnt = 0;
    for(const auto& card : getActivingPlayerCards()){
        std::cout << ctx.entityPool.getEntityRef(card)->status_.handle << " ";
        cnt++;
        if(cnt >= 10){
            cnt = 0;
            std::cout <<"]\n[ ";
        }
    }
    std::cout << "]\n" << std::endl;
}
