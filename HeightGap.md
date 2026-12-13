# 附录 · 斜矩形最小高度的猜测公式可以高估任意倍

**独立推导的加强问题，供复核。** [A338885](https://oeis.org/A338885) 的原猜想已有[宽度 655 的反例](https://isitsolved.com/journal/2611.00418/the-first-failure-of-the-tilted-rectangle-minimum)。这里讨论进一步的问题，不主张原反例或下列加强结论的优先权。

令 $H(n)$ 为宽 n 的轴对齐外框容纳一个四边都接触外框、且各边皆倾斜的格点矩形所需的最小高度。[A228286](https://oeis.org/A228286) 给出的猜测值为

$$
G(n)=\min_{xy+z=n}(x+yz),\qquad x,y,z\in\mathbb Z_{>0}.
$$

**命题。** 对每个固定整数 $m\ge2$，有无穷多对素数 $X<p<q\le 2X$ 满足

$$
n=pq+m^2,\qquad H(n)\le m(p+q),\qquad G(n)=q+m^2p.
$$

因而 $G(n)/H(n)>m/3$，比值无界。量词顺序很重要，先固定 m，再让 X 足够大。本论证没有给出小规模反例的高效搜索法。

## 从几何到因数

从最左点出发取两边 $(m^2,-mp)$ 和 $(pq,mq)$。内积为零，外框尺寸为 $(pq+m^2)\times m(p+q)$。猜测公式如果取 $z=m^2$，则 $y\mid pq$，四种选择中 $y=p$ 最优，因为 $p<q$ 且 p 足够大。若其他 z 也能使 $x+yz\le q+m^2p\le K X$，其中 $K=2(1+m^2)$，则 $x,y,z\le KX$，且

$$
4z(n-z)\le (x+yz)^2\le K^2X^2.
$$

由 $n-z\ge X^2/2$ 得 $z\le K^2/2$。并且 $X/(2K)\le y\le KX$。故只需同时排除有限多个固定非零位移 $h=m^2-z$，让 $pq+h$ 没有与 X 同量级的因数。

## 引理

固定 $h\ne0$ 及 $0<c<C$。在区间 $(X,2X]$ 的有序素数对中，$pq+h$ 有因数落在 $[cX,CX]$ 内的比例趋于零。

以下对数为自然对数。设 $L=\log\log X$，$Y=X^{1/L^3}$，$\mathcal P$ 为 $( (\log X)^{10},Y]$ 内素数，$\omega(u)$ 只计其中整除 u 的不同素数。由 Mertens 第二定理，$\sum_{r\in\mathcal P}1/r=L+O(\log L)$。

### 一条筛上界

设 $N(d)$ 为满足 $d\mid pq+h$ 的上述素数对数。若 $(d,h)>1$，则 X 充分大时为零。对 $(d,h)=1$，在两段范围 $1\le d\le X^{1/L}$ 或 $d\asymp X$ 内一致有

$$
N(d)\le \frac{X^2}{d}\exp(-2L+O(\log L)).
\tag{1}
$$

这里及下文，$\asymp$ 的比较常数固定。为证明 (1)，先把 p、q 放宽成区间内普通整数 u、v，保留 $uv\equiv-h\pmod d$。对每个 $r\in\mathcal P$ 且 $r\nmid d$，排除 $r\mid uv$。用 Bonferroni 上界截到偶数 $J=2\lceil L^2\rceil$ 项阶数。对每个所选素数，条件指示函数展开为

$$
[ r\mid u]+[r\mid v]-[r\mid u][r\mid v].
$$

因此要统计 $a\mid u,b\mid v$ 的子项，其中 $(ab,d)=1$，$a,b\le Y^J=X^{o(1)}$。这些子项总数至多 $\sum_{j\le J}3^jY^j=X^{o(1)}$。

写 $u=au',v=bv'$，所得乘积同余的右端为模 d 的单位。当 $d\asymp X$，按 [Shparlinski, Modular Hyperbolas, 式 (10)](https://arxiv.org/pdf/1103.2879) 的固定区间估计，子项为

$$
\frac{\varphi(d)X^2}{d^2ab}+O(X^{1/2+o(1)}).
$$

若区间长于 d，分成有界个长度不超过 d 的区间，取整产生的误差为 $O(1)$。对 $d\le X^{1/L}$，逐个可逆剩余类计数即可给出相同主项及 $O(X+d)$ 的误差，亦包括 $d=1$。两段总误差各自远小于 (1) 右端。

提出公共主项后，局部排除密度为 $2/r-1/r^2$。截断积与全积相差至多 $\sum_{j>J}(3L)^j/j!=o(e^{-10L})$，因为各阶初等对称和不超过对应幂和除以阶乘。又 $\sum_{r\in\mathcal P,r\mid d}1/r\ll\log(2d)/(\log X)^{10}=o(1)$，所以全积为 $\exp(-2L+O(\log L))$。这证明 (1)。

### 三个例外集合

由素数定理，素数对总量 $T\asymp X^2e^{-2L}$。以下三个集合各占 $o(T)$。

1. **重复因子。** 存在 $r\in\mathcal P$ 满足 $r^2\mid pq+h$。在 (1) 中对 $r^2$ 求和，比例至多为 $\exp(O(\log L))\sum_{r>(\log X)^{10}}r^{-2}=o(1)$。

2. **小素因数过多。** 设 $k=\lfloor L/2\rfloor$。对 $\binom{\omega(pq+h)}k$ 求和，把每个 k 元素素数集的乘积代入 (1)，因 $Y^k\le X^{1/L}$，其平均值至多为
   $$
   \exp(O(\log L))\frac{(L+O(\log L))^k}{k!}.
   $$
   当 $\omega(pq+h)\ge1.5L$，其贡献至少为 $\binom{\lceil1.5L\rceil}k$。相除并用 Stirling 公式，例外比例至多 $\exp(-(1.5\log1.5-0.5)L+O(\log L))=o(1)$。

3. **某个因数的小素因数过少。** 对任意固定 $0<c'<C'$，数 $d\in[c'X,C'X]$ 中满足 $\omega(d)\le0.75L$ 的个数至多
   $$
   X\exp\big(-(0.25+0.75\log0.75)L+O(\log L)\big).
   $$
   事实上取 $t=0.75$，展开 $t^{\omega(d)}=\prod_{r\in\mathcal P}(1-(1-t)[r\mid d])$，如前截到偶数阶 J 得上界。此加权 Bonferroni 不等式也可由让每个整除 d 的素数独立以概率 $1-t$ 入选，再估计无一入选的概率得到。各项的整除计数为区间长度除以相应素数乘积再加 $O(1)$，合计取整误差 $X^{o(1)}$。故权重和至多 $X\exp(-(1-t)L+O(\log L))$，再除以 $t^{0.75L}$ 即得。由于 $0.25+0.75\log0.75>0$，对这些 d 累加 (1)，得到 $o(T)$ 对。

若 $pq+h=d e$ 且 $d\in[cX,CX]$，则 e 也在固定倍数的 X 区间内。把第三类例外用到 d 和 e 所在的两个区间。排除第一类后，$\omega(pq+h)=\omega(d)+\omega(e)$。排除第三类后右端大于 $1.5L$，与排除第二类矛盾。引理得证。

对有限多个 h 取并集仍为 $o(T)$，去掉 $p=q$ 后再按大小排序即可证明命题。此附录独立于五行计数结果。
