# 用录像核对原版和复编版

想知道同一局打到第五关会不会偏，可以把按键原样交给两份程序，在游戏逻辑每次更新后直接取数。即使最终失误数相同，途中某颗子弹的位置、Boss 血量或一次道具加分也可能不同。

这是单独启动的测试。它会**执行**自备发行包中的原程序，也会执行本机复编后**还没有还原时间戳等标识**的 `native/Illusion.exe`。两边各用独立的 Wine、Xvfb、游戏目录和存档副本，隔离网络及声音设备。构建脚本和普通的 `test_source.py` 不会触发它。

## 先跑自带的三份录像

按[构建指南](../BUILDING.md)完成一次复编。命令从仓库根目录执行。下例使用 Wine 复编目录。如果已经接收 Windows 来宾结果，把 `build` 变量改为 `"$run/windows-build"`。

```bash
original=/path/to/ISD_v130.zip
run=.local/first
build="$run/build"
.venv/bin/python -m pip install numpy
.venv/bin/python -IB replays/test_compare.py
.venv/bin/python -IB replays/suite.py --original "$original" --build "$build" --out .local/tapes
```

测试环境为 x86-64 Linux，Wine 须能运行 32 位程序，需要 Bubblewrap、Xvfb、xvfb-run、xauth、日语区域数据、C 编译器，以及 X11、XTest、libpng 和支持 XXH3 的 xxHash 开发文件。自备 Xvfb 目录可加 `--xvfb-bin /path/to/bin`。需要允许本机父进程观察自己启动的 Wine 子进程。运行环境不支持硬件断点时，采集会报错。

默认从原包按摘要找录像，复编版先自己新建临时存档，再把相同初始内容分给两边。不读现有玩家目录。按游戏本身的右 Ctrl 快进，每次画面更新推进 20 个逻辑帧，每个逻辑帧都要比。三份录像依次运行。进程结束后保留本机的 `pairs/`，内含临时程序、数据、录像、存档和原始观测，请放在 Git 忽略的 `.local/` 下。每次输出到一个新目录。

- `replay-summary.json` 给出整批帧数、差异数、输入和两份 EXE 的摘要。
- `replay-final.tsv` 每行一对。`a` 是原版，`b` 是复编版。`*_diff` 为出现该类差异的逻辑帧数，同一帧可能落入多列。
- `replay-saved.tsv` 把每关末尾的十项数值和最终成绩与录像记录相比较。`recorded_score` 取自录像，`score` 取自本次实际重放。长分数按十进制文本阅读，导入表格时将这些列设为文本。
- `comparisons.json` 保留每项首次差异、帧数、各次结算分解与取样摘要。设置对照另有 `replay-controls.tsv`。

## 只想复现一个现象

下面两次运行用同一份 ENAMEL 录像。先关得分显示，再打开。两边程序应当一起从零失误通关变成第五关出局。这是检验工具能不能发现跑偏的对照。

```bash
.venv/bin/python -IB replays/run.py --original "$original" --build "$build" \
    --replay author --points 0 --rate 20 --out .local/labels-off
.venv/bin/python -IB replays/run.py --original "$original" --build "$build" \
    --replay author --points 1 --rate 20 --out .local/labels-on
```

已有采样可以反复查，下面两条都不启动游戏。

```bash
.venv/bin/python -IB replays/compare.py .local/labels-off/retail .local/labels-off/rebuilt \
    --json .local/labels-off/again.json
.venv/bin/python -IB replays/suite.py --review .local/tapes/pairs --out .local/again
```

## 加测原速、重来和不同设置

```bash
.venv/bin/python -IB replays/suite.py --original "$original" --build "$build" \
    --matrix --out .local/stock-matrix
```

只用自备的原包能跑 18 组。`--rate 1` 为原速，`--rate 4` 为左 Ctrl，`--rate 20` 为右 Ctrl。`--late-fast` 先原速开始再快进。`--retry` 在开局按一次 Backspace，程序需恰好重新回到第 1 帧一次。快进由按键触发，途中切换到快进的准确帧号仍会随桌面调度变化，两边的实际首帧分别保留。

另有三份本地测试录像 `ordinary-black.rpy`、`extra-black.rpy`、`extra-white.rpy`，来自模拟输入实跑。只有持有这些额外文件才能重做完整 41 组。`--test-save` 可指定对应的双机体通关测试存档。上述四个文件均按摘要校验，均未随仓库提供。省略存档时由程序新建，历史最高分等初值可能不同。下例的末行仅用来重读已有的 41 组结果。

```bash
.venv/bin/python -IB replays/suite.py --original "$original" --build "$build" \
    --matrix --fixtures /path/to/fixtures --test-save /path/to/fixtures/two-clears.stg \
    --out .local/all-tapes
.venv/bin/python -IB replays/suite.py --matrix --review .local/all-tapes/pairs --out .local/recount
```

## 怎样判定

1. [run.py](run.py) 先核对原版、复编成品和素材，再把副本交给[沙箱](inside.sh)。XTest 只负责游戏菜单、快进键、重来和退出。局内操作由游戏自己读取录像。
2. [sample.c](sample.c) 在自启子进程里设置硬件执行断点。取样位置是 [stepFrame](../Illusion/Main.cpp) 中 `simulateField()` 返回后进入 `updatePause()` 的时刻。记录 640 字节，另写 24 字节的颜色诊断。观察器读取状态，不改游戏内存、输入数组或程序文件。两个版本的地址一致，不能直接拿这组地址测其他游戏或其他布局。
3. [compare.py](compare.py) 检查录像版本和输入终止符，从第 1 帧查到结局或残机耗尽。漏帧、实际输入与录像不符、非法倍速、过早截断和没有正常退出都不通过。重来前的短段也检验连续性和按键，帧数单列。正式逐帧比较从重新开局开始。
4. 每个逻辑帧直接比较 491 字节，覆盖自机、按键、残机、分数、擦弹、Boss、判定、关卡、结算和浮点控制等。另比五类活动物体的数量、槽位及二维坐标摘要。敌机和道具还比较完整活动记录摘要。敌弹、激光和自机弹同时保留完整摘要与单独的颜色诊断。后一份在观测副本中仅将颜色字节置零再算摘要。完整结果保留差异，其他属性有差异会使测试失败。
5. 程序从标题开始计绘制帧，[自机弹](../Illusion/Player.cpp)和[敌弹](../Illusion/EnemyShot.cpp)有按这个计数选颜色的代码。绝对用时、绘制计数、实际快进切换帧、符卡得分动画单列。采样没有覆盖所有内存，摘要不能代替每字节对照，测试也不判定像素和声音。
6. [recorded.py](recorded.py) 另读录像保存的关末数据。过关时游戏先存状态，后推进关号和计数，取样对应记录中 `segment + 1` 的逻辑帧。对通关录像还按观察到的评级重新计算三项奖励和整个结算阶段的高低位分数。[整批复核](suite.py)还会比较同一开局条件下四种播放方式的逻辑与位置摘要。

两边一起复现原版录像的历史分差或出局，可以通过程序间的比较。它们和当年记录值的差别单列在保存值表里。阅读[实测结论](../docs/behavior.md)时可以沿着这两个问题分别检查。
