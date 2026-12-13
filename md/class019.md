# 019【必备】算法笔试中处理输入和输出

> 视频：[算法讲解019（B站 · 左程云）](https://www.bilibili.com/video/BV1sh4y1w7uv)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 笔试输入输出，机试必备

**本集解决什么**：同一道题（子矩阵的最大累加和）在三种判题形态下各写一遍——填函数、ACM 给定规模、ACM 按行读；再把两种读入工具（Kattio、FastReader/FastWriter）的适用边界钉死。算法本身后面才讲，本集只借它当载体，重点是**谁负责读、空间从哪来、输出怎么才不慢**。

**先学什么**：PPT 第 1 页原话是「前置知识：无」。本集不依赖任何算法前置，只要会 C++ 基本语法和 `vector` / `string` / `cin`；语法还不熟可以先看 [001 学习算法的语言问题](../notes/class001.html)，但不是本节题目的硬依赖。

PPT 同页把内容压成四句，正好对应本集六个文件：

| 原话要点 | 本集对应 |
| --- | --- |
| 1）填函数风格 | Code01 |
| 2）ACM 风格（笔试、比赛最常见）：规定数据量 / 按行读 | Code02、Code03 / Code04 |
| 2）c. 不要用 Scanner、System.out，IO 效率慢 | 对应 C++ 的关同步 `cin` / `'\n'`，以及 Code06 的手写快读 |
| 3）不推荐临时动态空间；4）推荐全局静态空间 | Code02 vs Code03 的对照 |

## 题目目录

- [子矩阵的最大累加和（填函数模式）](#p1)
- [同题 ACM 模式：给定规模、动态空间](#p2)
- [同题 ACM 模式：全静态空间复用](#p3)
- [按行读数据（A+B(7) 一类）](#p4)
- [Kattio：什么时候不能用 StreamTokenizer](#p5)
- [FastReader / FastWriter](#p6)

**文件索引**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_FillFunction.cpp](../cpp/class019/Code01_FillFunction.cpp) | [牛客 840eee05…](https://www.nowcoder.com/practice/840eee05dccd4ffd8f9433ce8085946b) | 填函数，无 main（本地自测 main：`n` + n×n 矩阵 → 答案） |
| [Code02_SpecifyAmount.cpp](../cpp/class019/Code02_SpecifyAmount.cpp) | [牛客 cb82a97d…](https://www.nowcoder.com/practice/cb82a97dcd0d48a7b1f4ee917e2c0409) | ACM，多组 `n m` + 矩阵 → 每组一行 |
| [Code03_StaticSpace.cpp](../cpp/class019/Code03_StaticSpace.cpp) | 同上 | ACM，静态空间复用 |
| [Code04_ReadByLine.cpp](../cpp/class019/Code04_ReadByLine.cpp) | [牛客模考 70070648](https://www.nowcoder.com/exam/test/70070648/detail?pid=27976983) | ACM，每行若干整数 → 每行一个和 |
| [Code05_Kattio.cpp](../cpp/class019/Code05_Kattio.cpp) | 无（工具演示） | `next / nextInt / nextDouble / nextLong` |
| [Code06_FastReaderWriter.cpp](../cpp/class019/Code06_FastReaderWriter.cpp) | 无（工具演示） | 按字节快读、带缓冲快写 |
| [tests.cpp](../cpp/class019/tests.cpp) | — | `#define NO_MAIN` 后 include 全部 |

---

## 一、Code01：子矩阵的最大累加和（填函数模式）

**关键观察**：子矩阵由上下左右四条边界决定，四条全枚举是 O(n²m²) 个矩阵、每个再 O(nm) 求和，做不到。但「固定上下边界之后，每一列的和各自是一个数」，二维问题就降成一维的**最大子段和**。

**为什么这样降维**（原课顺序）：

1. 固定上边界 `i`，辅助数组 `arr` 清零。
2. 下边界 `j` 从 `i` 往下走，每走一步把第 `j` 行累进 `arr`：此时 `arr[k]` 就是「第 i..j 行、第 k 列」这一整段的列和。
3. 于是「上下界 i..j 的最优子矩阵」等价于「`arr` 的最大子段和」，Kadane 一遍 O(m) 求出。
4. `i`、`j` 各 O(n) 种，每次 O(m)，总 O(n²m)。

**状态与不变量**：`arr[k]` 是当前上下界的第 k 列列和，`cur` 是以当前列结尾的最大子段和，`max` 是全局答案。每轮 `j` 开始前，`arr` 恰好等于 i..j 的列和——这一步对了，后面就只是 Kadane。

**关键一步**：

```cpp
for (int j = i; j < n; j++) {
    for (int k = 0; k < m; k++) {
        arr[k] += mat[j][k];                    // 下边界下移一行
    }
    max = std::max(max, maxSumSubarray(arr, m));
}
```

Kadane 里三行的顺序不能换：

```cpp
cur += arr[i];
max = std::max(max, cur);      // 先更新答案
cur = cur < 0 ? 0 : cur;       // 再决定要不要丢掉前缀
```

**边界与易错**：

- `max` 初值必须是 `INT_MIN`。写成 0 时全负矩阵会答 0：本次用临时副本验过，`[-5 -2; -9 -4]` 应输出 `-2`，初值 0 得到 `0`。
- `cur` 必须「先累加、再更新 max、最后判负清零」。先清零会漏掉「单元素就是最优」的情况。
- `sumOfSubMatrix(mat, n)` 内部转调的是 `maxSumSubmatrix(mat, n, n)`——原题是方阵入口，别把第二个 `n` 顺手写成 `m`；非方阵直接调三参数版。
- 局部变量名 `max` 遮蔽了 `std::max`，所以代码里每处都显式写 `std::max`。

**自测**：`2 / 1 2 / 3 4` 应输出 `10`（本次已运行）。它能抓到「列和累加错行」和「max 初值写成 0」两类；后者只在全负数据上暴露，所以 tests 里另外压了全负矩阵。

**复杂度**：时间 O(n²m)，200×200 时约 8×10⁶ 次基本操作；空间 O(m)（每层 `i` 新建一个 `arr`）。

---

## 二、Code02：同题 ACM 模式（给定规模、动态空间）

**关键观察**：算法一字不改，全部变化在「数据怎么进来、放哪、怎么出去」。原 Java 用 `BufferedReader + StreamTokenizer` 读、`PrintWriter` 写；C++ 的对等写法是关同步的 `cin / cout` 加 `'\n'`。

**关键一步**：

```cpp
while (cin >> n >> m) {                                  // 等价于 nextToken() != TT_EOF
    vector<vector<int>> mat(n, vector<int>(m));
    // ... 读入 n*m 个数
    cout << maxSumSubmatrix(mat, n, m) << '\n';
}
```

`while (cin >> n >> m)` 是「读到了就继续」，比 `while (!cin.eof())` 稳——后者会多跑一轮、拿上一轮的 n、m 再算一次。

**边界与易错**：

- `vector<vector<int>>(n, vector<int>(m))` 是值初始化，全 0；裸数组 `int mat[n][m]` 是垃圾值。Java 的 `new int[n][m]` 默认全 0，**这是本集最容易翻车的一处**。
- 输出一律 `'\n'`，别用 `endl`——每次 flush，大数据慢一个量级。
- 每组重新申请矩阵，组数多、规模大时是纯开销，下一节就改掉。
- 读入用 `cin >>` 而不是 `getline`：数字之间的空白由它自己跳过。

**自测**：两组输入 `2 3 / 1 2 3 / 4 5 6` 与 `1 1 / -5`，应输出 `21`、`-5`（本次已运行）。`21` 说明整矩阵全取；`-5` 专门抓「全负时把答案当 0」。

**复杂度**：单组 O(n²m)；空间 O(nm)，每组重新申请。

---

## 三、Code03：同题 ACM 模式（全静态空间复用）

**关键观察**：算法和 Code02 完全一样，只换空间策略：所有数组在程序启动时就位（`mat[201][201]`、`arr[201]`），每组只改写 `n`、`m` 当边界，不再申请也不释放。

**关键一步**：

```cpp
for (int i = 0; i < n; i++) {
    fill(arr, arr + m, 0);      // 对应 Arrays.fill(arr, 0, m, 0)
    for (int j = i; j < n; j++) { /* 同 Code02 */ }
}
```

**为什么必须清、且只清前 m 个**：`arr` 是跨组、跨 `i` 复用的，上一轮留下的列和不清就直接加，等于把旧数据算进这一组。本次做了对照实验（临时副本，故意去掉 `fill`）：连续两组 1×1 的 `[5]`、`[-3]`，第二组输出 `2`，正确答案是 `-3`——**静默错，不报错**。只清 `0..m` 是因为 `m` 之外的位置这一轮根本不会被读，清了是白费。

**边界与易错**：

- 只清 `arr`，不用清 `mat`：`mat` 的每个位置都在使用前被读入覆盖。
- 循环上界必须用 `n`、`m`，不能用 `MAXN`、`MAXM`——否则把上一组的残留数据算进来。
- 类内静态数组用 `inline static`（C++17），不需要类外再定义；`static const int MAXN = 201` 可以直接当维度。
- 这种写法把「每组 new 一次」的分配开销压到 0，代价是规模上限写死。

**自测**：同 Code02 的两组输入应输出 `21`、`-5`（本次已运行）。另外就是上面那条对照实验——它专门证明「不清 `arr`」不是理论风险，是能稳定复现的错。

**复杂度**：时间同 O(n²m)；空间 O(MAXN·MAXM) 固定，与数据组数无关。

---

## 四、Code04：按行读数据（A+B(7) 一类）

**关键观察**：这类题不告诉你每行几个数、也不告诉你几行，唯一的边界就是「行」。所以读入单位从 token 变成整行，切分自己做。

**关键一步**：

```cpp
while (getline(cin, line)) {
    cout << sumOfLine(line) << '\n';
}
```

`sumOfLine` 里用 `istringstream` 按任意空白切 token，再逐个 `stoi` 累加。

**为什么不用 `split(" ")`**：Java 原版按**单个空格**切，`"1  2"` 会切出一个空串，`Integer.valueOf("")` 直接抛 `NumberFormatException`。C++ 改用 `istringstream` 天然按任意空白切，连续空格、行首行尾空格都不会产生空 token。空行则输出 `0`（原版抛异常）——这是有意的行为差异，代码注释里标了。

**边界与易错**：

- 读整行只能用 `getline`。`cin >>` 会跳过换行，拿不到「行」的概念，也读不了空行。
- `stoi` 遇到非数字 token 抛 `std::invalid_argument`；本实现假定输入是合法整数，和判题前提一致。
- `sum` 是 `int`：一行三四个 10⁹ 级整数就会溢出。原 Java 也是 `int`，属于同样的限制，不是移植引入的。
- `getline` 在文件末尾没有换行符时仍能拿到最后一行内容，不要用「读到的字符串是否为空」判 EOF。

**自测**：三行输入 `1 2 3` / `4   5    6` / `-5 5`，应输出 `6`、`15`、`0`（本次已运行）。第二行抓「连续空格切出空串」，第三行抓「正负抵消要输出 0 而不是跳过」。

**复杂度**：O(输入总字符数)，每个字符过一遍。

---

## 五、Code05：Kattio——什么时候不能用 StreamTokenizer

**关键观察**：Java 的 `StreamTokenizer` 把所有数字先读进 `double nval`，再强转。`double` 只有 53 位尾数（约 15~16 位十进制），18 位整数必然失真。Kattio 换一条路：按行读 → 按空白切 token → `parseInt/parseLong/parseDouble`，不经过 double 中转。

**关键一步**：C++ 里没有 `StreamTokenizer`，为了保留原课的对照实验，`solve()` 显式走一次 double 中转：

```cpp
long long long1 = (long long)(double)tmp;   // 模拟 StreamTokenizer 先落 nval 再强转
long long long2 = io.nextLong();            // Kattio：字符串直接 stoll
```

**实跑对照**（本次已运行）：同一串 `131237128371723187`，double 中转得 `131237128371723184`（差 3），Kattio 得原值。科学计数法 `5.6920E+0001` 两条路都得 `56.92`——这一组数据上 `StreamTokenizer` 没翻车。原课说「科学计数法表达的 double 可能会读错」，但本样例没复现，具体哪种写法会错**待核实**。

**边界与易错**：

- **取舍**：`StreamTokenizer` 比 Kattio 快，只在它读不对时才换。C++ 的 `cin >> long long` 本来就不失真，所以这两个工具在 C++ 里的意义只剩「比 cin 更快」。
- `next()` 读到文件尾原版返回 `null`，C++ 版返回空串；`stoi("")` / `stoll("")` 会抛异常，调用方要自己判空。
- 复用 `istringstream` 换行时必须先 `clear()` 清掉 failbit/eofbit，再 `str(line)`；只 `str` 不清状态，下一次 `>>` 立刻失败。
- 混用 `cin >>` 和 `getline` 时，前者留下的换行会被后者的第一次 `getline` 读成空行。本文件靠「每个提示各等一次输入」让顺序对齐，生产代码里应统一一种读法。

**自测**：依次输入 `131237128371723187`、`5.6920E+0001`、`131237128371723187`、`5.6920E+0001`，实跑输出依次为 `131237128371723184`、`56.92`、`131237128371723187`、`56.92`（本次已运行）。tests 里另外断言了跨行取 token、负数、`println` 的换行格式。

**复杂度**：每个 token 均摊 O(长度)，比纯数字快读多一次字符串切分，这也是它更慢的原因。

---

## 六、Code06：FastReader / FastWriter

**关键观察**：最底层的快读不是「更聪明的解析」，而是「更少的系统调用」：一次 `read` 拿 1KB 进缓冲，之后逐字节取；快写先把字符拼进 8KB 缓冲，满了才 `write` 一次。

**关键一步**：

```
readByte：ptrbuf >= lenbuf ? 重填一块 : inbuf[ptrbuf++]
readLong：跳过非数字 → 可选 '-' → num = num * 10 + (b - '0')
write(x) ：ptr + 21 >= BUF_SIZE ? innerflush : 从后往前填 buf[ptr+d-1 .. ptr]
```

**为什么从后往前填**：先算出位数 `d`，个位就落在 `ptr+d-1`、十位落在 `ptr+d-2`……不用反转数组，也不用 `to_string` 的临时对象。

**边界与易错**：

- `LLONG_MIN` 取负是 UB（`-x` 溢出）。必须先特判，走字符串路径——本实现就是 `return write(to_string(x))`。
- 写整数前要保证 `ptr + 21 < BUF_SIZE`：19 位数字 + 符号 + 余量。少这道检查，数字会被劈在缓冲区边界上。
- `char` 在 x86 上默认有符号，`readByte` 返回前要转 `unsigned char`；否则 >127 的字节变负数，和 `'0'..'9'` 的比较全乱。
- `readByte` 到 EOF 返回 `-1`（Java 原版抛异常），`readLong` 在 EOF 处返回 `0`——调用方要自己判，别把 EOF 当数据。
- 快写必须 `close()` / `flush()`：缓冲区里没刷出去的内容直接丢。
- 原版 `FastWriter` 有 Writer / OutputStream / 文件三种构造，C++ 收成一个 `ostream&`；写文件就传 `ofstream`，语义不变。

**自测**：输入 `A 123 -4567890123456789`，应输出 `65` / `123` / `-4567890123456789`（本次已运行）。tests 里再用 3000 个整数强制多次 refill、2000 个数字强制多次 innerflush，并与 `ostringstream` 逐字节比对。

**复杂度**：读 O(总字节数)、写 O(总位数)，均摊每次调用 O(1)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `BufferedReader + StreamTokenizer + PrintWriter` | `ios::sync_with_stdio(false); cin.tie(nullptr);` + `'\n'`，或手写 `FastReader` |
| `new int[n][m]`（默认 0） | `vector<vector<int>>(n, vector<int>(m))` 值初始化；裸数组不初始化，会读到垃圾值 |
| `static int[][] mat` | `inline static int mat[MAXN][MAXM]`（C++17 免类外定义） |
| `Arrays.fill(arr, 0, m, 0)` | `fill(arr, arr + m, 0)`，静态复用**必须**清 |
| `Integer.MIN_VALUE` | `INT_MIN`，`max` 的初值不能写 0 |
| `line.split(" ")` | `istringstream` 按任意空白切；`split(" ")` 遇连续空格会切出空串 |
| `StreamTokenizer` 的 `nval` | C++ 直接读 `long long` 不失真；本集用 `(long long)(double)` 只为复现对照实验 |
| `Kattio.next()` 返回 `null` | 返回空串，`stoi("")` 会抛异常，调用方要判 |
| `byte` 运算 | `char` / `unsigned char`，注意符号位 |
| `Long.MIN_VALUE` | `LLONG_MIN`，取负前特判；快写缓冲要留 21 字节余量 |

数据规模：`MAXN = MAXM = 201`，即原题上限 200×200；元素范围题面未在源码中标注，测试按 ±1000 压，200×200 全 1000 的答案是 `40000000`，仍在 `int` 内。

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：6 个实现文件和 `tests.cpp` 都用 `..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall` 单独编译，全部 0 error、0 warning。
- demo main 本次实跑：
  - Code01 输入 `2 / 1 2 / 3 4` → `10`；
  - Code02 输入 `2 3 / 1 2 3 / 4 5 6` 与 `1 1 / -5` → `21`、`-5`；
  - Code03 同一输入 → `21`、`-5`；
  - Code04 输入 `1 2 3` / `4   5    6` / `-5 5` → `6`、`15`、`0`；
  - Code05 输入四行后输出 `131237128371723184`、`56.92`、`131237128371723187`、`56.92`；
  - Code06 输入 `A 123 -4567890123456789` → `65`、`123`、`-4567890123456789`。
- `tests.cpp` 本次实跑输出：
  ```
  [1] submatrix small: 3000 random + edge  ok
  [2] submatrix 200x200 boundary: 40000000 / -1000 / cross  ok
  [3] Code04 read by line: 1000 random + spacing edge  ok
  [4] Code05 Kattio: long/double/string/println  ok
  [5] Code06 FastReader/FastWriter: parse + buffer flush  ok
  all pass
  ```
- 两个关键断言的对照实验（临时文件 `tmpdir/exp19.cpp`，未进 `cpp/`，编译运行通过）：
  - 去掉 `fill(arr, arr + m, 0)` 后，连续两组 1×1 的 `[5]`、`[-3]` 得到 `group1=5 group2=2`，正确应为 `-3`；
  - `max` 初值 0 时，`[-5 -2; -9 -4]` 得到 `0`，正确应为 `-2`。
- 待核实：
  1. 牛客两条题目链接（`840eee05…`、`cb82a97d…`）照原 Java 注释保留，未联网核对可访问性；
  2. 原题的元素取值范围与 n、m 上限题面没随源码给出，只能从 `MAXN/MAXM = 201` 反推规模上限，元素范围按 ±1000 测；
  3. Code04 的牛客模考页面链接（`exam/test/70070648`）可能需要登录，未核对；
  4. 原课说 StreamTokenizer 读科学计数法 double 也可能出错，但 `5.6920E+0001` 这组实跑两边都对，具体哪种写法会错未复现。
- 未改 `cpp/` 下任何实现；上述对照实验只为验证笔记结论，没有拷回。

</details>
