# PLAN 待办

> 只放还没做的事；完成即删。
> 为什么 / 否决 / 踩坑 → `DEVLOG.md`；版本号 / 时间线 → `VERSION.md`；规则 → `CONVENTION.md`。
> 状态：`已到` = 现在能做；`未触发` = 等条件。线：`主` = 推进游戏；`支` = 旁支。
> 新行模板：`| 已到 | 支 | 事项 | 触发条件 / 判据 |`

## 待办

| 状态 | 线 | 事项 | 触发条件 / 判据 |
|---|---|---|---|
| 已到 | 主 | `Battle` 阶段机：`Phase` 枚举 + 单点 `switch`；发牌 / 打出 / 结算先用 println 闭环 | 按 S0–S2 顺序推进；跑通前不做动画、不碰渲染契约 |
| 未触发 | 主 | 手牌与玩家数组：`Hand{ owner, cards }` + `players_`（2 玩家） | 要做双人对局 |
| 未触发 | 主 | 回合制归属过滤：命中后只保留 `activePlayer_` 的牌 | 出现两个 player，否则能拖对面的牌 |
| 未触发 | 主 | 碰撞箱梯形变形：选中态收窄上沿，命中与绘制共用同一份 `corners()` | 卡牌要画成透视 |
| 未触发 | 主 | 收窄渲染契约·续：`Config` 运行时结构 + 实体帧表 + 动画 | 实体要播帧动画（现在每种一张静态图） |
| 未触发 | 主 | 让数据离开代码：JSON 读取 + 校验 + 失败回退 + 手动重载 | 有 3~4 样东西的位置要反复调 |
| 未触发 | 主 | 第二个游戏模式的世界数据落点（模式间怎么分家；不预设结构） | 第二个游戏模式出现 |
| 已到 | 支 | `LayerOut` 瘦身：`enumLayerID_` 用 `int`、`bout_` 用裸 `int`，`logic.cpp` 里硬编码 `== (int)GameStateKind::PuGame` | 改 `std::optional<int> bout_`，`LayerOut` 收成 3 字段，Logic 不再认识具体状态 |
| 已到 | 支 | 实体条目的 `rect_` 已无读者（实体分支只吃 `box_`），`RenderDataItem` 双几何的一半是死计算 | `PLAN:21` 并集收窄时一起删 |
| 已到 | 支 | `Box::pos` 是中心 / `Rect::pos` 是左上角，同名不同义（已连续踩两次） | 改名 `Box::centre`：跨 `box.h` / `entity.h` / `entityStore` / `battle` / `render` / `renderDataItem` 六处，机械改名 |
| 已到 | 支 | `fit.h` 的 `computeFitImpl` 放在头文件的匿名 namespace 里，每个 TU 一份拷贝 | 改成命名空间作用域的 `inline`（或直接用 `inline` 函数） |
| 已到 | 支 | `bout_` 恒为 0：`battle.cpp` 写死，没有回合数来源 | 加入真正的回合推进（`Settle` 结算后 +1） |
| 已到 | 支 | `render.cpp` 实体分支下 60+ 行注释掉的旧渲染代码 | 随时可删 |
| 已到 | 支 | `renderDataItem.h` / `battle.h` / `assetCache.h` 末尾缺换行，违反 `.editorconfig` | 一次改完 |
| 已到 | 支 | 绘制顺序靠 `push_back` 顺序隐式决定，`Logic::updateRenderData` 注释里的「排序」没实现 | 层序要调，或加入第四种 item |
| 已到 | 支 | `RenderDataItem` 是字段并集：`box_`/`rect_` 二选一、六个 bool 分属两类、`hp_`/`shield_` 仅玩家 | 出现第三种 item 类型 |
| 已到 | 支 | 暗面 `rgba` 硬编码在 `Pause::submitRender` | 要第二种遮罩色 |
| 已到 | 支 | `commitRenderData()` 按值返回 + `render()` 内又拷一份：每帧两次全量拷贝 | 快照条目上百，或要做性能测量 |
| 已到 | 支 | [缺陷] `cards_` 与实体池脱钩：`deleteEntitys` 不清手牌名册 | 打出牌后 `cards_` 留死 handle；按手牌遍历即崩 |
| 已到 | 支 | [缺陷] `Battle::onEnter` 未复位：首行 `*this = Battle{}` | 反复进出 PuGame 会带回上一局的手牌与选中 |
| 已到 | 支 | `w/h` 收进 `EntitySpec` 配置表（`PLAN:45` 的剩余半） | 卡牌与玩家尺寸/速度要分家 |
| 已到 | 支 | dt 单位进名字：`StateContext::dt` → `dtSec`，`Battle` / `EntityStore` 收 dt 的形参统一写 `dtSec` | 刚踩过"秒当毫秒"（见 DEVLOG V0.1.4）；纯改名，一次成型 |
| 已到 | 支 | 悬停结算重构：先倒序扫出 `hoveredID`，再一次性全量刷新；去掉 `!held(MouseL)` 门禁；处理鼠标出界残留；`updateHover` / `clearHover` 合一；删无调用者的 `clearAllHover` | 现状：按住鼠标、或鼠标移出窗口时悬停状态冻结 |
| 已到 | 支 | 悬停参数进配置：`Entity::hoverThreshold`（1.0 秒）每张牌存一份、`Button::hoverThreshold`（200 毫秒）另一份；`render.cpp` 的 1.1 / 1.25 / 0.05 / 0.125 是魔数 | 调一次手感要改三处以上 |
| 已到 | 支 | `HitTest` 从 `battle.cpp` 搬到头文件 | 别的状态 / 渲染也要用命中判定时 |
| 已到 | 支 | 不变量断言 `checkInvariants()`：`setoff.size()` == 活实体数、下标不指向墓碑、`handle` 唯一 | 手写 `if` + 打印，**不用 `assert`**（Release 带 `NDEBUG`） |
| 已到 | 支 | [缺陷] 绘制区比命中区大 30%（仅大厅开始按钮） | `fitApply(res, 1.3f)`：命中 200×80，绘制约 260×104 |
| 已到 | 支 | [缺陷] 设计分辨率硬编码两处 | `include/common.h` 的 `BackgroundRect`、`include/config/designView.h`（`FitResult::center` 已在 V0.1.3 消失） |
| 已到 | 支 | [缺陷] 长按阈值与业务耦合：点击只认 `Falling`，`DownL` 无消费者 | `ButtonStore::tick` |
| 已到 | 支 | [验证] 覆盖层（Pause）进出后按钮仍可用 | 跑一遍 Pause 进出；旧判断“已被分格覆盖”待实跑复核 |
| 已到 | 支 | 清理死代码（见下「清理候选」） | — |
| 已到 | 支 | `HandleInput` / `HandleInput2` 去重（4 个函数里 `HandleInput::EscPuase`、`HandleInput2::EscPop` 已无调用者） | — |
| 已到 | 支 | [清理] `platform/camera.*` 里是 `class Window`；`include/utils/` 只有一个头 | 各 1 处 include，随时可做 |
| 已到 | 支 | `Intend` 改有序队列：`enum class StateMsg` + `std::vector`，`changeSta` 的六个 `else if` 改单次排干 | 一帧内 `Pop` + `Replace` 能同时生效；`Logic::replaceSta` 里那行 `if (Pause) popSta` 可删 |
| 已到 | 支 | 排干结果分 `Applied` / `Rejected` / `Merged` 三类计数，帧末断言队列为空 | 故意 push 一条不适用消息，console 每帧报 `Rejected`；不报即计数没接上 |
| 已到 | 支 | `IGameState` 四回调改吃窄上下文（去 `Intend&` / `dt` / `MsgData&`），兑现 V0.1.0.7 那句"由类型强制" | `onExit` 里写 `ctx.intend` 必须编译不过 |
| 已到 | 支 | 单帧排干上限 16 条 + 溢出打印（手写 `if` + `cout`，不用 `assert`） | 构造自增循环，本帧停在第 16 条并打印剩余条数 |
| 已到 | 支 | `clearIntend` 语义反转：由"每帧清空"改为"每帧断言为空 + 告警" | 临时删掉 `changeSta` 一个分支，console 立刻报 leftover |
| 已到 | 支 | 定死"提交快照 vs 换栈"的顺序并写进 `CONVENTION.md` | 一帧内 `Pop` + `Replace` 后，渲染不再出现上一状态的按钮 |
| 未触发 | 支 | `Battle` 内部事件队列（允许跨帧、允许积压） | `Phase` 阶段机落地，且某条规则确实需要跨帧记住（如动画结束再结算）时 |
| 未触发 | 支 | `Button` 的长悬停没有任何视觉反馈（`isLongHover` 算出来了但没人用） | 按钮要有第二态贴图 / 描边时 |
| 未触发 | 支 | 确定性回放：`MsgData` 序列 + 固定 dt 喂 `Logic::tick`，期望值写成断言 | 出现「时有时无 / 只在特定顺序下复现」的 bug |
| 未触发 | 支 | Select 左/中键接入语义（难度 / 返回） | 语义定下来；Pause 三键已接线，Select 右键已通、左/中未接 |
| 未触发 | 支 | 能力门控表 + 仲裁管线 | 出现「同一对象在不同系统里被区别对待」 |
| 未触发 | 支 | 设计分辨率收敛到单一来源 | 要改设计分辨率之前 |
| 未触发 | 支 | 窗口缩放后鼠标命中的回归验证 | 有人报命中错位 |


## 清理候选（死代码）

- [ ] `Rect::intersects` — `common.h`，无调用者（引入旋转后，AABB 相交会误导）
- [ ] `Intend::replaceLobby` / `pushLobby` / `initGameData` — `intendEvent.h`，定义后无读者
- [ ] `Button::isLongPress` — `button.h`，声明后从不赋值
- [ ] `Logic::translateMsg()` / `PuGame::translateMsg()` — 无调用者（`F1_`/`Alt_` 只写不读）