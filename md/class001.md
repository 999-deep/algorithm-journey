# 001【入门】学习算法的语言问题以及如何开通gpt4

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

> 本集是整季的「开场白」：PPT 想说明的只有一件事——**学算法不是学语言**。
> 作者用一道 LeetCode 912（排序数组）当场演示「同一个思路换成另一门语言要改多少东西」，
> 结论是：真正要学的是下标含义、边界、循环不变式，语法只是外壳。
> 所以本集代码里的归并、随机快排、堆排序**不要求掌握**，后面的 021 / 023 / 025 会分别细讲。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 排序数组 Sort an Array | LeetCode 912 | [LanguageConversion.cpp](../cpp/class001/LanguageConversion.cpp) | 函数式：`vector<int>& sortArray(vector<int>&)`；文件内另附 ACM `main`：读 `n` 和 `n` 个整数，输出升序序列 |
| 本集对拍 / 边界测试 | — | [tests.cpp](../cpp/class001/tests.cpp) | 无输入，输出 `all pass` |

原始 Java 副本：[GitHub 原作者仓库](https://github.com/algorithmzuo/algorithm-journey/blob/main/src/class001/LanguageConversion.java)

---

## 一、题目：排序数组

- 数据范围（按 LeetCode 912 题面）：`1 <= nums.length <= 5 * 10^4`，`-5 * 10^4 <= nums[i] <= 5 * 10^4`。
- 要求：升序返回，且必须在 `O(n log n)` 内完成（题面明确卡掉了 `O(n^2)` 的冒泡/插入）。
- 原 Java 的入口做了长度保护：`if (nums.length > 1) mergeSort(nums);`——长度 0 或 1 天然有序，直接返回。
- 文件里保留了三份完整实现（归并 / 随机快排 / 堆排序），任选一份都能过题；保留三份是为了对照「同一节课里三种思路的代码长什么样」。

## 二、思路推导（按原作者注释顺序）

### 2.1 归并排序：自底向上，两两合并

原作者写的是**非递归版**，外层 `for (int l, m, r, step = 1; step < n; step <<= 1)`，`step` 的含义是「当前每个有序段的长度」，每轮把相邻两个长度为 `step` 的段合并成 `2 * step`。

```cpp
m = l + step - 1;
if (m + 1 >= n) { break; }              // 右边没有段了，剩下这段已经有序
r = min(l + (step << 1) - 1, n - 1);    // 右段可能被数组末尾截断
merge(arr, l, m, r);  l = r + 1;
```

为什么用自底向上而不是递归？合并的层次和每层的区间边界全部由 `step` 算出来，没有递归栈，也就不用担心栈深；对「语言转换」这个主题来说，它还能顺便说明：递归只是组织方式，不是算法的必需品。

**状态定义**：第 `k` 轮（`step = 2^k`）结束时，任意起点为 `2^k` 倍数的块，块内长度 `min(2^k, 剩余)` 的区间已经有序。

**转移**：`merge` 的前提是 `[l, m]` 与 `[m+1, r]` 各自有序；用 `p1`、`p2` 双指针取较小者写入 `help`，再把 `help[l..r]` 整段拷回 `nums`。比较写成 `nums[p1] <= nums[p2]`（带等号）时，相等元素先取左边，归并因此**稳定**。

**复杂度**：共 `log n` 轮，每轮所有 `merge` 合计扫描 `n` 个元素 → `O(n log n)`；`help` 数组是类内静态的 `MAXN = 50001`，额外空间 `O(n)`。

### 2.2 随机快速排序：三路 partition

```cpp
int x = arr[l + 随机下标];     // 随机选一个值作基准
partition(arr, l, r, x);       // 分成 < x | == x | > x 三段
int left = first, right = last;
sort(arr, l, left - 1);  sort(arr, right + 1, r);
```

`partition` 的三路写法是这段代码的核心，`first` / `last` 是等值区的左右端点（类内静态变量）：

- `nums[i] == x`：`i++`，等值区自然向右扩张；
- `nums[i] < x`：`swap(nums, first++, i++)`——`first` 左边恒为 `< x`，换过来的元素已看过，`i` 可以前进；
- `nums[i] > x`：`swap(nums, i, last--)`——`last` 右边恒为 `> x`，但换到 `i` 的元素**还没看过**，所以 `i` 原地不动。

**为什么必须随机**：如果固定取 `l` 或 `r` 作基准，已排序 / 逆序数组每次只切掉一个元素，退化成 `O(n^2)`（5×10^4 直接超时）。随机一次后，期望比较次数是 `2n ln n`，期望 `O(n log n)`；原作者注释里也点明了「随机这一下常数时间比较大，但只有这一下随机，才能在概率上把时间复杂度收敛到 `O(n log n)`」。

**为什么用三路而不是二路**：二路 partition 遇到「全部元素相同」时，只能切出 `0` 和 `n-1` 两段，同样退化 `O(n^2)`；三路把等值区一次性全部归位，全相同数组是 `O(n)`。tests.cpp 里专门用 50000 个 `42` 压了这条路径。

**复杂度**：期望 `O(n log n)`，最坏 `O(n^2)`（概率可忽略）；递归栈期望 `O(log n)`。

### 2.3 堆排序：先 O(n) 建堆，再反复弹出堆顶

```cpp
for (int i = n - 1; i >= 0; i--) heapify(nums, i, n);   // 自底向上建堆，O(n)
while (n > 1) { swap(nums, 0, --n); heapify(nums, 0, n); }
```

- 建堆从最后一个结点往前 `heapify`：调用 `heapify(i)` 时，`i` 的左右子树已经是堆（因为下标更大的结点先处理过），满足前提。这样建堆是 `O(n)`，不是逐个 `heapInsert` 的 `O(n log n)`。
- 排序阶段：堆顶是当前范围最大值，把它换到 `--n` 位置（已排好的尾部），再对新的堆顶 `heapify(0, n)`。
- `heapify(nums, i, s)`：`l = 2i + 1`，先在 `l` 与 `l+1` 中挑较大的 `best`，再和 `i` 比；`i` 更大就停，否则交换并继续下沉。
- `heapInsert` 原注释写明「堆排序用不上，但堆结构里是重要方法，所以这里保留」——它是新元素上浮的过程，025 讲堆结构时会用到，因此照原样保留，不删。

**状态定义**：`heapify(i, s)` 的前提是以 `i` 的左右孩子为根的子树都已是**大根堆**；调用结束后，以 `i` 为根、范围 `[0, s)` 内的这棵子树成为大根堆。

**复杂度**：建堆 `O(n)` + `n` 次弹出各 `O(log n)` → `O(n log n)`；原地排序，额外空间 `O(1)`。

### 2.4 三种实现的取舍

| 实现 | 时间（期望/最坏） | 额外空间 | 稳定性 | 本题适用性 |
| --- | --- | --- | --- | --- |
| 归并（自底向上） | `O(n log n)` / `O(n log n)` | `O(n)` | 稳定 | 稳定过题，常数略大 |
| 随机快排（三路） | `O(n log n)` / `O(n^2)` | `O(log n)` 栈 | 不稳定 | 实测最快，重复元素友好 |
| 堆排序 | `O(n log n)` / `O(n log n)` | `O(1)` | 不稳定 | 空间最省，缓存不友好 |

## 三、易错点

1. 归并内层 `m + 1 >= n` 时必须 `break` 而不是继续算 `r`：右边没有段，`merge` 会越界或做无效合并。
2. `r` 要用 `min(..., n - 1)` 截断，最后一组往往凑不满 `2 * step`。
3. 三路 partition 里 `> x` 分支**不能** `i++`，否则会跳过刚换上来的未检查元素——这是最常见的写错点。
4. `first` / `last` 是 partition 的输出，递归时必须先存进局部变量再递归（原代码正是 `int left = first; int right = last;`），否则内层递归会把静态变量覆盖掉。
5. 堆排序的循环是 `swap(nums, 0, --n)`，先自减再交换；写成 `swap(0, n); n--` 会把最大值换到还没归位的位置。
6. 建堆必须从 `n - 1` 往前，且 `heapify` 的边界传 `n`（左闭右开），不是 `n - 1`。

## 四、C++ 移植要点

- **类名与方法名全保留**。原 Java 是 `class LanguageConversion` 里再嵌一个 `class Solution`；C++ 里把方法拍平进 `struct LanguageConversion`，避免同一文件里出现 `Solution` 和原名类（会和 tests.cpp 里别的题冲突）。提交 LeetCode 时把 `LanguageConversion` 整体改名 `Solution` 即可。
- `int[]` → `vector<int>&`；`nums.length` → `nums.size()`；`Math.min` → `min`；`Math.random()` → `rand()`。注意 **Windows 上 `RAND_MAX` 只有 32767**，直接 `rand() % (r - l + 1)` 在区间长度大于 32768 时根本取不到后半段，pivot 会集中在左半边。这里改成两次 `rand()` 拼成 30 位再取模，保持「均匀随机选 pivot」的语义，代码中已注明。
- 类内静态数组：Java 的 `public static int[] help = new int[MAXN]` → C++17 的 `inline static int help[MAXN];`，不需要类外定义；`static const int MAXN = 50001` 在类内即可当数组长度用。
- **`sort` / `swap` 与 `std` 同名**：`using namespace std;` 之后，成员函数体里的非限定调用优先命中类成员（类作用域先于命名空间），所以 `sort(arr, l, r)`、`swap(nums, i, j)` 都解析到自己的版本，不会误调 `std::sort`。外部调用要写全 `LanguageConversion::swap`。
- `(i - 1) / 2` 在 `i = 0` 时：Java 得 `0`，C++ 整数除法向零截断也是 `0`，语义一致，不需要特判。
- `step <<= 1`、`step << 1` 用 `int` 足够（`n <= 5 * 10^4`），不会溢出；但 `l + (step << 1) - 1` 也控制在 `int` 内。
- 原文件没有 `main`（LeetCode 模式），这里补了一个 ACM `main` 方便本地跑；用 `#ifndef NO_MAIN` 包住，tests.cpp 里 `#define NO_MAIN` 后 include 就不会重复定义。

## 五、正确性验证

[tests.cpp](../cpp/class001/tests.cpp) 用 `#define NO_MAIN` 后 include 本集所有 cpp，做了这些检查（全部真实运行，输出 `all pass`）：

1. **固定边界**：空数组、单元素、两个元素（正序/逆序）、100 个全相同、100 个已升序、100 个逆序、含 `INT_MIN` / `INT_MAX` 的负数数组。
2. **小数据暴力对拍**：3000 组长度 `[0, 60]`、值域 `[-10, 10]` 的随机数组（窄值域制造大量重复，专压三路 partition 的 `==` 分支），三种排序 + `sortArray` 各跑一遍，与 `std::sort` 结果逐元素比对。
3. **宽值域对拍**：1000 组长度 `[0, 200]`、值域 `[-10^6, 10^6]` 的随机数组，覆盖普通分支。
4. **中等规模**：50 组长度 `[1, 5000]` 的随机数组，验证 `step` 倍增的轮数与快排递归深度。
5. **最大数据边界 `n = 50000`**：随机值、全相同（快排最坏形态）、已升序且大量重复、完全逆序、`INT_MIN`/`INT_MAX` 交替共 5 组，每组都过三种排序 + 入口函数。
6. `rand()` 使用固定种子 `20261211`，对拍可复现。

编译命令（w64devkit，`-Wall` 下 0 error、0 warning）：

```powershell
g++ -std=c++17 -O2 -Wall LanguageConversion.cpp -o LanguageConversion.exe
g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
.\tests.exe     # all pass
```

## 六、本集小结

1. 本集的「知识点」不是排序，而是**语言不是障碍**：同一份思路在 Java 和 C++ 里的差别，集中在容器（`int[]` vs `vector`）、静态成员写法、随机数 API 这几处，逻辑一行没变。
2. 三份实现恰好覆盖三种典型结构：归并 = 分治 + 辅助数组；快排 = 分治 + 原地划分 + 随机化；堆排 = 完全二叉树数组化 + 上浮/下沉。后面 021、023、025 会分别展开。
3. 值得带走的两个细节：三路 partition 的 `> x` 分支不前进；`first`/`last` 必须先存局部变量再递归。
4. 移植时最容易踩的坑是 `RAND_MAX` 只有 32767——在 Windows 上写随机化算法要留意，别让「随机」名存实亡。