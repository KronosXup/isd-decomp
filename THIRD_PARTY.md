# 原作、第三方依赖与授权

## 原作与项目范围

[《ILLUSION - Super Dimension.》](https://enamel9x.doorblog.jp/archives/1618118.html)由えなめる（ENAMEL SWORD！）制作。本项目根据发行程序的机器码、文件布局和运行行为重建 C++ 工程。未使用原作者的源码、工程文件或 PDB。文件划分、标识符及部分类型为重建时的推断。

本项目为非官方研究工程，未为重建代码或原作指定开源许可证。源码中含有运行所需的原作文字、路径、关卡流程及数值，相关内容的再分发范围尚未确认。

## 构建与测试依赖

| 依赖 | 用途及查阅位置 |
|---|---|
| Visual C++ 2008 Express SP1 | 原厂 x86 CL、LINK、VCBuild、VC9 CRT、PDB 服务、RC 和 SDK 6.0A 的头文件与库。适用条款见[微软介质](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso) |
| Windows SDK Update for Windows Vista | x64 主机上的 MT 清单工具。[微软说明](https://www.microsoft.com/en-us/download/details.aspx?id=14477) |
| DX Library 3.13d，山田 巧 | 采用[维护者补档](https://dxlib.xsrv.jp/cgi/patiobbs/patio.cgi?mode=view&no=5873)的 VC++ 3D 模型功能移除版，保留 14 个库原件。参见[许可和署名说明](https://dxlib.xsrv.jp/dxlicense.html)并核对对应历史版本 |
| Python 和 pefile | [Python](https://www.python.org/) 组织构建，[pefile 2024.8.26](https://pypi.org/project/pefile/2024.8.26/) 读取 PE |
| Wine、Bubblewrap、7-Zip | [Wine](https://www.winehq.org/) 运行微软工具，[Bubblewrap](https://github.com/containers/bubblewrap) 隔离构建，[7-Zip](https://www.7-zip.org/) 读取归档 |
| X11、Xvfb、XTest、libpng | 隔离开局与回放检查需要，参见 [X.Org](https://www.x.org/) 和 [libpng](https://www.libpng.org/pub/png/libpng.html) |
| NumPy、xxHash | [NumPy](https://numpy.org/) 读取逐帧记录，[xxHash](https://github.com/Cyan4973/xxHash) 的 XXH3 用于活动物体摘要。仅回放检查需要 |

DxLib 开发包包含 Independent JPEG Group、libpng、zlib、libtiff、Ogg、Vorbis、Theora、Bullet 等组件。开发包所含组件和最终链接进程序的代码范围有差别。各项许可及署名要求以对应版本、实际使用的组件和分发内容为准。

## 文件范围

[package.py](package.py) 按清单打包文本文件。源码包不含发行程序、图标、图像、声音、音乐、录像、存档、静态库或 SDK。

`VS2008/`、`ISD-1.30-VS2008.zip` 和 `windows/input.zip` 为本地构建输入，可能包含原作图标、厂商头文件、库及微软工具。构建结果 ZIP、PDB、日志、临时存档、采样目录和游戏画面均留在本地。

## 技术参考

- [Cirno-Labs TH08](https://github.com/Cirno-Labs/th08/blob/main/docs/exe-parity.md)　`/ORDER`、相同代码折叠及布局搜索。
- [FWGS VC6](https://github.com/FWGS/sdk-decomps/blob/main/docs/vc6-notes.md)　快速排序分区对同键次序的影响。
- [东方海惠堂](https://github.com/Renko2333/thkkd/blob/main/BUILD.md)　原生构建与历史标识副本的分别记录。
