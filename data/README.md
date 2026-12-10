# Evaluation data

[简体中文](README.zh-CN.md)

| File | Contents |
| --- | --- |
| [verified_summary.csv](verified_summary.csv) | 114 target and configuration pairs that agree with the paper: 52 from Table 4, 49 from Table 5, and 13 from Table 6 |
| [verified_workbook_runs.csv](verified_workbook_runs.csv) | The five counts for each pair, in workbook order, for a total of 570 rows |

Join the files on `paper_table`, `metric`, `target`, and `configuration`. Within a pair, `workbook_run` gives the run order and `workbook_first_row` is the one-based row index. `AFLS`, `HavocMAB-S`, and `DARWIN-S` correspond to Suzz(AFL), Suzz(HavocMAB), and Suzz(DARWIN).

Each pair has five numeric run counts. For Table 4, compare the integer part of their mean with the paper. For Tables 5 and 6, compare the mean directly. Empty cells do not count as zero. These files cover the counts that pass this check. They do not provide Figure 7 time series or identify individual log files.
