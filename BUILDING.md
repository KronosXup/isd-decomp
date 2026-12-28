# 从空目录复编与独立验收

这里固定的是日文 Windows 版 ISD!! 1.30。下面的命令均在解压后的 `isd-decomp` 根目录执行。默认在 Linux 上准备依赖并运行两次 Wine 构建。原生 Windows 可用同一份准备结果独立编译。两条路径最后都由宿主机核对完整文件。

## 1. 准备参照和工具

原版请自备 `ISD_v130.zip`。参照是其中唯一的 `ISD_v130/Illusion.exe`，长度 2,767,872，SHA-256 为 `bf2f972be20f07c84e17aaa3be82bed1e637eb201349e6adf88ea9ce91ca57d6`。构建准备只提取其图标，原版程序不作为可执行输入。图标由编号 100 的组及一份图像重建，所得 ICO 为 4,286 字节，SHA-256 为 `730cda7a75019d6cc49048a109a9da01b32e9f51f28bcc8972384d56881512fb`。

用系统 `/usr` 下的 Python 3.11 或更新版本创建虚拟环境。需要 7-Zip 的 `7zz` 或 `7z` 和对 UDF、CAB、7z 的读取支持。Wine 路线另需可启动 32 位 Windows 程序的 Wine、wineboot、wineserver、Bubblewrap 和带 ja_JP 数据的 localedef。实测为 x86-64 Linux，使用系统 Python 3.14 与 pefile 2024.8.26。

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python -IB test_source.py
```

准备下列原件即可。下载后保留文件名，放在同一目录。软件本身的授权见[说明](THIRD_PARTY.md)。源码包不附带任何安装介质。

| 文件名与来源 | 长度 | SHA-256 |
|---|---:|---|
| [VS2008ExpressWithSP1ENUX1504728.iso](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso) | 784,902,144 | `6d3b5eedfa461969c5d645871b53002d162a2e238486900d2fdf71774d53fb91` |
| [6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso](https://download.microsoft.com/download/4/2/6/42684501-9ec5-43dd-9dfe-c8c9dfa6a66f/6.1.6000.16384.10.WindowsSDK_Vista_Feb2007Update_rtm.DVD.Rel.iso) | 1,237,436,416 | `f544c8ec782921a64ffed4b41206aa3d6e16d0cf47c78a5bc26308ae0c2251ea` |
| [DxLibNoneModel_VC_3_13d.exe](https://dxlib.xsrv.jp/DxLib/DxLibNoneModel_VC_3_13d.exe) | 6,440,081 | `c7ad0a026f11b2c2078d8ea4a8d09147ec65af52de3391f16aba0fd2229257f4` |

最后一份是[维护者临时补档的 VC++ 无模型包](https://dxlib.xsrv.jp/cgi/patiobbs/patio.cgi?mode=view&no=5873)，在线地址可能失效。普通完整版同样标 3.13d，但静态库不同。不要更名替代。脚本把 EXE 当归档读取，不运行自解压程序或安装器。默认不下载，明确加 `--download` 才会请求缺少的三份依赖。已有文件即使校验失败也不会被覆盖。

## 2. 两次 Wine 复编

```bash
original=/path/to/ISD_v130.zip
archives=/path/to/archives
run=.local/first
.venv/bin/python -IB rebuild.py --original "$original" --archives "$archives" --out "$run"
```

`--archives` 默认为 `.local/archives`。`--sevenzip /path/to/7z` 可指定解包程序。`--out` 只能指向新目录或空目录，省略时在 `.local/runs/` 下新建。本地运行会产生图标、库、可执行文件、调试符号与日志，均不应混入文本源码包。

1. [prepare.py](tools/prepare.py) 校验归档长度和摘要，再展开原厂 VC9、SDK 头、系统库、清单工具、5 个 DxLib 头和 14 个官方库。只取用所需文件。SDK 更新介质只用来提供原厂 MT。
2. [solution.py](tools/solution.py) 对照[45 项清单](evidence/solution.sha256)，从项目文本和原厂库生成 VS2008 工程。源码按 CP932 与 CRLF 存储。不要用自动转码或统一换行的工具覆盖。
3. [cold.py](cold.py) 以只读方式映射编译器、工程、排序表和少量构建脚本，运行全新的隔离 Wine 前缀。原包、参照程序、历史 OBJ、构建结果与用户主目录不挂载。虚拟 E 盘只在这次编译中存在。另一个临时目录解压工程 ZIP，重新编译一次。两次不共用 PDB、OBJ 或前缀。
4. [vs2008.py](tools/vs2008.py) 调用 VCBuild，观察并保留 MT 嵌入清单前的 LINK 输出。额外的 `/debugtype:cv,fixup` 和 `/ltcgout:Release\Illusion.obj` 让核验程序能检查引用和编译器结果。`/ORDER:@E:\order.txt` 只指定 101 个游戏符号的排列。
5. Wine 先在临时前缀中执行 `wineboot -i` 和 `wineboot -u`，确认能查询 SamSs。Wine 与 Windows 都直接使用原厂 `mspdb80.dll` 和 `mspdbsrv.exe`。隔离构建前后核对 CL、LINK 和三个 PDB 组件的副本，摘要写入 `wine-tools.json`。
6. 原生文件始终保留。先生成仅五字段还原的副本，再检查 Wine 特有的四项资源描述。最后用未屏蔽任何区域的比较和独立来源检查验收。失败时查看保留的原生输出和诊断信息。

## 3. 原生 Windows 独立复编

在上一条命令加 `--windows`，即可在同一个新目录中准备 Windows 子目录。如果只需要 Windows 编译而不运行 Wine，可在 Linux 上单独准备。

```bash
original=/path/to/ISD_v130.zip
archives=/path/to/archives
run=.local/windows-only
.venv/bin/python -IB rebuild.py --original "$original" --archives "$archives" --out "$run" --windows-only
```

把这次输出里的 `windows` 目录放到自己有权使用的离线 Windows 环境，保留整个目录。不要把原版 ZIP 复制进去。实测使用 Windows 11 x64、Windows PowerShell 5.1，未安装完整 Visual Studio。临时 E 盘用于还原原版 CodeView 路径。如果 E 已被占用，脚本退出，不会卸载现有映射。可使用空闲的隔离来宾。

在该目录中运行 `build.cmd`。脚本随包带有 [Capture.cs](windows/Capture.cs) 和本地装载配置。它对输入做摘要核验，在临时目录解压工具和工程，用 subst 映射空闲的 E 盘，执行 `Release|Win32` 原生重编。退出时撤销本次映射。构建日志、原始程序和验证所需的中间文件打包到同目录 `results.zip`。临时目录名由脚本打印，以便排查失败。

把这次生成的结果 ZIP 作为数据交回同一 Linux 准备目录。默认位置是 `$run/windows/results.zip`，另存时可传 `--results /path/to/results.zip`。

```bash
.venv/bin/python -IB rebuild.py --original "$original" --accept-windows "$run"
.venv/bin/python -IB verify.py --original "$original" --build "$run/windows-build" --kit "$run/kit"
```

在 Windows 路径上，五项历史标识副本必须已经与原版**整文件一致**。如果仍有其他差异就停止，不能用 Wine 的资源还原来代过。`--accept-windows` 只向新建的 `windows-build` 写入结果。

## 4. 从文件反查构建

| 路径 | 用途 |
|---|---|
| `VS2008/` | 本地 45 项项目输入。工程中的 E 盘排序文件由启动脚本在临时空间准备 |
| `ISD-1.30-VS2008.zip` | 含 `★Illusion/` 和 `order.txt`，仅供本地复编 |
| `build/`、`unpacked/` | 两个独立 Wine 结果 |
| `windows-build/` | 仅接收 Windows 结果后存在 |
| 各结果中的 `link/` | MT 前的原始链接结果，长度 2,767,360 |
| `native/` | VCBuild 成品、同一次的 PDB 和 MAP |
| `intermediate/` | 编译单元、LTCG OBJ 和原生编译日志 |
| `identity5/` | 只恢复五项历史标识的副本 |
| `Release/` | 严格通过后的副本，和 `native/` 分开 |
| `normalization.json` | 九项的宽度、偏移、旧值、新值和实际变化位置 |
| `audit.json` | 分阶段文件比较、代码来源、地址、变量、常量和 59 个库入口 |

单看一个现成文件时，不需要工具链或工程目录。该命令只读，任何字节不同都会以非零状态退出。要比较原始输出，可以把路径改为 `native/Illusion.exe`，预期会报告构建标识差异。

```bash
.venv/bin/python -IB verify.py --original "$original" --candidate "$run/build/Release/Illusion.exe"
.venv/bin/python -IB verify.py --original "$original" --build "$run/build" --kit "$run/kit" --json "$run/again.json"
```

第二条命令还会把库成员、PDB 和 MAP 对上。`--json` 使用新的文件名。未指定 `--kit` 的独立检查不会宣称再次验证了 3,906 个库代码块的来源。所有摘要的比较边界见[验收记录](evidence/build.md)。

## 5. 静音运行测试及打包

Wine 复编可加 `--smoke`，需要 C 编译器、X11、XTest、libpng 开发库、Xvfb、xvfb-run 和 xauth。自备 Xvfb 工具目录可加 `--xvfb-bin /path/to/bin`。也可以对已核验的构建单独测试。

```bash
.venv/bin/python -IB checks/smoke.py --original "$original" --build "$run/build" --out "$run/check-play"
.venv/bin/python -IB test_source.py --original "$original" --run "$run"
.venv/bin/python -IB package.py /new/path/isd-decomp-source.zip
```

测试进程看不到系统音频设备、玩家存档和网络。`check-play` 等路径需为空。静音检查覆盖开局与重进，不能替代回放或像素对照。`test_source.py` 的普通测试不需要游戏原件；带上述参数时追加实物对照和故意制造的错误样本。`package.py` 只按文本白名单创建新文件。它不会把本机工程 ZIP 或原版图标装进去。

### 另行测试原包录像

[回放指南](replays/README.md)提供从原包开始的完整命令。需要另装 NumPy 和支持 XXH3 的 xxHash 开发库。这一步会实际运行原版 EXE，原版与复编版各自使用隔离、静音的临时环境。默认三份录像，无需提供玩家存档。它独立于构建、整包验收和静音开局检查。

## 6. 常见的验收失败

- **找不到依赖**　确认三份归档的文件名、大小、SHA-256。区分完整包和 3D 模型功能移除包。
- **第一轮工程清单不同**　先查 CP932、CRLF 和工具版本。默认只验收这组固定源文件。研究改动应另开工作目录，保留原清单作对照。
- **Windows 原始成品能运行，五字段仍不匹配**　核对 E 盘、PDB 路径、`/ORDER` 顺序、VCBuild/MT 版本和原生资源描述，不要扩大允许还原的字段。
- **日志只看到 2,767,360 字节**　这是嵌入清单前的阶段，不能与完整发行文件混为一谈。
- **旧文档要求四个包或重建静态库**　那属于历史版本。要从本地 Git 历史取回旧树，可在另一个新目录执行 `git worktree add --detach /path/to/old 0db52e7`。当前默认构建没有旧库处理步骤。
