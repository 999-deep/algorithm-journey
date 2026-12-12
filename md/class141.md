# 141【扩展】中国剩余定理及其扩展

> **适用范围**：C · ACM 省选 / 金牌 — 有序表全家（AVL、跳表、替罪羊、Treap、Splay），省选级，蓝桥和机试都用不到

本集是「数论工具箱」的收口一集：把前面 041（同余的加减乘）、099（逆元与除法同余）、139（裴蜀定理、扩展欧几里得）、140（二元一次不定方程的通解结构）四块积木拼成两个模板——**中国剩余定理 CRT** 和 **扩展中国剩余定理 EXCRT**，再用两道题（猜数字、屠龙勇士）练「把实际问题翻译成同余方程组」。

开篇是《孙子算经》的著名问题：「有物不知其数，三三数之剩二，五五数之剩三，七七数之剩二，问物几何？」，也就是韩信点兵。这个问题就是 `x ≡ 2 (mod 3), x ≡ 3 (mod 5), x ≡ 2 (mod 7)`，答案 23。

| 能力 | CRT | EXCRT |
| --- | --- | --- |
| 模数要求 | 必须两两互质 | 任意（可重复质因子） |
| 核心工具 | 逆元（扩欧求逆） | 扩欧解 `ax + by = c` 的一般解 |
| 复杂度 | O(n·log) | O(n·log)，多一个 gcd 判断无解 |
| 能否判无解 | 互质时必有解 | 需要 `c % d != 0` 判无解 |

---

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 中国剩余定理模版 | 洛谷 P1495 曹冲养猪 | [Code01_CRT.cpp](../cpp/class141/Code01_CRT.cpp) | ACM：`n`，随后 n 行 `m r`；输出一行最小正数解 |
| 扩展中国剩余定理模版 | 洛谷 P4777（同链接也过 P1495） | [Code02_EXCRT.cpp](../cpp/class141/Code02_EXCRT.cpp) | ACM：`n`，随后 n 行 `m r`；输出一行解，无解输出 `-1` |
| 猜数字 | 洛谷 P3868 [TJOI2009] | [Code03_GuessNumber.cpp](../cpp/class141/Code03_GuessNumber.cpp) | ACM：`n`，一行 n 个 `r`，一行 n 个 `m`；输出一行解（文件内同时保留 `crt` / `excrt` 两版，`main` 调 `excrt`） |
| 屠龙勇士 | 洛谷 P4774 [NOI2018] | [Code04_DragonSlayer.cpp](../cpp/class141/Code04_DragonSlayer.cpp) | ACM：先 `cases`，每组 `n m` + 四行数组 `hp[] recovery[] reward[] init[]`；每组输出一行答案或 `-1` |
| 对拍 / 边界测试 | 本集自测 | [tests.cpp](../cpp/class141/tests.cpp) | 无输入，输出 `all pass` |

---

## 1. 中国剩余定理（Code01_CRT）

### 题目

给出 n 个同余方程 `x ≡ r[i] (mod m[i])`，**所有 m[i] 两两互质**，求满足全部方程的最小正数解 x。

数据范围（PPT slide3）：`1 <= n <= 10`，`0 <= r[i]、m[i] <= 10^5`，所有 m[i] 的乘积 `<= 10^18`。

### 思路推导（保留原作者的构造顺序）

原作者给的不是「证明」而是「构造」，核心一句话：

> 求解的原理：`x = c1 + c2 + c3 + ... + cn`，如果 `i != j`，`ci % mi = ri`，`ci % mj = 0`，则 x 达标。

也就是说，第 i 项只负责第 i 个方程，对别的方程必须「隐身」（被别的模数整除）。于是：

1. 先算 `lcm = m1 * m2 * ... * mn`。因为模数两两互质，这个乘积就是最小公倍数；
2. 对第 i 个方程，令 `ai = lcm / m[i]`。此时 `ai` 已经是所有 `m[j] (j != i)` 的倍数——自带隐身属性；
3. 但 `ai % m[i]` 不一定等于 1，所以求 `ai` 在 `% m[i]` 意义下的逆元 `inv`，让 `ai * inv ≡ 1 (mod m[i])`；
4. 于是 `ci = (r[i] * ai * inv) % lcm`，它满足 `ci % m[i] = r[i]`，且 `ci % m[j] = 0 (j != i)`，符合要求；
5. 全部加起来再 `% lcm`：`x = (c1 + c2 + ... + cn) % lcm`。通解是 `x = k * lcm + 最小正数解`，所以这个余数就是最小正数解。

**为什么必须两两互质**：`lcm = 乘积` 这一步只在互质时成立；更本质的是，`ai = lcm / m[i]` 必须与 `m[i]` 互质才存在逆元。若 `gcd(m[i], m[j]) > 1`，`ai` 里就含了 `m[i]` 的因子，逆元不存在，构造直接崩掉——这正是 EXCRT 要解决的问题。

### 状态定义

CRT 是「一次性构造」，没有迭代状态，唯一的不变量是：

- `lcm` = 所有模数之积（= 最小公倍数）；
- `ans` = 已经累加的部分和，每加一项立刻 `% lcm`，保证不溢出。

### 转移

对每个 i：`ai = lcm / m[i]` → `exgcd(ai, m[i])` 得到 `x = ai⁻¹ (mod m[i])` → `ci = r[i] * ai * ai⁻¹ % lcm` → `ans = (ans + ci) % lcm`。

### 复杂度

`n` 次扩欧 + `n` 次龟速乘，`O(n (log m + log lcm))`；空间 `O(n)`。

### 易错点

- `ai * x` 与 `r[i] * (...)` 都可能到 `10^18 * 10^5` 量级，**必须用龟速乘（`multiply`）**，不能直接乘；
- `multiply` 里先 `(a % mod + mod) % mod` 归一化，因为 `x`（逆元）由扩欧返回时可能是负数；
- 若所有 `r[i]` 都为 0，模板返回 `0`——`0` 满足全部同余但不是「最小正数解」（应为 `lcm`）。原 java 就是这个行为，本集**保持原样不做改动**，遇到这种数据要自己补一句 `if (ans == 0) ans = lcm;`；
- 提交时把结构体名 `Code01_CRT` 改成 `Main`（原 java 注释的要求）。

---

## 2. 扩展中国剩余定理（Code02_EXCRT）

### 前置小结论（PPT slide4，来自讲解140）

- 若 `ax + by = d = gcd(a, b)` 有特解 `(x0, y0)`，通解是 `x = x0 + (b/d)·n`，`y = y0 - (a/d)·n`；
- 若 `ax + by = c` 且 `d | c`，则特解是 `(x0·c/d, y0·c/d)`，通解形式不变；
- **最小非负特解** = `(x0·c/d) % (b/d)`，取非负余数。

这三行是 EXCRT 的全部理论基础：每合并一个方程，就是解一次二元一次不定方程，然后取最小非负特解。

### 题目

`n` 个同余方程 `x ≡ r[i] (mod m[i])`，**m[i] 不一定互质**，求最小非负解；无解返回 `-1`。

数据范围：`n <= 10^5`，`r[i]、m[i] <= 10^12`，所有 `m[i]` 的最小公倍数 `<= 10^18`。

### 思路推导（PPT slide5 的 9 步，与原 java 注释一一对应）

1. 初始令 `lcm = 1, tail = 0`，则 `ans = lcm * x + tail` 恒成立（此时 `ans = x`，覆盖所有整数）；
2. 当前来到方程 `ans = m[i] * y + r[i]`，与 `ans = lcm * x + tail` 联立相减：
   `lcm * x + m[i] * y = r[i] - tail`；
3. 记 `a = lcm, b = m[i], c = r[i] - tail`，用扩欧解 `ax + by = c`；
4. 若 `c % d != 0`（`d = gcd(a, b)`），方程无整数解 → 整个同余方程组无解，返回 `-1`；
5. 否则取最小非负特解 `x0 = (x * (c/d)) % (b/d)`；
6. 通解 `x = x0 + (b/d)·n`，代回 `ans = lcm * x + tail`：
   `ans = lcm·(b/d)·n + (lcm·x0 + tail)`；
7. 令 `lcm' = lcm·(b/d)`，`tail' = (lcm·x0 + tail) % lcm'`；
8. 于是表达式又变回 `ans = lcm' * x + tail'` 的形状，带着新的 `(lcm', tail')` 处理下一个方程；
9. 全部处理完，`tail` 就是最小非负解。

原 java 注释把这段写得更「工程化」，逐行对应代码：

```cpp
c = ((r[i] - tail) % b + b) % b;   // 先把 c 归一到 [0, b)
exgcd(lcm, b);                      // d, x, y
if (c % d != 0) return -1;          // 无解
x0 = multiply(x, c / d, b / d);     // 最小非负特解，% (b/d)
tmp = lcm * (b / d);                // lcm'
tail = (tail + multiply(x0, lcm, tmp)) % tmp;
lcm = tmp;
```

### 状态定义

不变量是一个二元组 `(lcm, tail)`：**「前 i 个方程的全部解，恰好是 `ans ≡ tail (mod lcm)`」**，等价写法 `ans = lcm * x + tail`。

- 初始状态 `(1, 0)`：所有整数都满足，不设限；
- 终止状态：`tail` 即答案，且 `0 <= tail < lcm`。

### 转移

`(lcm, tail)` + 方程 `x ≡ r (mod m)` → `(lcm·(m/d), (tail + lcm·x0) % (lcm·m/d))`，其中 `x0` 是 `lcm·x + m·y = r - tail` 的最小非负特解，`d = gcd(lcm, m)`。若 `(r - tail) % d != 0`，转移到「无解」。

### 复杂度

每个方程一次扩欧（`O(log min(lcm, m))`）+ 一次龟速乘，总 `O(n log C)`，`C <= 10^18`；空间 `O(n)`（存两个数组）。

### 易错点

- `c` 必须是 `[0, b)` 的非负余数。C++ 和 Java 的 `%` 都向零截断，负数取模仍是负的，所以 `((r - tail) % b + b) % b` 这一层不能省；
- `x0` 取的是 `% (b/d)` 而不是 `% b`：通解步长是 `b/d`，用 `b` 会漏解；
- `tail` 更新后必须 `% tmp`，否则 `tail` 会涨到 `lcm` 以上，下一轮 `c` 就错；
- `x` 由扩欧返回可能是负数，所以 `multiply` 必须先归一化；
- `lcm` 逼近 `10^18` 时，`lcm * (b/d)` 理论上有溢出风险，题目用「最小公倍数 <= 10^18」把这个风险排除掉了——这个约束必须遵守；
- 无解时题目要输出 `-1`，别输出 `0`。

---

## 3. 猜数字（Code03_GuessNumber）

### 题目

给定长度 n 的两组数 `r[]`、`m[]`，`m[]` 两两互质，求最小正数解 x，满足 `m[i] | (x - r[i])`，即 `x ≡ r[i] (mod m[i])`。

数据范围：`n <= 10`，`-10^9 <= r[i] <= 10^9`，`1 <= m[i] <= 6 * 10^3`，所有 `m[i]` 的乘积 `<= 10^18`。

### 思路推导

题目唯一的「新东西」是**余数可以是负数**：条件 `m[i] | (x - r[i])` 与 `x ≡ r[i] (mod m[i])` 完全等价，负余数在模意义下天然合法（`x - (-7)` 是 `m` 的倍数，跟 `x ≡ m-7` 是一回事）。所以：

1. 读入时先做 `r[i] = (r[i] % m[i] + m[i]) % m[i]`，把余数搬进 `[0, m[i])`；
2. 之后直接套模板。因为模数两两互质，CRT 和 EXCRT 都能解，且答案唯一（模 lcm）。

原作者在同一个文件里**同时保留了两版实现**：`crt` 和 `excrt`，`main` 里默认调 `excrt`，`crt` 那行被注释掉：

```cpp
// printf("%lld\n", Code03_GuessNumber::crt(n)); // 中国剩余定理解决
printf("%lld\n", Code03_GuessNumber::excrt(n)); // 扩展中国剩余定理解决
```

这也是本集想传达的取舍：互质时 CRT 常数更小、更好写；不互质时只能用 EXCRT。EXCRT 在互质数据上退化成 CRT 的答案，两版结果必然一致（`tests.cpp` 里专门对拍了这一条）。

### 状态定义与转移

同第 2 节：`(lcm, tail)` 表示 `ans ≡ tail (mod lcm)`。转移就是把 `m[i]` 对应的方程并进去，`c = (r[i] - tail) % m[i]` 取非负。

### 复杂度

`O(n log)`，`n <= 10`，可忽略。

### 易错点

- 输入顺序是**先一整行 r，再一整行 m**（不是每行一对），读错直接全错；
- `m[i]` 可以等于 1：此时 `b = 1`，`b/d = 1`，`multiply(..., 1)` 返回 0，模板仍然正确（`x ≡ 0 (mod 1)` 是恒等式）；
- 负余数归一化只能做一次，别在 `excrt` 里重复加 `m`（会破坏 `c` 的范围）；
- 结果可能为 0（所有 `r[i]` 归一化后都是 0），题目要「最小正数解」，实际数据里一般不会出现全 0。

---

## 4. 屠龙勇士（Code04_DragonSlayer）

### 题目

n 只巨龙，血量 `hp[i]`，恢复能力 `recovery[i]`；初始 m 把剑，攻击力 `init[i]`。

- 每只龙**只有血量恰好为 0 才能被杀死**；
- 面对某只龙只能用固定的剑：攻击力不高于当前血量且最大的一把；若没有这样的剑，就选攻击力最低的一把；
- 按 1~n 顺序讨伐，第 i 只龙被杀后那把剑消失，同时奖励一把攻击力 `reward[i]` 的剑；
- 勇士策略：对每只龙都**只砍 ans 下**，把血量打到 `<= 0`，然后在恢复过程中若恰好出现血量 0，该龙死亡；
- 求能杀死所有龙的最小 `ans`，做不到返回 `-1`。

PPT slide8 给的标签就是解法：「有序表的使用 + 转化为 `bi * ans ≡ ri (% mi)` 方程组 + 特殊处理」。

### 第一步：有序表选剑（与 ans 无关）

剑的选择**完全不依赖 ans**：只依赖当前血量 `hp[i]` 和剑的集合。所以可以先用一棵有序表模拟一遍，把每只龙用哪把剑（`attack[i]`）定下来。原 java 用 `TreeMap<Long, Integer>`（值 → 把数），C++ 对应 `std::map<long long, int>`：

```cpp
auto it = sorted.upper_bound(hp[i]);      // 第一个 > hp[i] 的
if (it == sorted.begin()) sword = sorted.begin()->first;  // 没有 <= hp 的 → 取最小
else { --it; sword = it->first; }         // 回退一步 = floorKey
```

同时算出 `max = max over i of ceil(hp[i] / attack[i])`：这是「把每只龙打到 <= 0」所需的最少打击次数中的最大值，后面要用。

顺便把血量换成余数形式：`hp[i] %= recovery[i]`（等价于「先恢复若干轮再看剩多少」）。

### 第二步：把「恰好归零」翻译成同余方程

对第 i 只龙：砍 ans 下，总伤害 `ans * attack[i]`；恢复 k 轮，每轮 `recovery[i]`。恰好归零意味着

```
ans * attack[i] = hp[i] + k * recovery[i]     (k 为整数)
```

对 `recovery[i]` 取模，k 项消失：

```
attack[i] * ans ≡ hp[i] (mod recovery[i])
```

这是一组**系数不是 1** 的同余方程（`bi * ans ≡ ri (mod mi)` 型）。处理办法和 EXCRT 一模一样，只是把 `a` 从 `lcm` 换成 `attack[i] * lcm`：

```
attack[i] * lcm * x + recovery[i] * y = hp[i] - attack[i] * tail
a = attack[i] * lcm        (mod recovery[i] 意义下)
b = recovery[i]
c = hp[i] - attack[i] * tail
```

然后 `exgcd(a, b)`，`c % d != 0` 就 `-1`，`x0 = x * (c/d) % (b/d)`，`lcm' = lcm * (b/d)`，`tail' = (tail + lcm * x0) % lcm'`。

### 第三步：特殊处理——`ans >= max`

原作者的注释把这一步讲得最透，直接搬过来：

> 上面的大思路是，对每只怪兽，根据如下的公式，整理出同余式
> `ans * a[i] = h[i] + 每只怪兽若干恢复次数 * r[i]`
> 同余式为，`ans * a[i] ≡ h[i] (% r[i])`
> 注意！能建立起的同余式，需要默认"每只怪兽若干恢复次数"的范围是整数
> 最终解出，`ans = k * lcm + tail`，tail 是最小正数解
> 但实际情况是，"每只怪兽若干恢复次数"毫无疑问是非负的，并不是整个整数域
> 也就是说，需要确保把每只怪兽的血量砍到<=0，然后才能保证，每只怪兽若干恢复次数>=0

换句话说：同余方程只保证「存在某个整数 k」，没保证 `k >= 0`。而 `k >= 0` 等价于「这一刀砍下去血量已经 `<= 0`」，也就是 `ans >= ceil(hp[i]/attack[i])`，对所有 i 取 max 就是 `ans >= max`。于是：

- 若 `tail >= max`，答案就是 `tail`（`k = 0`）；
- 否则往上抬到最近的、`>= max` 且 `≡ tail (mod lcm)` 的数：
  `ans = ((max - tail + lcm - 1) / lcm) * lcm + tail`。

### 状态定义

外层用有序表模拟剑的分配，状态是「当前剑的多重集合 + 当前龙的下标」；内层是 EXCRT 的 `(lcm, tail)`，含义是「已经合并的方程的全部解为 `ans ≡ tail (mod lcm)`」。最后用 `max` 做一次「向上取整到合法区间」的修正。

### 复杂度

选剑 `O((n + m) log m)`；合并方程 `O(n log C)`，`C <= 10^18`。空间 `O(n + m)`。

### 易错点

- **选剑必须用原始血量**，`hp[i] %= recovery[i]` 要放在选完剑之后（原代码顺序就是先 `attack[i]`、再取模）；
- `reward[i]` 的剑要**在选完之后**入表，否则会用到还没得到的剑；
- 剑用掉后计数减到 0 要删键，否则 `floorKey` 会取到不存在的剑；
- `attack[i] * tail` 在 `long long` 上可能溢出（`attack` 可以很大、`tail` 可以接近 `1e18`）。原 java 直接乘，本集 C++ 版改用 `__int128` 取余，**数学结果一致但不会溢出**，已在代码注释里标注；
- 原 java 的局部变量叫 `max`，C++ 里会和 `std::max` 打架（局部变量会遮蔽函数模板，`max(...)` 就调不到了），移植时改名 `mx`，语义不变，代码注释里写明了；
- `recovery[i] == 1` 时 `multiply(..., 1)` 返回 0、`exgcd(0, 1)` 得到 `d = 1`，模板仍然正确，不用特判；
- 一组数据跑完，下一组要重新 `sorted.clear()`（`allocate` 里做了）。

---

## C++ 移植要点

| Java | C++ | 说明 |
| --- | --- | --- |
| `public class CodeXX` | `struct CodeXX` | 保留原类名；提交时改 `Main` |
| `public static long m[]` | `inline static long long m[MAXN]` | C++17 类内静态数组用 `inline static`，免类外定义 |
| `TreeMap<Long, Integer>` | `std::map<long long, int>` | `floorKey` = `upper_bound` 回退一步；`firstKey` = `begin()` |
| `Math.max` / 局部变量 `max` | `std::max` / 改名 `mx` | 局部变量 `max` 会遮蔽 `std::max` |
| `StreamTokenizer.nval`（double） | `scanf("%lld")` | Java 版用 double 读整数，超过 `2^53` 会丢精度；C++ 直接用 `long long` 读更准 |
| `long` 溢出（静默回绕） | `__int128` / 龟速乘 | 屠龙勇士的 `attack[i] * tail` 用 `__int128` 兜底 |
| `%` 对负数 | 同语义 | 两边都向零截断，所以都必须 `(x % m + m) % m` |
| 递归 `exgcd` | 同写法 | 递归深度 `O(log)`，本集不需要 `-Wl,--stack` |

其余约定：每个 cpp 用 `#ifndef NO_MAIN` 包住 `main`，方便 `tests.cpp` 用 `#define NO_MAIN` + `#include` 直接复用模板；`exgcd`、`multiply`、`d/x/y/px/py` 四件套在每集每个文件里都按原样保留，不做跨文件共享（避免 include 冲突）。

---

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` 把 4 个 cpp 全部 include 进来，跑了 6 组检查，实际输出：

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

逐项说明：

1. **crt**（3000 组随机）：从 10 个小素数里不重复挑 1~4 个作互质模数，枚举 `x ∈ [1, lcm]` 暴力求最小解，与 `Code01_CRT::crt` 比对（按 `mod lcm` 同余比较，兼顾返回 0 的情况），并额外校验返回值本身满足每个方程；
2. **excrt**（3000 组随机）：模数取 1~12 的任意数（故意造出不互质、甚至矛盾的系统），余数允许超过模数；暴力枚举 `[1, lcm]`，要求 `excrt` 与暴力**同解或同为 -1**；
3. **guessnumber**（3000 组随机）：余数取 `[-30, 30]`，先按 `main` 的逻辑归一化，再比对 `excrt`；模数互质时额外验证 `crt` 与 `excrt` 结果一致；
4. **dragon**（4000 组随机）：另写一份**独立暴力**——用 `multiset<long long>` 重新实现选剑，然后从 `ans = 1` 开始逐个模拟 `ans*attack[i] >= hp[i]` 且 `(ans*attack[i] - hp[i]) % recovery[i] == 0`，扫到 `max + lcm(recovery)` 为止（这个上界是完备的：合法性以 `lcm` 为周期，且必须 `>= max`）。结果 1854 组有解、2146 组无解，全部与 `compute` 一致；
5. **multiply**（2000 组随机）：`multiply(a, b, mod)` 与 `(__int128)a * b % mod` 对拍，覆盖负数与大模数；
6. **大边界**：`lcm ≈ 2×10^18` 的三方程系统，CRT 与 EXCRT 结果一致、满足全部方程、且是 `[0, lcm)` 内唯一解；非互质大数系统（`2p, 3p, 5`）由同一 `x0` 反推余数后验证解正确且 `< lcm`；`n = 10^5` 的规模边界（大部分模数为 1）跑通；
7. **cross**（1000 组）：互质随机数据上 `Code01::crt` 与 `Code02::excrt` 必须完全相等——两套独立流程互相印证。

另外单独对 4 个可执行文件做了 main 的 I/O 冒烟测试：

| 输入 | 输出 | 说明 |
| --- | --- | --- |
| `3 / 3 1 / 5 1 / 7 2` | `16` | 16%3=1, 16%5=1, 16%7=2 |
| `3 / 2 1 / 3 2 / 5 3` | `23` | 韩信点兵的另一个版本，23%2=1, 23%3=2, 23%5=3 |
| `3 / 1 2 3 / 2 3 5` | `23` | 猜数字的 r 行 + m 行格式 |
| 屠龙勇士：`hp=5 rec=3 reward=1 sword=2` 与 `hp=2 rec=1 reward=2 sword=3` | `4` / `1` | 手算：第一条 `2·ans ≡ 2 (mod 3)` → `ans ≡ 1`，且 `ans >= ceil(5/2)=3` → 4；第二条 `ans >= 1` 且 `dmg - 2` 被 1 整除 → 1 |

---

## 本集小结

- **CRT**：互质条件下「构造 + 累加」。`ci` 要既能满足自己的方程、又要被别人的模数整除，靠的正是 `ai = lcm/m[i]` 与逆元。模数不互质就构造不出逆元，所以必须换 EXCRT。
- **EXCRT**：本质是「合并两个同余式」。把 `ans = lcm·x + tail` 与 `ans = m·y + r` 相减，得到二元一次不定方程，取最小非负特解 `x0`，就得到新的 `(lcm', tail')`。合并 n 次，`O(n log C)`。
- 两套模板共用 `exgcd` + 龟速乘，`10^18` 量级下**乘法必须防溢出**，这是本集所有代码的共同点。
- **屠龙勇士**展示了模板的真实用法：先用有序表把「选剑」这个与 ans 无关的部分算掉，剩下的「恰好归零」自然写成 `attack[i]·ans ≡ hp[i] (mod recovery[i])`；再补一个 `ans >= max` 的区间修正，把「k 必须非负」这个被同余式丢掉的约束捡回来。
- 数论题的通用套路：**先翻译成同余方程，再看模数是否互质选模板，最后检查题目额外的非负/正数/上界约束**——本集四道题正好把这三步各演练了一遍。