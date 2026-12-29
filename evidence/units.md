# 编译单元与全局对象

发行程序的 CodeView 路径以 `★Illusion/Release/Illusion.pdb` 结尾，链接器版本为 9.0。Rich 记录中产品号 138、构建号 30729 的计数为 18。当前工程采用 Visual C++ 2008 SP1，并对 18 个 C++ 编译单元启用全程序优化。生成的 Rich 记录与发行程序相同。

PE 入口为 `0x0053E12E`。CRT 初始化后调用位于 `0x00401460` 的 `WinMain`。工程使用链接器默认入口选择规则。

## 源文件索引

下表按 LINK 的输入顺序排列。VCBuild 日志中的编译顺序可能相反。编号从 0 开始，对应[函数表](functions.tsv)。地址基于映像基址 `0x00400000`，长度只统计函数体。每个编译单元的独立函数在链接后占据一段连续的编号。编号 98 的 `moveBossTo` 由 `Boss.cpp` 定义。

| 编译单元 | 函数编号 | 首地址 | 函数体字节 | 职责 |
|---|---:|---:|---:|---|
| [Main.cpp](../Illusion/Main.cpp) | 0–3 | 00401000 | 1,100 | 全局对象、初始化和帧计时 |
| [Entry.cpp](../Illusion/Entry.cpp) | 4 | 00401460 | 90 | WinMain、保存及退出 |
| [Bullet.cpp](../Illusion/Bullet.cpp) | 5–6 | 004014f0 | 15,589 | 弹和激光的运动 |
| [Enemy.cpp](../Illusion/Enemy.cpp) | 7–11 | 00405340 | 12,662 | 敌机创建、轨迹和击破 |
| [EnemyShot.cpp](../Illusion/EnemyShot.cpp) | 12–14 | 00408710 | 35,327 | 道中弹幕、扇形弹和激光 |
| [Draw.cpp](../Illusion/Draw.cpp) | 15–18 | 00411290 | 19,427 | HUD、光标及场景渲染 |
| [Collision.cpp](../Illusion/Collision.cpp) | 19 | 00415fa0 | 5,569 | 场上更新和碰撞判定 |
| [Stage.cpp](../Illusion/Stage.cpp) | 20–29 | 00417580 | 25,605 | 关卡时序、练习及片尾 |
| [Menu.cpp](../Illusion/Menu.cpp) | 30–41 | 0041da40 | 20,826 | 标题、选人、输入名字及设置 |
| [Score.cpp](../Illusion/Score.cpp) | 42–49 | 00422d00 | 4,163 | 分数计算与数字绘制 |
| [Input.cpp](../Illusion/Input.cpp) | 50–52 | 00423d90 | 394 | 键盘、手柄和快捷键 |
| [Player.cpp](../Illusion/Player.cpp) | 53–62 | 00423f30 | 7,642 | 自机、射击、雷及续关 |
| [Item.cpp](../Illusion/Item.cpp) | 63–65 | 00425d90 | 2,248 | 掉落、收取及计分 |
| [File.cpp](../Illusion/File.cpp) | 66–78 | 004266b0 | 5,269 | 存档、设置、回放及资源加载 |
| [Math.cpp](../Illusion/Math.cpp) | 79–86 | 00427c00 | 696 | 随机数、数值运算及消弹特效 |
| [System.cpp](../Illusion/System.cpp) | 87–92 | 00427ef0 | 1,742 | 音量、播放、记录及返回标题 |
| [Boss.cpp](../Illusion/Boss.cpp) | 93–99 | 004285f0 | 12,128 | Boss 阶段、符卡和移动 |
| [BossShot.cpp](../Illusion/BossShot.cpp) | 100 | 0042b910 | 71,343 | Boss 弹幕 |

## 头文件与内联定义

| 文件 | 内容 |
|---|---|
| [define.h](../Illusion/define.h) | DxLib 与系统声明、菜单按键宏 |
| [struct.h](../Illusion/struct.h) | 数据结构与尺寸检查 |
| [function.h](../Illusion/function.h) | 函数声明及内联辅助函数 |
| [aim-player.inl](../Illusion/aim-player.inl) | `Bullet.cpp` 与 `Enemy.cpp` 共用的 `aimPlayerFrom` 定义 |
| [GV.h](../Illusion/GV.h) | 全局对象声明，对象定义位于 [Main.cpp](../Illusion/Main.cpp) |

## 全局对象

[globals.tsv](globals.tsv) 记录 154 个对象，共 2,401,507 字节，另有 38 字节对齐。存储范围为 `[0x008AC978, 0x00AF6E81)`，最后一个对象为 `extends[5]`。姓名输入光标的列和行分别位于 `0x00A295CC` 和 `0x00A295CD`，在工程中对应同一对象的两个字段。

[globals_pdb.py](../checks/globals_pdb.py) 从本次生成的 PDB 读取类型、数组尺寸和地址，并核对 MAP。游戏区的 9,221 处全局数据引用涉及 556 个不同地址，包含全部 154 个对象的起始地址。

## 源码与符号对应关系

- [Main.cpp](../Illusion/Main.cpp) 中的 `Clock` 每 60 帧计算平均耗时，直接向全局变量 `meanFrameMs` 累加样本。改用局部变量累加会影响寄存器保存时机。当前函数体为 239 字节。
- [Draw.cpp](../Illusion/Draw.cpp) 的 `RenderGame` 通过局部引用读取回放标记。[Boss.cpp](../Illusion/Boss.cpp) 结算时先更新本局收取数，再区分回放与正式记录。两处访问顺序影响访存指令。
- [dx.tsv](dx.tsv) 保留 59 个 DxLib 入口的初始暂名。初筛中 47 处只有一个候选，8 处有多个候选，4 处片段过短。最终名称根据 MAP、PDB 和 905 处游戏调用确定。例如，`Setup` 中原暂记为 `_limitFps` 的调用对应 `SetWindowIconID(100)`。
- `DeleteGraph` 和 `DeleteSoundMem` 的链接地址均为 `0x00462380`。PDB 记录的函数体来自 `DxSound.obj`。[File.cpp](../Illusion/File.cpp) 中的调用传入关卡背景图句柄，据此采用 `DeleteGraph`。

文件名、函数分组、类型名、字段含义和工程 GUID 属于重建工程的定义。
