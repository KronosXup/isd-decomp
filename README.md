# ISD!! 1.30 · C++ 源码重建

[《ILLUSION - Super Dimension.》](https://enamel9x.doorblog.jp/archives/1618118.html)是えなめる（ENAMEL SWORD！）制作的弹幕射击游戏。这个非官方工程从 Windows 版 1.30 的程序出发，用 18 个 C++ 编译单元和一份 Visual C++ 2008 解决方案重建游戏。

**可以复编出与原版逐字节一致的 Illusion.exe。** 验收对象是经过[五库处理和九项字段还原](evidence/build.md)的最终副本。原始 LINK 输出、嵌入清单后的成品和最终副本都单独保留。完全省去静态库处理的[另一组实验](evidence/phase13.md)还没有达成整文件匹配。

| 比较对象 | 实测结果 |
|---|---|
| 游戏代码 | 101 个函数，连同跳转表和对齐共 246,128 字节一致 |
| 原生成品的 `.text` | 2,105,856 字节一致，包含游戏、DxLib 和运行库代码 |
| 最终文件 | 两次构建各 2,767,872 字节，逐字节比较差异为 0，没有忽略区间 |

1.30 原版和两份最终文件的 SHA-256 均为 `bf2f972be20f07c84e17aaa3be82bed1e637eb201349e6adf88ea9ce91ca57d6`。

## 从一帧读起

[Entry.cpp](Illusion/Entry.cpp) 的 `WinMain` 很短。按下 F12 跳出主循环，接下来先保存分数，再关闭 DxLib。真正的一帧在 [Main.cpp](Illusion/Main.cpp) 的 `stepFrame` 里。

- 想看一发子弹从哪里来，可以从 [Stage.cpp](Illusion/Stage.cpp) 的关卡事件跟到 [EnemyShot.cpp](Illusion/EnemyShot.cpp) 或 [BossShot.cpp](Illusion/BossShot.cpp)，再看 [Bullet.cpp](Illusion/Bullet.cpp) 怎样移动它。
- 想看判定和画面怎样衔接，可以对照 [Collision.cpp](Illusion/Collision.cpp) 的 `simulateField` 和 [Draw.cpp](Illusion/Draw.cpp) 的 `RenderGame`。主循环会先按 `stepsPerFrame` 推进逻辑，再画一帧。
- 想从反汇编地址找到函数，可以查[函数表](evidence/functions.tsv)、[全局变量表](evidence/globals.tsv)和[文件分工](evidence/units.md)。

函数名、类型和文件边界是根据编译结果推定的。所核验的发行包里没有工程源码，字节一致也无法唯一确定原来的写法。

## 复编

先备好自己的 `ISD_v130.zip`，按[构建指南](BUILDING.md)准备 Linux 环境。从源码根目录运行下列命令，把最后一行的路径换成本机原包的位置。`--download` 只从微软和 DxLib 官网获取缺少的构建依赖，四份合计约 2 GB。

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -IB rebuild.py --original /path/to/ISD_v130.zip --download
```

脚本先核验本地程序，从它的图标资源生成 ICO。随后分别从源码、从解压后的独立 VS2008 工程构建，在两次构建退出后核对完整文件。默认在 `.local/runs/` 下新建目录，结束时打印本机解决方案和比较报告的位置。

已有离线依赖、只想核对某份 EXE，或者要运行静音测试，见[构建与独立复验](BUILDING.md)。另提供[官方无模型库对照工程的生成方法](BUILDING.md#直接使用无模型发行包)。这条路径可在 VC2008 中直接使用全部 14 个发行库，尚未实现整文件一致。

## 来源与范围

这是独立重建的研究工程。源码包不含原作程序、图标文件、图像包、音乐、存档、静态库或微软工具链。代码仍包含原作程序需要的文字和数值。当前没有为重建代码指定开源许可证，详见[第三方组件和授权状态](THIRD_PARTY.md)。
