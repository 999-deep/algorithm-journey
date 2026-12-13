# 032【必备】位图

> 视频：[算法讲解032（B站 · 左程云）](https://www.bilibili.com/video/BV1yr4y1Z7jb)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：位图就是「用 bit 当 bool 的数组」：`num / 32` 找到第几个 int、`num % 32` 找到这一位，四个操作各一条位运算，单次 O(1)、空间只有 n/8 字节。第二题 LeetCode 2166 在位图上加了「整体翻转」，靠一个懒标记加两个计数器，把 `flip / all / one / count` 全做成 O(1)。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解003-二进制和位运算、讲解005-对数器」。对应 [003 二进制和位运算](../notes/class003.html) 和 [005 对数器-验证的重要手段](../notes/class005.html)。位运算给的是 `| & ^ ~ << >>` 的语义，对数器给的是第一题的验证方式——这题没有测试链接，PPT 也写明「当你找不到测试链接的时候就用对数器验证」。

**PPT 对位图的定义**（原话）：「位图原理其实就是用 bit 组成的数组来存放值，用 bit 状态 1、0 代表存在、不存在，取值和存值操作都用位运算。限制是必须为连续范围且不能过大。好处是极大的节省空间，因为 1 个数字只占用 1 个 bit 的空间。」

## 题目目录

- [位图：add / remove / reverse / contains](#p1)
- [设计位集（LeetCode 2166）](#p2)

**文件**：

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_Bitset.cpp](../cpp/class032/Code01_Bitset.cpp) | 无外链，原 java 自带对数器 main | ACM / 对数器；`main` 直接跑 `test()` |
| [Code02_DesignBitsetTest.cpp](../cpp/class032/Code02_DesignBitsetTest.cpp) | [LeetCode 2166](https://leetcode.cn/problems/design-bitset/) | LeetCode 接口类；cpp 补了本地 main 读指令流 |
| [tests.cpp](../cpp/class032/tests.cpp) | — | `#define NO_MAIN` 后 include 两个实现，输出 `all pass` |

---

## 一、Code01：位图的实现（add / remove / reverse / contains）

**关键观察**：一个 `int` 装 32 个「在不在」。数字 `num` 落在 `set[num / 32]` 的第 `num % 32` 位。四个操作正好对应位运算的四个基本动作：置 1 用 `|=`，清 0 用 `&= ~`，取反用 `^=`，查询用 `>> & 1`。

**数组长度怎么定**：`(n + 31) / 32`。原注释特意留了向上取整公式「a/b 如果结果想向上取整，可以写成 `(a+b-1)/b`，前提是 a 和 b 都是非负数」。`n = 32` 时 `32/32 = 1` 恰好够；`n = 33` 时 `33/32 = 1` 就不够，所以要 `(33+31)/32 = 2`。少算一个字就是越界。

**状态与不变量**：`set[k]` 的第 j 位 = 数字 `32k + j` 是否存在；合法下标是 `0..n-1`；最后一个字尾部多出来的补位永远是 0（构造时清零，且没有任何操作会写到 `n` 以外）。

**关键一步**：

```cpp
set[num / 32] |=  bit(num % 32);   // add
set[num / 32] &= ~bit(num % 32);   // remove
set[num / 32] ^=  bit(num % 32);   // reverse
((set[num / 32] >> (num % 32)) & 1) == 1;   // contains
```

**为什么这几个操作可以随便重复**：`x | 1 = 1`、`x & 0 = 0`，所以 `add`、`remove` 是幂等的；`x ^ 1` 两次回到原值，所以 `reverse` 自反。位图这一层天生不怕重复调用——但一旦外面还挂着计数器（就是第二题的 `ones`），幂等就必须自己重新保证。

**边界与易错**：

- `1 << 31` 是这题移植的第一坑。`num % 32` 可以等于 31：Java 里 `1 << 31` 恰好是 `Integer.MIN_VALUE`，合法；C++ 里对 `int` 左移 31 位是 UB。统一写 `(int)(1u << bit)`。
- 查询时把负数右移也是实现定义行为，先转 `unsigned` 再 `>>`，`& 1` 的结果才和 Java 一致。
- 不检查越界：原注释「使用时 num 不要超过初始化的大小」就是约束。Java 越界抛异常，C++ 是静默踩内存，写错更难发现。
- 空间账：n 个位 = n/8 字节。`n = 10^6` 时数组 31250 个 int，约 125 KB；换成 `bool[]` 是 1 MB，换成 `HashSet<Integer>` 还要算哈希桶和装箱对象。

**自测**：本集的 main 就是对数器——`n = 1000`，`10000` 次随机 `add / remove / reverse`，同时维护一个 `HashSet`，最后逐下标比对 `contains`。本次实跑打印：

```
测试开始 / 调用阶段开始 / 调用阶段结束 / 验证阶段开始 / 验证阶段结束 / 测试结束
```

全程没有「出错了!」（本次已运行）。这条能抓「字下标或位下标算错」和「最后一个字越界写坏邻位」。

**复杂度**：构造 O(n/32)；四个操作 O(1)；空间 O(n/32) 个 int。

---

## 二、Code02：设计位集（LeetCode 2166）

**题目**：维护 n 个位，初始全 0，支持 `fix(i)` 置 1、`unfix(i)` 置 0、`flip()` 整体取反，以及 `all()` / `one()` / `count()` / `toString()`。数据范围：`1 ≤ size ≤ 10^5`，所有方法总共最多调用 `10^5` 次，其中 `toString` 最多 5 次（已核对 LeetCode 题面）。

**关键观察**：`flip()` 是整体取反。如果真去翻每一位，单次 `O(n/32)`，十万次调用直接爆。正确做法是**只翻一个标记**：数组里存「物理位」，用户看到的是「逻辑位」，两者差一个异或——`逻辑值 = 物理位 ^ reverse`。

**状态与不变量**：

| 名字 | 含义 |
| --- | --- |
| `set[k]` | 第 k 个字的**物理位** |
| `size` | 位数（原 java 是 `private final int size`） |
| `zeros` / `ones` | 逻辑值为 0 / 1 的位数 |
| `reverse` | 懒翻转标记；`false` 时物理 = 逻辑，`true` 时物理 = 逻辑取反 |

不变式：**`zeros + ones == size`，且两个计数器始终按逻辑值计数**。三个 O(1) 查询全建在这条上。

**关键一步**：`fix` / `unfix` 必须按 `reverse` 分两支，判据相反：

```cpp
// fix：非翻转态要 physical 0 → 1；翻转态要 physical 1 → 0
if (!reverse) { if ((set[index] & mask) == 0) { zeros--; ones++; set[index] |=  mask; } }
else          { if ((set[index] & mask) != 0) { zeros--; ones++; set[index] ^=  mask; } }
```

`flip()` 只有三行：

```cpp
reverse = !reverse;
int tmp = zeros; zeros = ones; ones = tmp;
```

**为什么必须先在位图上判断**：只有这一位真的从逻辑 0 变成逻辑 1，才允许 `zeros-- / ones++`。`|=` 本身幂等，计数器不幂等——重复 `fix` 同一个位置会把 `ones` 加爆，`all()` 和 `count()` 全跟着错。这是这题最容易「小数据测不出来」的地方。

**为什么 `flip` 不用动数组**：翻转之后「1 的个数」正好等于原来「0 的个数」，交换两个计数器就够，数组一个字节都不用碰，O(1)。

**为什么 `all()` 用 `ones == size`，而不是检查每个字是不是全 1**：n 不是 32 的倍数时，最后一个字高位是补出来的空位。`reverse = true` 时这些空位物理是 0、逻辑变成 1，如果按「字全 1」判断会被骗过去。计数器绕开了这个坑，代价是计数器必须时刻准确。

**`toString` 是唯一的 O(n)**：

```cpp
for (int i = 0, k = 0, number, status; i < size; k++) {
    number = set[k];
    for (int j = 0; j < 32 && i < size; j++, i++) {
        status = ((unsigned)number >> j) & 1;
        status ^= reverse ? 1 : 0;
        builder.push_back((char)('0' + status));
    }
}
```

`i < size` 这个截断不能删。`n = 33` 且 flip 过时，不截断会把第 33~63 位补位的逻辑 1 也输出，串长从 33 变成 64。题面限制 `toString` 最多调 5 次，所以 O(n) 的总代价可以接受。

**边界与易错**：

1. `flip()` 忘交换 `zeros/ones`：`count()` 立刻返回旧值。
2. `fix` / `unfix` 的两个分支写反：计数器慢性漂移，小数据随机测未必抓得到，必须逐操作对拍。
3. 判断条件 `==` / `!=` 写反：同上，计数器从第一次操作就开始错。
4. `all()` 用「每个字都是 `0xFFFFFFFF`」：会被最后一个字的补位骗过。
5. `toString` 漏 `i < size`：n 非 32 倍数且 flip 过就错。
6. C++ 里 `const int size` 只能在初始化列表里赋值，写成 `size = n;` 直接编译报错。
7. `1 << 31` 同样是 UB，用 `(int)(1u << bit)`。

**自测**：LeetCode 官方样例——`n = 5`，依次 `fix 3 / fix 1 / flip / all / unfix 0 / flip / one / unfix 0 / count / str`，应输出 `false / true / 2 / 01010`。本次实跑逐行对上（本次已运行）。这条样例同时抓两件事：`flip` 不换计数（`all`/`one`/`count` 会错）、翻转态下 `fix`/`unfix` 的物理位语义写反（`toString` 会错）。

**复杂度**：构造 O(n/32)；`fix / unfix / flip / all / one / count` 全部 O(1)；`toString` O(n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| `int[]` 初始化 | Java `new int[len]` 自动清零；C++ 用 `vector<int> set; set.assign(len, 0)`，同样清零 |
| `1 << bit` | `bit` 可能等于 31，`int` 左移 31 位在 C++ 是 UB；统一 `(int)(1u << bit)`，位模式与 Java 相同 |
| 负数右移 | 查询 / `toString` 里先把字转 `unsigned` 再 `>>`，避免算术右移补符号位 |
| `private final int size` | C++ 的 `const int size` 只能在初始化列表赋值：`Bitset(int n) : size(n) { ... }` |
| `Math.random()` | 对数器里换成 `mt19937` + `uniform_real_distribution`；语义不变，只是随机源 |
| `HashSet<Integer>` | 换成 `unordered_set<int>`，`add / remove / contains` 对应 `insert / erase / count` |
| `StringBuilder.append(int)` | Java 的 `append(int)` 拼的是十进制数字；C++ 必须 `(char)('0' + status)`，否则拼出来是字符码 |
| 提交类名 | 2166 要求的顶层类名就是 `Bitset`，不是 `Solution`；要把内层 `Bitset` 提出来 |
| main | 原 java 的 `main` 是对数器 / 无输入；C++ 用 `#ifndef NO_MAIN` 隔离，`tests.cpp` 用 `#define NO_MAIN` + include 复用实现 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：`Code01_Bitset.cpp`、`Code02_DesignBitsetTest.cpp`、`tests.cpp` 均 `g++ -std=c++17 -O2 -Wall`，0 error、0 warning。
- `Code01_Bitset.exe` 本次实跑输出：`测试开始 / 调用阶段开始 / 调用阶段结束 / 验证阶段开始 / 验证阶段结束 / 测试结束`，没有「出错了!」。
- `Code02_DesignBitsetTest.exe` 本地 main 本次实跑：
  - 官方样例 `5 / fix 3 / fix 1 / flip / all / unfix 0 / flip / one / unfix 0 / count / str` → `false / true / 2 / 01010`；
  - `n = 1`：`str` → `0`，`all` → `false`，`one` → `false`，`fix 0` 后 `str` → `1`，`flip` 后 `str` → `0`、`count` → `0`。
- `tests.cpp` 本次实跑：`all pass (558 组检查)`，约 0.99 秒。分组：
  - Code01 小规模随机对拍 200 组（`n ≤ 200`，每组 300 次操作，每 997 步中途全量校验）；
  - Code01 字边界 `n ∈ {1,2,31,32,33,63,64,65,96,127,128,129}`：500 次随机操作 + 逐位 exhaustive（每次只开一位、全校验、再关掉）+ 幂等性（add 两次 / reverse 两次 / remove 两次）；
  - Code01 大边界 `n = 1000 / 100000 / 1000000` 各 2 万 / 2 万 / 20 万次操作后全量比对，另有 `n = 10^6` 只开最后一位的用例；
  - Code02 随机对拍 300 组（`n ≤ 70`，每组 120 次操作，**每一步**都比 `all/one/count`，小 `n` 时每步还比 `toString`）；
  - Code02 字边界 `n ∈ {1,2,31,32,33,63,64,65,96,127,128,129,1000}`；
  - Code02 极端状态：`n = 1` 的 `fix → flip → 翻转态 fix → 再 flip` 状态机、`n = 32` 全 1 后 `unfix(31)` 再 flip（压 `1 << 31` 符号位）、`n = 1000` 全 1 翻全 0；
  - Code02 大边界 `n = 10^5`：2 万次随机操作，另有全 `fix` 后逐字符检查 10 万个 `'1'`、`unfix(n-1)`、`flip` 后 `count() == 1`。
- 数据范围：2166 `1 ≤ size ≤ 10^5`，总调用 `≤ 10^5`、`toString ≤ 5`（已核对题面）。Code01 无题面范围，原注释只约束「num 不要超过初始化大小」。
</details>
