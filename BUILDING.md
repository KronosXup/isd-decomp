# 构建与独立复验

完整流程需要自备的 ISD!! 1.30 和四份官方工具归档。只核对现有 EXE 时，安装 Python 依赖后可直接跳到[单文件比较](#单文件比较)。

## 环境

自动构建在 x86-64 Linux 上通过 Wine 运行微软的 x86 编译器和 x64 清单工具。实测环境为 Python 3.14、Wine 11.23、Bubblewrap 0.13.1 和 7-Zip 26.06。没有安装 Visual Studio，也不需要改动系统的 Wine 前缀。

- Python 3.11 或更高版本，使用 `/usr` 下的解释器，或由它创建的虚拟环境。隔离环境只读挂载系统工具目录。
- Wine，要求能同时运行 32 位及 64 位 Windows 工具。需要 `wine` 和 `wineserver`。
- `bwrap`、`localedef`、日文 locale 源文件、`cmp` 和支持 UDF、CAB、7z 的 `7zz` 或 `7z`。宿主机须允许 Bubblewrap 创建用户和网络命名空间。
- 可选的静音测试还需要 C 编译器、X11、XTest 和 libpng 开发文件、`Xvfb`、`xvfb-run`、`xauth` 及可用的软件 OpenGL 渲染环境。

在源码根目录准备 Python 环境。后面的命令在同一个 Bash 终端中运行。

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
PY="$PWD/.venv/bin/python"
ORIGINAL="/path/to/ISD_v130.zip"
```

把 `ORIGINAL` 设成实际的本地文件。程序会查找唯一的 `ISD_v130/Illusion.exe`，要求长度为 2,767,872 且 SHA-256 与 [README](README.md) 一致。它不会下载游戏。只有运行测试还需要同包的原始游戏数据及配置。

## 一次完成构建、复编和验收

首次允许从官方来源下载构建依赖时，运行以下命令。脚本只下载缺失的依赖。已有离线归档时可直接使用下一节的命令。

```bash
"$PY" -IB rebuild.py --original "$ORIGINAL" --download --out .local/first
```

输出目录必须为空。省略 `--out` 会在 `.local/runs/` 下创建新目录。默认缓存目录为 `.local/archives/`。再次运行可省去 `--download`。如果 7-Zip 没有加入 PATH，用 `--sevenzip /path/to/7zz` 指定可执行文件。

1. 检查本地 1.30 程序，单独还原图标。不往源码树写入 ICO。
2. 核验并展开四份官方归档，在隔离环境中用 VC8 编译 DxLib，准备五个库，再用 VC9 编译游戏。
3. 把生成的 42 个工程文件打成本机 ZIP，在另一个临时目录解压。仅用这份工程、VC9、SDK 和核验清单独立复编。
4. 保存原始 LINK 映像和嵌入清单后的 EXE。分别在副本上还原[九个明确字段](evidence/build.md)，由 Python 和 `cmp` 检查全部字节，最后运行回归测试。只有请求的项目全部通过后才会生成 `passed.json`。

两次构建的编译环境都不挂入原版游戏、上一次构建的 EXE、旧游戏 OBJ 或验收用地址表。新 PDB 与对应的 `native` 文件配套。调试请用这个版本。

## 离线依赖和完整对照

将四份原件放进同一目录并保留文件名。文件名链接指向发行方，完整字节数与 SHA-256 固定在 [tools/prepare.py](tools/prepare.py)。

| 官方文件 | 字节数 | 用途 |
|---|---:|---|
| [VS2008ExpressWithSP1ENUX1504728.iso](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso) | 784,902,144 | 英文 VC9 SP1、VCBuild、CRT 和 SDK 6.0A |
| [6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso](https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso) | 1,237,436,416 | VC8 编译器与 MT |
| [DxLib_VC3_13d.exe](https://dxlib.xsrv.jp/DxLib/DxLib_VC3_13d.exe) | 18,683,673 | VC 开发包，只读解包 |
| [DxLibMake3_13d.zip](https://dxlib.xsrv.jp/DxLib/DxLibMake3_13d.zip) | 2,919,656 | DxLib 库源码和头文件 |

```bash
ARCHIVES="/path/to/archives"
RUN="$PWD/.local/controls"
"$PY" -IB rebuild.py --original "$ORIGINAL" --archives "$ARCHIVES" \
    --out "$RUN" --controls --smoke -j 6
```

- `--controls` 增加三次单独构建，检查省去符号处理、换用完整版开发库、移动工程目录各自造成的差异。普通模式有 42 项构建回归，带对照时有 45 项。
- `--smoke` 在断网、禁用实际声音设备的临时 Xvfb 桌面中测试开局与存档。它只运行本次构建的程序。包含对照时会测试四份程序，各启动两次。自备 Xvfb 工具目录可用 `--xvfb-bin /path/to/bin` 指定。
- `-j` 只控制 DxLib 编译的并行度，默认 4。所有构建都使用 Release Win32。

不需要图形运行检查时省去 `--smoke`。单独做默认构建时，下文把 `RUN` 换成那次的输出目录，并省去 `--controls`。

## 检查本地结果

| 相对 RUN 的位置 | 内容 |
|---|---|
| `build/VS2008/Illusion.sln` | 已配好依赖的 2008 工程 |
| `ISD-1.30-VS2008.zip` | 实际解压复编过的本机工程，含图标和库，不能当作源码候选包 |
| `build/link/Illusion.exe`、`direct/link/Illusion.exe` | 嵌入清单前的映像 |
| `build/native/`、`direct/native/` | 原生 EXE、PDB 和 MAP |
| `build/Release/Illusion.exe`、`direct/Release/Illusion.exe` | 最终逐字节验收的两个副本 |
| `build/symbols.json`、两处 `normalization.json` | 各库成员的处理记录和字段前后值 |
| `isolation.json`、`comparison.json`、`tests.log`、`passed.json` | 隔离范围、完整比较、回归和完成记录 |
| `baseline/`、`vendor/`、`relocated/` | 仅在开启对照时存在 |
| `smoke/` | 仅在运行测试时生成，含本机截图和临时存档摘要 |

已有这些输出后，可以不再编译，单独重跑验收与回归。下面的例子使用带对照的那次构建。

```bash
"$PY" -IB verify.py --original "$ORIGINAL" --kit "$RUN/kit" \
    --build "$RUN/build" --direct "$RUN/direct" --controls
"$PY" -IB test_phase12.py --original "$ORIGINAL" --kit "$RUN/kit" \
    --build "$RUN/build" --direct "$RUN/direct" --controls -v
```

也可脱离项目验证器，用 `bsdtar` 与 `cmp` 分别比对两个文件。成功时 `cmp` 没有输出，退出码为 0。

```bash
set -eo pipefail
for d in build direct; do
    bsdtar -xOf "$ORIGINAL" ISD_v130/Illusion.exe | cmp - "$RUN/$d/Release/Illusion.exe"
    sha256sum "$RUN/$d/Release/Illusion.exe"
done
```

## 单文件比较

只需 Python 和 [requirements.txt](requirements.txt) 中的 pefile。`verify.py` 的 `--candidate` 以整文件判定成败，任一字节不同会返回非零退出码。单文件比较的 `--original` 也可直接指向已提取的原版 EXE。

```bash
"$PY" -IB verify.py --original "$ORIGINAL" --candidate "$RUN/build/Release/Illusion.exe"
"$PY" -IB checks/measure.py --original "$ORIGINAL" --candidate "$RUN/build/native/Illusion.exe"
```

第二条命令只读测量原生文件，分别给出游戏区、完整代码节和整文件的差异。测量成功不等于匹配。另有[第 13 阶段的 Windows 记录](evidence/phase13.md)用于了解未经符号处理的结果。

## 直接使用无模型发行包

如果已有 [DxLib 3.13d 的 VC 无模型包](https://dxlib.xsrv.jp/cgi/patiobbs/patio.cgi?mode=view&no=5873)，可以单独生成一个使用 14 个原厂库的工程。这个步骤只需 Python、pefile、7-Zip 和自备的两个归档。无需 VC6、VC8 或 Wine。维护者提供的是临时下载，脚本只读取本地文件。

```bash
"$PY" -IB nomodel.py --original "$ORIGINAL" \
    --package /path/to/DxLibNoneModel_VC_3_13d.exe --out .local/nomodel
```

打开 `.local/nomodel/Illusion.sln`，在 VC2008 SP1 选择 Release Win32。程序从已核验的开发包中读取 5 个头文件和 14 个静态库，直接交给 VCBuild。不会运行自解压程序，不处理库成员，不创建历史标识副本。要指定 7-Zip 路径可加 `--sevenzip`。

这是用于研究普通链接行为的对照工程。运行前请阅读[实测数据](evidence/phase13.md)。要复验逐字节一致的结果，仍使用 `rebuild.py`。两条路径的本机工程都含有原版图标与外部库，不应和文本源码包混淆。

## 用 Visual Studio 打开

在独立目录解压本机生成的 `ISD-1.30-VS2008.zip`，打开 `★Illusion/Illusion.sln`，选择 **Release | Win32**。也可以在已经设置好的 Visual C++ 2008 SP1 开发命令行中，从解决方案所在目录执行这条命令。

```bat
VCBuild.exe /nologo /useenv /rebuild Illusion.sln "Release|Win32"
```

这个工程可以用于查看和修改游戏。保留 C++、头文件、解决方案、工程文件和 RC 的 CP932 编码与 CRLF 换行。源码仓库根目录的同名解决方案只是输入模板，尚未准备头文件、库和图标。

手动编译只得到该目录下的原生成品。原版 PE 记录了 PDB 路径，换目录会改变路径及后续部分符号地址，普通 Windows 目录下直接编译不能保证字节一致。严格复验请使用前面的隔离命令。实际游玩还需要本机游戏数据，测试时使用单独副本，避免写入日常存档。

## 只打包源码

```bash
"$PY" -IB test_source.py --original "$ORIGINAL" -v
"$PY" -IB package.py ../isd-decomp-source.zip
```

测试中的 `--original` 可省略，此时不检查真实图标的提取。要同时验证官方无模型工程，在测试命令里加 `--nomodel /path/to/DxLibNoneModel_VC_3_13d.exe`，必要时再加 `--sevenzip`。打包命令按文件名清单创建新的文本源码 ZIP，不需要游戏、Wine 或工具归档。已存在的目标文件不会被覆盖。
