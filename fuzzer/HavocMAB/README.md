# HavocMAB

[简体中文](README.zh-CN.md)

HavocMAB is the baseline for Suzz(HavocMAB). Its mutation operator policy uses a multi-armed bandit. The main loop is in `afl-fuzz.c` and the bandit routines are in `bandit.h`.

For the comparison setup and evaluation counts, see [Suzz](../../README.md). For AFL conventions, see the [AFL manual](../AFL/UPSTREAM.md). This component's terms are in [LICENSE](LICENSE).
