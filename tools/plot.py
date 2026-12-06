"""
Plot the benchmark times written by src/benchmarks.cpp.

Usage:
    python3 tools/plot.py PATH [--k K] [--out DIR]

Example:
    python3 tools/plot.py output/benchmark_cntp_2026_11_15_13_34.json --k 16

For each distance k (or only the given one), saves <name>_k<k>.png to DIR (default: latex/slides/assets/images/ in
the project root), with the average time of each algorithm over increasing N and its standard
deviation as error bars.
"""

import argparse
import json
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np

OUTPUT_DIR = Path(__file__).resolve().parent.parent / "latex" / "slides" / "assets" / "images"

# Fixed order, so each algorithm keeps its color and marker in every figure
ALGORITHMS = (
    ("lemma3", "Lemma 3", "#2a78d6", "o"),
    ("alg1", "Alg1", "#eb6834", "s"),
    ("alg2", "Alg2", "#1baf7a", "^"),
)


def parse_args() -> tuple[str, int | None, Path]:
    """
    Parse command line arguments.

    Returns the path to the benchmark file, the distance to plot, if given, and the output directory.
    """
    parser = argparse.ArgumentParser("plot")
    parser.add_argument("path", help="Caminho do arquivo .json do benchmark")
    parser.add_argument("--k", type=int, default=None, help="Distância a plotar (padrão: todas)")
    parser.add_argument("--out", type=Path, default=OUTPUT_DIR, help="Output directory")

    args = parser.parse_args()

    return args.path, args.k, args.out


def style_axes(ax: plt.Axes) -> None:
    """Recessive grid and axes, so the data stands out."""
    ax.grid(True, which="major", color="#e5e5e5", linewidth=0.8)
    ax.set_axisbelow(True)

    for side in ("top", "right"):
        ax.spines[side].set_visible(False)


def save_figure(fig: plt.Figure, path: Path) -> None:
    """Save a figure and release its memory."""
    fig.tight_layout()
    fig.savefig(path)
    plt.close(fig)


def plot_k(benchmark: dict, k: int, path: Path) -> None:
    """Save the average time of each algorithm over increasing N, for a fixed distance k."""
    results = sorted((r for r in benchmark["results"] if r["k"] == k), key=lambda r: r["N"])
    ns = [r["N"] for r in results]

    fig, ax = plt.subplots(figsize=(8, 6), facecolor="white")
    style_axes(ax)

    for key, label, color, marker in ALGORITHMS:
        # Nanoseconds to microseconds
        times = [np.array(r["ns"][key]) / 1000 for r in results]
        means = np.array([t.mean() for t in times])
        stds = np.array([t.std(ddof=1) if len(t) > 1 else 0.0 for t in times])

        ax.errorbar(
            ns,
            means,
            yerr=stds,
            color=color,
            marker=marker,
            markersize=6,
            linewidth=2,
            capsize=3,
            label=label,
        )

        # Direct label at the end of each line, in text color
        ax.annotate(
            label,
            (ns[-1], means[-1]),
            xytext=(8, 0),
            textcoords="offset points",
            verticalalignment="center",
            fontfamily="serif",
        )

    # Times span several orders of magnitude, and N doubles at each step
    ax.set_xscale("log", base=2)
    ax.set_yscale("log")
    ax.set_xticks(ns)
    ax.set_xticklabels([str(n) for n in ns])

    ax.set_title(f"Tempo Médio por N (n = {benchmark['n']}, k = {k})", fontfamily="serif")
    ax.set_xlabel("N", fontfamily="serif")
    ax.set_ylabel("Tempo (µs)", fontfamily="serif")
    ax.legend(loc="upper left")

    save_figure(fig, path)


def main():
    path, k, output_dir = parse_args()

    with open(path) as file:
        benchmark = json.load(file)

    ks = sorted({r["k"] for r in benchmark["results"]}) if k is None else [k]

    output_dir.mkdir(parents=True, exist_ok=True)

    for k in ks:
        output = output_dir / f"{Path(path).stem}_k{k}.png"
        plot_k(benchmark, k, output)
        print(f"Saved {output}")


if __name__ == "__main__":
    main()
