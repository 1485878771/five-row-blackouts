# Five-row rectangle blackouts · 复核指南

先读 FiveRows.md。另一个独立数论结果见 HeightGap.md。全部计算在本地完成，无需联网取数据。

## 一键重算

在解压后的目录里执行 `sh reproduce.sh`。需 Linux、g++（支持 C++17 与 GNU 头文件）、Python 3、NumPy、SciPy、sha256sum。测试环境使用 Python 3.12、NumPy 2.3.5 和 SciPy 1.17.0。不要用 Python 的 -O 参数，它会关闭断言。脚本在 fresh 子目录里重建并比对文件。

## 快速复核

只运行 `python3 verify.py` 会使用包内六张稀疏矩阵，检查图结构、增长率区间和 380 次多项式证书，生成 terms.txt。程序假定 SciPy 返回的强连通分量按逆拓扑编号，并用断言核查此条件。verification.txt 和 direct.txt 是参考输出。浮点常数的最后几位可能随平台变化。

- grid.cpp 构造自动机并做等价类压缩。p3.txt、p5.txt、p6.txt、p9.txt、p10.txt 和 p17.txt 是生成函数的整数矩阵数据。
- brute.cpp 用等长且中点相同的对角线枚举矩形，直接测试任意两矩形的对称差是否全黑。它与主算法共用二分图结构定理，独立实现几何检查，不使用主算法的状态或判定表。
- root.txt 按降幂存放多项式的 381 个整数系数。候选式由模素数线性递推和中国剩余定理找到，证明只用精确代入，不依赖猜式过程。
- verify.py 检验整数证书并估算首项常数。terms.txt 每行是列数和精确方案数，从 0 到 100。
- 所有矩阵的行列编号从 1 开始。首行给维数及起始编号，其余行依次给行号、接受标志和后继编号列表，重复编号计重数。
