# Suzz

[简体中文](README.zh-CN.md)

Suzz studies how seed selection and mutation budget affect greybox fuzzing. The paper defines a seed score using execution time, mutation depth, and selection frequency. Each attribute is scored by its proximity to a reference value, and the highest score determines the selection probability after clipping. The paper also describes an energy policy that uses execution feedback to adjust the mutation budget.

## Code

| Host | Baseline | With Suzz |
| --- | --- | --- |
| AFL | [AFL](fuzzer/AFL/README.md) | [AFLS](fuzzer/AFLS/README.md) |
| HavocMAB | [HavocMAB](fuzzer/HavocMAB/README.md) | [HavocMAB-S](fuzzer/HavocMAB-S/README.md) |
| DARWIN | [DARWIN](fuzzer/DARWIN/README.md) | [DARWIN-S](fuzzer/DARWIN-S/README.md) |

Build the benchmark targets separately. The Python example checks the paper's arithmetic without running the C schedulers.

## Check the scoring example

Run with Python 3 from the repository root. No third-party packages are needed.

```sh
python3 examples/paper_math.py
```

The [example](examples/paper_math.py) covers depth proximity, Z-score screening, and probability clipping in Figures 3–5. The three synthetic selection probabilities are `0.05`, `0.60`, and `0.95`. [EnergyPolicy](examples/energy_interface.py) declares the abstract methods for Algorithm 2.

## Data and seeds

See the [data guide](data/README.md) for evaluation counts checked against Tables 4–6, their corresponding run counts, and the comparison rules. The [seed directory](seed/README.md) lists the input formats.

## License and citation

Each C component includes its own license. Please cite the [paper](suzz_scp.pdf) when using Suzz or its results.

Xingquan Mao, Wenjun Feng, Jinfu Chen, Yisong Liu, Zhehao Li, and Fan Zhou. *Suzz: Attribute-Proximity-Based Seed Prioritization and Energy Allocation for Greybox Fuzzing*.
