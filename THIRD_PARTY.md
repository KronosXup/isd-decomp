# 作品、工具和授权状态

## 原作与重建工程

[《ILLUSION - Super Dimension.》](https://enamel9x.doorblog.jp/archives/1618118.html)由えなめる（ENAMEL SWORD！）制作。本项目通过发行程序的行为、机器码和布局重建 C++ 工程。未获得作者当年的源码、符号文件、注释或原始工程。名称与分组有推断成分。没有证据表明作者参与、批准或支持本项目。

**这是非官方研究工程。** 本仓库没有为原作或重建代码指定开源许可证。原作文字及相关内容的再分发范围尚未确认。源码包不含原版图标、游戏 EXE、图形、音乐、声音包、回放或存档。即便如此，工程仍保留运行所需的文字、路径、关卡流程和数值。

## 依赖及出处

| 依赖 | 用途及查阅位置 |
|---|---|
| Visual C++ 2008 Express SP1 | 原厂 x86 CL、LINK、VCBuild、VC9 CRT、PDB 服务、RC 和 SDK 6.0A 的头文件与库。适用条款见[微软介质](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso) |
| Windows SDK Update for Windows Vista | x64 主机上的 MT 清单工具。[微软说明](https://www.microsoft.com/en-us/download/details.aspx?id=14477) |
| DX Library 3.13d，山田 巧 | 采用[维护者补档](https://dxlib.xsrv.jp/cgi/patiobbs/patio.cgi?mode=view&no=5873)的 VC++ 3D 模型功能移除版，保留 14 个库原件。查阅[许可和署名说明](https://dxlib.xsrv.jp/dxlicense.html)并核对对应历史版本 |
| Python 和 pefile | [Python](https://www.python.org/) 组织构建，[pefile 2024.8.26](https://pypi.org/project/pefile/2024.8.26/) 读取 PE |
| Wine、Bubblewrap、7-Zip | [Wine](https://www.winehq.org/) 运行微软工具，[Bubblewrap](https://github.com/containers/bubblewrap) 隔离构建，[7-Zip](https://www.7-zip.org/) 读取归档 |
| X11、Xvfb、XTest、libpng | 隔离开局与回放检查需要，参见 [X.Org](https://www.x.org/) 和 [libpng](https://www.libpng.org/pub/png/libpng.html) |
| NumPy、xxHash | [NumPy](https://numpy.org/) 读取逐帧记录，[xxHash](https://github.com/Cyan4973/xxHash) 的 XXH3 用于活动物体摘要。仅回放检查需要 |

开发包中还涉及 Independent JPEG Group、libpng、zlib、libtiff、Ogg、Vorbis、Theora、Bullet 等不同组件。带有某份开发库不代表最终 EXE 采用了其中的全部代码。核对具体版本及分发物时应查看对应组件的版权、署名和许可条件。上表只作依赖说明，不能替代所需声明。

## 文件边界

[源码包清单](package.py)仅收文本。构建时在本机准备的 `VS2008/`、`ISD-1.30-VS2008.zip` 和 `windows/input.zip` 含原作图标、厂商头文件、库或微软工具。结果 ZIP、PDB、日志、临时存档、回放采样目录和游戏画面也仅作本地复核。不要把这些目录作为源码包发布。

## 研究参考

- [Cirno-Labs 的 TH08 整包匹配说明](https://github.com/Cirno-Labs/th08/blob/main/docs/exe-parity.md)记录了 `/ORDER`、ICF 与布局搜索的工作。
- [FWGS 的 VC6 笔记](https://github.com/FWGS/sdk-decomps/blob/main/docs/vc6-notes.md)讨论了不稳定排序及分区对重复项的影响。
- [海惠堂的原生构建记录](https://github.com/Renko2333/thkkd/blob/main/BUILD.md)展示了如何分开保留原生结果与还原历史标识的副本。

这里保留的是 ISD 的原料、边界和验证方法说明。其他项目在不同工具链上的参数、许可与结论不自动适用于本工程。
