# 第三方组件和授权状态

## 原作与重建代码

《ISD!!》（ILLUSION - Super Dimension.）由えなめる（ENAMEL SWORD！）制作。作品信息见[作者介绍页](https://enamel9x.doorblog.jp/archives/1618118.html)和游戏附带的说明书。本工程由发行版 1.30 的行为、机器码和文件结构反推而来，未取得作者的原始开发工程，也不代表作者。

目前没有为本工程授予开源许可证。公开分发重建代码、原作文字、图标、素材和生成程序的授权范围尚未确认。构建与验证工具也没有单独声明许可。仓库中保留了运行游戏所需的文字、路径、关卡逻辑和参数，移除独立资源文件并不能解决所有授权问题。

源码包内只有源文件、工程描述、脚本、核对表和文档。原作 ZIP 由使用者自行提供。原版 EXE 不会解压到源码树，也不会作为外部程序运行。可选运行测试会在临时目录使用原包内的图像、声音、键位和配置数据，测试程序来自本机复编。

## 构建依赖

| 组件 | 本工程如何使用 | 查阅位置 |
|---|---|---|
| Microsoft Visual C++ 2008 Express SP1 | VC9、VCBuild、静态 CRT、SDK 6.0A 工具与头文件 | [微软发行介质](https://download.microsoft.com/download/e/8/e/e8eeb394-7f42-4963-a2d8-29559b738298/VS2008ExpressWithSP1ENUX1504728.iso)及所附许可条款 |
| Microsoft Windows SDK Update for Windows Vista | VC8 编译器及清单工具 | [微软下载页](https://www.microsoft.com/en-us/download/details.aspx?id=14477)及所附许可条款 |
| DxLib 3.13d，山田 巧 | 库源码、头文件和 x86 开发库，部分成员在本地重新归档 | [官方历史版本](https://dxlib.xsrv.jp/dxolddload.html)、[官方署名与许可说明](https://dxlib.xsrv.jp/dxlicense.html) |
| Python 与 pefile | 校验归档、解析 PE 和复验结果 | [Python](https://www.python.org/)、[pefile 2024.8.26](https://pypi.org/project/pefile/2024.8.26/) |
| Wine、Bubblewrap、7-Zip | 运行微软工具、隔离构建和解包 | [Wine](https://www.winehq.org/)、[Bubblewrap](https://github.com/containers/bubblewrap)、[7-Zip](https://www.7-zip.org/) |
| X11、Xvfb、XTest、libpng | 仅用于可选的本机静音运行测试 | [X.Org](https://www.x.org/)、[libpng](https://www.libpng.org/pub/png/libpng.html) |

DxLib 的开发包还涉及 Independent JPEG Group 的 JPEG 实现、libpng、zlib、libtiff、Xiph.Org 的 Ogg、Vorbis、Theora、Bullet 及其他组件。具体使用范围与库配置有关。对照历史版本时，应查阅 3.13d 开发包内的 `DxLib_VC/help/dxlicense.html`，其中列有各组件的署名、版权和使用说明。该文件在本次核验的归档内的 SHA-256 为 `55d877d6f35845ab515edd2b1d9c024033c1c0d8f852ec03ca6f57dc7c604e22`。

本工程不附带上述工具、SDK、第三方源码或库文件。下载选项只访问[固定依赖清单](tools/prepare.py)中的四份官方文件，使用前请核对其附带条款。

## 本地生成物

构建生成的 VS2008 工程目录和工程 ZIP 含原版图标、DxLib 头文件、原始库和处理后的库。生成的 EXE 含游戏程序、图标和静态链接的第三方代码。PDB、构建记录、运行截图及测试存档也只供本地核对。这些文件都不在[源码包清单](package.py)中。
