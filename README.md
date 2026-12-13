# Five-row rectangle blackouts

Computational results for [OEIS A401225](https://oeis.org/A401225). On a grid of five rows and n columns, hide n+6 points so that the remaining visible corners distinguish every pair of rectangles, including tilted ones. How many ways are there to do this?

**Status** — AI-assisted research draft, open for independent verification. The arguments and code were developed with ChatGPT. The results have not been peer reviewed. No priority claim is made.

## Results

The [main note in Chinese](FiveRows.md) gives an exact rational generating function in sparse matrix form and a computer-assisted argument for the asymptotic formula

$$
a_n \sim C n^6 \rho^n, \qquad \rho \approx 3.54387564628271962.
$$

The leading constant is estimated numerically at $1.3215190 \times 10^{-8}$. The growth-rate interval is verified with integer arithmetic. See [the original question by Arjun Pemmasani](https://github.com/apemm/rectangle-blackouts/blob/main/papers/enumeration/sections/sec9_end.tex) and [the structural result used here](https://arxiv.org/abs/2612.06440).

| Columns | Valid blackouts |
| ---: | ---: |
| 23 | 5,510,071,794,736 |
| 24 | 26,173,142,765,158 |
| 25 | 122,364,527,657,914 |
| 26 | 564,005,977,757,378 |

[Exact counts through 100 columns](terms.txt) · [Polynomial certificate](root.txt) · [Verification output](verification.txt)

## Reproduce

On Linux with Python 3.12, g++, and GNU coreutils, run the following from the repository root.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r requirements.txt
sh reproduce.sh
```

The script checks the supplied hashes, runs the independent small-grid enumeration, regenerates all six matrices in `fresh/`, and compares them byte for byte. It then verifies the spectral certificate and compares all counts through 100 columns. Run `python3 verify.py` for the matrix checks alone. Keep Python assertions enabled.

## 中文说明

本项目研究五行格点上如何遮去 n+6 个点，让任意两个矩形都能通过剩下的顶点区分。主文给出精确的矩阵形式生成函数和增长率的计算机辅助证明，欢迎独立复核。

- [主文与证明](FiveRows.md) · [中文复核指南](REPRODUCE.md)
- [状态图构造](grid.cpp) · [独立枚举](brute.cpp) · [证书检验](verify.py)
- [独立附录](HeightGap.md)讨论另一道斜矩形最小高度问题。附录的数论论证不在复跑脚本的检验范围内。

## License

[MIT](LICENSE). Referenced publications and external resources retain their own terms.
