# Shields_Knight 约定

> 本文件管「两条通道」「版本号」「文档分工」「提交格式」「自测」「目录约定」，不描述代码。
> 规则自 **V0.1.1** 起生效；§1「两条通道」、§7 三问、§8 应急提交自 **V0.1.7** 起生效。

## 1 两条通道：存档 / 发版

| | **存档**（日常） | **发版**（声明一个回退锚点） |
|---|---|---|
| 什么时候 | 随时，包括火急火燎 | 主流程跑通，且相对上一个 tag 有净改善 |
| 命令 | `git add -A` + `git commit -m "wip(<范围>): …"` | commit 带版本号 + `git tag -a` |
| 要动 md 吗 | **不动** | `VERSION.md` 一行 + §7 三问 |
| 占版本号吗 | **不占** | 占 |

> 判据：**发版 = 打 tag。没有 tag 的 commit 不占版本号，也不写 `VERSION.md`。**

## 2 版本号

`大.小.批次.批次内序号`，例 `V0.1.0.6`。

- **批次**：引入「改变后续代码形状」的改动——接口签名、数据归属、依赖方向。不是"改了很多代码"。
- **批次内序号**：同一批次里的迭代，含试错与修补。为 `.0` 时省略（`V0.1.1` 即 `V0.1.1.0`）。
- 一个版本 = 一到多个 commit，**以 git tag 为准**。工作区代表"上一版之后"，不占版本号。
- 版本号只出现在：git tag、commit subject、`VERSION.md`、`DEVLOG.md` 的版本手记标题。声明稳定版时 README 可有一行。**`PLAN.md` 不写版本号。**
- V0.1.1 之前编号不规则（3 段与 4 段混用），以 commit 信息为准，**不追改历史**。

## 3 发版 = 打 tag

- **判据**：回退锚点。主流程跑通，且相对上一个 tag 有净改善。**不要求零缺陷。**
- **跑不通主流程 → 不打 tag。** 它就不是回退锚点，也不需要 `UNSTABLE` 之类的新标记。
- 事后才发现某版有问题 → 在 `VERSION.md` 那一行加注记（`⚠ 已知缺陷：…`）。**tag 不删。**
- 默认**不声明稳定版**。声明时：README 写一行「稳定版：`Vx`」，另打 `stable/<版本>` tag。
- 与 README 不符的 `stable/` tag 可删（唯一特例，经过见 `VERSION.md` 脚注）。
- 发版用 **annotated tag**，message 写 2~3 行 release note。tag 记"当时这么声明过"，不删。
- V0.1.1 之前 tag 不齐全：不追认、不补打。**V0.1.1 之后漏打的照补。**

## 4 五份文档分工

| 文件 | 时间轴 | 只管 | 频率 |
|---|---|---|---|
| `README.md` | 慢变 | 是什么 / 怎么搭 / 怎么跑 / 一段现状 | 极低 |
| `PLAN.md` | 现在 + 将来 | 还没做什么 + 触发条件；**现在坏了什么也折成待办** | 每次任务 |
| `VERSION.md` | 过去（流水） | 版本 / 日期 / 一句话 | **发版时**一行 |
| `DEVLOG.md` | 过去（why） | 为什么这么改、否决了什么、踩了哪些坑、跨版本判据 | 有新判断时 |
| `CONVENTION.md` | 规则 | 本文件 | 极低 |

- **第二处出现同一事实 → 写指针，不复制。**
- 完成的事不进 `PLAN.md`；只有「改完又生出的待办」才进。
- `DIRECTION.md` 已删除（V0.1.1），**不再重建**。
- `DEVLOG.md` 的三条写入规则（版本手记 append-only / 方法论只增不删 / "现在"不进本文件）写在它自己的头部，**只有那一处**。

## 5 提交信息

```text
wip(<范围>): 一句话                      ← 存档，不带版本号
Vx.y.z <类型>(<范围>): 一句话主改动       ← 发版
```

类型取 `feat` / `refactor` / `fix` / `docs` / `chore` / `wip`。
body：一眼看不出「为什么 / 边界」时才写；一条一行，不重复 subject。

## 6 自测（改到看得见的行为时跑）

```text
□ Lobby → Select → PuGame：能进、Esc 能退
□ 背景：Lobby 显示大厅背景，Select / PuGame 显示牌桌背景，Pause 不换背景（露出下层）
□ 牌能拖动；拖出窗口松手不瞬移
□ 卡牌显示贴图；碰撞箱红框与素材对齐（`Contain` 的等比留白属正常）
□ 悬停时贴图放大 1.1 / 1.5 倍，命中框不缩放
□ 点牌的任意位置都能选中
□ Alt 走完一轮阶段，牌数不变
□ 反复进出 PuGame：手牌 4 张、位置归位
```

> 改动了任何「看得见的行为」→ **同一个 commit 里同步改本清单**。清单对不上现实 = 它已经失效。

## 7 发版三问（只在打 tag 时跑）

1. §6 那六条跑过一遍了吗？
2. `VERSION.md` 加了一行？`CMakeLists.txt` 的 `project VERSION` 对齐了？
3. `git diff --cached --name-status` 看过一眼？`.vscode/` / `build/` 没混进去？

## 8 应急提交

急的时候：**只写 commit，不动任何 md。**

```text
git add -A
git commit -m "wip(<范围>): 一句话"
```

不带版本号、不加 `VERSION.md` 行、不打 tag、不跑自测。
git 历史不会因为不写文档而丢失；文档是给人看的索引，不是正确性保证。
`wip` 开头的 commit **不占版本号**，所以不会污染 `VERSION.md` 的时间线。

## 9 目录约定

> 规则自 **V0.1.2.9** 起生效；判据与踩坑见 `DEVLOG.md` 同名手记。

### 三条不变量

1. **`include/` 是零依赖区。** 其中任何头只允许依赖：标准库、`SFML::System`、以及 `include/` 内部。禁止出现 `#include "logic/…"`、`"input/…"`、`"render/…"`、`"platform/…"`。
2. **头文件必须自足。** 每个 `.h` 单独编得过（自己 include 自己用到的每一个类型）。`.cpp` 可以靠传递。
3. **跨目录 include 一律从 `src` 起算**（`-I ${CMAKE_SOURCE_DIR}/src` 已就位）；同目录/子目录可用短名。不要再写 `../`。

### 目录与允许的依赖方向

| 目录 | 干什么 | 允许 include |
|---|---|---|
| `src/include/` | 零依赖区：基础类型、闭集词表、编译期配置、视图换算 | 标准库、SFML::System、`include/` 内部 |
| `src/input/` | SFML 事件 → `MsgData`（唯一产出者） | `include/` |
| `src/platform/` | 窗口与 OS：建窗、resize、IME | `include/`、SFML::Graphics/Window |
| `src/logic/` | 世界状态、状态机、意图结算 | `include/`、`input/msgData.h` |
| `src/render/` | `RenderData` → 屏幕 | `include/`、`logic/contract/` |
| `src/main.cpp` | 组装与主循环 | 全部 |


### 加文件前的三问

1. **谁写它？** 只有一个写者 → 跟写者走；一个写者都没有（闭集词表/常量）→ `include/`。
2. **它是不是"只由这一帧的物理输入决定"？** 是 → `input/msgData.h`。需要知道"现在是哪个状态"才能算出来 → 那是**意图**，归 `logic/`。
3. **它依赖外部系统吗？** 依赖 SFML::Graphics / OS 的，永远不进 `include/`。

### 命名

- 名字是**名词**，不是角色：`ButtonStore` / `EntityStore` / `StateStack` / `Cache` 好；`Manager` / `Controller` / `Handler` 不写。
- **同后缀必须同语义**：两个 `Store` 若一个是"唯一真相"、一个是"可重建的镜像"，就得有一个改名。
- **文件名必须等于内容**：`camera.h` 装 `Window`、`renderDataPu.h` 装 `RenderDataEntity`，都算违例。由于历史原因，暂时豁免这两个例子。
