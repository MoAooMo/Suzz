"""Check the seed scores and selection probabilities in Figures 3–5."""

from math import isclose
from statistics import mean, pstdev


def main():
    # Figure 3 lists these deviations from the depth reference of 95.
    deviations = (70, 57, 76, 65, 10, 63, 14, 51, 45, 0,
                  59, 2, 69, 23, 69, 78, 79, 59, 72, 10)
    largest_deviation = max(deviations)
    scores = tuple(1 - deviation / largest_deviation for deviation in deviations)
    assert isclose(scores[9], 1.0)
    assert isclose(scores[11], 77 / 79)
    assert isclose(scores[16], 0.0)

    # A synthetic queue illustrates the Z-score screening in Figure 4.
    sample = (2, 3, 4, 5, 6, 7, 100)
    center, spread = mean(sample), pstdev(sample)
    assert abs((sample[-1] - center) / spread) > 2
    assert abs((sample[-2] - center) / spread) <= 2

    # Synthetic proximity scores illustrate Figure 5 and Equation 6.
    examples = ((0.02, 0.01, 0.00), (0.45, 0.60, 0.20), (1.00, 0.70, 0.15))
    probabilities = tuple(min(0.95, max(0.05, max(row))) for row in examples)
    assert probabilities == (0.05, 0.60, 0.95)

    print(f"Figure 3 depth scores for S10, S12, and S17: "
          f"{scores[9]:.6f}, {scores[11]:.6f}, {scores[16]:.6f}")
    print("Synthetic selection probabilities:", *probabilities)


if __name__ == "__main__":
    main()
