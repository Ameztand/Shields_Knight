# Shields_Knight

一个基于 **SFML 3.1 / C++17** 的桌面游戏外壳，用来验证一套最小引擎骨架：

> **输入 → `MsgData` → 状态机 → `LayerOut` → `RenderData` → 渲染**
>
> 状态内部分三段：`ButtonInteract` / `EntityInteract` 认鼠标、`Battle` 认规则、`PuGame` 负责落笔与投影。

目标不是通用引擎，而是一个**能扛住自己项目**的最小引擎子集。

---

## 现状

能开窗、能画背景和按钮、能按 Esc 走栈、按钮能点。
窗口可自由缩放，画面等比不变形并自动留黑边。

`RenderData` 由三条轴拼成：`state_` 是栈序，`item_` 是每层一桶的条目，`Background_` 是帧级唯一一条背景。
状态只提交一份「陈述」（`LayerOut`：本层的条目 / 背景 / 回合数），由 `Logic` 汇合成一帧；`submitRender` 不再收 `StateContext`。
渲染层只认 `RenderDataItem` 和 handle，不认识 `Button` / `Entity`。

实体已接美术：卡牌与玩家按种类查表取图（`kAssetCardTable` / `kAssetPlayerTable`），缺图按 `AssetSpec::rgb` 回退纯色。

**交互**：按钮与实体各持一份指针状态——`ButtonInteract` 管按钮（悬停 / 按压 / 长按 / 点击事件），`EntityInteract` 管实体（悬停 / 按压 / 拖动）。仲裁是「按下时按钮优先；一旦按在实体上，指针归实体独占（捕获），直到松手或出窗」。拖动是锁存事件：越过 6px 阈值即持续 `Drag`，松手回槽。
`collisionBox_` 的写入收口在 `PuGame::updateCardLocation` 一处；布局只认「选中 / 按下 / 拖动」，悬停只影响渲染缩放。

**战斗**：`Battle` 只留阶段机、手牌名册与选中（`selectedCardID_` / `selectedPlayerID_`），不再认识 `MsgData` / `dt`，也不再写坐标。
`InteractIntent` 是每帧重建的投影：两个按钮 bool + `click` / `drag` 事件 + `heldID`。
点 `Confirm` 推进战斗阶段（仅 `Active` 阶段可点）：`Setup → Start → Active → End → Settle`，循环；`Setup` 阶段自动发一张牌，`Settle` 阶段结算选中的手牌。

**几何**：统一为 `Box`（`centre` + float 宽高），`Rect` 已并入；命中判定由 `Box::contains()` 自己提供。
悬停时**贴图**放大 1.1 倍、长悬停 1.5 倍（命中框不缩放）；选中 / 拖动直接把 `box.centre.y` 抬高（布局即真相），不再用 `RenderDataItem::offset_` 画偏移。

**调试**：`F1` 面板（全局生效）—— 左上角打印鼠标设计坐标，并让按钮与实体的碰撞箱常驻。点按切换、长按显示、松手消失。

**已知缺陷**（详见 `PLAN.md`）：实体悬停在按住期间冻结；`Pause` 覆盖 `PuGame` 时下层按钮仍绘制但点不中；拖动松手直接回槽，没有落点判定；手牌每轮 +1。

---

## 构建

### 前置

| 依赖 | 版本 | 本机路径 |
|---|---|---|
| MinGW g++ | 14.2.0 | `D:\vsCodeTools\mingw64\bin` |
| SFML | 3.1.0 | `D:\vsCodeTools\SFML-3.1.0`（MSVC 用 `D:\vsCodeTools\SFML-3.1.0-MSVC\SFML-3.1.0`） |
| CMake | ≥ 3.25 | `D:\vsCodeTools\cmake-4.4.4-windows-x86_64` |

路径不同时只改 `CMakePresets.json`，`CMakeLists.txt` 不用动。

### 命令行
```
cmake --preset mingw
cmake --build --preset mingw
build\mingw\bin\Shields_Knight.exe
```

### VS 2022

直接打开文件夹，选 `msvc` 预设（排在第一位，打开即默认）。Release 但带 `/Od /Z7 /DEBUG`，所以**能断点调试**。

### VS Code

装 **CMake Tools** 扩展，`Ctrl+,` 把 `cmake.cmakePath` 指向 `cmake.exe`。打开项目后状态栏显示 `mingw`，**F7** 构建，`F5` 调试。

### 产物

`build/<preset>/bin/` 是运行目录。`pic/` 与 SFML 的 dll 由构建自动拷入，**整个文件夹可直接拷走运行**——资源用相对路径 `./pic/...`，所以工作目录必须在这个 `bin/` 下（不是项目根）。

`pic/` **不入库**（见 `.gitignore`）：新克隆需自备该目录；缺失时渲染层回退为纯色方块，程序照常启动。

---

## 目录

```
src/
├─ main.cpp                 主循环：poll → Exit 判定 → tick → 提交快照 → render
├─ include/                 零依赖区：只依赖标准库与 SFML::System
│  ├─ common.h              Vec2 / Position
│  ├─ box.h                 Box（centre + float 宽高）+ left/top/right/bottom / leftFor/topFor / fitSize / contains
│  ├─ gameStateKind.h       状态闭集 ID + kStateCount
│  ├─ 闭集词表（身份 / 种类 / 阶段）
│  │  ├─ buttonHandle.h     按钮身份：每个具体按钮一个值，资源表与 switch 的键
│  │  ├─ buttonPhaseKind.h  按钮分组：四状态各 All + PuGameActivePhase（枚举已就位，尚未接线）
│  │  ├─ backgroundHandle.h 背景身份：Null / NullBackground / LobbyBackground
│  │  ├─ entityKind.h       实体大类：Null / Card / Player
│  │  ├─ cardKind.h         卡牌种类：testAOneSkill / testATwoSkill / …
│  │  └─ playerKind.h       玩家种类：testPlayer / testEnemy
│  ├─ config/               编译期配置数据（全部 constexpr）
│  │  ├─ assetTable.h       AssetSpec + 四张资源表（按钮 / 背景 / 卡牌 / 玩家，各按自己的 handle 索引）
│  │  ├─ backgroundTable.h  BackgroundConfig{Box, BackgroundHandle} + kBackgroundTable（按 handle 索引）
│  │  ├─ buttonTable.h      ButtonConfig{Box, ButtonHandle} + kButtonTable（状态 → 按钮表）
│  │  ├─ colorTable.h       ColorKey → 0xRRGGBB（render 层再转 sf::Color）
│  │  ├─ designView.h       世界分辨率 1920×1080
│  │  └─ rectTable.h        所有区域常量（按钮区 / 背景区；中心坐标）
│  ├─ view/                 像素 ↔ 设计坐标
│  │  ├─ screen.h           Screen：缩放、黑边、toDesign
│  │  └─ fit.h              缩放策略 Cover / Contain / Stretch；computeFit(Box)
│  └─ utils/
│     └─ time_clock.h       每帧 dt（秒，钳制 0.1s）：帧循环唯一的时间来源
├─ input/                   输入层
│  ├─ msgData.h             KeySta / MsgData / held()：纯数据，不含 SFML
│  └─ input.h|cpp           Input：五态判定 + 鼠标坐标映射（出设计区即 nullopt）
├─ platform/                窗口层
│  └─ camera.h|cpp          class Window（文件名待改 window.*；Win32 侧禁输入法）
├─ render/                  渲染层：只读 RenderData，不认识 Button / Entity
│  ├─ render.h|cpp          View/letterbox + 背景一次 + 按层拆 item；drawAsset 只吃 Box
│  │                        碰撞箱：debugPanel_ 全画，否则只画悬停的那个
│  └─ assetCache.h|cpp      四组纹理槽，各按 handle 索引；缺图按 AssetSpec.rgb 回退纯色
└─ logic/                   逻辑层
   ├─ logic.h|cpp           调度：输入 → F1 → 按钮 → 状态机 → 按层汇合成 RenderData
   ├─ debug.h               DoubleBool：点按切换 / 长按显示 / 松手消失（F1 用）
   ├─ intendEvent.h         Intend（意图闭集）+ clearIntend
   ├─ button/               按钮：纯配置 + 启用位表（无运行期态）
   │  └─ buttonStore.h|cpp  ButtonStore：一张按钮表（`Button` 已并入 `include/config/buttonTable.h`）+ phase + enabled 位表
   ├─ entity/               实体数据
   │  ├─ entity.h           EntityStatus（handle / kind / box / 悬停·长按阈值）+ 业务字段（hp·shield / section·atk）
   │  └─ entityStore.h|cpp  dense 池；registerEntitys 按 CardKind / PlayerKind 重载；getAllEntitys / getEntity / getEntityRef
   ├─ interact/             指针状态（过程量）：按钮与实体各一份，互不认识
   │  ├─ buttonInteract.h|cpp  悬停 / 按压 / 长按 / 点击（事件）；四个状态共用
   │  └─ entityInteract.h|cpp  悬停 / 按压 / 拖动（锁存事件）；只认 EntityStore
   ├─ stateMachine/         GameStateMachine（push/pop/replace/getStateAt）+ IGameState
   │  └─ gameState/
   │     ├─ gameState.h|cpp      Lobby / Select / Pause（四回调 + tick + submitRender）
   │     ├─ puGameState.h|cpp    PuGame：串 tick 顺序（按钮 → 实体 → 意图 → 战斗）+ 手牌布局落笔
   │     └─ puGameStateLogic/    PuGame 的内部件
   │        ├─ phase.h           Phase 枚举 + nextPhase（一局内的时间结构）
   │        ├─ interactIntent.h  每帧投影：按钮 bool ×2 + click / drag + heldID（Battle 的唯一输入）
   │        ├─ battleContext.h   BattleContext（Battle 的输入：InteractIntent& + EntityStore&）
   │        └─ battle.h|cpp      战斗：Phase 阶段机 + 手牌名册 + 选中
   └─ contract/             快照与帧上下文——render 唯一可见的 logic 目录
      ├─ renderData.h       RenderData（state_ + item_ + Background_ + debugPanel_ / mousePos_）
      ├─ renderDataItem.h   RenderDataItem（type_ / enumKind_ / enumSubKind_ + 单个 Box + 标志位）
      ├─ layerOut.h         LayerOut（一层的陈述：items_ / Background_ / bout_）
      └─ stateContext.h     StateContext（帧中段：意图 / dt / 输入）
```

---

## 工具链约定

| 场景 | 预设 | 说明 |
|---|---|---|
| VS 2022 | `msvc` | Ninja + MSVC x64。x64 环境由 VS 自动注入；**普通 PowerShell 里直接跑会捡到 32 位 cl.exe**，表现为 `SFML_DIR-NOTFOUND` |
| VS Code / 任何终端 | `mingw` | MinGW g++，编译器与 make 都写死绝对路径，不依赖环境变量 |

- 两个预设都显式指定 `SFML_DIR`，不靠 `CMAKE_PREFIX_PATH` 搜索（搜索会同时命中 MinGW 包和 vc17 包，选哪个靠运气）
- `CMakeLists.txt` 里有 x64 自检：32 位 MSVC 会在 configure 阶段直接给中文报错，不再是 `SFML_DIR-NOTFOUND`
- 源文件用 `file(GLOB_RECURSE ... CONFIGURE_DEPENDS)` 自动收集，**新增 `.cpp` 不用改本文件**。代价是 IDE 看不到显式文件列表，VS 会弹「建议修改 CMake 脚本」——一律取消

## 源码编码约定

- 所有源文件必须是 **UTF-8（无 BOM）**。`/source-charset:utf-8` 已开启，GBK 文件会报 C4819 / C2001
- VS 新建文件默认用系统 ANSI（GBK），保存时需选「编码保存 → UTF-8 无签名」
- 控制台输出**只用 ASCII**：执行字符集是 GBK(936)，与 UTF-8 终端不一致时中文（尤其全角标点）会乱码
- 调试输出统一用 `std::cout << ... << std::endl`，不混用 `printf`（`\n` 不保证 flush，`std::endl` 会）

---

## 文档

| 文件 | 内容 |
|---|---|
| `docs/PLAN.md` | 待办（只放还没做的事） |
| `docs/VERSION.md` | 版本时间线（版本 / 日期 / commit / tag） |
| `docs/DEVLOG.md` | 为什么这么改、否决方案、踩坑 |
| `docs/CONVENTION.md` | 版本号、存档/发版两条通道、文档分工、提交格式、自测、目录约定 |