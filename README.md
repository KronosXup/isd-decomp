# ISD!! 1.30

[《ILLUSION - Super Dimension.》](https://enamel9x.doorblog.jp/archives/1618118.html)的非官方 C++ 反编译工程。原作由えなめる制作，目标版本为日文 Windows 版 1.30（x86）。

仓库包含 Visual Studio 2008 工程、构建脚本和验证记录。函数名、类型与编译单元划分根据发行程序推定。游戏文件和第三方开发包需自行准备。重建代码尚未指定开源许可证，详见[授权说明](THIRD_PARTY.md)。

## 构建

工具链为 Visual C++ 2008 SP1。工程包含 18 个 C++ 编译单元，直接链接 DxLib 3.13d 无模型版的 14 个 x86 静态库。链接时不使用 `/ORDER` 或外部排序表，游戏源码不含 `__forceinline`。工程源文件使用 CP932 编码和 CRLF 换行。

在 x86-64 Linux 上按[构建指南](BUILDING.md)安装 Wine 等依赖。准备原包 `ISD_v130.zip`，将两份微软安装介质和 DxLib 开发包放入 `.local/archives/`。输出目录须为空或尚未创建。

```bash
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt

original=/path/to/ISD_v130.zip
.venv/bin/python -IB rebuild.py --original "$original" --out .local/first
```

默认执行两次独立构建。第一次从工程目录编译，结果写入 `.local/first/build/`。第二次解压工程包后编译，结果写入 `.local/first/unpacked/`。在 Windows 上编译时，先在 Linux 上通过 `--windows-only` 准备[离线构建目录](BUILDING.md#3-windows-构建)。

## 文件比对

比对基准为原包中的 `ISD_v130/Illusion.exe`。在[已验证的 Windows 和 Wine 构建](evidence/build.md)中，嵌入清单后的 `.text` 节与发行版一致。构建脚本保留原始文件，另生成两份副本。下表中的路径相对于每次构建的输出目录。差异字节数取自具体样本，会随构建标识变化。

| 输出 | 内容 |
|---|---|
| `native/Illusion.exe` | VCBuild 嵌入清单后的原始文件。Windows 11 样本与发行版相差 29 字节，[Wine 样本](evidence/wine-pdb.json)相差 36 字节 |
| `identity5/Illusion.exe` | 恢复两处时间戳、PDB GUID 和 Age，重新计算 PE 校验和。Windows 样本在此阶段与发行版一致 |
| `Release/Illusion.exe` | Wine 构建另行还原资源节虚拟大小和三处 CodePage。两种环境的最终副本均与发行版逐字节一致 |

```bash
.venv/bin/python -IB verify.py --original "$original" --candidate .local/first/build/Release/Illusion.exe
```

`verify.py --candidate` 逐字节比较整个文件，任何差异都返回非零状态。参照文件大小为 2,767,872 字节，SHA-256 为 `bf2f972be20f07c84e17aaa3be82bed1e637eb201349e6adf88ea9ce91ca57d6`。

## 回放测试

[测试脚本](replays/README.md)分别运行发行程序和未还原标识的 `native/Illusion.exe`，比较输入、逻辑状态及活动物体的位置摘要。[当前 Windows 构建的 9 份回放](evidence/replay-noorder.tsv)共 322,970 个逻辑帧。两份程序的核心状态和活动物体位置摘要逐帧一致。计时、绘制和颜色等字段存在差异，未比较逐帧画面。样本来源及历史批次见[回放报告](docs/behavior.md)。

## 工程索引

- [编译单元](evidence/units.md) · [函数表](evidence/functions.tsv) · [全局变量](evidence/globals.tsv) · [DxLib 入口](evidence/dx.tsv)
- [工程重建记录](docs/history.md) · [链接顺序与相同代码折叠](docs/order.md) · [静态库对照](evidence/phase13.md)
- [构建记录与字段偏移](evidence/build.md) · [布局对照表](evidence/layout.tsv) · [第三方依赖与授权说明](THIRD_PARTY.md)
