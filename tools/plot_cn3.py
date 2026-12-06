"""
Plot the CN3 benchmark times written by src/benchmarks.cpp, in the style of Fig. S1 of El-Kebir et al.

Usage:
    python3 tools/plot_cn3.py PATH [--out DIR]

Saves <name>.png to DIR (default: latex/slides/assets/images/ in the project root), with the average time of each algorithm over
increasing n, one line per N, on a log scale.
"""

import argparse
import json
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import FuncFormatter

OUTPUT_DIR = Path(__file__).resolve().parent.parent / "latex" / "slides" / "assets" / "images"

# DP-Alg1 in warm colors, DP-Alg2 in cool colors; each N gets a shade within its algorithm's colormap
ALGORITHMS = (
    ("dp_alg1", "DP-Alg1", ":", plt.cm.autumn, (0.0, 0.6)),
    ("dp_alg2", "DP-Alg2", "--", plt.cm.winter, (0.0, 1.0)),
)


def main():
    parser = argparse.ArgumentParser("plot_cn3")
    parser.add_argument("path", help="Caminho do arquivo .json do benchmark")
    parser.add_argument("--out", type=Path, default=OUTPUT_DIR, help="Output directory")
    args = parser.parse_args()
    path = args.path

    with open(path) as file:
        benchmark = json.load(file)

    fig, ax = plt.subplots(figsize=(9, 6), facecolor="white")
    ax.set_axisbelow(True)

    lowest, highest = np.inf, 0.0

    for key, label, style, colormap, (start, stop) in ALGORITHMS:
        # Highest N first, so the legend follows the vertical order of the lines, as in the paper
        Ns = sorted({r["N"] for r in benchmark["results"] if key in r["ns"]}, reverse=True)
        colors = colormap(np.linspace(start, stop, len(Ns)))

        for N, color in zip(Ns, colors):
            rows = sorted((r for r in benchmark["results"] if r["N"] == N and key in r["ns"]), key=lambda r: r["n"])

            # Nanoseconds to seconds
            means = [np.mean(r["ns"][key]) / 1e9 for r in rows]
            lowest, highest = min(lowest, min(means)), max(highest, max(means))

            ax.plot([r["n"] for r in rows], means, style, marker=".", color=color, label=f"{label} N={N}")

    # Same axes as Fig. S1: linear n from 0 to 1000 in steps of 100, log time in whole decades
    ax.set_xlim(0, 1000)
    ax.set_xticks(range(0, 1001, 100))
    ax.set_yscale("log")
    ax.set_ylim(10 ** np.floor(np.log10(lowest)), 10 ** np.ceil(np.log10(highest)))
    ax.yaxis.set_major_formatter(FuncFormatter(lambda y, _: f"{y:.10f}".rstrip("0").rstrip(".")))
    ax.grid(True, which="major", color="#c8c8c8", linewidth=0.8)
    ax.grid(True, which="minor", color="#ececec", linewidth=0.5)

    ax.set_title("Tempo Médio: DP-Alg1 vs. DP-Alg2", fontfamily="serif")
    ax.set_xlabel("n", fontfamily="serif")
    ax.set_ylabel("log$_{10}$(s)", fontfamily="serif")
    ax.legend(loc="center left", bbox_to_anchor=(1, 0.5), fontsize="small")

    args.out.mkdir(parents=True, exist_ok=True)
    output = args.out / f"{Path(path).stem}.png"

    fig.tight_layout()
    fig.savefig(output)
    plt.close(fig)

    print(f"Saved {output}")


if __name__ == "__main__":
    main()
