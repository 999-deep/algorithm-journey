# 023【必备】随机快速排序

> 视频：[算法讲解023（B站 · 左程云）](https://www.bilibili.com/video/BV1cc411F7Y6)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**：用同一份代码讲清随机快排的两版划分——经典版 `partition1`（`<=x` 挤到左边、把 `x` 换到切分点上）和荷兰国旗版 `partition2`（`<x | =x | >x` 三段，等值区一次性归位），并说清「随机这一下」到底买到了什么：期望 `O(n log n)`，最坏仍是 `O(n²)`。

**先学什么**：PPT 第 1 页原话是「前置知识：讲解007-时间复杂度和空间复杂度-分析随机行为的时间复杂度的部分」，即 [007 时间复杂度和空间复杂度](../notes/class007.html)。那节课讲的「期望按概率加权、最坏情况不能被期望掩盖」正是本集复杂度结论的依据；PPT 第 1 页另列了「经典随机快速排序流程」「荷兰国旗问题优化随机快速排序流程」两段提纲。

## 题目目录

- [P1177【模板】快速排序（ACM 版，两版划分）](#p1)
- [LeetCode 912 排序数组（填函数版）](#p2)

**文件**

| 文件 | 原题 | 模式 |
| --- | --- | --- |
| [Code01_QuickSort.cpp](../cpp/class023/Code01_QuickSort.cpp) | [洛谷 P1177](https://www.luogu.com.cn/problem/P1177) | ACM：读 `n` 和 `n` 个整数，输出升序序列 |
| [Code02_QuickSort.cpp](../cpp/class023/Code02_QuickSort.cpp) | [LeetCode 912](https://leetcode.cn/problems/sort-an-array/) | 填函数：`vector<int> sortArray(vector<int>&)`，文件内另带本地 main |
| [tests.cpp](../cpp/class023/tests.cpp) | — | `#define NO_MAIN` 后 include 两份实现，四版划分全部与 `std::sort` 对拍 |

两个实现文件里都**并排放着两版**：`quickSort1` + `partition1`（原注释标「不推荐」）和 `quickSort2` + `partition2`（标「推荐」）。所以本节按「同一文件的两次演进」讲，不按文件切题。

---

## 一、Code01：P1177【模板】快速排序（ACM 版）

**题目**：读入 `n` 个整数，升序输出。`n ≤ 10^5`，实现里 `MAXN = 100001` 就是照这个开的。原 java 用 `StreamTokenizer` + `PrintWriter`，注释特意强调「这是输入输出处理效率很高的写法」——这题卡常数，`O(n log n)` 能过，退化成 `O(n²)` 就过不去。

**关键观察**：快排的代价只取决于「每次划分把区间切成什么比例」，而这个比例由**划分值 `x` 的秩**决定。`x` 从 `[l, r]` 里随机取一个下标再取值，秩的分布就与数据长什么样无关——已升序、已降序、全相同这些「专门针对快排」的数据全部失效。这是随机化买到的唯一东西，也是它为什么只是「期望」`O(n log n)`：随机仍可能连抽极值，只是概率随 `n` 指数级下降。

**为什么按这两版演进**（对应 PPT 的后两段提纲）：

1. **经典版 `partition1`**：一趟扫完，`arr[l..a-1]` 全部 `<= x`，剩下 `> x`。问题在于 `x` 本身可能停在这段中间的任意位置（被比它小的数一路往左挤），切分点不干净。
2. **荷兰国旗版 `partition2`**：把 `== x` 单独拎成中间一段，一次划分后**所有等于 `x` 的元素同时就位**、永不进入递归。PPT 原话是「选出一个数字x，数组在划分时会搞定所有值是x的数字」，这就是优化点。

**经典版为什么要 `xi` + 一次交换**：只扫一遍，`a-1` 位置上的数不一定等于 `x`。原作者把语义做干净：让**返回位置上的值恰好是 `x`**，这样 `mid` 从此固定，左右两段都不含 `x`，区间严格缩小。做法是在 `<= x` 区域里记住某个 `x` 的位置：

```cpp
int a = l, xi = 0;
for (int i = l; i <= r; i++) {
    if (arr[i] <= x) {
        swap(a, i);
        if (arr[a] == x) xi = a;   // 记在 <=x 区里的 x
        a++;
    }
}
swap(xi, a - 1);                   // 把一个 x 换到切分点
return a - 1;
```

注意 `if (arr[a] == x)` 是在 `swap` **之后**判的：换进 `a` 的才是这块区域的新成员。

**状态与不变量**：

| 名字 | 含义 |
| --- | --- |
| `l, r` | 当前处理的闭区间 |
| `x` | 本层随机选出的**值**（不是下标） |
| `a` | `partition1` 里 `<=x` 区的右开边界：`arr[l..a-1]` 全 `<= x` |
| `xi` | `<=x` 区里某个 `== x` 的下标 |
| `first, last` | `partition2` 划分后 `==x` 区的闭区间 |
| `left, right` | 递归前保存的 `first/last` 副本 |

`partition2` 的循环不变量（`i` 之前都判完）：`arr[l..first-1] < x`、`arr[first..i-1] == x`、`arr[i..last]` 未判、`arr[last+1..r] > x`。

**关键一步**：三路划分里 `> x` 的分支**不能推进 `i`**，因为从 `last` 换过来的是没判过的元素。

```cpp
while (i <= last) {
    if (arr[i] == x) i++;
    else if (arr[i] < x) swap(first++, i++);
    else swap(i, last--);          // i 不动，重新判换过来的数
}
```

递归前必须存副本，否则深层递归回来 `first/last` 已被改写：

```cpp
partition2(l, r, x);
int left = first, right = last;
quickSort2(l, left - 1);
quickSort2(right + 1, r);          // 等值区整段排除
```

**边界与易错**：

1. **`x` 必须真取自 `[l, r]`**。注释第一句「已知 `arr[l....r]` 范围上一定有 `x` 这个值」就是前提。若 `x` 不在区间内，`xi` 会停在初值 `0`，最后 `swap(xi, a-1)` 把 `arr[0]` 卷进来直接毁数组。
2. 返回 `a-1` 不是 `a`：`a` 是右开边界。
3. 递归区间是 `(l, mid-1)`、`(mid+1, r)`，不含 `mid`；写成 `(l, mid)` 会死递归。
4. `swap(first++, i++)` 是「先交换、两个指针再各自加一」，拆开写容易错。
5. 经典版在**全相同数据**上每次划分只切掉最右边一个：所有数都 `<= x`，`a` 走到 `r+1`，`mid = r`，递归退化成 `(l, r-1)` 单链，深度 `n`。原注释「甚至在洛谷上测试因为递归开太多层会爆栈」说的就是它。

**自测**：

- P1177 样例 `5 / 4 2 4 5 1` → `1 2 4 4 5`（本次已运行）。
- 10 万个全相同（本次实测）：经典版 **约 4.3 秒**，推荐版 **约 0 ms**（计时精度内）。这条专抓「重复值退化」——经典版 `mid == r` 一层只切一个，时间 `O(n²)`；荷兰国旗版一层划分完 `[first,last]` 覆盖全区间，左右都空，直接结束。

**复杂度**：期望 `O(n log n)`、最坏 `O(n²)`（每层都抽到极值）；递归栈期望 `O(log n)`、最坏 `O(n)`；划分原地，额外空间 `O(1)`。三路划分改善的是「大量重复值」与常数，**不能**把最坏情况变成 `O(n log n)`。

---

## 二、Code02：LeetCode 912 排序数组（填函数版）

**题目**：给整数数组 `nums`，升序排序后返回。`1 ≤ nums.length ≤ 5×10^4`，`-5×10^4 ≤ nums[i] ≤ 5×10^4`——值域窄、重复值多，正是荷兰国旗版的主场。

**关键观察**：逻辑与 Code01 逐行同构，四个函数一一对应；差别只在「数组从哪来」——Code01 是类内 `inline static int arr[MAXN]`，Code02 是参数 `vector<int>& arr`。所以这节只记差异，不重复推导。

**为什么还要留一份**：这是填函数（LeetCode）风格的最小骨架，`sortArray` 只判长度再转调，提交时把 `struct Code02_QuickSort` 改名 `Solution` 即可。tests 用它验证「没有全局数组时划分同样正确」。

**关键一步**：入口只判一次长度，0/1 个元素不进递归。

```cpp
static vector<int> sortArray(vector<int>& nums) {
    if ((int)nums.size() > 1) quickSort2(nums, 0, (int)nums.size() - 1);
    return nums;
}
```

`first/last` 仍是类作用域静态量，跨函数传递划分结果的方式与 Code01 完全一致。

**边界与易错**：`nums.size()` 是 `size_t`，与 `int` 相减/比较要写 `(int)nums.size()`，否则 `-Wall` 下 `-Wsign-compare` 会报；`quickSort1` 只在小数据上对拍，10 万规模只用 `quickSort2`（经典版会退化，见上）。

**自测**：`6 / 3 2 1 5 6 4` → `1 2 3 4 5 6`（本次已运行）。空数组、单元素、两元素相同/逆序由 tests 覆盖（本次已运行），抓「入口长度判断漏写」和「单元素进递归后越界」。

**复杂度**：与 Code01 相同，期望 `O(n log n)`、最坏 `O(n²)`，额外空间 `O(1)`（不算返回值拷贝）。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | 说明 |
| --- | --- |
| 随机源 | `Math.random()` 返回 `double` 再强转；C++ 用 `mt19937` + `rng() % (r-l+1)` 封成 `randomInt(l, r)`，取模偏差在 `n ≤ 10^5` 时可忽略 |
| 类内静态数组 | `public static int[] arr` → C++17 `inline static int arr[MAXN]`，免类外定义 |
| `first/last` | 同样是全局量，Java 的静态字段与 C++ 的 `inline static` 成员，递归覆盖问题一模一样 |
| 数组参数 | Java 数组天然引用语义 → C++ 必须 `vector<int>&`；`swap` 在 Code01 里操作全局数组、在 Code02 里多带一个 `vector&` 参数 |
| 定义顺序 | Code02 里 `quickSort2` 在源码中先于 `first/last` 出现，C++ 的 complete-class context 允许这样用，**不用**补前置声明 |
| 输入输出 | `BufferedReader + StreamTokenizer + PrintWriter` → `ios::sync_with_stdio(false); cin.tie(nullptr);` |
| 栈 | 经典版深度可到 `n`；本机 exe 栈 2 MB，`n = 10^5` 靠小栈帧勉强没崩（实测），但不能当作「不会爆栈」的保证 |

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译（`g++ -std=c++17 -O2 -Wall`，w64devkit GCC 16.2）：`Code01_QuickSort.cpp`、`Code02_QuickSort.cpp`、`tests.cpp` 三个都 0 error、0 warning。
- demo main 本次实跑：
  - `Code01`：输入 `5` / `4 2 4 5 1`，输出 `1 2 4 4 5`。
  - `Code02`：输入 `6` / `3 2 1 5 6 4`，输出 `1 2 3 4 5 6`。
- `tests.cpp` 本次实跑输出：`all pass (3061 组检查)`。检查内容：空/单元素/两元素边界；3000 组随机小数组（值域三档：3 个值、`[-10,10]`、约 `±5×10^8`）四版全对拍；50 组 `n ∈ [200,1000)` 只用 5 个值的极端重复；`n = 100000` 的全相同、升序、降序、随机、两值五组只跑推荐版并与 `std::sort` 全等比较；`sortArray` 入口 10 万随机值。
- 附加探针（写在 `tmpdir/`，未入库）：`probe023.cpp` 用 `quickSort1` 跑 10 万个 42 → 耗时 4265 ms、无崩溃，输出 `ok n=100000`；`probe023b.cpp` 同数据用 `quickSort2` → 约 0 ms。该 exe 的 `SizeOfStackReserve = 2097152`（2 MB），说明经典版的递归深度 `n` 只是**刚好**塞进 2 MB 栈帧，不是安全写法。
- 待核实：P1177 的完整数据范围（本地只按 `MAXN = 100001` 反推 `n ≤ 10^5`，值域未逐项核对原题面）；原注释「洛谷上爆栈」未在洛谷环境复现，只在本地测到 `O(n²)` 的耗时退化。

</details>
