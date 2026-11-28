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

void Battle::addCardFormBuffer(BattleContext &battleCtx)
{
    for(auto& card : cardBuffer_)
    {
        //不该改归并，就这样
        addCard(battleCtx, card);
    }
    //清空缓冲区（就是在这里清理！）
    cardBuffer_.clear();
}

void Battle::removeCard(BattleContext& battleCtx, uint32_t id)
{
    auto it = std::find(cards_.begin(), cards_.end(), id);
    if (it != cards_.end()) cards_.erase(it);   // ← 这行 if 是必须的，为什么？
}

void Battle::addPlayer(BattleContext& battleCtx, uint32_t id)
{
    players_.push_back(id);
}

void Battle::removePlayer(BattleContext& battleCtx, uint32_t id)
{
}

void Battle::reflowHandCard(BattleContext &battleCtx) const
{
    int len = cards_.size();
    for(int i=0; i<len; i++){
        if(Entity* e = battleCtx.entityPool.getEntityRef(cards_[i])){
            e->collisionBox_.pos.x = 184 + i * 96.f;//考虑进配置表
        }
    }
}

void Battle::applyDragOffset(BattleContext &battleCtx)
{
    //处理拖动偏移
    if(cursorRefs_.draggedID_ != 0 && cursorRefs_.draggedCentrePos_.has_value())
    {
        if(Entity* e = battleCtx.entityPool.getEntityRef(cursorRefs_.draggedID_)){
            e->collisionBox_.pos.x += cursorRefs_.draggedOffset_.x;
            e->collisionBox_.pos.y += cursorRefs_.draggedOffset_.y;
        }
    }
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

void Battle::endDrag(BattleContext& battleCtx)
    {
        //松开拖动
        if(Entity* e = battleCtx.entityPool.getEntityRef(cursorRefs_.draggedID_)){
            if(e->kind_ == EntityKind::Card) 
            {
                reflowHandCard(battleCtx);//处理x轴
                //处理y轴
                float y = cursorRefs_.draggedID_== cursorRefs_.heldID_? 1000.f : 1080.f;
                e->collisionBox_.pos.y = y;

                //或者使用draggedStartPos_？
            }
        }
        
        cursorRefs_.draggedCentrePos_ = std::nullopt;
        cursorRefs_.draggedOffset_ = {0,0};
        cursorRefs_.draggedStartPos_ = std::nullopt;
        cursorRefs_.draggedID_ = 0;
    };

void Battle::handleMsg(StateContext &stateCtx, BattleContext &battleCtx)
{
    const MsgData& msgData = stateCtx.msgData;
    EntityStore& pool = battleCtx.entityPool;
    const std::optional<Position>& mouse = stateCtx.msgData.MousePos;
    
    if (!mouse) 
    {
        cursorRefs_.hoverID_ = 0;
        endDrag(battleCtx);                       // 出窗/黑边/失焦
    }
    else
    {
        //获取重叠实体
        std::vector<uint32_t> overEntitys;//改成单uint32_t？
        for(const auto& ety : pool.getAllEntitys()){
            if (HitTest::contains(ety, *mouse)) overEntitys.push_back(ety.handle_);
        }

        //最上面的实体
        const uint32_t hit = overEntitys.empty() ? 0 : overEntitys.back();

        //更新悬停实体
        cursorRefs_.hoverID_ = mouse ? hit : 0;
        //统一更新悬停状态
        for(auto & ety : pool.getAllEntitys()){
            if(Entity* e = pool.getEntityRef(ety.handle_)){
                //更新悬停时间和是否长悬停
                if(e->handle_ == cursorRefs_.hoverID_)
                {
                    e->hoverTime += stateCtx.dt;
                    e->isLongHover = e->hoverTime >= e->hoverThreshold;
                }
                else{
                    e->hoverTime = 0.0;
                    e->isLongHover = false;
                }
            }
        }

        //更新悬停抬高（不应该放这里？）
        //检查抬升应该只检查牌的上半部分？（防止鬼畜）
        uint32_t highHoverCard = hit;
        if(cursorRefs_.heldID_ != 0 && pool.getEntity(cursorRefs_.heldID_)->kind_ == EntityKind::Card) 
        {
            highHoverCard = cursorRefs_.heldID_;
        }
        for(auto & ety : cards_)
        {
            if(Entity* e = pool.getEntityRef(ety)){
                if(cursorRefs_.draggedID_ == e->handle_)continue;
                if(e->handle_ == highHoverCard)
                {
                    e->collisionBox_.pos.y = 1000.f;
                }
                else
                {
                    e->collisionBox_.pos.y = 1080.f;
                }
            }
        }
        

        //处理拖动
        if (msgData.MouseL == KeySta::Falling && mouse)
        {
            cursorRefs_.heldID_ = hit;//选择最后一个实体
            cursorRefs_.draggedID_ = hit;//标记拖动最后一个实体//临时禁掉拖动
            if(hit != 0)
            {
                cursorRefs_.draggedStartPos_ = msgData.MousePos;//设置拖动开始位置
                cursorRefs_.draggedCentrePos_ = msgData.MousePos;//设置拖动中心坐标
                cursorRefs_.draggedOffset_    = {0,0};
            }
        }   
        else if (MsgData::held(msgData.MouseL) && mouse) {
            if (cursorRefs_.draggedID_ != 0 && cursorRefs_.draggedCentrePos_.has_value()) {
                if (const Entity* e = pool.getEntity(cursorRefs_.draggedID_)) {
                    Position offset = cursorRefs_.draggedCentrePos_.value();
                    offset.x = mouse->x - offset.x;
                    offset.y = mouse->y - offset.y;
                    cursorRefs_.draggedOffset_ = offset;
                }
            }
            cursorRefs_.draggedCentrePos_ = msgData.MousePos;      // ← 移出内层 if：每帧都要记锚点
        }
        else if (msgData.MouseL == KeySta::Rising || !mouse) {
            endDrag(battleCtx);
        }
    }
}


void Battle::handlePhase(StateContext& stateCtx, BattleContext &battleCtx)
{
    switch (phase_) {
    case Phase::Setup:  phaseSetup(battleCtx);  break;
    case Phase::Start:  phaseStart(battleCtx);  break;
    case Phase::Active: phaseActive(stateCtx, battleCtx); break;
    case Phase::End:    phaseEnd(battleCtx);    break;
    case Phase::Settle: phaseSettle(battleCtx); break;
    default:break;
    }
}

void Battle::phaseSetup(BattleContext& battleCtx)
{
    //选牌阶段？
    for(int i = 0; i < 1; i++)//临时把发5张牌改成发一张模拟选牌
    {
        uint32_t handle = spawnCard(battleCtx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,40});//设置护盾区间
        cardBuffer_.push_back(handle);
    }
    

    updatePhase();//应该压入队列，而不是直接切换
}

void Battle::phaseStart(BattleContext& battleCtx)
{
    std::cout << "start" << std::endl;

    //添加手牌
    addCardFormBuffer(battleCtx);
    reflowHandCard(battleCtx);
    
    updatePhase();
}

void Battle::phaseActive(StateContext& stateCtx, BattleContext& battleCtx)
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

    if(stateCtx.msgData.Alt == KeySta::Falling) updatePhase();
}

void Battle::phaseEnd(BattleContext &battleCtx)
{
    std::cout << "end" << std::endl;
    updatePhase();
}

void Battle::phaseSettle(BattleContext& battleCtx)
{
    std::cout << "settle" << "\n" << std::endl;
    const uint32_t held = cursorRefs_.heldID_;
    //清理拖动
    if(held == cursorRefs_.draggedID_) cursorRefs_.draggedID_ = 0;
    cursorRefs_.draggedCentrePos_ = std::nullopt;
    //清理手牌引用
    removeCard(battleCtx, held);
    //清理实体
    battleCtx.entityPool.deleteEntitys(held);
    //清理选中
    cursorRefs_.heldID_ = 0;
    //更新状态机
    updatePhase();
}

void Battle::onEnter(StateContext &stateCtx, BattleContext &battleCtx)
{
    *this = Battle{};//?

    for(int i=0; i<4; i++){
        //生成卡牌,初始位置暂时乱填，后面兼容选牌，选完牌再调整位置
        uint32_t handle = spawnCard(battleCtx, CardKind::testAOneSkill, {100.f + i * 100.f,100.f}, {0,40});//设置护盾区间
        addCard(battleCtx, handle);
    }

    uint32_t handle = spawnPlayer(battleCtx, PlayerKind::testPlayer, {400.f, 400.f}, 10000, 0.8f);//设置生命值为100,护盾最大值为100
    addPlayer(battleCtx, handle);

    phase_ = Phase::Setup;
}

void Battle::onExit(StateContext& stateCtx, BattleContext &battleCtx)
{
}

void Battle::onSuspend(StateContext &stateCtx, BattleContext &battleCtx)
{
    //endDrag(battleCtx);
}

void Battle::onResume(StateContext &stateCtx, BattleContext &battleCtx)
{
    endDrag(battleCtx);
}

void Battle::tick(StateContext &stateCtx, BattleContext &battleCtx)
{
    //处理消息
    handleMsg(stateCtx, battleCtx);

    //模拟流转
    //临时搭建而不是队列
    handlePhase(stateCtx, battleCtx);

    //处理拖动偏移
    applyDragOffset(battleCtx);



    //tick时直接把submitRender提交给pugame？
    
}

void Battle::submitRender(BattleContext& battleCtx, LayerOut &out)
{
    //添加实体
    for (auto& ety : battleCtx.entityPool.getAllEntitys())
    {
        RenderDataItem item{ (int)(ety.kind_), ety.collisionBox_ };

        item.enumKind_ = (int)ety.kind_;
        item.enumSubKind_  = (ety.kind_ == EntityKind::Card)? (int)ety.cardKind_: (int)ety.playerKind_;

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
