# Suzz

[English](README.md)

Suzz 研究种子选择和变异预算如何影响灰盒模糊测试。论文使用执行时间、变异深度和选择频率三个属性，根据每个属性与参考值的接近程度分别评分，再对最高分限幅，得到种子的选择概率。论文还描述了如何根据执行反馈调整变异预算。

## 代码

| 宿主 | 基线 | Suzz 变体 |
| --- | --- | --- |
| AFL | [AFL](fuzzer/AFL/README.zh-CN.md) | [AFLS](fuzzer/AFLS/README.zh-CN.md) |
| HavocMAB | [HavocMAB](fuzzer/HavocMAB/README.zh-CN.md) | [HavocMAB-S](fuzzer/HavocMAB-S/README.zh-CN.md) |
| DARWIN | [DARWIN](fuzzer/DARWIN/README.zh-CN.md) | [DARWIN-S](fuzzer/DARWIN-S/README.zh-CN.md) |

被测程序需单独构建。验证论文中的数值计算可以直接运行下面的 Python 示例，无需启动 C 调度器。

## 验证评分示例

在仓库根目录使用 Python 3 运行以下命令，无需第三方依赖。

```sh
python3 examples/paper_math.py
```

[示例](examples/paper_math.py)检查图 3 至图 5 中的深度接近度、Z 分数筛选和选择概率限幅。三个构造样例的选择概率依次为 `0.05`、`0.60` 和 `0.95`。[EnergyPolicy](examples/energy_interface.py) 声明了算法 2 的抽象方法。

## 数据与种子

[数据说明](data/README.zh-CN.md)提供与论文表 4 至表 6 核对过的计数、对应的逐次运行记录及比较规则。[种子目录](seed/README.zh-CN.md)列出了输入文件格式。

## 许可与引用

各 C 组件附有各自的许可证。使用 Suzz 或引用其实验结果时，请引用[论文](suzz_scp.pdf)。

Xingquan Mao、Wenjun Feng、Jinfu Chen、Yisong Liu、Zhehao Li 和 Fan Zhou。*Suzz: Attribute-Proximity-Based Seed Prioritization and Energy Allocation for Greybox Fuzzing*。
