# 从主循环到各个编译单元

原版的 CodeView 记录保留了项目目录末尾的 `★Illusion/Release/Illusion.pdb`。文件头给出的链接器版本是 9.0，Rich 记录里产品号 138、构建号 30729 的计数恰好是 18。这里将游戏拆为 18 个开启全程序优化的 C++ 编译单元，交给 Visual C++ 2008 SP1 后能够重现原版的 Rich 记录。

Windows 从 `0x0053E12E` 的运行库启动代码进入。CRT 初始化完成后调用 `0x00401460` 的 `WinMain`，后者才是游戏入口。工程让链接器按默认规则选择入口。

## 哪段代码在哪个文件

表格按 LINK 接收对象文件的顺序排列。VCBuild 日志里的编译进度可能与此相反。编号对应[函数表](functions.tsv)，从 0 开始。地址按映像基址 `0x00400000` 计算，长度只计函数体。编号 98 的 moveBossTo 在 Main.cpp 中定义，最终地址落在两段 Boss 代码之间。编译单元、源码定义顺序和成品地址顺序是三个不同概念。

| 编译单元 | 函数编号 | 首地址 | 函数体字节 | 职责 |
|---|---:|---:|---:|---|
| [Main.cpp](../Illusion/Main.cpp) | 0–3、98 | 00401000 | 1,306 | 全局对象、初始化、帧计时与 moveBossTo |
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
| [Boss.cpp](../Illusion/Boss.cpp) | 93–97、99 | 004285f0 | 11,922 | Boss 阶段、符卡及漫游 |
| [BossShot.cpp](../Illusion/BossShot.cpp) | 100 | 0042b910 | 71,343 | Boss 弹幕 |

## 头文件与全局数据

[define.h](../Illusion/define.h) 引入 DxLib 和系统声明并定义菜单按键宏。[struct.h](../Illusion/struct.h) 定义类型，包含尺寸检查。[function.h](../Illusion/function.h) 汇总函数声明和内联辅助函数。[GV.h](../Illusion/GV.h) 声明由 [Main.cpp](../Illusion/Main.cpp) 集中定义的全局变量。

[变量表](globals.tsv) 记录 154 个对象，合计 2,401,507 字节，中间还有 38 字节对齐。起点为 `0x008AC978`，末尾的 `extends[5]` 在 `0x00AF6E81` 前结束。例如，姓名输入光标的列和行位于 `0x00A295CC` 和 `0x00A295CD`，在工程中是同一个对象的两个字段。

[全局变量检查](../checks/globals_pdb.py) 从本次生成的 PDB 读取类型、数组尺寸和地址，再和 MAP 核对。游戏区的 9,221 处全局数据引用覆盖 556 个地址，包含这 154 个对象的起点。

## 几处值得对照的写法

- [Main.cpp](../Illusion/Main.cpp) 的 `Clock` 每 60 帧求一次平均耗时，直接把样本加到全局变量 `meanFrameMs` 里。另用局部变量累加会改变编译器保存寄存器的时机。这段 239 字节的代码和其余函数一起参与链接时代码生成。
- [Draw.cpp](../Illusion/Draw.cpp) 的 `RenderGame` 用局部引用读取回放标记。[Boss.cpp](../Illusion/Boss.cpp) 结算时先更新本局收取数，再区分回放与正式记录。改变访问顺序会影响对应的访存指令。
- [DxLib 对照表](dx.tsv) 保留了只看未链接代码时的早期暂名。最初 47 处只有一个候选，8 处有多个，4 处短到难以辨认。现在可用 MAP、PDB 和 905 处游戏调用交叉核对全部 59 个入口。例如原先暂记为 `_limitFps` 的函数实际设置窗口图标，见 `Setup` 中的 `SetWindowIconID(100)`。
- `DeleteGraph` 和 `DeleteSoundMem` 被 LINK 合并到 `0x00462380`。MAP 有两个名字，PDB 显示保留的函数体来自 DxSound.obj。[File.cpp](../Illusion/File.cpp) 那处传入的是关卡背景图句柄，所以源码写作 `DeleteGraph`。只看目标地址无法区分这两种调用。

原程序可以核对机器码和布局。这里的文件名、函数分组、类型名、字段含义和工程 GUID 仍是重建时的选择。
