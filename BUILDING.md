# 构建与验证

目标平台为 Win32（x86），配置为 `Release|Win32`。工程准备和结果验证在 Linux 上运行。编译可在 Wine 或独立 Windows 环境中执行。下文命令的工作目录为仓库根目录。

## 1. 依赖

- Linux x86-64，系统 `/usr` 下的 Python 3.11 或更高版本，支持 UDF、CAB 和 7z 的 `7zz` 或 `7z`。
- Wine 构建需要支持 32 位程序的 Wine、`wineboot`、`wineserver`、Bubblewrap 和包含 `ja_JP` 数据的 `localedef`。
- Windows 构建需要可用的 E 盘盘符。测试环境为 Windows 11 x64 和 Windows PowerShell 5.1。

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -IB test_source.py
```

`requirements.txt` 固定 `pefile 2024.8.26`。测试环境使用 Python 3.14。单独运行 `test_source.py` 时，依赖原版文件和构建产物的测试会跳过。

### 游戏发行包

自备 `ISD_v130.zip`。包内应有唯一的 `ISD_v130/Illusion.exe`，文件大小为 2,767,872 字节，SHA-256 为 `bf2f972be20f07c84e17aaa3be82bed1e637eb201349e6adf88ea9ce91ca57d6`。

准备脚本从编号为 100 的图标组与对应的图像资源生成 `Illusion.ico`。长度为 4,286 字节，SHA-256 为 `730cda7a75019d6cc49048a109a9da01b32e9f51f28bcc8972384d56881512fb`。其余构建输入来自仓库和以下开发包。原版 EXE 仅作资源提取及比对使用，构建过程不执行原版。

### 开发包

把三个归档放在 `.local/archives/`，或通过 `--archives` 指定所在目录。文件名、长度和 SHA-256 均参与校验。授权信息见 [THIRD_PARTY.md](THIRD_PARTY.md)。

| 文件名与来源 | 长度 | SHA-256 |
|---|---:|---|
| [VS2008ExpressWithSP1ENUX1504728.iso](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso) | 784,902,144 | `6d3b5eedfa461969c5d645871b53002d162a2e238486900d2fdf71774d53fb91` |
| [6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso](https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso) | 1,237,436,416 | `f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea` |
| [DxLibNoneModel_VC_3_13d.exe](https://dxlib.xsrv.jp/DxLib/DxLibNoneModel_VC_3_13d.exe) | 6,440,081 | `c7ad0a026f11b2c2078d8ea4a8d09147ec65af52de3391f16aba0fd2229257f4` |

DxLib 使用 [3.13d 无模型版](https://dxlib.xsrv.jp/cgi/patiobbs/patio.cgi?mode=view&no=5873)。同版本完整版中的静态库与此处的输入不同。维护者提供的临时地址可能失效。

默认从本地读取归档。`--download` 从官方站点下载缺少的文件，已有文件校验失败时停止。自解压包按归档读取，不运行其中的安装程序。

## 2. Wine 构建

```bash
original=/path/to/ISD_v130.zip
archives=/path/to/archives
run=.local/first
.venv/bin/python -IB rebuild.py --original "$original" --archives "$archives" --out "$run"
```

`--out` 接受新目录或空目录。省略时脚本在 `.local/runs/` 下创建目录。`--sevenzip /path/to/7z` 可指定解包程序。

1. [prepare.py](tools/prepare.py) 校验归档并提取 VC9、SDK 头文件和系统库、MT、5 个 DxLib 头文件及 14 个静态库。SDK 更新介质仅用于提供 MT。
2. [solution.py](tools/solution.py) 按 [46 项输入清单](evidence/solution.sha256)生成 VS2008 工程。工程源文件保留 CP932 编码和 CRLF 换行。
3. [cold.py](cold.py) 为两次构建分别创建 Wine 前缀和临时 E 盘。首次使用准备好的工程目录，第二次重新解压工程 ZIP。两次构建不共享 OBJ、PDB 或前缀。编译沙箱仅挂载所需工具、工程和构建脚本，不挂载原包、主目录和已有编译结果。
4. [winbuild.py](tools/winbuild.py) 执行 `wineboot -i` 和 `wineboot -u`，检查 SamSs 服务。Wine 与 Windows 均使用原厂 `mspdb80.dll` 和 `mspdbsrv.exe`。Wine 构建前后对 CL、LINK 和三个 PDB 组件的副本计算摘要，保存在 `wine-tools.json`。
5. [vs2008.py](tools/vs2008.py) 调用 VCBuild，保留 MT 嵌入清单前的 LINK 输出。`/debugtype:cv,fixup` 和 `/ltcgout:Release\Illusion.obj` 提供引用及编译器输出记录。LINK 读取工程列出的 18 个 OBJ。构建脚本和工程均不传入 `/ORDER`。
6. [rebuild.py](rebuild.py) 保存原始成品，在副本中还原构建标识和资源描述字段，并调用 [verify.py](verify.py) 比对整份文件及各项来源。

## 3. Windows 构建

`--windows` 在执行 Wine 构建的同时准备 Windows 所需的文件。以下命令只准备 Windows 构建目录。

```bash
original=/path/to/ISD_v130.zip
archives=/path/to/archives
run=.local/windows-only
.venv/bin/python -IB rebuild.py --original "$original" --archives "$archives" --out "$run" --windows-only
```

将 `$run/windows/` 复制到 Windows 环境，在该目录运行 `build.cmd`。无需复制原版 ZIP，也无需预装完整的 Visual Studio。

脚本校验输入，在临时目录中解压工具和工程，使用 `subst` 将空闲的 E 盘映射到工程所在目录，以匹配 CodeView 记录中的路径。若 E 盘已占用，脚本直接退出。编译完成后撤销本次映射。随附的 [Capture.cs](windows/Capture.cs) 用于保存构建中间结果。

把输出的 `results.zip` 复制回 Linux 上的 `$run/windows/`。也可以通过 `--results /path/to/results.zip` 指定其他位置。

```bash
.venv/bin/python -IB rebuild.py --original "$original" --accept-windows "$run"
.venv/bin/python -IB verify.py --original "$original" --build "$run/windows-build" --kit "$run/kit"
```

`--accept-windows` 将结果写入新建的 `windows-build/`。Windows 输出在还原五项标识后必须与发行程序一致。此项验证失败时停止，不应用 Wine 的资源字段处理。

## 4. 输出与复核

| 路径 | 用途 |
|---|---|
| `VS2008/` | 46 项工程输入，包括 `Illusion/aim-player.inl` |
| `ISD-1.30-VS2008.zip` | 仅含 `★Illusion/` 目录下的工程输入，仅供本地复编 |
| `build/`、`unpacked/` | 两个独立 Wine 结果 |
| `windows-build/` | 仅接收 Windows 结果后存在 |
| 各结果中的 `link/` | MT 前的原始链接结果，长度 2,767,360 |
| `native/` | VCBuild 成品、同一次的 PDB 和 MAP |
| `intermediate/` | 编译单元、LTCG OBJ 和原生编译日志 |
| `identity5/` | 只恢复五项历史标识的副本 |
| `Release/` | 通过文件摘要校验的副本 |
| `normalization.json` | 九个字段的宽度、偏移、旧值、新值和实际变化位置 |
| `audit.json` | 分阶段文件比较、代码来源、地址、变量、常量和 59 个库入口 |

以下示例使用第 2 节的 Wine 输出目录（`run=.local/first`）。第一条命令只读比较两个文件，任一字节不同即返回非零状态。第二条命令结合工具目录、PDB 和 MAP 核对库成员与 3,906 个库代码块。`--json` 指向新文件。

```bash
run=.local/first
.venv/bin/python -IB verify.py --original "$original" --candidate "$run/build/Release/Illusion.exe"
.venv/bin/python -IB verify.py --original "$original" --build "$run/build" --kit "$run/kit" --json "$run/again.json"
```

把 `--candidate` 指向 `native/Illusion.exe` 可直接查看还原前的差异。字段偏移和测试样本见[文件比对记录](evidence/build.md)。调试时使用同一次构建的 `native/Illusion.exe` 和 `native/Illusion.pdb`。

## 5. 运行测试与打包

`--smoke` 在隔离的 Wine 与 Xvfb 环境中测试开局、保存和重进。依赖 C 编译器、X11、XTest 和 libpng 开发文件，以及 Xvfb、xvfb-run、xauth。可通过 `--xvfb-bin /path/to/bin` 指定工具目录。对已有构建可单独执行以下命令。

```bash
.venv/bin/python -IB checks/smoke.py --original "$original" --build "$run/build" --out "$run/check-play"
.venv/bin/python -IB test_source.py --original "$original" --run "$run"
.venv/bin/python -IB package.py /new/path/isd-decomp-source.zip
```

测试使用临时存档，不接入网络、系统声音设备或玩家目录。`check-play` 需为空。带 `--original` 和 `--run` 的源码测试包括原版文件、实际构建与故意引入的错误样本。`package.py` 只打包清单中的文本文件，输出路径需不存在。

[回放测试](replays/README.md)额外依赖 NumPy 和支持 XXH3 的 xxHash 开发文件。该测试单独启动，实际执行发行程序与复编成品。

## 6. 故障排查

| 现象 | 检查项 |
|---|---|
| 开发包校验失败 | 检查文件名、长度、摘要和 DxLib 发行类型 |
| 工程清单不一致 | 检查 CP932 编码、CRLF 换行、文件改动和工具版本 |
| Windows 五字段副本不一致 | 检查 E 盘映射、PDB 路径、编译单元和函数定义顺序、VCBuild 和 MT 版本、资源描述字段 |
| 文件长度为 2,767,360 字节 | 这是嵌入清单前的 LINK 输出。完整成品位于 `native/` |
| 工程包中有 `order.txt` | 该包对应较早的链接配置。可用 `git worktree add --detach /path/to/ordered 0966681` 检出配套脚本，当前配置需重新生成工程包 |
| 旧流程需要四份归档或重建静态库 | 旧版在提交 `56bc141`，可用 `git worktree add --detach /path/to/old 56bc141` 单独检出 |
