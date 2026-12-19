# 版本时间线

> 只记「什么时候、哪一刀、一句话」。

> 为什么 / 否决 / 踩坑 → `DEVLOG.md`；还没做 → `PLAN.md`；规则 → `CONVENTION.md`。

> `V0.1.1` 版本之前tag不稳定，故写入哈希。往后的版本打上tag，不再写入哈希。

| 版本 | 日期 | 一句话 |
|---|---|---|
| V0.2.0 | 2026-12-19 | 项目定位从引擎骨架转为卡牌对战原型；Battle 通过 PlayerStore/CardStore/BuffStore 访问数据，TurnScheduler 接管回合顺序，README 与文档重写；⚠ 已知缺陷：AttackPower 仍为独立实例，Buff 图标尚未接入，事件队列未启用，AI 与测试仍直接写选中 ID |
| V0.1.10 | 2026-12-13 | 交互拆家：`Interact` 拆成 `ButtonInteract`（按钮悬停 / 按压 / 长按 / 点击）与 `EntityInteract`（实体悬停 / 按压 / 拖动），四个状态共用同一份按钮实现；指针捕获——实体拖动期间按钮整体让位；拖动改为锁存事件（越过阈值持续 `Drag`，松手或出窗结束）；布局只认「选中 / 拖动」，悬停退出位置计算；`reset()` 同时清结果快照，避免过期事件 |
| V0.1.9 | 2026-12-08 | 交互抽离：新建 `Interact`（`interact.h/.cpp` + `interactContext.h`），命中 / 悬停 / 按住 / 拖动全归它，两态机 + 抓取差绝对定位；`Battle` 摘掉 `StateContext`、不再写坐标，只留规则与选中（`selectedCardID_` / `selectedPlayerID_`）；`BattleIntent` 收成 4 字段；`collisionBox_` 写入收口到 `PuGame::updateCardLocation`；`Rect` 并入 `Box`（`centre` + float），`RenderDataItem` 收成单几何；新增 F1 调试面板（`DoubleBool`：点按切换 / 长按显示 / 松手消失） |
| V0.1.8 | 2026-11-25 | 接缝改 `LayerOut`（状态只陈述、`Logic` 只归档，`submitRender` 不再吃 `StateContext`）；背景独立成 `BackgroundHandle` + `backgroundTable`，`ButtonKind` 退役；实体种类拆 `EntityKind` + `CardKind`/`PlayerKind`，实体接美术（`assetTable` 拆四表）；`fit.h` 主实现改 float 原生，新增 `computeFit(Box)`，渲染路径去掉 int 截断 |
| V0.1.7 | 2026-11-23 | 渲染快照逐层投影：`RenderData` 改 `state_` + `item_` 按层分桶，`RenderDataItem` 统一 Button/Entity；`ButtonKind` 收窄、新增 `ButtonHandle` 作身份轴，资源表改按 handle 索引；`Box` 搬进 `include/`；`GameStateMachine` 增 `getStateAt` |
| V0.1.6 | 2026-11-22 | `PuGameData` 退场（字段归 `Battle`，`BattleContext` 收窄为 `EntityStore`）；`EntityKind` 增 `Card`/`Player`；`Entity` 保持 POD + `CollisionBox`（`pos` 为中心）；实体池改 dense（`erase` 删除、弃墓碑、`handle` 全面替换 `id`） |
| V0.1.5 | 2026-11-21 | `Battle` 阶段机 `Phase` + 单点 switch 流转 |
| V0.1.4 | 2026-11-20 | 拆黑板：`Intend` 独立成文件、`StateContext` 收口为唯一帧上下文、`Data` 删除；`TimeClock` 产出 dt（秒制 + 钳制），拖动/悬停机制搬进 `Battle` |
| V0.1.3 | 2026-11-19 | 资源表 + 加载失败回退纯色；`fitInto`/`fitApply` 合并为 `computeFit`，`FitResult` 收窄为 scale / pos |
| V0.1.2.11 | 2026-11-19 | 修复停止追踪 `pic/` 后的哈希问题和文档问题， `stable/V0.1.2.9` 迁为常规 tag `V0.1.2.9`（同提交 `9de6cb0`） |
| V0.1.2.10 | 2026-11-19 | 停止追踪 `pic/` 并重写历史，改写历史哈希 |
| V0.1.2.9 | 2026-11-19 | 结构重构（含 .1–.9）：`include/` 收敛为零依赖区；Manager→Store 正名；目录按「谁写它」重整 （事实上.1–.9每条都是独立的commit, 仅.9打tag） |
| V0.1.2 | 2026-11-17 | 种类/实例 ID 分离（`EntityKind` + `EntityHandle`）；`getEntity`/`setEntity` 取代可变数组；选中 + 拖动 + 两级悬停 |
| V0.1.1 | 2026-11-15 | 实体归状态持有；文档分家（PLAN / VERSION / DEVLOG / CONVENTION） |
| V0.1.0.7 | 2026-11-14 | `3e437c4` WASD + dt + float；imm32；CMake VERSION 未跟 |
| V0.1.0.6 | 2026-11-13 | `3cd88d9` 生命周期四事件；拆 PuGame；实体骨架；DIRECTION 新增 |
| V0.1.0.5 | 2026-11-01 | `89c36fe` StateContext；tick 吃每帧上下文 |
| V0.1.0.4 | 2026-11-01 | `36225cb` 背景按状态切换；按钮贴图占位；时间戳打通 |
| V0.1.0.3 | 2026-11-01 | `73aee5b` `zoom.h` → `fit.h`；`FitResult` 承载 center / size / pos |
| V0.1.0.2 | 2026-10-26 | `cd7d016` 分离 `Window`；`sf::View` + letterbox；双工具链 |
| V0.1.0.1 | 2026-10-19 | `9956094` 接入 CMake；README / PLAN / DEVLOG 拆分（原 `README_PLAN.md`） |
| V0.1.0 | 2026-10-19 | `dd90217` 逻辑层：状态机 + 按钮表驱动 + 数据黑板 |
| V0.0.2 | 2026-10-02 | `662fc6b` 时间组块 |
| V0.0.1 | 2026-09-24 | `268486d` 输入重构 |
| V0.0.0 | 2026-09-24 | `51820c3` 初始化项目与基础架构 |

> `stable/V0.1.2.9` 于 2026-11-19 迁为常规 tag `V0.1.2.9`：① README 从未写下「稳定版：V0.1.2.9」，按 `CONVENTION.md` §2 当时本就没有稳定版；② `pic/` 移出仓库后「克隆即可运行」不再成立。被删的 tag 对象是 `e264a32`，其指向的提交 `9de6cb0` 仍在主线。要重建：`git tag -a V0.1.2.9 9de6cb0`。
> 2026-11-19 重写历史清除 pic/，此前哈希全部变更，本表已是重写后的值。
> 2026-10-19 的 `c7bb7df` 是 README 小改，不占版本号。
> `V0.1.0.1`–`V0.1.0.7` 当时都没有打 tag；按 `CONVENTION.md` §2 不追认、不补打，回退锚点用 commit。
