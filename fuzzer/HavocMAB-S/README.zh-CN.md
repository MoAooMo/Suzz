# HavocMAB-S

[English](README.md)

HavocMAB-S 实现 Suzz(HavocMAB)。队列选择位于 `afl-fuzz.c`，属性评分函数位于 `seedschedule.h`，变异算子调度仍由 `bandit.h` 实现。

对照配置和实验计数见 [Suzz](../../README.zh-CN.md)，AFL 的通用约定见 [AFL 中文手册](../AFL-UPSTREAM.zh-CN.md)。本组件的许可条款见 [LICENSE](LICENSE)。
