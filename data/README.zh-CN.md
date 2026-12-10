# 实验数据

[English](README.md)

| 文件 | 内容 |
| --- | --- |
| [verified_summary.csv](verified_summary.csv) | 与论文吻合的 114 组目标及配置。其中表 4 有 52 组，表 5 有 49 组，表 6 有 13 组 |
| [verified_workbook_runs.csv](verified_workbook_runs.csv) | 按工作簿顺序列出每组的五次运行计数，共 570 行 |

使用 `paper_table`、`metric`、`target` 和 `configuration` 关联两份文件。组内运行序号见 `workbook_run`，`workbook_first_row` 是从 1 开始的工作簿行号。`AFLS`、`HavocMAB-S` 和 `DARWIN-S` 分别对应论文中的 Suzz(AFL)、Suzz(HavocMAB) 和 Suzz(DARWIN)。

每组包含五个数值型运行计数。表 4 比较五次均值的整数部分，表 5 和表 6 直接比较均值。空白单元格不计为零。文件仅收录通过该规则核对的计数，不包含图 7 的时间序列，也不对应到单个日志文件。
