# 141【扩展】中国剩余定理及其扩展

> 视频：[算法讲解141（B站 · 左程云）](https://www.bilibili.com/video/BV17JHEebEGC)

> **适用范围**：C · ACM 省选 / 金牌 — 数论（中国剩余定理 / 扩展中国剩余定理），省选级，蓝桥和机试都用不到

**本集解决什么**：把一堆同余方程 `x ≡ r[i] (mod m[i])` 合并成一个。模数两两互质时用 CRT 的构造法一次算完；模数任意（甚至不互质）时用 EXCRT 逐条合并，顺手判无解。最后两道题练的是同一件事：把「恰好归零」「至少多 c」这类条件翻译成同余式。

**先学什么**：PPT 第 1 页原话列了四条——「讲解041 - 同余原理，加减乘的同余」「讲解099 - 逆元和除法同余，逆元的意义，除法同余」「讲解139 - 裴蜀定理和扩展欧几里得算法，扩展欧几里得算法详解，扩展欧几里得算法求逆元」「讲解140 - 扩展欧几里得和二元一次不定方程，分析解如何变化的数学工具」。其中 [139 裴蜀定理和扩展欧几里得算法](../notes/class139.html)、[140 扩展欧几里得和二元一次不定方程](../notes/class140.html) 是硬前置：本集两个模板里的 `exgcd` 和「通解 = 特解 + 步长·k」都直接来自这两集。041、099 的笔记页尚未生成，只能按 PPT 标注理解，**待核实**它们的具体集号页面是否另行补建。

## 题目目录

- [中国剩余定理模版（P1495）](#p1)
- [扩展中国剩余定理模版（P4777）](#p2)
- [猜数字（P3868）](#p3)
- [屠龙勇士（P4774）](#p4)

**文件**：每题一个实现文件——[Code01_CRT.cpp](../cpp/class141/Code01_CRT.cpp)、[Code02_EXCRT.cpp](../cpp/class141/Code02_EXCRT.cpp)、[Code03_GuessNumber.cpp](../cpp/class141/Code03_GuessNumber.cpp)、[Code04_DragonSlayer.cpp](../cpp/class141/Code04_DragonSlayer.cpp)；对拍在 [tests.cpp](../cpp/class141/tests.cpp)。

---

## 一、Code01：中国剩余定理模版（P1495）

**关键观察**：要凑的那个 `x` 可以拆成 `x = c1 + c2 + ... + cn`，让第 i 项只对第 i 条方程负责：`ci % m[i] = r[i]`，而对别的模数 `ci % m[j] = 0 (j != i)`。这样相加之后每条方程自动成立。`ai = lcm / m[i]` 天生就是所有 `m[j] (j != i)` 的倍数，正好满足「对别人隐身」；再乘上 `ai` 在 `% m[i]` 下的逆元，就能把余数从 1 调成 `r[i]`。

**关键一步**：

```cpp
ai = lcm / m[i];
exgcd(ai, m[i]);                                   // 得到 ai 的逆元 x
ci = multiply(r[i], multiply(ai, x, lcm), lcm);     // ci 只负责第 i 条
ans = (ans + ci) % lcm;
```

**边界与易错**：

1. `ai`、`r[i]` 都可能到 `10^18` 量级，`ai * x` 直接乘会溢出 `long long`，必须用龟速乘 `multiply`。
2. 扩欧返回的逆元 `x` 可能是负数，`multiply` 开头 `(a % mod + mod) % mod` 这一层不能省。
3. 互质是逆元存在的前提：`gcd(ai, m[i]) != 1` 时扩欧给出的 `x` 不是逆元，构造直接失效。这个模板只适用于题面保证互质的数据。
4. 全部 `r[i] = 0` 时模板返回 `0`，而题目要「最小正数解」，严格说应为 `lcm`。洛谷 P1495 的数据是否会出现全 0 未核对，**待核实**；稳妥写法在返回前补 `if (ans == 0) ans = lcm;`。
5. 原 Java 用 `StreamTokenizer.nval`（double）读整数，超过 `2^53` 会丢精度；C++ 版改 `scanf("%lld")`。

**自测**：

```
3
3 1
5 1
7 2
```

应输出 `16`（本次已运行；16 % 3 = 1，16 % 5 = 1，16 % 7 = 2）。故意把逆元乘反、或漏掉龟速乘的取模，这条会给出不满足某条方程的错解。

**复杂度**：`n` 次扩欧 + `2n` 次龟速乘，`O(n (log m + log lcm))` 时间；`O(n)` 空间。

## 二、Code02：扩展中国剩余定理模版（P4777）

**关键观察**：不再要求互质，改成一条一条合并。维护「前 i 条方程的全部解恰好是 `ans = lcm * x + tail`」，其中 `lcm` 是前 i 个模数的最小公倍数、`tail` 是最小非负特解。加入下一条 `ans = m[i] * y + r[i]` 时，两式相减得到二元一次不定方程 `lcm * x + m[i] * y = r[i] - tail`，用扩欧解它，再把 `x` 的通解代回去，状态又变回同样的形状。

**状态与不变量**：`(lcm, tail)` 表示 `ans ≡ tail (mod lcm)`，且 `0 <= tail < lcm`。初始 `(1, 0)` 表示「所有整数都满足」；每合并一条方程，`lcm` 变成 `lcm * (b/d)`，`tail` 变成 `(tail + lcm * x0) % lcm'`。

**关键一步**：

```cpp
b = m[i];
c = ((r[i] - tail) % b + b) % b;
exgcd(lcm, b);                       // d = gcd(lcm, b)，x 是 lcm 的系数
if (c % d != 0) return -1;           // 无整数解
x0 = multiply(x, c / d, b / d);      // 最小非负特解，模 b/d 而不是 b
tmp = lcm * (b / d);
tail = (tail + multiply(x0, lcm, tmp)) % tmp;
lcm = tmp;
```

**边界与易错**：

1. `c` 必须先归一到 `[0, b)`。C++ 的 `%` 向零截断，`(r[i] - tail)` 为负时直接取模仍是负数。
2. `x0` 取 `% (b/d)`：通解步长是 `b/d`，用 `b` 会漏掉一部分解。
3. `tail` 更新后必须 `% tmp`，否则它会涨到 `lcm` 以上，下一轮的 `c` 全错。
4. 无解输出 `-1`，别输出 `0`。
5. `lcm * (b/d)` 依赖题面「所有模数的最小公倍数 ≤ 10^18」这一约束；换成更大的数据要上 `__int128`。
6. 余数 `r[i]` 可以大于等于 `m[i]`，公式本身能处理，但 `c` 的归一化不能省。

**自测**：

```
3
3 1
5 1
7 2
```

应输出 `16`（本次已运行，与 Code01 交叉验证）。

再测一组不互质且矛盾的数据：

```
2
2 0
4 1
```

应输出 `-1`（本次已运行）。这条专抓「忘了判 `c % d != 0`」——漏判时程序会给出一个只满足第一条方程的假解。

**复杂度**：每条方程一次扩欧 + 两次龟速乘，`O(n log C)`，`C ≤ 10^18`；`O(n)` 空间。

## 三、Code03：猜数字（P3868）

**关键观察**：题面条件 `m[i] | (x - r[i])` 与 `x ≡ r[i] (mod m[i])` 完全等价，唯一的新东西是 `r[i]` 可以为负。负余数在模意义下本来就合法（`-1 ≡ m-1`），所以读入后先统一搬进 `[0, m[i])`，剩下的就是模板。题面保证 `m[]` 两两互质，因此 `crt` 和 `excrt` 都能解；文件里两版都保留，`main` 调 `excrt`。

**关键一步**：

```cpp
for (int i = 1; i <= n; i++)
    r[i] = (r[i] % m[i] + m[i]) % m[i];
printf("%lld\n", Code03_GuessNumber::excrt(n));
```

**边界与易错**：

1. 输入顺序是**先一整行 `r[]`，再一整行 `m[]`**，不是每行一对；读错直接全错。
2. 负余数只归一化一次。在 `excrt` 内部再补加一次 `m` 会破坏 `c ∈ [0, b)` 的前提。
3. `m[i] = 1` 合法：`b/d = 1`，`multiply(..., 1)` 返回 0，方程恒成立，模板不用特判。
4. 所有 `r[i]` 归一化后全 0 时，`excrt` 返回 0；题目要最小正数解，这种数据是否出现**待核实**。
5. 结果类型是 `long long`，`m[]` 乘积可到 `10^18`，别用 `int`。

**自测**：

```
3
1 1 2
3 5 7
```

应输出 `16`（本次已运行）。

再测负余数：

```
1
-1
3
```

应输出 `2`（本次已运行，`-1 ≡ 2 (mod 3)`）。这条能抓到「忘了把负余数搬正」——不搬时会输出 `-1`。

**复杂度**：`n ≤ 10`，一次合并一条，`O(n log max m)`，可忽略。

## 四、Code04：屠龙勇士（P4774）

**关键观察**：整道题分两段，第一段和 `ans` 完全无关——选哪把剑只看当前血量和剑的集合，所以先用一棵有序表把每只龙对应的 `attack[i]` 定下来，同时算出 `mx = max ceil(hp[i] / attack[i])`。第二段才是同余：砍 `ans` 下、恢复 `k` 轮后恰好归零，即

```
ans * attack[i] = hp[i] + k * recovery[i]
```

对 `recovery[i]` 取模，`k` 项消失，得到 `attack[i] * ans ≡ hp[i] (mod recovery[i])`——系数不是 1 的同余方程组，合并方式和 EXCRT 一样，只是把 `lcm` 换成 `attack[i] * lcm`。

**状态与不变量**：外层是有序表里「还剩哪些剑、各几把」；内层仍是 `(lcm, tail)`，表示已合并方程的全部解为 `ans ≡ tail (mod lcm)`。最后还多一个约束 `ans >= mx`，它不来自同余，而来自「恢复次数 `k` 必须非负」。

**关键一步**：

```cpp
a = multiply(attack[i], lcm, recovery[i]);       // 系数 attack[i]*lcm，先取模防溢出
b = recovery[i];
c = (long long)(((( __int128)hp[i] - (__int128)attack[i] * tail) % b + b) % b);
exgcd(a, b);
if (c % d != 0) return -1;
x0 = multiply(x, c / d, b / d);
tmp = lcm * (b / d);
tail = (tail + multiply(x0, lcm, tmp)) % tmp;
lcm = tmp;
```

解完之后把解抬到 `>= mx`：

```cpp
if (tail >= mx) ans = tail;
else ans = (mx - tail + lcm - 1) / lcm * lcm + tail;
```

**边界与易错**：

1. 选剑必须用**原始血量**，`hp[i] %= recovery[i]` 要放在选完剑之后；顺序反了会选错剑。
2. `reward[i]` 的剑要等这一只龙选完再入表，否则会提前用到还没到手的剑。
3. 剑用掉后计数减到 0 必须删键，否则下一次 `floorKey` 会取到一把已经不在的剑。C++ 的对应写法是 `upper_bound(hp[i])` 回退一步；回退不了（`it == begin()`）才取 `begin()`。
4. `attack[i] * tail` 在 `long long` 上可能溢出。原 Java 直接乘，C++ 版改用 `__int128` 取余，数学结果不变。
5. 原 Java 的局部变量叫 `max`，C++ 里会遮蔽 `std::max`，移植时改名 `mx`，语义不变。
6. `recovery[i] = 1` 时 `multiply(..., 1)` 返回 0、`exgcd(0, 1)` 得 `d = 1`，模板仍然正确，不用特判。
7. 多组数据之间 `sorted` 要清空（`allocate` 开头做了 `sorted.clear()`）。
8. `mx` 是「把所有龙打到 ≤ 0 所需打击次数的最大值」；漏掉 `ans >= mx` 会把恢复次数算成负数，答案偏小。

**自测**：

```
1
1 1
5
3
1
2
```

即 `n = 1, m = 1, hp = 5, recovery = 3, reward = 1, init = 2`，应输出 `4`（本次已运行）。手算：`2 * ans ≡ 5 ≡ 2 (mod 3)` 得 `ans ≡ 1 (mod 3)`；又 `ans >= ceil(5/2) = 3`，最小合法值是 4。

再测无解：

```
1
1 1
1
2
1
2
```

即 `hp = 1, recovery = 2, attack = 2`，应输出 `-1`（本次已运行）。`2 * ans ≡ 1 (mod 2)` 左边恒为偶数，无解；漏判 `c % d` 会输出一个假答案。

**复杂度**：选剑 `O((n + m) log m)`；合并方程 `O(n log C)`，`C ≤ 10^18`；空间 `O(n + m)`。

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 类名 | 原 Java 的 `public class CodeXX` 改成 `struct CodeXX`，提交时统一改 `Main` |
| 类内静态数组 | `inline static long long m[MAXN]`，C++17 免类外定义 |
| `TreeMap<Long, Integer>` | 换 `std::map<long long, int>`；`floorKey(x)` = `upper_bound(x)` 回退一步，`firstKey()` = `begin()` |
| `Math.max` 与局部变量 `max` | 局部变量 `max` 会遮蔽 `std::max`，屠龙勇士里改名 `mx` |
| 读入 | Java 的 `StreamTokenizer.nval` 是 double，大整数会丢精度；C++ 用 `scanf("%lld")` / `cin` 直接读 `long long` |
| 负余数 | 两边 `%` 都向零截断，都必须 `(x % m + m) % m` |
| 溢出 | 龟速乘 `multiply` 全程取模；屠龙勇士的 `attack[i] * tail` 用 `__int128` 兜底 |
| 多组数据 | C++ 静态数组不会自动清零，该清的 `head/cnt/dist/update/enter/sorted` 一个都不能漏 |

数据范围：P1495 的 `n ≤ 10`、模数积 `≤ 10^18`；P4777 的 `n ≤ 10^5`、`m[i] ≤ 10^12`、最小公倍数 `≤ 10^18`；P3868 的 `n ≤ 10`、`|r[i]| ≤ 10^9`、`m[i] ≤ 6×10^3`；P4774 的数组规模见题面，本实现按 `MAXN = 100001` 开。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：四个实现文件逐个 `g++ -std=c++17 -O2 -Wall`，全部 0 error、0 warning；`tests.cpp` 加 `-Wl,--stack,268435456` 后同样 0 error、0 warning。
- demo main 本次实跑：
  - Code01 输入 `3 / 3 1 / 5 1 / 7 2` → `16`；
  - Code02 同一输入 → `16`；输入 `2 / 2 0 / 4 1` → `-1`；
  - Code03 输入 `3 / 1 1 2 / 3 5 7` → `16`；输入 `1 / -1 / 3` → `2`；
  - Code04 输入 `1 / 1 1 / 5 / 3 / 1 / 2` → `4`；输入 `1 / 1 1 / 1 / 2 / 1 / 2` → `-1`。
- `tests.cpp` 本次实跑输出：

```
crt ok
excrt ok
guessnumber ok
dragon ok (solvable=1854, unsolvable=2146)
multiply ok
big-lcm ok (1999999732000008946)
big-excrt ok
scale ok
cross ok
all pass
```

- 对拍覆盖：CRT 3000 组互质小素数 vs 枚举；EXCRT 3000 组任意模数（含矛盾系统）vs 枚举；猜数字 3000 组含负余数；屠龙勇士 4000 组 vs 独立 `multiset` 模拟；龟速乘 2000 组 vs `__int128`；另有 `lcm ≈ 2×10^18`、非互质大数、`n = 10^5` 规模边界和 CRT/EXCRT 交叉验证。
- 待核实：PPT 前置 041、099 的笔记页不存在；P1495 / P3868 是否允许「全 0 余数」导致答案为 0，未查题面数据。

</details>
