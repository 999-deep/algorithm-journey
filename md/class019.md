# 019【必备】算法笔试中处理输入和输出

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 笔试输入输出，机试必备

本集不讲算法，讲的是**同一道题在不同判题形态下怎么写**，以及**输入输出怎么才够快、够稳**。

题目统一用「子矩阵的最大累加和」（后面的课会讲思路，本集只借它当载体），分别演示：

- 填函数模式：只要写一个函数，输入输出由裁判代码负责（`Code01`）；
- ACM 模式、每组给定数据规模：动态申请空间（`Code02`）与全静态空间复用（`Code03`）；
- 没有给定数据规模、只能按行读（`Code04`）；
- 两个读入工具的写法与取舍：`Kattio`（`Code05`）、`FastReader`/`FastWriter`（`Code06`）。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 子矩阵的最大累加和（填函数） | 牛客 `840eee05dccd4ffd8f9433ce8085946b` | [Code01_FillFunction.cpp](../cpp/class019/Code01_FillFunction.cpp) | 无 main（本地自测 main：`n` + n×n 矩阵 → 答案） |
| 子矩阵的最大累加和（给定规模、动态空间） | 牛客 `cb82a97dcd0d48a7b1f4ee917e2c0409` | [Code02_SpecifyAmount.cpp](../cpp/class019/Code02_SpecifyAmount.cpp) | 多组 `n m` + 矩阵 → 每组一行答案 |
| 子矩阵的最大累加和（给定规模、静态空间） | 同上 | [Code03_StaticSpace.cpp](../cpp/class019/Code03_StaticSpace.cpp) | 同上 |
| 按行读数据求和（A+B(7) 一类） | 牛客模考 `70070648` / `pid=27976983` | [Code04_ReadByLine.cpp](../cpp/class019/Code04_ReadByLine.cpp) | 每行若干整数 → 每行一个和，读到 EOF |
| Kattio 读入类 | 无（工具演示） | [Code05_Kattio.cpp](../cpp/class019/Code05_Kattio.cpp) | 交互式演示；`next/nextInt/nextDouble/nextLong` |
| FastReader / FastWriter | 无（工具演示） | [Code06_FastReaderWriter.cpp](../cpp/class019/Code06_FastReaderWriter.cpp) | 交互式演示；按字节快读、缓冲快写 |

题解测试：[tests.cpp](../cpp/class019/tests.cpp)。

## Code01 子矩阵的最大累加和（填函数模式）

**题目**：给定 n 行 m 列整数矩阵，求所有子矩阵中元素和的最大值。牛客上只提交 `sumOfSubMatrix` 一个函数，输入输出由裁判完成，所以原 Java 里没有 `main`。

**思路推导**（原课顺序）：

1. 直接枚举四个边界是 O(n²m²)，每算一次和再乘 O(nm)，不可接受。
2. 固定子矩阵的**上边界 i**，让下边界 j 从 i 往下走。走一步就把第 j 行累加进一个长度 m 的辅助数组 `arr`：此时 `arr[k]` 就是「第 i..j 行、第 k 列」这一整段的列和。
3. 于是「上下边界为 i..j 的最大子矩阵」等价于「`arr` 的最大子段和」，一遍 O(m) 的 Kadane 就能求出来。
4. i 有 O(n) 种、j 有 O(n) 种、每次 O(m)，总复杂度 **O(n²m)**。

**状态定义**：

- `arr[k]`：当前上下界 i..j 下，第 k 列的列和；
- `cur`：以当前位置结尾的最大子段和；`max`：全局答案。

**转移**：

```
arr[k] += mat[j][k]              // 下边界下移一行
cur += arr[k];
max = max(max, cur);
cur = cur < 0 ? 0 : cur;         // 前缀为负就丢掉，从下一列重新开始
```

**复杂度**：时间 O(n²m)，空间 O(m)（每层 i 重新开一个 `arr`）。

**易错点**：

- `max` 初值必须是 `INT_MIN` 而不是 0：全负数矩阵的答案是一个负数。
- `cur` 在累加之后才判负清零，顺序反了会漏掉单元素为最优的情况。
- 原题 `sumOfSubMatrix(mat, n)` 是**方阵**版本，内部转调 `maxSumSubmatrix(mat, n, n)`；不要顺手把第二个 n 写成 m。

## Code02 同题 ACM 模式（每组给定规模、动态申请）

**题目**：多组数据，每组先读 `n m`，再读 n×m 矩阵，输出该组的最大子矩阵和，直到文件结束。

**思路推导**：算法与 Code01 完全一致，变化只在「怎么拿到数据、怎么放数据」。原 Java 用 `BufferedReader + StreamTokenizer` 读、`PrintWriter` 写，每组 `new int[n][m]`、`new int[m]`。

**状态定义 / 转移**：同 Code01（`arr` 为列和、`cur` 为最大子段和）。

**复杂度**：单组 O(n²m)；空间 O(nm)，每组重新申请。

**易错点**：

- Java 的 `while (in.nextToken() != StreamTokenizer.TT_EOF)` 在 C++ 里对应 `while (cin >> n >> m)`；用 `cin >> n` 判 EOF 更直接。
- Java 的 `new int[n][m]` 默认全 0；C++ 的 `vector<vector<int>>(n, vector<int>(m))` 值初始化也是 0，但**裸数组 `int mat[n][m]` 不是**，这类「Java 默认 0、C++ 是垃圾值」的差异是本集最容易翻车的地方。
- 输出用 `'\n'`，不要 `endl`（每次都 flush，大数据会慢一个量级）。

## Code03 同题 ACM 模式（全静态空间复用）

**题目**：与 Code02 同一道题。

**思路推导**：大厂笔试/比赛里，反复 `new` 是有代价的。原课推荐的做法是：**所有空间在类加载时就申请好，之后每轮只复用、不重建**。矩阵开 `MAXN=201 × MAXM=201`，辅助数组开 `MAXM`，当前规模用全局 `n, m` 卡住边界。

**状态定义**：

- `mat[MAXN][MAXM]`：当前这组数据的矩阵；
- `arr[MAXM]`：列和辅助数组，**跨组复用**；
- `n, m`：当前组的行、列数，其余位置一律不碰。

**转移**：与 Code02 相同，只是数组换成了静态区。关键的一步是每层 i 开始前：

```cpp
fill(arr, arr + m, 0);   // 对应 Java 的 Arrays.fill(arr, 0, m, 0)
```

**复杂度**：时间不变，O(n²m)；空间 O(MAXN·MAXM)，与数据组数无关。

**易错点**：

- **必须清空 `arr` 的前 m 个位置**。上一组/上一层留下的列和会直接污染这一层的 Kadane，答案变大且毫无提示；只清 `0..m` 而不是整个 `MAXM`，是因为 `m` 之外的位置根本没被读过。
- 只把 `n, m` 当边界，不要用 `MAXN/MAXM` 去循环，否则会把上一组的残留数据算进来。
- C++ 里类内静态数组用 `inline static`（C++17），不需要再写类外定义；`static const int MAXN = 201;` 可以直接当数组维度。

## Code04 按行读数据（没有给定数据规模）

**题目**：每行若干个整数，输出这一行所有整数的和，读到文件结束。对应牛客模考里的「7. A+B(7)」：**没有告诉你每行几个数、也没有告诉你多少行**，只能按行读、自己切分。

**思路推导**：

1. `getline` 读一整行；
2. 按空白切分成若干 token；
3. 逐个解析、累加、输出；
4. 循环到 `getline` 失败为止。

**状态定义**：`line` 当前行文本；`parts` 切分结果；`sum` 本行累加和（三者都对应原 Java 的类静态字段）。

**转移**：`sum = 0` → 对每个 token `sum += stoi(token)` → 输出 → 读下一行。

**复杂度**：O(总字符数)。

**易错点**：

- 原版用 `line.split(" ")`，只认**单个空格**；一行里出现连续空格会切出空串，`Integer.valueOf("")` 直接抛异常。C++ 这里改用 `istringstream` 按任意空白切分（改动已在代码注释里标出），更稳。
- 空行在原版会抛异常，这里输出 0；这是行为差异，已记录。
- 行尾可能没有换行符，`getline` 仍然能取到内容，不要用 `cin >>` 去读整行。

## Code05 Kattio：什么时候不能用 StreamTokenizer

**题目**：没有具体题目，是读入工具的教学文件。

**思路推导**（原课重点）：

1. `StreamTokenizer` 快，但它把**所有数字都读进 `double nval`**，再 `(int)/(long)` 强转。`double` 只有 53 位有效位，18 位的 long 必然失真：`131237128371723187` 读出来是 `131237128371723184`；科学计数法的 double 也可能读错。
2. `Kattio` 的做法是「按行读 → 按空白切成字符串 token → 用 `Integer/Long/Double.parseDouble` 解析」，**不经过 double 中转**，所以 18 位整数、科学计数法都正确。
3. 但 `Kattio` 比 `StreamTokenizer` 慢（多了一次字符串切分），所以**只在 StreamTokenizer 读不对的时候才换**：要逐个读字符串、要读超过 2^53 的 long、要读科学计数法 double。

**状态定义**：`r` 输入流；`st` 当前行切分出的 token 流；`line` 当前行缓存。

**转移**：`next()` 先从当前 token 流取；取不到就 `getline` 读下一行、重建 token 流再取。

**复杂度**：每个 token 均摊 O(长度)。

**易错点**：

- `next()` 读到文件尾时原版返回 `null`，C++ 版返回空串，调用方要自己判空（`stoi("")` 会抛异常）。
- 用 `istringstream` 复用同一个对象换行时，必须先 `clear()` 清掉 failbit，再 `str(line)`。
- C++ 的 `cin >> long long` 本来就不失真，没有 Java 这个坑；代码里的 `(long long)(double)` 只是**为了复现原课的对照实验**，不是推荐写法。

## Code06 FastReader / FastWriter

**题目**：工具文件（课上没讲）。`FastReader` 按字节快读并手写整数解析，`FastWriter` 带定长缓冲输出整数。

**思路推导**：

1. 一次 `read` 拿一块字节进缓冲区（原版 1024 字节），`readByte()` 从缓冲区里取，取完再读下一块——避免「一个字符一次系统调用」。
2. `readLong()` 跳过所有非数字、非 `-` 的字节，遇到 `-` 记符号，然后逐位 `num = num * 10 + (b - '0')`，遇到非数字就返回。
3. `FastWriter` 先在 8KB 的 `buf` 里拼字符，满了才 `write` 出去；写整数时用 `countDigits` 判断位数，把数字**从后往前**填进 `buf[ptr + d - 1 .. ptr]`，再 `ptr += d`，避免 `to_string` 的临时对象。

**状态定义**：`FastReader` 的 `inbuf/lenbuf/ptrbuf`（缓冲区、有效字节数、当前读位置）；`FastWriter` 的 `buf/ptr`（输出缓冲、已填字节数）。

**转移**：

```
readByte: ptrbuf >= lenbuf ? 重新 read 一块 : 取 inbuf[ptrbuf++]
readLong: 跳过非数字 → 可选 '-' → 循环乘 10 加位 → 非数字则返回
write(long): ptr + 21 >= BUF_SIZE ? innerflush : 继续
```

**复杂度**：读 O(总字节数)，写 O(总位数)；均摊 O(1)。

**易错点**：

- `x == LLONG_MIN` 时 `-x` 溢出（UB），必须先特判、走字符串路径。
- 写整数前要保证 `ptr + 21 < BUF_SIZE`（19 位数字 + 符号 + 余量），否则数字会被截断在缓冲区边界上。
- `ptr == BUF_SIZE` 之后必须立刻 flush，不能让 `buf[ptr++]` 越界。
- C++ 的 `char` 在 x86 上默认有符号，`readByte()` 返回时转成 `unsigned char` 再比较，避免高位字节变成负数。

## C++ 移植要点

| Java | C++17 | 说明 |
| --- | --- | --- |
| `Integer.MIN_VALUE` / `MAX_VALUE` | `INT_MIN` / `INT_MAX` | `max` 初值必须是 `INT_MIN` |
| `long` | `long long` | 18 位整数必须用 64 位 |
| `Long.MIN_VALUE` | `LLONG_MIN` | 取负前特判 |
| `new int[n][m]`（默认 0） | `vector<vector<int>>(n, vector<int>(m))` | 裸数组不初始化，会读到垃圾值 |
| `static int[] arr` | `inline static int arr[N]` | C++17 免类外定义 |
| `Arrays.fill(arr, 0, m, 0)` | `fill(arr, arr + m, 0)` | 静态空间复用时**必须**清 |
| `BufferedReader + StreamTokenizer` | `ios::sync_with_stdio(false); cin.tie(nullptr);` | 或手写 `FastReader` |
| `PrintWriter.println` | `cout << x << '\n'` | 不用 `endl` |
| `line.split(" ")` | `istringstream` 按空白切 | `split(" ")` 遇连续空格会切出空串 |
| `(int) in.nval` | 直接读 `long long` | Java 走 double 会丢精度，C++ 不会 |
| `byte` 运算 | `char` / `unsigned char` | 注意符号位 |

原 Java 里的中文注释、题目链接、`solve`/`show` 两个演示方法、`Kattio` 与 `FastReader`/`FastWriter` 的完整实现都保留在对应 cpp 里；`main` 统一用 `#ifndef NO_MAIN` 包住，方便 `tests.cpp` 用 `#define NO_MAIN` 一次 include 全部文件。

另外两处**有意为之的改动**，都已在代码注释中标明：

1. `Code04`：`split(" ")` → `istringstream`（原因：连续空格会切出空串导致解析异常），并把每行求和抽成 `sumOfLine` 以便对拍，`main` 逻辑不变。
2. `Code05`：C++ 没有 `StreamTokenizer`，`solve()` 里用 `(long long)(double)` 中转**模拟**它把数字读成 `nval` 的失真行为，用来保留原课的对照实验。

## 正确性验证

`tests.cpp` 用 `#define NO_MAIN` include 本集全部 6 个 cpp，实际编译运行（`g++ -std=c++17 -O2 -Wall`，0 error、0 warning），输出 `all pass`。检查项：

1. **小数据暴力对拍**：3000 组随机矩阵（n,m ∈ [1,5]，元素 ∈ [-10,10]），四重循环枚举所有子矩阵求和作为暴力答案，`Code01` / `Code02` / `Code03` 三份实现分别比对；
2. **方阵入口**：`sumOfSubMatrix` 与暴力一致；全负数 2×3 矩阵答案为最大单元素 `-2`；
3. **最大数据边界 200×200**：全 `1000` → `40000000`（整个矩阵）；全 `-1000` → `-1000`；随机 200×200 用「二维前缀和 + 枚举上下界 + Kadane」的独立实现（long long）交叉验证三份实现；
4. **1×1 边界**：`-42` → `-42`；
5. **Code04**：1000 组随机行与逐项求和比对，并检查切出的 token 个数；额外覆盖连续多空格、空行、正负抵消；
6. **Code05 Kattio**：读 18 位 long（`131237128371723187`）、科学计数法 double（`5.6920E+0001` → 56.92）、字符串、负 long；跨行取 token；`println` 输出格式；并断言 `(long long)(double)` 确实会失真，证明确实存在这个坑；
7. **Code06 FastReader**：读字符 ASCII、int、负 18 位 long；3000 个整数强制触发 1024 字节缓冲区的多次 refill 后求和比对；
8. **Code06 FastWriter**：`0/±1/LLONG_MAX/LLONG_MIN/13 位负数` 逐个与 `ostringstream` 输出比对；2000 个数字（约 10KB）强制触发 8KB 缓冲的多次 `innerflush`；链式调用 `write(...).write(...).writeln(...)`。

各 cpp 的 `main` 也单独跑过样例：`Code02`/`Code03` 对 `2 3 / 1 2 3 / 4 5 6` 输出 `21`、对 `1 1 / -5` 输出 `-5`；`Code04` 对 `1 2 3` 输出 `6`；`Code01` 对 `2 / 1 2 / 3 4` 输出 `10`；`Code06` 读 `A 123 -4567890123456789` 输出 `65 / 123 / -4567890123456789`。

## 本集小结

- 同一道题，判题形态决定你写什么：**填函数**只管函数体，**ACM** 要自己读多组、自己管空间，**按行读**要自己切分。
- 空间策略上，比赛里优先**静态空间 + 手动清零复用**（Code03），而不是每组 `new`（Code02）；但静态复用一定要清干净，否则上一组的数据会静默污染答案。
- 读入工具的选择顺序：`cin`（关同步）→ `FastReader` 手写快读 → `StreamTokenizer`（Java）→ `Kattio`（只在精度/字符串场景才用）。
- Java 转 C++ 最大的坑不是语法，而是**初始化语义**（Java 数组默认 0，C++ 裸数组不是）和**整数宽度**（`int` 溢出、`LLONG_MIN` 取负、double 中转掉精度）。