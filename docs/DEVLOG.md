# Shields_Knight 开发手记

> 本文件记录 **过去**：为什么这么改、否决了什么、踩在哪里、试过什么错的。
> **「改了什么」由 git 与 `VERSION.md` 记录；「现在坏了什么 / 还没做什么」在 `PLAN.md`；「规则」在 `CONVENTION.md`。**
>
> **三条硬规则**
> 1. **版本手记 append-only**：新条目加在最上面，旧条目不改；计划与实际不符 → **新增一段**差异说明
> 2. **方法论只增不删**：失效就原地标 `已失效（自 Vx）` + 原因
> 3. **「现在」不进本文件**：缺陷、状态、待办都在 `PLAN.md`
>
> 写入前自问：**「这段话一年后还有用吗？」**
> V0.1.1 做过一次文档迁移（旧条目重排、`DIRECTION.md` 删除），此后按上述规则执行。

---

## 现行方法论

> 只增不删。跨版本有效，与具体代码形状无关。

### A 打包与拆分

**1. 生命周期一致 + 写者唯一 → 才该打包成一个 struct。** 有一条"否"就拆。

**2. 一个实例抽不出共性。** 等第二个实例出现再抽象。现在抽出来的"共性"，多半第一个实例的特例。

**3. 派生数据 vs 权威数据 → 决定要不要 Manager。**
- 派生（从输入 / 配置算出来，没有作者）→ 需要中心去算 → Manager 合理（`ButtonStore`）
- 权威（游戏逻辑写进去）→ 作者自己持有（状态持有的 `EntityStore`）
- 给权威数据安排代理作者，就是"别扭"的来源

### B 数据流与边界

**4. 分层 tick 顺序。** 状态机先 tick → 再结算意图 → 最后提交渲染。三个小项目才摸出来，最贵的一条。

**5. 数据与意图分离。** 黑板存"世界是什么"，意图存"我想让世界变成什么"。发意图的人不依赖执行的人，**谁读谁负责**。

**6. 快照装描述，不装对象（投影 vs 镜像）。** 判据：快照的头文件认识几个 domain 类型。认识越多，离"渲染层开始判断游戏规则"越近。
例外：`Entity` 现在很瘦，`vector<Entity>` 镜像暂时无害——但它有到期日。

**7. 栈是控制流，不是渲染清单。** "遍历栈 = 渲染层"只在"每个状态的可见物恰好等于它自己"时成立。
绘制顺序属于层（layer），不属于栈。

**8. 差异必须来自数据表，不能来自代码里的魔法数。** `1.3f` 是坏的（代码里拍脑袋），帧表里的 `offset` 是好的。两张矩形可以不等，但不等的原因必须在表里。

**9. `logic` 不该认识渲染类型。** 渲染只读描述。目前 `logic/` 只依赖 SFML System，不依赖 Graphics——这是最干净的那条线，别破。

### C 时序与增量

**10. dt 由帧循环算一次，对象只消费。**
"每个对象自己存 lastTime"只在每个对象每帧都被 tick 时等价；一旦跳过（暂停、眩晕、被覆盖），对象里的 last 会过期，恢复时一次把欠的时间全还回来。
差别不在减法，在**谁的记录不会过期**。

**11. 跨帧的量用 `+= dt` 累积，不用 `now - start`。**
累积只在被 tick 的那几帧增长 → 暂停、跳过、慢放全部自动正确。绝对差会把所有"没被 tick 的时间"算进去。

**12. 会动的东西用 float 坐标。**
`int` 每帧截断，扔掉的小数永远回不来：慢的会冻住（30px/s @60fps → 0.5px/帧 → 0），快的系统性偏慢，速度还随帧率变。

**13. 每帧全量重建是终态，不是妥协。**
实现上持有一个实例 `clear()` 后复用（`clear()` 不释放 capacity）。第二帧起零分配。

### D 工程节奏

**14. 触发条件驱动，不按"结构债最重"排。**
每写一个待办，必须能说出"什么条件到了才做它"。答不出就是"想做"，不是"该做"。

**15. 一次只动一条所有权边。**
搬家比新增贵，因为要重排所有人的邻居。搬之前写"行为清单"，搬完逐条对；允许丑的中间态。

**16. 无调用者的接口不写。** 答不出"调用者是谁、什么时候调"就不是接口，是负债。

**17. 边沿量与层级度要分层。**
只在 1 帧存在的量（`Falling` / `Rising`）的消费者不能待在条件门后面——`if (phase)` / `if (state)`
里的 `== Falling` 会永久丢掉落在门外的那些帧，症状是"有时点了没反应"，且和手速相关。
同理，数组顺序一旦被当作层级或优先级，删除策略就不能再打乱它（`swap-remove` 由此出局）。

**18. "空"只住一层。**
存储层用哨兵（`kind == Null` / 空槽位），接口层用 `nullptr`；两层都放哨兵就是两份真相，必须永远同步，
而没有任何东西保证它。顺带：`constexpr Entity Eentity = {}` 会要求类型是字面类型，
`std::vector` 成员与虚析构都进不来。

### E 过程量与事件

**19. 过程量有两种生命周期：状态（每帧有效）与事件（一帧有效）。**
名字必须标出来（`dragging` / `clickEvent`）；同一个字段混用两种语义，不是"重复触发"就是"永远不清"。

**20. 每帧重建的快照里，"只写一次"的字段就是 bug。**
要么每帧写，要么明确列进事件结构；`reset()` 也必须同时清快照，否则上层会重复消费过期值。
（`grabOffset` 只在按下帧写 → 中心贴鼠标；`reset()` 不清 `result_` → 过期事件。）

**21. 谁拥有数据，谁算派生。**
下游不要用"鼠标 − 抓取差"重新拼几何，也不要替拥有者判"是否在拖"。每搬一次派生，就要再搬一次它的生命周期。

**22. 状态要靠边沿推进，不要用状态反推。**
`dragging` 由鼠标位移累计决定；若用"实体位置变了"反推，而位置又要等 `dragging` 才写，就是死锁——拖不动且看不出为什么。

**23. 布局是规则状态的投影，过程量不进布局。**
悬停一旦参与 `riseID`，指针一动槽位就抖；按下时清悬停，又会下坠一帧。悬停只该影响渲染。

**24. 所有权按"谁需要"分布，不按"概念属于谁"集中。**
`Interact` 集中了"交互"这个概念的完整实现，代价是只有按钮的状态带不动它——这不是实现问题，是所有权判据选错了。

**25. 重构开工前先写一句"这次要让哪一类 bug 在结构上不可能发生"。**
写不出来，就是在同一个坑里换姿势。写了这句的几轮都收敛了（事件/状态分离、布局只认选中拖动），没写的就绕回来了（把交互集中到一个类）。

### 不能删的资产

| 资产 | 为什么 |
|---|---|
| `Screen` + `sf::View` letterbox | 正确且完整，能扛任意窗口尺寸 |
| 表驱动的可点注册表（`kButtonTable`） | 加一个按钮 = 加一条数据，不改流程 |
| 栈式状态机 + 四事件 | push / pop / replace 语义干净，覆盖层免费受益 |
| 双工具链 + 字符集处理 | 一份源码 MinGW / MSVC 都能编，VS 可断点，中文不乱码 |
| `logic/` 不依赖 SFML Graphics | 唯一的干净边界 |

---

## 踩坑记录

> 只追加。每条记"症状 → 根因 → 排查手段"。

### 前置声明的 class-key 必须和定义一致（LNK2019 的真凶）

`struct Button` 的定义，前置声明必须也写 `struct Button;`。

MSVC 把 class-key 编进 mangled name（`U`=struct，`V`=class），g++ 的 Itanium ABI 不区分。
结果：**g++ 链接通过，MSVC 报「找不到明明定义了的函数」**。

排查：对定义方和引用方的 `.obj` 跑 `dumpbin /SYMBOLS`，看括号里是 `class` 还是 `struct`。
这招对所有 LNK2019 通用，比重读代码快得多。

### 源码文件编码必须是 UTF-8 无 BOM

`CMakeLists.txt` 开了 `/source-charset:utf-8`，GBK 文件会报 C4819 / C2001。
VS 新建文件默认用系统 ANSI（GBK），要另存为 UTF-8。项目根 `.editorconfig` 已固定 `charset = utf-8`。

### 调试输出一律用 ASCII

执行字符集是 GBK(936)，VS Code 终端默认 UTF-8(65001)。中文要过「源码 → 执行字符集 → 控制台代码页」三关，全角标点尤其容易乱码；ASCII 零关。

### `printf` 与 `std::cout` 不要混用

`printf` 的 `\n` 只在连控制台时刷新，被重定向时是全缓冲；`std::cout` 的 `std::endl` 强制 flush。
混用会出现「cout 有输出、printf 没有」。

### 32 位 MSVC + 64 位 SFML = `SFML_DIR-NOTFOUND`

普通 PowerShell 里跑 `cmake --preset msvc`，会捡到 VS 的默认 `Hostx86` 工具链。SFML 包是 64 位，被 config 的架构检查拒绝 → `REQUIRED` 失败 → 没有 `build.ninja` → `cmake --build` 报「找不到 build.ninja」。

排查：看 `build/msvc/CMakeCache.txt` 里的 `CMAKE_CXX_COMPILER` 是 `Hostx64` 还是 `Hostx86`。
**`CMAKE_CXX_COMPILER` 一旦写进缓存就不会重新检测**，配错了必须删整个 `build/msvc`（VS 开着时删不掉，先关 VS）。

### 构建产物不一致会伪造出假的 LNK2019

`.obj` 是 11 天前的、源码是今天的，照样能链上去，然后报一个"符号不存在"。
判据：同一目录下所有 `.obj` 的时间戳应该在同一分钟内。不是就 clean 重建。

### `cd /d` 是 cmd 的，不是 PowerShell 的

PowerShell 的 `cd` 是 `Set-Location` 别名，没有 `/d` 参数 → `/d` 被当位置参数 → 报错。
PowerShell 里不需要 `/d`（本来就跨盘符）；路径有空格必须加引号。

### 移动项目目录后 `cmake --build` 报 CMakeCache / VerifyGlobs

**现象**：把整个项目文件夹改名或搬走（`build/` 跟着走）后：

```text
CMake Error: The current CMakeCache.txt directory .../test/.../build/mingw/CMakeCache.txt
is different than the directory .../新建文件夹/.../build/mingw where CMakeCache.txt was created
CMake Error: Not a file: .../build/mingw/CMakeFiles/VerifyGlobs.cmake
```

第二行的路径常显示成 `鏂板缓鏂囦欢澶筡…`：那是 UTF-8 的「新建文件夹\」被按 GBK 显示，`\`(0x5C) 被当作 GBK 尾字节吃掉了。**乱码只是显示，不是病因。**

**根因**：`build/` 里的 `CMakeCache.txt`、`Makefile`、`Makefile.cmake`、`VerifyGlobs.cmake`、`build.make` 全是绝对路径（本项目有 120 处源文件路径）。移动目录 = 缓存指向一个已不存在的位置；CMake 检测到不一致会硬报错退出，**不会自愈**。

**处置**：`cmake --fresh --preset mingw`（≥3.24），或删掉 `build/` 后重新 configure，再 `cmake --build --preset mingw`。只跑 `cmake --preset` 遇到过期缓存不会重建，必须先删或先 `--fresh`。

**判据**：`CMakeCache.txt` 里的 `CMAKE_HOME_DIRECTORY` 必须等于当前源码路径，不等于就说明这棵树是别处的。

**推论**：`build/` 永远不入库——入了 git，每个克隆者都会中同一招，报错里还会出现别人机器上的路径。`.gitignore` 里那条 `build/` 是对的。

### 位置语义改了，`setPosition` 的语义不会跟着改

`CollisionBox::pos` 从"左上角"改成"中心"之后，`sf::RectangleShape::setPosition` 仍然要**左上角**。
写成 `setPosition({ ety.left() - ety.collisionBox_.pos.x, ... })` 时 `pos` 两边抵消，结果恒为 `-w/2`：
四张牌全部画在 (-50,-50)，只剩画布左上角 50×50 露出来。
**判据**：改完出现"看得见但点不中"或"画对了点不中"，先比对绘制与命中是不是同一套派生边界。

### 一个变量的唯一赋值点被放在依赖它的条件内部（死锁 if）

`draggedCentrePos_` 初值 `Epos`，唯一赋值 `setDraggedCentrePos(...)` 写在
`if (getDraggedCentrePos() != Epos)` **里面** → 条件永假 → 锚点永远等于初值 → 拖不动。
**追法**：grep 出该变量的全部写入行，逐行看它是否在某个依赖它的分支内部。

### `const` 数据成员会让容器的整对象赋值静默失效

`const uint32_t handle_` 使隐式拷贝赋值被 delete → `entitys_[i] = e` 编不过，`std::sort` 同时不可用。
容器的元素类型不要加 `const` 成员，约束写在注释里（`entity.h:14` 已经是第三次踩）。

---

## 版本手记

> 倒序，最新在上。只记"为什么"；"改了什么"见 `VERSION.md` 与 git。

### V0.2.0 — 从引擎骨架转入卡牌对战原型

**判断**：项目已经不再处于“验证游戏框架是否成立”的阶段。战斗流程、卡牌结算、护盾破韧、Buff 归属和行动顺序都已经进入实际玩法路径，README 继续以引擎能力为主线会掩盖真正的产品重心。这次是阶段变化，不是普通的重构编号前进。

**落地**：
- Battle 的运行期数据访问收口到 Store：`PlayerStore` 管玩家，`CardStore` 管卡牌与手牌，`BuffStore` 管 owner→handle 和 Buff 生命周期；`TurnScheduler` 独立维护行动顺序和回合数。
- `BattleContext` 移除 `EntityStore`，只保留输入 Intent；Battle 不再直接读取实体池。
- `BuffPool` 与 `BuffStore` 分开：池负责 handle 到 Buff 实例，Store 负责玩家持有的 Buff 序列；`getBuff(handle)` 只做句柄解析，不承担所有权判断。
- README 重写为游戏视角，文档补充 Entity 拆分、AI 与测试改走 Intent 的后续方向。

**否决**：
- 继续让 Battle 直接持有或查询 `EntityStore`：这会让“数据归属在 Store”的边界永远只是命名变化。
- 把 Buff 挂进 `EntityStore` 或 `ButtonStore` 来复用渲染：EntityStore 会把 HUD 实例混入玩家/卡牌的渲染层级和命中优先级；ButtonStore 的 handle 来自静态表，无法为同 kind 的 Buff 动态生成多实例。
- 将 `getBuff(handle)` 改成每次检查 owner：所有权已经由玩家的 Buff 列表建立，handle 是能力凭证；需要校验的是写操作，尤其是移除操作不能先删除池再检查 owner。
- 本轮把玩家和卡牌物理拆成两个池：Store 边界先成立，类型化 handle 和 UI/交互尚未准备好，物理拆分留到后续。

**踩坑**：
- 旧 `PlayerStore::getPlayer` 直接转发池查询，卡牌也能从玩家 Store 取到；点击卡牌会被玩家分支截走。现在改为调用 `EntityStore::getPlayer` / `getCard` 的类型过滤，但这同时说明“共享池 + 领域包装”的边界仍然很薄。
- `TurnScheduler` 曾把 `bout_ == 0` 当成未初始化标志，而 `setup` 正是把回合数设为 0；首轮永远选不出行动者。之后补齐了首轮 `isFirst` 标记，并在重建顺序前清空 `roundOrder_`。
- 跳过结算交给调度器后，`phaseActive` 仍等待玩家操作，窗口里会卡在 Active；测试固定注入确认，掩盖了问题。跳过必须由阶段流程自动推进。

**边界**：
- 玩家和卡牌仍共用 `EntityStore`，类型过滤仍在实体池的 `getPlayer` / `getCard` 上。
- AI 行为树仍是占位，Battle 中的 AI 分支和 `sk_test` 仍直接写选中 ID；后续统一改为 Intent 输入。
- Buff 图标尚未显示；后续按动态渲染项处理，不使用静态 ButtonStore 承载同 kind 多实例。血条是固定实例，可继续走按钮渲染。
- AttackPower 当前仍为独立实例；事件队列尚未重新启用。

以上未完成项在 `PLAN.md` 继续跟踪，DEVLOG 不重复维护待办。

### V0.1.10 — 交互拆家：按钮与实体各持一份指针状态

**判断**：悬停 / 按压 / 计时是**过程量**，不该写在 `Button` / `Entity` 里；但"一个 `Interact` 同时管按钮和实体"会让只有按钮的状态（Lobby/Select/Pause）带不动它——因为实体那一半依赖 `EntityStore`。所以按**目标类型**拆：`ButtonInteract`（只认 `ButtonStore`）+ `EntityInteract`（只认 `EntityStore`），由状态自己编排。

**否决**：
- 把 `Interact` 上提到 `Logic` 做全局唯一：四个状态共用一份指针态，换状态要手动清悬停/按压，且 Logic 要重新认识按钮表和实体池——回到 V0.1.9 刚摘掉的位置。
- 单个 `Pointer` + `target` variant（按钮/实体二选一）：仲裁天然唯一，但简单状态被迫携带空 `EntityStore`，且命中顺序变成内部策略。

**落地**：`MouseL` 五态分派（Falling / DownS / DownL / Rising / Null）；`Drag` 是锁存事件，越过阈值即置位，松手或出窗结束；指针捕获——实体拖动期间 `handleInput` 直接跳过按钮；布局的抬升来源是「选中 → 按下 → 悬停」，悬停降为兜底，只影响渲染缩放。

**踩坑**（都是"过程量与派生量混在一起"的变种）：
1. `grabOffset` 只在按下帧写进结果快照，按住期间是 0 → 实体中心直接贴鼠标；
2. "是否在拖"用实体位置差判断，而位置又要等"是否在拖"才写 → 死锁，永远拖不动；
3. 布局用 `hoverID` 当抬升来源，按下时悬停被清 → 按下瞬间牌下坠一帧，松手再弹回；
4. `reset()` 只清成员不清结果快照 → 指针被按钮吃掉的那几帧，上层重复消费过期事件。

**边界**：悬停仍在 `Null` 帧更新（按住期间冻结）；拖动松手即回槽，没有落点判定；`Pause` 覆盖时下层按钮仍绘制但点不中。

### V0.1.9 — 交互抽离：`Interact` 只持鼠标事实，`Battle` 只持规则与选中

**现象**：`Battle` 同时管三件事 —— 阶段规则、手牌名册、以及"鼠标现在在干什么"（`CursorRefs` 的 held / hover / dragged / anchor / offset）。症状三处同源：① `collisionBox_.pos` 有三个写者（`reflowHandCard` 排位、`applyDragOffset` 加偏移、`submitRender` 的悬停抬高），顺序靠 `tick` 里四行的先后隐式约定，拖动位移每帧被下一行的 reflow 冲掉；② `handleMsg` 直接摸 `msgData` 与 `stateCtx.dt`，`Battle` 五个对外接口都拖着 `StateContext`；③ 拖到一半被删的牌留下悬空句柄。

**判断**：交互状态是**过程量** —— 只在一次交互内有效（按住期间 / 拖动期间 / 悬停期间），既不是权威世界数据，也不该进渲染快照。这补上了方法论 3 缺的第三类：派生 / 权威之外还有"过程量"。过程量归 `Interact`，`Battle` 只保留规则需要的**结果**（选中的是谁）。

**否决**：用事件队列通知"某张牌被删了，快清选中"。理由：事件有送达时机 —— 异步消费时那一帧仍悬空，同步派发等于直接改对方成员；而且只有一个观察者。改用池自查（`getEntity(id) != nullptr`）。句柄可能失效是 `EntityStore` 返回 `nullptr` 的固有成本，Unity 的 `Object == null`、Godot 的 `is_instance_valid` 同款。

**否决**：把"鼠标选中"按**类型**拆成 `heldCardID_` / `heldPlayerID_` 放在交互层。拆错轴 —— 需要同时存在的是"持久选中"与"临时按住"两种**生命周期**，不是"卡"与"玩家"两种类型。结果两个字段互相污染：点玩家把 `heldCardID_` 设成玩家 → `deriveRise` 的候选被占 → 悬停抬升全灭。最终按生命周期拆：`Interact::heldID_`（按下锁、松开清）与 `Battle::selectedCardID_`（跨点击持久）。

**落地**：`Interact::tick` 两态 switch（Normal / Dragging），拖动期不做命中、`hoverID_` 锁死；拖动写**绝对位置**（`mouse - grabOffset`），所以布局每帧全量重排也不打架 —— 布局先写、拖动后覆盖，被拖那张靠 `hasOffset` 把 rise 与 dragged 视作同一几何自动"占位"；`interactContext.h` 收 `{msgData, pool, dt}`；`BattleIntent` 从 7 字段收到 4（3 bool + `heldID_`），`Battle` 五个对外接口去掉 `StateContext`。

**踩坑**：改 `include/` 里的类型语义比改 `src/` 危险一个量级 —— 它被 30+ 文件包含。`Rect` 从"左上角 + int"改成"中心 + float"时构造函数丢了 `constexpr`，`rectTable.h` 的 12 个 `constexpr Rect` 全报 "not a literal type"（编译器救了这一半）；但**配置表坐标还是按左上角写的**，编译器一声不吭 —— 背景中心落在 (0,0)、整个 UI 偏 (-100,-40)。教训：改语义必须连配置数据一起改，编译绿不算过。

**踩坑**：`Rect` 并入 `Box` 后 `RenderDataItem` 只剩一个构造函数（默认 `ItemType::Entity`），按钮被构造成了实体。因为 `enumKind_` 是 `int` 且两种枚举值域重叠（`EntityKind::Card` = 1 与 `ButtonHandle::LobbyStart` = 1），按钮没报错、只是被当成卡 / 玩家画；handle 3~9 的按钮一个分支都不匹配、彻底不渲染。症状："有的按钮错位、有的消失，只有悬停红框位置是对的"。修法：构造函数带 `ItemType` 标签。

**踩坑**：拖动时选中框黄红交替。根因是"按下"被当成了"点击" —— `Interact` 每次 `Falling` 都报 `pressedThisFrame_`，而拖动也从 `Falling` 开始，于是每拖一次 `Battle` 就 toggle 一次选中。临时用"按住期间维持选中"压住；正解是分离 click 与 drag（见 `PLAN`）。

**边界**：click 与 drag 尚未分离 —— 拖动会改选中，且点按钮（非实体）会清空选中，做功能按钮之前必须先解决。手牌每轮 +1。`ButtonPhaseKind` 已有枚举但 `ButtonStore` 仍是一维（按状态），`PuGameActivePhase` 无人使用。

### V0.1.8 — 接缝换成「层提交陈述」：`LayerOut`、背景分轴、实体接美术

**现象**：V0.1.7 的 `submitRender(StateContext& ctx, vector<RenderDataItem>& out)` 有三处说不清：① `out` 是裸 vector，层只能交条目，交不了帧级标量——背景和回合数无处安放，只能挤进 item 或塞进 ctx；② `ctx` 在渲染路径上只被用来读 `buttonList`，而它按**栈顶**构造，非顶层的层拿到的是错的按钮表；③ 四个状态的 `submitRender` 还在 push 按钮，和 `Logic::updateRenderData` 重复。

**判断**：`submitRender` 的语义是「层提交自己的陈述」，那就该有一个结构化出参。判据是「帧级字段的装填者必须唯一」——不是把整帧 `RenderData&` 交给层（那样每层可写任何格子、最后写者胜），而是给每层一个**它自己的**出参 `LayerOut`，由 `Logic` 在一处汇合成帧。

**否决**：让某一层直接 `#include "logic/contract/renderData.h"` 并写 `renderData.bout_`。否决理由：帧级字段会退化成全栈共享的单格，写者不唯一；而且 `submitRender` 收 `RenderData&` 等于把整帧所有权下放给四个状态，权限大于需求。

**落地**：`layerOut.h` 定义 `{ enumLayerID_, items_, Background_, bout_ }`，`IGameState::submitRender(LayerOut&)`，`StateContext&` 从渲染路径退出；按钮投影彻底归 `Logic`（四个状态不再 push 按钮），`ButtonKind` 随之退役（它唯一职责是「是不是背景」这一 bit）；背景独立成 `BackgroundHandle` + `kBackgroundTable`（**按 handle 索引，不按状态**）+ `RenderData::Background_`，状态自己报背景、`Pause` 报 `Null` 表示不声明；实体种类拆两层（`EntityKind` 判别 + `CardKind`/`PlayerKind` 具体种类）进 `RenderDataItem::enumSubKind_`，`assetTable` 拆成四表；`fit.h` 主实现改成 float 原生 `computeFitImpl`，`Rect` / `Box` 各三行适配。

**踩坑**：`fit.h` 一度照抄出两份 26 行的 `computeFit`（`Rect` 版、`Box` 版），只差「宽高从哪来」和「中心怎么算」两行，策略 switch 与 `extraScale` 尾段全是复制品。加一条新 `FitPolicy` 要改两处；而 `extraScale` 尾段改一处漏一处时，症状是「按钮悬停位置对、卡牌悬停偏移」——只有把鼠标移到卡牌上才看得见。后改为一份 float 主实现 + 两个适配器。

**踩坑**：`Box::pos` 是**中心**、`Rect::pos` 是**左上角**，字段同名不同义。接美术时把 `Box::pos` 当 `Rect::pos` 传给 `computeFit`，贴图整体右移 `w/2`、下移 `h/2`，表现为「美术和碰撞箱错位」；而调试红框是用 `leftFor/topFor` 算的、位置正确，所以看起来像美术画错了。修法：`box.left()/top()`；同时给 `box.h` 的 `pos` 补上 `//中心坐标`。

**边界**：`RenderDataItem` 现在是 `type_ + enumKind_ + enumSubKind_` 三层 + `box_`/`rect_` 双份几何 + 6 个 bool + `hp_`/`shield_`，字段并集比 V0.1.7 更重。`bout_` 恒为 0（`battle.cpp` 写死），回合数还没有真实来源。`Pause` 不报背景也不上覆盖层，暂停时看到的是下层背景。

### V0.1.7 — 渲染快照逐层投影：`RenderDataItem` 统一载荷，`ButtonKind` / `ButtonHandle` 分轴

**现象**：`RenderData` 里装的是 `Button` 与 `Entity` 的**本体**，`render.cpp` 直接调 `leftFor(1.1f)`、读 `isHovered`、拿 `handle_ == selectedID_` 判选中，还要 `#include "logic/button/button.h"`。快照认识两个 domain 类型，渲染层已经在替逻辑回答"放大几倍"。

**判断**：快照装描述，不装对象（方法论 6）。判据是"快照的头文件认识几个 domain 类型"，这次从 2 降到 0：`RenderDataItem` 只带 `Box` + `int enumKind_` + 标志位，`ItemType` 区分 Button / Entity。

**否决**：给按钮加 `uint32_t handle` 当身份，照抄实体的 `handle_`。实体需要运行期句柄是因为**有外键**——`cards_` / `heldID_` 跨帧引用某一张具体的牌；按钮是配置表里的常量，点下去当场在同一个 switch 里处理完，没有外键。改成 `ButtonHandle` 枚举：**身份是代码里的一个分支就存 enum，是数据才存 id**。附带收益是 switch 保住了编译期检查，而 `uint32_t` 会让拼错的数字静默通过。

**否决**：资源表继续按 `ButtonKind` 索引。五个 UI 按钮共用 `NormalUIButton` 一格，就全画成同一张图；两张背景（`background.png` / `background_null.png`）塌成一个 `Background` kind，只能填一个 path。改按 `ButtonHandle` 索引后，"每个身份一张图"成为默认，也不需要再单独开一个 `BackgroundKind`。

**落地**：按钮的投影从状态的 `submitRender` 上移到 `Logic::updateRenderData`。理由是 `ctx.buttonList` 是**栈顶状态**的按钮，不是"这一层"的按钮——放在状态里，Pause 压栈后 PuGame 层会拿 Pause 的按钮再画一遍；而 Lobby / Select / Pause 的 `submitRender` 全空就是没按钮。按钮是 `ButtonStore` 的派生数据，`Logic` 持有全量，按层取即可。

**踩坑**：背景改成 item 之后，`PuGame::submitRender` 先 push 实体、再 push 按钮（含全屏背景），背景画在红方块之上——红方块"画了但看不见"。`std::cout` 能证明画了，证明不了看得见。**层序不能靠 push 顺序**：它取决于配置表里两行的排列，对调一下画面就变。

**踩坑**：`for (const auto& sta : getStaStack()) getState()->submitRender(...)` 里 `getState()` 永远取栈顶。两层栈时两次都提交 Pause，下层世界从未进过快照：暂停时黑屏，把 Pause 背景注释掉就全黑。单层栈时恰好正确，所以只在暂停时显形。补 `GameStateMachine::getStateAt(index)` 才修掉。

**踩坑**：`Rect` 同时声明了 `constexpr Rect(Position,int,int)` 和 `explicit Rect(Position,int,int)`。C++ 不按 `constexpr` / `explicit` 区分类重载，签名相同就是重定义；而 `common.h` 被 `box.h` / `entity.h` / `button.h` / `msgData.h` 一路 include，36 个 TU 一起挂。**动 `include/` 之后先全量 syntax check，再动 `.cpp`。**

**边界**：背景仍是每个状态各 push 一条全屏 item，Pause 层会盖住下层实体；`RenderDataItem` 是字段并集（`box_` / `rect_` 二选一、六个 bool 分属两类、`hp_` / `shield_` 仅玩家）。两条都进了 `PLAN.md`。

### V0.1.6 — 数据归属收口：`PuGameData` 退场，实体池改 dense

> `V0.1.5` 只落了阶段机（`Phase` + 单点 switch），没动数据归属，手记并入本条。

**否决**：给 `EntityStore` 交出 `std::vector<Entity>&`。外部一次 `erase` / `push_back` 就让
`HandleToIndex_` 与 `entitys_` 脱钩，而"handle↔下标同步"是这个类唯一的职责。改成：全池只给
`const&`（`getAllEntitys`），改动走单体可写入口 `getEntityRef(handle)`。

**否决**：swap-remove 删除（与末尾互换）。它打乱数组顺序，而顺序正被当作**层级**（渲染层叠次序）
和**选中优先级**（取最后一个命中 = 视觉最上层）使用。改用 `erase`：保持创建序；代价 O(N) 在 N=10 时无感；
而且"整个重建索引"不会漏更新——逐项更新漏一行是静默错误（map 指向错槽，改到的不是那张牌）。

**落地**：`Entity` 保持 POD，几何收进 `CollisionBox`（`pos` 是中心）；派生边界 `left/top/right/bottom`
与绘制专用 `leftFor/topFor/shapeSize(scale)` 共用同一份定义。

**边界**：`cards_` 仍与池子脱钩（`deleteEntitys` 不清名册），`onEnter` 未复位；两条见 `PLAN.md`。

### V0.1.4 — `Data` 退场：意图出黑板、帧上下文收口、dt 回到帧循环

**现象**：`Data` 一个类同时装着四样东西——时间戳与 dt、本帧输入、意图（`gameIntend`）、按钮快照（`buttons_`）。状态只要拿到 `Data&` 就能顺手读时间、读输入、写意图、读按钮；四个生命周期入口那条"只该碰世界状态"的纪律纯靠自觉。同一类问题还有第二处：`buttonStore.cpp` 用绝对差、`entityStore.cpp` 用 `+= dt` 算悬停，暂停期间按钮的长悬停仍会触发。

**判断**：`Data` 里没有"数据"，只有三件**机制**：一个时钟、一份本帧输入快照、一组被下游读的派生量。写者和生命周期都不同，按方法论 1 该拆。而且"一帧的上下文"应该是一个**每帧新建的值**，不是跨帧存活的唯一实例——后者一定会被当黑板用。

**落地**：
- `logic/intendEvent.h`：`Intend` 独立，归 `Logic` 持有；状态只拿 `Intend&`，写意图不必再绕黑板。
- `logic/contract/stateContext.h`：`StateContext{ Intend&, const double dt, const MsgData&, const std::vector<Button>& }`，四个字段来自四个所有者，**装配点只有一个**（`Logic::tick`）。
- `IGameState` 四事件 + `tick` 全改吃 `StateContext&`：状态再也拿不到 `getNow()` / `getDeltaSec()` / `pushMsgData()`，"签名即权限"从注释变成类型。
- `include/utils/time_clock.h`：`tick()` 产出**秒**（`*0.001`）+ 钳制 0.1s + 负值保护，`now()` 一帧只取一次；main 变成 `const double dt = clock.tick();`。
- `PuGame::tick` 里的选中 / 拖动 / 悬停整块搬进 `puGameStateLogic/battle.{h,cpp}`，签名为 `Battle::tick(StateContext&, BattleContext&)`；`PuGame` 从 233 行降到约 96 行。
- `logic/dataStore.h` 删除。

**否决**：① 让 `Data` 改名 `WorldCache` 并负责搭 `ctx`——`StateContext` 的四个字段来自四个所有者（`Logic` / 时钟 / 输入 / `ButtonStore`），谁搭它就得认识这四家，等于把刚拆的 hub 换个名字装回去；② dt 留在 `Data` 里由 `Logic` 更新——那样 `ButtonStore` 必须继续认识黑板，"dt 由帧循环算一次"（方法论 10）就还是注释；③ 只动 `StateContext` 不动时钟——`TimeClock::now()` 与 `Data::updataNow()` 本来就是同一个时钟的两半。

**边界**：这次唯一被踩出来的坑是单位——`TimeClock::tick()` 第一版漏了 `*0.001`，一帧后的 `hoverTime` 就超过 1.0 秒阈值，两级悬停塌成一级；已补换算、钳制与负值保护，但 `reset()` 仍未复位 `lastNow_`（靠负值保护兜住，重置后损失一帧）。`RenderData` 里仍是 `Button` / `Entity` 本体，镜像是下次的事。

### V0.1.3 — 美术资源从「运行前提」降级为「可选输入」

**现象**：`render.cpp` 里 `loadFromFile` 写在按钮循环内、每帧执行；背景用 `static sf::Texture` + `loaded` 标志，失败后每帧重试并刷屏。

**判断**：美术资源应当是可选输入，不是运行前提。缺图时按 `kind` 回退纯色，程序照常跑。

**落地**：`AssetSpec{ path, policy, rgb, extraScale }` 进 `include/config/assetTable.h`（零依赖区，不许出现 `sf::Color`/`sf::Texture`，颜色只存 `0xRRGGBB`）；纹理与加载状态在 `render/assetCache.*`，只在 `onEnter` 加载一次，失败各报一次、**永不重试**；背景与按钮共用 `drawAsset` 一条路。

**否决**：① 继续用 `static` 纹理——多状态无法各自加载，且失败会逐帧重试；② 把 `sf::Color` 写进 `include/`——破零依赖不变量；③ 保留 `if (kind == lobbystartButton)` 特例——kind 一多就退化成 switch 地狱。

**边界**：`1.3f` 从代码挪进配置表（方法论 8）；但绘制区仍比命中区大 30%，这次没修，`PLAN.md` 里仍标着。

### V0.1.2.1–.9 — 结构重构：目录按「谁写它」重整

> 改了什么见 `VERSION.md` 与 git；这里只记为什么。

#### 为什么按「谁写它」分，而不是按层或按文件类型

**否决一：按调用方（层）分。** `common.h` 被 12 处引用、分属 4 个目录；按层放会让另外三层反向依赖它。`#include` 是文本包含，不是依赖承诺——**读者可以很多，作者通常只有一个**。

**否决二：按文件类型分（声明 / 配置）。** `ButtonConfig` 同时是声明和配置，`Button` 同时是声明和运行期态，按类型分必然逼同一个概念横跨两处。`include/` 原来的病就是这么来的：`config_button_table.h` 为了一个 `size_t` 常量，去 include 一个满是虚函数的接口。

**现行判据：先问「谁能改它」。** 唯一写者 → 跟写者走；无写者（闭集词表/常量）→ `include/`；需要知道"现在是哪个状态"才能算出来的 → 那是意图，归状态。

#### 准入测试：`include/` 的资格是编出来的，不是聊出来的

只给 `-I src/include` + SFML 路径，对每个头跑 `g++ -fsyntax-only -x c++`，编得过才有资格进 `include/`。这把"该不该放这"从判断题变成执行题——`renderData.h` 就是被这条挡在门外的（它认识 `Button` / `Entity`）。

#### 踩坑：`IInputLayer` 不是接口，是命名空间

- 全仓库 **0 处** `IInputLayer&/*`（虚表一次没被用过），却有 **40 处** `IInputLayer::KeySta` 这类限定名。
- 它是 logic 层唯一的 SFML 泄漏源：`logic.h → dataStore.h → IInputLayer.h → screen.h → SFML`。拆出 `input/msgData.h` 后，`logic.cpp` 只给 `-Isrc` 就能编过。
- 结论：**数据契约要独立成头**，别寄居在一个用不上的接口里。接口留不留，等有第二个来源再定。

#### 踩坑：`<array>` 不带 `uint32_t`，`<vector>` 不带 `size_t`

V0.1.2 引入 `EntityHandle{ uint32_t id; }` 后，MinGW 有 5 个 TU 编不过，MSVC 却编得过——因为 `<memory>` / `<iostream>` / `SFML/Graphics/RenderWindow.hpp` 恰好会带出 `uint32_t`，谁先 include 谁就活。
判据：**头文件必须自足**；`.cpp` 靠传递可以接受。

#### 踩坑：`class State` 装的是栈

类名叫 `State`，内容是 `vector<unique_ptr<IGameState>>`，而"状态"的基类也叫 `IGameState`——文件和类、类与基类三方撞词。改名 `GameStateMachine` 后，文件、类、职责三者对齐。

#### 改名对照（本文历史条目保持原名，不追改）

| 旧 | 新 |
|---|---|
| `IInputLayer::MsgData` | `MsgData`（`input/msgData.h`） |
| `IGameState::GameSta` + `kStateCount` | `GameStateKind` + `kStateCount`（`include/gameStateKind.h`） |
| `ButtonID` | `ButtonKind`（`include/buttonKind.h`） |
| `ButtonManager` | `ButtonStore`（`logic/button/`） |
| `EntityManager` | `EntityStore`（`logic/entity/`） |
| `class State` | `GameStateMachine` |
| `include/type_render_data.h` | `logic/contract/renderData.h` |
| `include/type_render_entity.h` | `logic/contract/renderDataPu.h` |
| `include/context/stateContext.h` | `logic/contract/stateContext.h` |
| `include/config_design_view.h` | `include/config/designView.h` |
| `include/config_rect.h` | `include/config/buttonTableRect.h` |

### V0.1.2 — 种类 / 实例 ID 分离

> 改了什么见 `VERSION.md` 与 commit；这里只记为什么。

#### 为什么把 `EntityID` 拆成 `EntityKind` + `EntityHandle`

原 `EntityID` 的实际语义是"这是什么"（种类），却被 `setoff` 当成"这是哪一个"（实例）用：
`std::unordered_map<EntityID, int>` 一张表只有一格，等于默认了「每种类最多一个实例」。
注册第二个同种实体时 `setoff[id] = i` 直接覆盖，前一个槽既不会被 `deleteEntitys` 回收、`kind` 也还是活的——
**泄漏槽继续被渲染、被命中，但表里查不到它**。往卡牌推进时这一步必然要拆（同名牌多张）。

结论：**标量与序列走 `PuGameData`（选中 / 悬停 / 拖拽锚点），实例本体留在 `EntityStore` 的槽里，两边用 handle 当桥。**

#### 踩坑：`Entity temp = manager.getEntity(id)` 是拷贝

`getEntity` 返回 `const Entity&`，但声明成 `Entity temp` 就是拷贝初始化，改 `temp.pos` 改的是栈上的副本，
池子一个字节没动。症状是「拖动完全没反应」，和「没写这段代码」长得一样；编译器只给一个「设了但没读」的警告。
修法：拷贝出来 → 改 → `setEntity` 写回。`getEntity` / `setEntity` 必须成对。

#### 踩坑：单位差 1000 倍

`Data::getDeltaSec()` 是**秒**，而 `Entity::hoverThreshold` 当初按毫秒写 `200.0` → 长悬停要连续悬停 200 秒才亮。
判据：**跨层传时间量时把单位写进变量名**（`dtSec` / `nowMs`），别靠注释——注释会过期。

#### 踩坑：`assert` 在本工程里是空的

`CMakeLists.txt` 强制 `Release`，`CMAKE_CXX_FLAGS_RELEASE` 自带 `-DNDEBUG` / `/DNDEBUG`（见 `build/*/CMakeCache.txt`），
`assert` 整句被编掉、不报错。自检一律手写 `if (!cond) { std::cout << ... }`。

### V0.1.1 — 实体归状态持有

> 改了什么见 `VERSION.md` 与 commit；这里只记为什么。

#### 为什么放弃「实体进 GameData」的原计划

V0.1.0.6 的设想是：实体搬进 `PuGameData`，渲染走 `collectView` + `View`。
实际做成的是：实体留在 `EntityStore` 里，只把**持有者**从 `Logic` 换成状态自身。

判据见方法论 3：`EntityStore` 现在有**真实职责**（槽位复用 `freeList_` + ID→下标 `setoff`），
而原计划的三条理由（状态够不着 / 需维护注册三件套 / 生命周期不跟状态）在持有者改变后**全部消失**。

**给未来的自己**：想拆它之前，先看它现在有没有职责。

#### 为什么接缝叫 `submitRender` 而不是 `collectView`

原设想是"`Logic` 遍历整个栈，每个状态 `collectView` 往 `View` 里 push"。
实际是"`Logic` 只调**栈顶**的 `submitRender`，各状态往自己那一格写"。

差别在**载荷**：现在是 `vector<Entity>` **镜像**，不是中立的投影。
镜像暂时无害（`Entity` 只有 `ID / pos / vel / w / h / speed`），
但 `Entity` 长出 `hp / alive / animTime` 那天，渲染层就会拿到逻辑专属字段——那时必须改投影。
**红线**：哪天想在 `render.cpp` 里写 `if (hp <= 0)`，就是改投影的信号。

#### 为什么 `renderData` 留在 `Logic` 成员上（不改成每帧局部）

`Logic::updateRenderData()` 只填栈顶那一格，而 `renderData` 是 `Logic` 的**成员**（不是每帧新建）。
所以暂停时 `entitys_[Pause]` 被填空，`entitys_[PuGame]` **保留上一帧的值**；渲染遍历整个栈时照样画出 PuGame 的实体。

效果是对的（世界冻结仍可见），但**它是"旧值没被清"这个副作用**。
哪天为了"单帧唯一真相"把 `renderData` 改成局部变量，**世界会在暂停时消失**——而且很难查。

#### 计划与实际的差异：`Entity::alive` 没有落地

- V0.1.0.6 里写的"临时裁决者 `Entity::alive`"**没有落地**；`Entity` 上没有 `alive` 字段（身份字段只有 `ID`）。
- `deleteEntitys` 只把 `ID` 置 `Null`，实体仍在 `vector` 里，`submitRender` 整份交出 → 死槽会被画出来。
  这条差异的现状与待办见 `PLAN.md`。

#### 为什么重排文档：PLAN 只留待办

V0.0.0–V0.1.0 只有一份 `README_PLAN.md`（已完成 / 版本记录 / 已知问题 / 重构目标）。
V0.1.0.1 拆成 README + PLAN + DEVLOG 时，PLAN 把版本记录和已知问题一起带走了；
后来状态矩阵、缺陷表、死代码表、迁移执行单继续往 PLAN 里堆，PLAN 变成了五合一。

V0.1.1 起按时间轴分家：

- `VERSION.md`：版本流水（版本 / 日期 / commit / tag）
- `PLAN.md`：只放待办
- `DEVLOG.md`：为什么、否决、踩坑
- `CONVENTION.md`：规则

#### 为什么删掉 `DIRECTION.md`

它原本是"一次性的 AI 指南"，V0.1.0.6 才加，V0.1.1 就删。内容分三处：
次序 / 触发条件 → `PLAN.md`；判据 / 否决 → 本文件；版本流水 → `VERSION.md`。
留着它只会多一个会过期的"第二真相"。

---

### V0.1.0.7 — dt 与 float 坐标

#### 为什么 dt 中央算一次

"每个对象自己存 `lastTime`"只在**每个对象每帧都被 tick** 时等价。
一旦跳过（暂停、眩晕、状态被覆盖），对象里的 `last` 会过期，恢复时一次把欠的时间全还回去。
`Data` 里那个 `last` 每帧都被刷新——差别不在减法，在**谁的记录不会过期**。

#### 为什么坐标必须 float

`int` 每帧截断，扔掉的小数永远回不来：
慢的会冻住（30px/s @60fps → 0.5px/帧 → 0），快的系统性偏慢，而且速度随帧率变。

`300px/s ÷ 60fps = 正好 5.0` 恰好掩盖了这个问题——换成 250 或 144fps 立刻暴露。
**验收 dt 生效的唯一方法**：锁 30 帧和锁 144 帧，走一样快。

#### 输入法会吃掉 WASD

中文输入法处于中文态时，字母键被 IME 拿去组词，游戏收不到。
修法：`ImmAssociateContext(hwnd, nullptr)` 建窗后调一次（`imm32` 要进 CMake 的链接列表，MinGW 的 `#pragma comment(lib)` 无效）。

---

### V0.1.0.6 — 状态生命周期四事件

> 当时的设计意图是 `collectView(View&)` 成为接缝；**实际最终改为 `submitRender`（只提交栈顶），见 V0.1.1 手记**。

#### 为什么加 `onSuspend` / `onResume`

「进入暂停就 `cnt /= 2`」这种规则：不该写进 `Pause`（UI 不该懂游戏规则），也不该在每个触发暂停的调用点手写（规则会散落）。

**缺的不是接口，是状态机的「被覆盖」事件。** 补上之后规则只有一份，任何覆盖层（背包、对话框、商店）压上来都自动生效。

生命周期调用序列：

| 动作 | 序列 |
|---|---|
| 启动（栈空） | `Lobby.onEnter` |
| replace（栈 1） | `旧.onExit` → `新.onEnter` |
| push（栈 1） | `栈顶.onSuspend` → `新.onEnter` |
| pop（栈 2） | `栈顶.onExit` → `新栈顶.onResume` |
| pop（栈 1） | `旧.onExit`（栈空，无 resume） |
| 暂停中重开（栈 2） | `Pause.onExit` → `PuGame.onResume` → `PuGame.onExit` → `新.onEnter` |

**最后一行是坑**：`replaceSta` = `popSta` + `pushSta`，所以「恢复」紧接「销毁」。
`onResume` 里不要放必须持久、必须成对的逻辑。

各回调的职责判据：**对象还活着吗？**

| 情形 | 回调 |
|---|---|
| 新建 / 销毁 | `onEnter` / `onExit` |
| 活着但被盖住 / 重新露出 | `onSuspend` / `onResume` |
| 每帧 | `tick` |

#### 为什么 `GameData` 不放进 `Data`

判据是方法论 1：生命周期是否一致？写者是否唯一？

`now_` / 输入快照 / 意图是「每帧被覆盖」，`cnt` 是「跨帧累积」——不一致，拆。
`Data` 的身份是**本帧通信板**，不是世界状态。它叫 `Data` 是因为最初「什么数据都往这放」，但内容其实已经很专一。

---

### V0.1.0 — 逻辑层 + 按钮为什么重做

#### 这版做了什么

- 新增 `src/logic/`，把主干接通：`Input → Logic::tick → RenderData → Renderer::render`
- 状态机：栈式 `Lobby / Select / Pause / PuGame`，`onEnter/onExit` 成对，`push/pop/replace` 时按钮随之挂载/卸载
- 按钮表驱动：`ButtonConfig`（区域 + ID，静态配置）与 `Button`（运行时态）分离
- 状态机 `tick(Data&)` 只读黑板快照，不再直接吃输入结构体

#### 按钮版 v1（错的）

`class Button` 持有 `isHovered / isPressed / hoverStartTime`，
由状态的 `onEnter` 注册、`onExit` 销毁，配一个 `ButtonStore`。

**结果：写不下去。** 三个症状：

- 悬停/按下本是**输入派生**，却被存进控件 → 必须有注册 / 同步 / 销毁三件套
- 渲染快照在注册那一刻生成、之后不再更新 → 点击无视觉反馈
- 状态自己维护按钮列表，和 `kButtonTable` 表重复硬编码

**根因：** 把"每帧都变的派生数据"存进了"跨帧存活的对象"。
生命周期不一致 → 必然需要一个协调者（`ButtonStore` 就是那个被迫诞生的角色）。

#### 按钮版 v2（现行判断）

**按钮不是控件，是"表 + 每帧由输入算出的当帧快照"。**

- 静态：`ButtonConfig{ area, ID }` 放 `kButtonTable`（表驱动，状态不持有）
- 动态：`Button{ 悬停/点击/长按/长悬停 }` 每帧由输入统一算
- 语义：按钮只产 `ButtonKind`，**翻译成什么意图由状态决定**，按钮不知道游戏语义

**判断一条"该不该打包成 struct"的规则** → 升级为方法论 1。

#### 其他这版的决定

- **鼠标并入五态**：输入层 `translate()` 里鼠标左键与键盘共用同一套 `Falling/DownS/DownL/Rising` 判定（`COUNT = KeyCount + 1`）。鼠标不该单独写一套状态机。
- **退出交给状态机**：`main` 不再直接判 Esc 退出，改为 `logic.Exit()`（状态栈空）。
- **主循环四段式**：`poll → Exit 判定 → tick → commitRenderData → render`。

#### 黑板：局部反推全局

起点是局部黑板（一个模块内的共享状态），几个项目后反推成全局黑板。关键的区分：

- **逻辑上的全局**（好）：本帧本游戏的全部知识，所有决策都从它读。
- **物理上的全局**（坏）：单例 / `static` / 谁都能拿到的 `GetData()`。

**规矩**：黑板是"逻辑上的唯一知识源"，但必须是"**物理上的私有成员 + 显式传参**"。
一旦某个模块能绕开参数拿到黑板，它就变成了隐式依赖。

---

### V0.0.x

初始化 / 输入重构（`IInputLayer` + 五态 `KeySta`）/ 时间组块（`TimeClock`）。无决策记录。

---

## 唠嗑

上面的信息多数是 ai 提炼总结。因为这是第一次写开发文档，让 ai 反推文档经历过。

其实非常痛苦，因为我直接把上一个小项目的架构照搬过来，体量不匹配，光是抽象出一个按钮适配就走了不少弯路。试过状态自己持有、logic 持有状态注册，最后走适配器。

基本上，就是打通了数据流，勉强能编译运行。不管了，先交 git 睡觉，有啥待办 bug 什么的明天再说。

2026.10.19 01:15
