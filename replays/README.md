# 回放回归测试

本目录的脚本在两个独立的 Wine 环境中依次运行发行版 `Illusion.exe` 和复编目录下的 `native/Illusion.exe`。后者保留本次构建生成的时间戳、调试标识和校验和。两边使用相同的录像、游戏设置、素材和初始存档。每一组先运行发行程序，退出后再启动复编程序。批量测试也依次运行各组。

程序间对照检查相同逻辑帧的状态。录像记录对照检查关末和结算数据。发行版回放的成绩也可能与录像保存值不同，因此两项结果分别报告。测量数据见[回放测试报告](../docs/behavior.md)。

## 运行环境

- 已按[构建指南](../BUILDING.md)生成的构建目录，以及 `ISD_v130.zip`。
- x86-64 Linux、支持 32 位程序的 Wine、Bubblewrap、Xvfb、xvfb-run、xauth、日语区域数据。
- Python 虚拟环境、NumPy、C 编译器、X11、XTest、libpng 和支持 XXH3 的 xxHash 开发文件。
- 系统允许父进程观察自己启动的 Wine 子进程，并设置硬件执行断点。

所有命令从仓库根目录运行。`--out` 使用新目录或空目录。通过 `--xvfb-bin /path/to/bin` 可指定 Xvfb 工具目录。

## 原包录像

以下命令使用 Wine 构建结果。已接收 Windows 编译结果时，将 `build` 设为 `"$run/windows-build"`。

```bash
original=/path/to/ISD_v130.zip
run=.local/first
build="$run/build"
.venv/bin/python -m pip install numpy
.venv/bin/python -IB replays/test_compare.py
.venv/bin/python -IB replays/suite.py --original "$original" --build "$build" --out .local/tapes
```

`test_compare.py` 使用人工数据测试比较器，不执行游戏。`suite.py` 会启动两个程序。默认按文件摘要选取原包中的三份录像，用复编程序新建临时存档，再将同一份存档复制到两边。默认使用右 Ctrl 快进，每个绘制帧推进 20 个逻辑帧，采样覆盖每个逻辑帧。

以下命令对三份原包录像执行 18 组测试，覆盖原速、快进和得分显示开关。

```bash
.venv/bin/python -IB replays/suite.py --original "$original" --build "$build" \
    --matrix --out .local/stock-matrix
```

[逐组记录](../evidence/replay-bundled.tsv)和[汇总](../evidence/replay-bundled.json)来自提交 `6b4debe` 的独立复编。测试结果与另三份本地样本的测量范围见[测试报告](../docs/behavior.md)。

## 单项测试

[run.py](run.py) 每次执行一组。以下两条命令仅改变 ENAMEL 录像的道具得分显示开关。发行版的预期结果分别为第 67,279 帧通关和第 64,301 帧出局。

```bash
.venv/bin/python -IB replays/run.py --original "$original" --build "$build" \
    --replay author --points 0 --rate 20 --out .local/labels-off
.venv/bin/python -IB replays/run.py --original "$original" --build "$build" \
    --replay author --points 1 --rate 20 --out .local/labels-on
```

| 选项 | 含义 |
|---|---|
| `--replay` | 录像标识。原包可选 `author`、`151216`、`160103` |
| `--points 0` / `--points 1` | 关闭或启用道具得分显示 |
| `--rate 1` / `4` / `20` | 原速、左 Ctrl 快进、右 Ctrl 快进 |
| `--late-fast` | 先按原速播放，再切换到指定倍速。记录两边实际切换帧 |
| `--retry` | 开局按一次 Backspace。检查重来前的输入和连续性，正式比较从重来后的第 1 帧开始 |
| `--test-save` | 使用指定的双机体通关测试存档。省略时由程序创建存档 |

## 自备录像

`--replay-file` 可指定本机保存的 ISD!! 1.30 正篇或 Extra 录像。脚本读取文件，核对长度、版本、按键终止符、模式和初始关卡等字段，再将原始内容复制到两个临时目录。样本名称固定为 `trial.rpy`，记录使用文件内容的 SHA-256。只使用来源可信的录像。练习模式不在此入口的验证范围内。

```bash
.venv/bin/python -IB replays/run.py --original "$original" --build "$build" \
    --replay-file /path/to/sample.rpy --points 1 --rate 20 --out .local/sample
```

`--replay-file` 与 `--replay`、`--fixtures` 互斥。得分显示设置未保存在录像中，自备录像默认开启。使用 `--points 0` 可关闭显示，`--retry` 可指定开局重来。复验同一份录像的不同配置时应使用不同的输出目录。重复播放同一按键流时，不能按播放次数统计独立样本。

## 扩展样本与离线复核

完整的 41 组测试还需要 `ordinary-black.rpy`、`extra-black.rpy` 和 `extra-white.rpy`。这些录像由模拟输入录制，和 `two-clears.stg` 一样按摘要校验，均不随仓库分发。下列命令分别执行完整测试和离线复核。

```bash
.venv/bin/python -IB replays/suite.py --original "$original" --build "$build" \
    --matrix --fixtures /path/to/fixtures --test-save /path/to/fixtures/two-clears.stg \
    --out .local/all-tapes
.venv/bin/python -IB replays/suite.py --matrix --review .local/all-tapes/pairs --out .local/recount
```

已有采样可通过 [compare.py](compare.py) 或 `suite.py --review` 重新比对。复核可在不启动游戏的情况下执行。

```bash
.venv/bin/python -IB replays/compare.py .local/labels-off/retail .local/labels-off/rebuilt \
    --json .local/labels-off/again.json
.venv/bin/python -IB replays/suite.py --review .local/tapes/pairs --out .local/again
```

## 输出

| 文件 | 内容 |
|---|---|
| `report.json` | 单项测试的输入、采样摘要、帧数和差异 |
| `replay-summary.json` | 批次、EXE、初始存档及录像的摘要和差异计数 |
| `replay-final.tsv` | 每组的结束帧、成绩和差异帧数。`a` 代表发行版，`b` 代表复编版。多列可能包含同一帧 |
| `replay-saved.tsv` | 关末与结算数据。`recorded_score` 为录像保存值，`score` 为实测值。导入表格时按十进制文本读取分数 |
| `replay-controls.tsv` | 设置对照中各字段首次出现差异的帧号 |
| `comparisons.json` | 各组的首次差异、结算分解和摘要 |

批量测试在 `pairs/` 保留两边的临时游戏目录、存档与原始采样。测试进程不接入网络和系统声音设备，不访问玩家目录。输出仅用于本地核验。

## 采样与判定

1. [run.py](run.py) 校验程序及输入文件，在[沙箱](inside.sh)中启动各自的 Wine 前缀与 Xvfb。XTest 用于菜单、快进、重来和退出，局内按键由游戏从录像读取。
2. [sample.c](sample.c) 在 [stepFrame](../Illusion/Main.cpp) 调用 `simulateField()` 后、进入 `updatePause()` 时采样。每帧写入 640 字节和一份 24 字节的颜色诊断记录。采样器基于 1.30 的地址布局，仅读取游戏状态。
3. [compare.py](compare.py) 检查版本、输入终止符、帧连续性、逐帧按键、倍速及进程退出状态。每帧直接比较 491 字节，并核对五类活动物体的数量、槽位和坐标摘要。敌机与道具还核对完整活动记录摘要。
4. 敌弹、激光和自机弹的颜色受绘制计数影响。比较器记录完整属性差异，另在采样副本中仅清零颜色字节后计算摘要。其他属性的摘要不同会导致测试失败。用时、绘制计数、快进切换和得分动画单列。
5. [recorded.py](recorded.py) 按 `segment + 1` 读取过关后的采样，核对十项关末数据。通关时根据实测评级复算三项奖励及结算阶段的分数。[suite.py](suite.py) 另核对相同开局条件下不同播放方式的逻辑与位置摘要。

`report.json` 中的 `passed` 表示程序间对照结果。以发行版实际播放的最后一次逻辑更新为终点，要求复编版的帧数、结束状态和上述比较项一致。两边同时出局也可能通过。没有到达游戏结束状态的截断记录会被拒绝。

`last.end` 区分通关（`clear`）、出局（`out`）和读到输入终止符（`terminator`）。若文件记录了 N 个按键，且回放在第 N 次更新后仍在进行，[updateWeapons](../Illusion/Player.cpp) 可在下一次更新读取 `0xFF` 并置结束标志。比较器保留这次更新，只允许在该位置读到终止符，拒绝其后的额外帧。

`tape_checks.recorded_end` 另行核对录像保存的结局、关卡和预期结束帧。录制时出局的文件将最终状态保存在当前关卡槽内，预期帧数为 N。通关时终点按 1.30 的片尾逻辑计算。`final.different` 列出保存值与实测值不同的字段。

[9 份快进回归记录](../evidence/replay-noorder.tsv)中，`tape_sha256` 对应整个文件，`inputs_sha256` 只计算逐帧按键，不含终止符。`same_endpoint` 表示结局、关卡和帧数与记录相符，`final_diff` 为结算或出局数据的差异字段。

本目录的脚本不采集全部进程内存、像素或音频输出。[11 份原速回放的逐帧画面对照](../docs/behavior.md#逐帧状态与画面对照)使用单独的受控时钟和画面采集环境。这里的 `--rate 1` 仅指定游戏播放速度，不会启用该时钟或采集画面。
