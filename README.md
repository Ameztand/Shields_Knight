# Shields_Knight

基于 **SFML 3.1 / C++17** 的单机单人回合制卡牌对战原型。

>项目早期用于验证一套最小的游戏框架；现在已转入卡牌对战原型阶段。当前主要推进的是战斗流程、卡牌结算、角色能力与可玩内容，框架部分只作为实现基础继续演进。

## 项目定位

Shields_Knight 是一款单机单人回合制卡牌对战游戏原型：

- 当前对局为骑士（我方）对神父（敌方）；
- 目标是逐步接入两名角色的完整卡牌与能力体系；
- 目前处于测试对局阶段，只有一张测试牌和占位 AI；
- 重点已经不再是“验证引擎能力”，而是把战斗流程、数据归属和卡牌机制做成可扩展的游戏结构。

## 当前可玩

- **对局**：1v1 测试对局，骑士对神父。
- **手牌**：双方初始各有 4 张测试牌；每个行动开始摸 1 张；手牌上限 12。
- **阶段**：`Setup → Start → Active → Settle → End`，循环推进。
- **行动顺序**：每轮按速度排序，`TurnScheduler` 维护当前行动者与回合数。
- **战斗**：伤害分配、生命与护盾扣除、破韧、僵直与恢复、死亡与胜负判定。
- **Buff**：当前已接入 `AttackPower`；`BuffStore` 管理玩家归属与到期，`BuffPool` 管理实例。
- **界面**：Lobby / Select / Pause / PuGame 四个状态；按钮、血条、护盾条、F1 调试面板、手牌布局与悬停效果。
- **AI 占位**：`BehaviorTree` 目前只会选第一张手牌；测试时可以关闭。

## 操作

- 鼠标左键点击卡牌或玩家：选中 / 取消选中。
- 点击空白区域：清空当前选中。
- 鼠标按住并拖动卡牌：拖动卡牌。
- 点击 `Confirm`：在 `Active` 阶段确认选择并进入 `Settle`。
- `Esc`：
  - 在 `Select` 返回大厅；
  - 在 `PuGame` 打开暂停界面；
  - 在 `Pause` 返回下层。
- 暂停界面按钮：继续、重新开始、返回大厅。
- `F1`：调试面板开关；用于显示鼠标设计坐标和常驻碰撞箱。

## 构建与运行

### 前置

| 依赖 | 版本 | 本机路径 |
|---|---|---|
| MinGW g++ | 14.2.0 | `D:\vsCodeTools\mingw64\bin` |
| SFML | 3.1.0 | `D:\vsCodeTools\SFML-3.1.0`（MSVC 用 `D:\vsCodeTools\SFML-3.1.0-MSVC\SFML-3.1.0`） |
| CMake | ≥ 3.25 | `D:\vsCodeTools\cmake-4.4.4-windows-x86_64` |

路径不同时只修改 `CMakePresets.json`，不要改 `CMakeLists.txt` 里的绝对路径。

### 命令行

```powershell
cmake --preset mingw
cmake --build --preset mingw
.\build\mingw\bin\Shields_Knight.exe
```

### VS 2022

直接打开文件夹，选择 `msvc` 预设。该预设使用 Ninja + MSVC x64，已把 `SFML_DIR` 指向 vc17 包。

### VS Code

安装 **CMake Tools** 扩展，把 `cmake.cmakePath` 指向 `cmake.exe`。打开项目后选择 `mingw` 预设，使用 F7 构建、F5 调试。

### 运行目录与资源

- 构建产物位于 `build/<preset>/bin/`；
- 运行时的相对资源路径以 `./pic/...` 为准，工作目录需要位于对应的 `bin/` 目录；
- `pic/` 不纳入版本控制，缺失时渲染层会回退为纯色方块；
- `build/`、`.vs/` 同样不纳入版本控制。

### 测试

两个 CMake 预设默认开启 `SK_BUILD_TESTS`：

```powershell
ctest --preset mingw
```

当前 `sk_test` 仍是打印观察型测试，没有断言，也不是正式的回归测试框架。它目前会直接调用 `Battle` 的测试 setter 驱动敌方回合，后续应改为和 AI 一样通过 `InteractIntent` 驱动。

## 架构概览

### 主流程

```text
Input / MsgData
      ↓
Logic
      ↓
GameStateMachine
      ↓
PuGame ──→ Battle ──→ LayerOut ──→ RenderData ──→ Render
              │
              ├─ PlayerStore
              ├─ CardStore
              ├─ BuffStore
              └─ TurnScheduler
```

### 数据归属

- **`BattleContext`**：当前只承载 `InteractIntent` 引用，不再包含 `EntityStore`。
- **`Battle`**：负责阶段流程、选中的卡牌与玩家、结算编排和胜负判断；运行期数据访问通过 Store 完成，不直接操作底层实体池。
- **`PlayerStore`**：管理玩家名册、玩家注册和玩家相关查询。
- **`CardStore`**：管理卡牌缓冲、玩家手牌和卡牌查询。
- **`BuffStore`**：管理玩家到 Buff handle 的映射、叠加和过期；`getBuffsList(player)` 是归属入口，`getBuff(handle)` 只负责把 handle 解析为 Buff。
- **`BuffPool`**：Buff 实例池，负责 handle 与 Buff 对象的存取。
- **`TurnScheduler`**：负责速度排序、当前行动者、行动推进和回合数；玩家状态通过 `PlayerStore` 查询。
- **`EntityStore`**：目前仍同时存放玩家与卡牌，并被渲染和交互层直接使用。`PlayerStore` / `CardStore` 的类型过滤暂时借助实体池的 `getPlayer` / `getCard`。

> Battle 在构造时仍会接收 `EntityStore` 和 `BuffPool` 来装配内部 Store，但运行期不直接通过它们读取数据。

### 战斗阶段

- **Setup**：推进到当前行动者，显示当前玩家的手牌，把抽牌放入缓冲区。
- **Start**：把缓冲区中的牌加入手牌；如果本回合被标记为跳过摸牌，则清空缓冲。
- **Active**：等待玩家输入，或由占位 AI 选择手牌和目标。
- **Settle**：结算选中的卡牌；如果当前行动被标记为跳过结算，则直接进入 End。
- **End**：清理打出的牌、处理破韧与恢复、更新 Buff 持续回合、检查死亡与游戏结束，然后流转到下一阶段。

### 渲染与 UI

- `ButtonInteract` 管理按钮的悬停、按压、长按和点击；
- `EntityInteract` 管理实体（卡牌、玩家）的悬停、按压与拖动；
- `PuGame` 负责卡牌布局和把数据投影为 `LayerOut`；
- `Logic` 汇总各栈层的提交，得到 `RenderData`；
- `Render` 只认识 `RenderDataItem`，不直接认识 `Button` / `Entity`；
- 当前血条与护盾条通过固定按钮渲染；
- Buff 图标尚未显示，后续准备使用独立的动态渲染项，不进入静态 `ButtonStore`，也不进入 `EntityStore`。

## 当前边界与后续方向

以下内容是本版本明确尚未完成的边界，具体待办见 `docs/PLAN.md`：

- **完整卡池与牌堆尚未接入**：当前只有 `testAOneSkill` 接入结算规则；抽牌仍是以测试牌临时生成。
- **角色能力未完成**：当前只有基础测试对局，骑士与神父的完整能力、资源和卡牌体系尚未实现。
- **Entity 分离**：玩家与卡牌仍共享 `EntityStore`，并由 `PlayerStore` / `CardStore` 在逻辑上包装。后续计划把它们拆成独立的领域模型与池，并引入类型化 handle；Buff 不进入 EntityStore。
- **AI 仍直接写选中状态**：`BehaviorTree` 是占位实现，当前会直接写 `selectedCardID_` / `selectedPlayerID_`。后续 AI 行为树应改为产出 `InteractIntent`，不再直接修改 Battle 的选中状态。
- **测试仍直接写选中状态**：`sk_test` 当前使用 `setSelectedCardID` / `setSelectedPlayerID` 驱动敌方行动。后续测试也要和 AI、玩家输入一样通过 `InteractIntent` 驱动，并删除这些仅测试使用的 setter。
- **Buff 可视化未完成**：Buff 目前只在逻辑层生效，还没有图标、层数和持续时间显示。
- **Buff 叠层策略未启用**：当前 `AttackPower` 仍按独立实例处理，尚未启用等级叠加。
- **Battle 事件队列未启用**：`events_` 相关代码仍处于边缘状态，后续需要在具体延迟/触发机制出现后重新设计。
- **测试尚无可执行断言**：`sk_test` 目前只打印战斗过程，适合观察，不足以作为自动回归保护。

## 目录结构

```text
Shields_Knight/
├─ CMakeLists.txt
├─ CMakePresets.json
├─ README.md
├─ docs/
│  ├─ PLAN.md              还没做的事
│  ├─ VERSION.md           版本时间线
│  ├─ DEVLOG.md            为什么这么改、否决与踩坑
│  └─ CONVENTION.md        版本、提交、文档和目录约定
├─ src/
│  ├─ main.cpp
│  ├─ include/             零依赖契约区
│  │  ├─ config/           资源、按钮、背景、颜色、区域配置
│  │  ├─ utils/            时间工具
│  │  └─ view/             屏幕与缩放适配
│  ├─ input/               MsgData / Input
│  ├─ platform/            窗口
│  ├─ render/              渲染与资源缓存
│  └─ logic/
│     ├─ logic.*           输入、状态机、渲染汇总
│     ├─ debug.h           F1 调试逻辑
│     ├─ intendEvent.h     意图定义
│     ├─ stateMachine/     GameStateMachine / IGameState
│     ├─ gameState/
│     │  ├─ gameState.*    Lobby / Select / Pause
│     │  └─ puGame/
│     │     ├─ puGameState.*
│     │     └─ logic/
│     │        ├─ battle/          阶段机、选中、战斗上下文
│     │        ├─ player/          PlayerStore
│     │        ├─ card/            CardStore
│     │        ├─ buff/            BuffStore
│     │        ├─ turnScheduler/   行动顺序与回合数
│     │        └─ settleRule/      卡牌结算规则
│     ├─ entity/           Entity / EntityStore（玩家与卡牌暂共享）
│     ├─ buff/             BuffPool / Buff 定义
│     ├─ button/           ButtonStore
│     ├─ behaviorTree/     AI 行为树占位
│     ├─ cardSettleRule/   卡牌结算公式
│     ├─ interact/         按钮与实体交互
│     └─ contract/         LayerOut / RenderData / StateContext
└─ tests/
   ├─ CMakeLists.txt
   └─ sk_test.cpp
```

## 文档

| 文件 | 内容 |
|---|---|
| `docs/PLAN.md` | 待办与后续方向 |
| `docs/VERSION.md` | 版本时间线 |
| `docs/DEVLOG.md` | 为什么这么改、否决了什么、踩坑记录 |
| `docs/CONVENTION.md` | 版本号、提交、自测和目录约定 |