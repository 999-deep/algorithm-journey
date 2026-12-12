# 093【必备】贪心经典题目专题5

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 贪心六讲和博弈论，蓝桥爱出，机试偶有

> 对应视频：左程云《算法通关》第 093 集（贪心经典题目专题5）
> 原始 Java 源码：`src/class093/`（5 个文件）
> 课件：`算法讲解093【必备】贪心经典题目专题5.pptx`
> 本篇是讲解笔记，**每个题目都有独立的 C++ 文件**，见下面的索引表。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
|---|---|---|---|
| 跳跃游戏 II | LeetCode 45 | [Code01_JumpGameII.cpp](../cpp/class093/Code01_JumpGameII.cpp) | LeetCode，`jump(nums)` |
| 灌溉花园的最少水龙头数目 | LeetCode 1326 | [Code02_MinimumTaps.cpp](../cpp/class093/Code02_MinimumTaps.cpp) | LeetCode，`minTaps(n, ranges)` |
| 字符串转化 | LeetCode 1153（会员）/ LintCode 3869 | [Code03_StringTransforms.cpp](../cpp/class093/Code03_StringTransforms.cpp) | LeetCode，`canConvert(str1, str2)` |
| 过河问题 | 洛谷 P1809 | [Code04_CrossRiver.cpp](../cpp/class093/Code04_CrossRiver.cpp) | ACM，多组输入到 EOF |
| 超级洗衣机 | LeetCode 517 | [Code05_SuperWashingMachines.cpp](../cpp/class093/Code05_SuperWashingMachines.cpp) | LeetCode，`findMinMoves(machines)` |

对拍与边界测试单独放在 [tests.cpp](../cpp/class093/tests.cpp)，用 `#define NO_MAIN` 把各题的 `main` 屏蔽掉再逐个 include。

## 编译

```bash
# 单题
g++ -std=c++17 -O2 -Wall Code01_JumpGameII.cpp -o Code01
# 全部对拍（含 1e4、1e5 等边界）
g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
```

---

## 0. 本集思想：贪心 = 发现能加速求解的结构

课件对本集五道题的定位很一致：**都不是「排序后取」那种模板贪心，而是先看清题目的结构，再让扫描/递推变快**。

- 跳跃游戏 II、灌溉花园：本质是**区间覆盖的 BFS 层数**，用两个「最右边界」变量 `cur / next` 把 BFS 压成一次线性扫描。
- 字符串转化：不是「选什么」，而是**判定可行性**——把字母看成点、转化关系看成有向边，问题变成「这个映射合不合法、有没有环解不开」。
- 过河问题：每一步只有两种值得考虑的搬运方式，于是从「搜索」降成**线性 dp**。
- 超级洗衣机：把「步数」拆成**每个切口的流量**和**单台机器的吞吐**，答案就是所有瓶颈的最大值。

课件里那句提醒在本集体现得最明显：*重点不是证明，而是题目的特征，以及贪心方式的特征*。下面每题都给出为什么这样贪的理由，但代码本身都只有十几行。

---

## 1. 跳跃游戏 II

### 题目

给定长度为 `n` 的数组 `nums`，初始在 0 下标，`nums[i]` 表示从 `i` 往右跳的最大距离。返回到达 `n-1` 下标的最少跳跃次数，测试用例保证一定能到达。

链接：<https://leetcode.cn/problems/jump-game-ii/>

### 思路推导（保留原作者推导顺序）

原注释把两个变量说得很清楚：

- `cur`：**当前步数以内**，最右能到哪；
- `next`：**如果再走一步**（当前步数 + 1）以内，最右能到哪；
- `ans`：已经付出的步数。

从左到右遍历每个下标 `i`：

1. 如果 `cur < i`，说明**用 `ans` 步根本走不到 `i`**，必须再付一步，于是 `ans++`、`cur = next`。注释原话：「cur包括了i所在的位置，不用付出额外步数；cur没有包括i所在的位置，需要付出额外步数」。
2. 然后无论是否加步，都用 `next = max(next, i + nums[i])` 把「从 `i` 再跳一步能到的最右位置」并入下一层。

为什么这是最优？把「跳 k 步能到达的下标集合」看成 BFS 的第 k 层。因为能跳的距离是连续区间，第 k 层恰好是 `[0, cur]` 这样一个前缀。`next` 就是「第 k 层里所有点各自再跳一步」的并集的最右端，所以 `next` 正好是第 k+1 层的前缀右端。每一层都取到最远，层数自然最少——这就是贪心取「层边界」的严格含义。

### 状态定义

- `cur`：第 `ans` 层的右边界（`ans` 步内可达的最右下标）。
- `next`：第 `ans+1` 层的右边界（再走一步可达的最右下标）。

### 转移

```
for i = 0 .. n-1:
    if cur < i:  ans += 1;  cur = next
    next = max(next, i + nums[i])
```

### 复杂度

- 时间 `O(n)`，一次扫描。
- 额外空间 `O(1)`。
- 本题 `1 <= n <= 1e4`，`0 <= nums[i] <= 1000`。

### 易错点

- `cur < i` 用的是严格小于：`cur == i` 表示 `i` 正好在本层边界上，不需要加步。
- `next` 的更新必须在判断之后，否则会把「本层」的信息混进下一层（本集 tests 里专门用全 1 的数组验证步数，错一位立刻炸）。
- `n == 1` 时答案是 0，循环里 `cur(0) < 0` 不成立，自然返回 0。
- 这题保证可达，所以不需要判 `-1`；不可达版本是跳跃游戏 I（55 题）。

### C++ 移植

- `arr.length` → `arr.size()`，比较时转 `int` 避免 `size_t` 符号警告。
- `Math.max` → `max`。
- 参数用 `vector<int>&`，tests.cpp 直接传左值。

完整代码见 [Code01_JumpGameII.cpp](../cpp/class093/Code01_JumpGameII.cpp)。

---

## 2. 灌溉花园的最少水龙头数目

### 题目

花园是数轴上的 `[0, n]`。点 `i`（`0 <= i <= n`）处有一个水龙头，打开后能浇 `[i-ranges[i], i+ranges[i]]`。求浇满整个花园的最少水龙头数，浇不满返回 `-1`。

链接：<https://leetcode.cn/problems/minimum-number-of-taps-to-open-to-water-a-garden/>

### 思路推导（保留原作者推导顺序）

第一步是**区间归并**，原注释写得很直白：

> `right[i] = j`：所有左边界在 `i` 的水龙头里，影响到的最右右边界是 `j`。

即对每个水龙头 `i`，先把它能覆盖的左端点夹到 0：`start = max(0, i - ranges[i])`，再用 `i + ranges[i]` 去更新 `right[start]` 的最大值。这样「从某个位置起跳能到多远」就被压缩进一个长度为 `n+1` 的数组，和上一题的 `nums` 完全同构。

第二步就是上一题的扫描，但多了一个失败判定：

- `cur`：当前已选 `ans` 个水龙头，能连续覆盖到的最右点；
- `next`：再多选一个，能覆盖到的最右点；
- 扫描 `i = 0 .. n-1`，先 `next = max(next, right[i])`；
- 当 `i == cur` 时，说明「再往右走一步就没有已选水龙头能覆盖了」，必须再开一个：
  - 若 `next > i`，则可以推进：`cur = next`、`ans++`；
  - 否则 `next <= i`，说明 `(i, next]` 这段是空洞，永远浇不到，直接返回 `-1`。

为什么从 `i` 扫到 `n-1` 就够？花园的最后一个点是 `n`，只要能连续覆盖到 `n` 就完成；循环结束时最后一个成功推进的 `cur` 必然 `>= n`（否则会在某个 `i == cur` 处失败），而每次推进都对应真实选中的一个水龙头。

为什么归并到「左端点」而不是别的？因为贪心推进时，我们只关心「当前能覆盖到 `cur`，那么所有左端点 `<= cur` 的水龙头都可以选」。把左端点相同的区间取最右，是这一步的唯一有效信息，其余都被支配了。

### 状态定义

- `right[s]`：左端点被夹到 `s` 的所有水龙头中，最远的右端点。
- `cur`：已选水龙头的连续覆盖右边界。
- `next`：候选集合（左端点已被覆盖）里的最远右端点。

### 转移

```
for i = 0 .. n-1:
    next = max(next, right[i])
    if i == cur:
        if next > i: cur = next; ans++
        else: return -1
```

### 复杂度

- 时间 `O(n)`，空间 `O(n)`。
- 本题 `1 <= n <= 1e4`，`0 <= ranges[i] <= 100`。

### 易错点

- `right` 的下标是**被夹到 0 之后的左端点**，不是水龙头编号；`i - ranges[i]` 可能为负，必须先 `max(0, ...)`。
- 右端点 `i + ranges[i]` 可能超过 `n`，不需要夹（循环只到 `n-1`，超出的部分天然算覆盖）。
- 判定用 `next > i` 而不是 `next >= i`：等于 `i` 说明一步没前进，是死路。
- `i == cur` 的判断要在更新 `next` 之后，否则会漏掉「当前点自己就能往后延伸」的水龙头。
- `n = 0` 时花园长度为 0，返回 0（代码里循环不执行）。

### C++ 移植

- Java 的 `int[] right = new int[n+1]` → `vector<int> right(n + 1, 0)`。
- `Math.max(0, i - ranges[i])` → `max(0, i - ranges[i])`。
- `ranges` 长度必须是 `n+1`，tests.cpp 按这个约定构造。

完整代码见 [Code02_MinimumTaps.cpp](../cpp/class093/Code02_MinimumTaps.cpp)。

---

## 3. 字符串转化

### 题目

两个等长字符串 `str1`、`str2`。每次操作可以把 `str1` 中**出现的所有相同字母一起**换成另一个小写字母，可以操作 0 次或多次，问能否变成 `str2`。

链接：<https://leetcode.cn/problems/string-transforms-into-another-string/>、<https://www.lintcode.com/problem/3869>

### 思路推导（保留原作者推导顺序）

原注释只留了三行，但每一行都对应一个必要条件：

1. `str1.equals(str2)` 直接返回 `true`（零次转化）。
2. 统计 `str2` 的字符种类数 `kinds`。**若 `kinds == 26` 直接返回 `false`**。理由：转化时想把字母 `x` 换成 `y`，如果 `y` 已经被占用、而你想交换两个字母，就必须借一个**当前没出现在目标里**的字母做中转；`str2` 用满了 26 个字母，就没有任何中转字母可用。哪怕 `str1` 只需要一次简单替换，只要目标占满 26 个字母、且 `str1 != str2`，也一定失败。
3. 对 `str1` 中同一个字母 `x` 的所有出现位置，`str2` 在对应位置的字母必须相同。否则 `x` 要同时变成两个不同的字母，而操作是「所有相同字母一起变」，做不到。代码用 `map[x] = 上次出现的位置` 实现：`map[cur] != -1 && str2[map[cur]] != str2[i]` 即冲突。

这三条也是**充分的**：把「`str1` 的字母 → `str2` 的字母」看成一个部分函数，每个字母最多一个出边。因为 `kinds < 26`，存在空闲字母。函数图里每个连通块要么是一条链、要么是一个环：
- 链：从链尾往链头方向依次替换即可；
- 环：先用空闲字母把环上某个字母「挪走」腾出位置，再顺着链替换，最后把空闲字母改回目标字母。

所以「无冲突 + 有空闲字母」就够了。`str1` 用多少种字母无所谓：多种字母映射到同一个目标字母是允许的（合并），不会冲突。

### 状态定义（判定视角）

- `map[x]`：`str1` 中字母 `x` 上一次出现的位置（初值 `-1`）。
- `kinds`：`str2` 中出现的字母种类数。

### 转移 / 判定规则

```
if str1 == str2: return true
统计 str2 的 kinds；if kinds == 26: return false
map[*] = -1
for i in 0..len-1:
    x = str1[i]
    if map[x] != -1 and str2[map[x]] != str2[i]: return false
    map[x] = i
return true
```

### 复杂度

- 时间 `O(n + 26)`，空间 `O(26)`。
- 本题 `1 <= len <= 1e4`。

### 易错点

- 第 2 步的 `kinds == 26` 判定容易被漏掉，它是本题唯一的「全局」条件。
- 第 3 步比较的是 `str2` 的两个位置，不是 `str1`；`str1` 同字母是前提，检查的是目标是否一致。
- `map` 要初始化为 `-1`，不能用 0，因为位置 0 是合法值。
- C++ 的 `char` 参与算术要显式转 `int`/`char`，`str2[i] - 'a'` 直接用没问题，但别把 `char` 当字符串比较。
- 不要真的去模拟转化过程：交换类操作可能需要 26 个字母做中转，模拟会指数爆炸。

### C++ 移植

- `Arrays.fill(map, -1)` → 手写循环（也可 `std::fill(map, map + 26, -1)`）。
- `String.equals` → `==`；`str2.charAt(i)` → `str2[i]`。
- 参数用 `const string&` 避免拷贝；本集 tests 的 BFS 暴力用 4 个字母（a~d）留一个中转位，才和题目的 26 字母语义等价。

完整代码见 [Code03_StringTransforms.cpp](../cpp/class093/Code03_StringTransforms.cpp)。

---

## 4. 过河问题（洛谷 P1809）

### 题目

`n` 个人在西岸，船一次最多坐两人。船上有一个人时，过河时间等于这个人的时间；有两个人时，等于两人时间的最大值。求所有人到东岸的最少总时间。

链接：<https://www.luogu.com.cn/problem/P1809>

输入格式：第一行 `n`，接下来 `n` 行每行一个 `T`（原 Java 用 `StreamTokenizer`，等价于 `cin >>`）。

### 思路推导（保留原作者推导顺序）

先把时间**升序排序**，记排序后为 `nums[0] <= nums[1] <= ...`，令 `a = nums[0]`（最快）、`b = nums[1]`（第二快）。原注释没有展开，但 dp 的两个转移项恰好对应把「当前最慢的两个人」送过河的两种方式：

**方式一：最快的人当摆渡人。**
`dp[i-1]` 表示前 `i` 个人（下标 `0..i-1`）已经过河、船在东岸。让 `a` 划回来（`a`），再让 `a` 和 `i` 一起过去（`nums[i]`）。代价：

```
dp[i-1] + a + nums[i]
```

**方式二：两个最快的人配合，一次送走两个最慢的。**
`dp[i-2]` 表示 `0..i-2` 已过河。让 `a、b` 先过去（`b`），`a` 回来（`a`），`i-1、i` 一起过去（`nums[i]`），`b` 再回来（`b`）。代价：

```
dp[i-2] + b + b + nums[i] + a
```

两者取 min。写成代码就是：

```cpp
dp[i] = min(dp[i-1] + nums[i] + nums[0],
            dp[i-2] + nums[1] + nums[1] + nums[i] + nums[0]);
```

为什么只有这两种？考虑当前最慢的 `i`，它最终必须过河：要么单独被人送（方式一，送它的人还得把船弄回来），要么和最慢的 `i-1` 同船（方式二，因为让 `i` 和 `i-1` 同船一定不比让 `i` 和更快的同船差，而省下的那次船程需要 `a、b` 来回配合）。所以按最慢者归纳，最优解必是这两种之一。

边界：
- `dp[0] = nums[0]`（一个人自己过）；
- `dp[1] = nums[1]`（两个人一起过，取较大者）；
- `dp[2] = nums[0] + nums[1] + nums[2]`（`a、b` 过去，`a` 回来，`a、c` 过去）。

### 状态定义

- `dp[i]`：前 `i+1` 个人（下标 `0..i`）全部到东岸、船也在东岸的最少时间。
- 排序后 `nums` 升序。

### 转移

```
dp[0] = nums[0]
dp[1] = nums[1]
dp[2] = nums[0] + nums[1] + nums[2]
dp[i] = min(dp[i-1] + nums[i] + nums[0],
            dp[i-2] + 2*nums[1] + nums[i] + nums[0])   (i >= 3)
```

### 复杂度

- 排序 `O(n log n)`，dp `O(n)`，总 `O(n log n)`；空间 `O(n)`。
- 洛谷数据：`4 <= n <= 1e5`，`1 <= T <= 1e7`。

### 易错点（含原版溢出，必看）

- **溢出**：原 Java 的 `nums`、`dp`、`minCost()` 全是 `int`。`n = 1e5`、每人 `1e7` 时，答案约 `2 * 1e5 * 1e7 = 2e12`，远超 `int` 上限 `2147483647`。Java 的 `int` 会静默回绕，C++ 的有符号溢出更是未定义行为。**本移植把 `nums`、`dp`、`minCost()` 全部改成 `long long`，这是对原版 bug 的修正**，文件头注释里已标注。
- 排序是对 `nums[0..n-1]` 排序，不是整个 `MAXN` 数组；C++ 写 `sort(nums, nums + n)`。
- `n < 3` 时不能访问 `dp[2]`，三个 `if (n >= k)` 判断要保留。
- 多组输入要读到 EOF，每组的 `n` 会覆盖上一组；`nums` 只用到前 `n` 个，不需要清空。
- 输入是「先 n，再 n 行」，但 `cin >>` 会忽略换行，和原 `StreamTokenizer` 行为一致。

### C++ 移植

- `Arrays.sort(nums, 0, n)` → `sort(nums, nums + n)`。
- 类内静态数组：`inline static long long nums[MAXN];`（C++17 免类外定义）。
- `Math.min` → `min`；`(int) in.nval` → `cin >>` 直接读。
- ACM 模式提交时把 `Code04_CrossRiver` 改成 `Main`。

完整代码见 [Code04_CrossRiver.cpp](../cpp/class093/Code04_CrossRiver.cpp)。

---

## 5. 超级洗衣机

### 题目

`n` 台洗衣机排成一排，每步可选任意 `m` 台（`1 <= m <= n`），同时把每台的一件衣服送到相邻的一台。求让所有洗衣机衣服数相等的最少步数，做不到返回 `-1`。

链接：<https://leetcode.cn/problems/super-washing-machines/>

### 思路推导（保留原作者推导顺序）

原注释的关键句是：**「每台洗衣机最终要求的衣服数量一定是平均值」**，以及「`leftNeed` / `rightNeed` / `bottleNeck`」。

1. 总和 `sum` 不能被 `n` 整除 → 永远不可能相等，返回 `-1`。
2. 令 `avg = sum / n`。在机器 `i` 处把队伍切成左右两段：
   - `leftNeed = i * avg - leftSum`：左边 `i` 台总共差多少件（正数表示左边缺，需要从右边运进来）；
   - `rightNeed = (n-i-1) * avg - (sum - leftSum - arr[i])`：右边差多少件。
3. 机器 `i` 是左右之间的**唯一通道**，所有跨越切口 `i` 的衣服都必须经过它：
   - 若 `leftNeed > 0 && rightNeed > 0`：两边都缺，机器 `i` 要同时往左、往右各送。但每一步它**只能送出一件**（选中的机器一步只送一件给一个邻居），所以它至少需要 `leftNeed + rightNeed` 步；
   - 否则：只有一个方向有净流量，至少需要 `max(|leftNeed|, |rightNeed|)` 步。
4. 答案取所有切口 `bottleNeck` 的最大值——瓶颈决定总步数。

为什么这个下界能达到？每一件需要跨越切口的衣服都只能由相邻机器一步步传递，而所有机器可以**并行**工作；按「离目标还差多少」分层推进，每步同时处理所有能处理的机器，恰好用 `max(瓶颈)` 步完成。原注释用 `bottleNeck`（瓶颈）这个词，就是这个意思。

补充一个等价视角（本集 tests 用它做独立交叉验证）：答案还等于 `max( max_i |Σ_{j<=i}(arr[j]-avg)|, max_i (arr[i]-avg) )`。前者是每个切口的累积失衡（必须跨过去的净件数），后者是单台机器的盈余（它一步只能送出一件）。

### 状态定义

- `leftSum`：`0..i-1` 的衣服总数。
- `leftNeed`：左边还缺多少件（负数表示左边多）。
- `rightNeed`：右边还缺多少件。
- `ans`：所有切口瓶颈的最大值。

### 转移

```
if sum % n != 0: return -1
avg = sum / n
for i = 0 .. n-1:
    leftNeed  = i*avg - leftSum
    rightNeed = (n-i-1)*avg - (sum - leftSum - arr[i])
    if leftNeed > 0 and rightNeed > 0: bottleNeck = leftNeed + rightNeed
    else:                             bottleNeck = max(|leftNeed|, |rightNeed|)
    ans = max(ans, bottleNeck)
    leftSum += arr[i]
```

### 复杂度

- 时间 `O(n)`，额外空间 `O(1)`。
- 本题 `1 <= n <= 1e4`，`0 <= machines[i] <= 1e5`；`sum <= 1e9`，`int` 够用。

### 易错点

- 只有 `sum % n != 0` 才返回 `-1`；`sum % n == 0` 时一定可以（线状连通，逐件传递总能到位），不要额外判别的条件。
- `leftNeed` / `rightNeed` 的符号：正数是「缺」，负数是「多」，`bottleNeck` 的两个分支不能写反。
- 两边都缺时是 **加**（`leftNeed + rightNeed`），不是取 max：机器 `i` 一步只能送一件。
- `leftSum` 的更新放在循环末尾（原 Java 写在 for 的更新表达式里），C++ 照抄即可。
- `i * avg` 可能到 `1e9`，`int` 刚好够；若题目把 `machines[i]` 放大就要换 `long long`。

### C++ 移植

- `arr.length` → `arr.size()`；`Math.abs` → `abs`（对 `int` 重载）。
- `Math.max` → `max`。
- 原 Java 的 for 更新表达式 `leftSum += arr[i], i++` 在 C++ 里同样合法，保留原写法。

完整代码见 [Code05_SuperWashingMachines.cpp](../cpp/class093/Code05_SuperWashingMachines.cpp)。

---

## C++ 移植要点（汇总）

| Java | C++17 | 注意 |
|---|---|---|
| `class` + `static` 方法 | `struct CodeXX_Name { static ... }` | 保留原类名，LeetCode 提交改 `Solution`，洛谷改 `Main` |
| `static int[] arr = new int[MAXN]` | `inline static int arr[MAXN];` | C++17 的 `inline static` 免类外定义 |
| `arr.length` | `arr.size()` | 与 `int` 比较时显式 `(int)`，避免 `size_t` 警告 |
| `Arrays.sort(a, 0, n)` | `sort(a, a + n)` | 只排前 n 个 |
| `Arrays.fill(map, -1)` | 循环 / `std::fill` | 初值不能是 0 |
| `String.equals` / `compareTo` | `==` / `<` | 字典序一致 |
| `charAt(i)` | `s[i]` | 返回 `char`，算术要转 `int` |
| `Math.max/min/abs` | `max/min/abs` | 类型要匹配，避免 `int`/`long long` 混用歧义 |
| `int` 溢出静默回绕 | 有符号溢出是 UB | P1809 答案可达 2e12，必须 `long long`（已修正） |
| `StreamTokenizer` 多组到 EOF | `while (cin >> n)` | 行为等价，够快 |
| `System.out.println` | `cout << ... << "\n"` | 避免 `endl` 频繁刷新 |

## 正确性验证

[tests.cpp](../cpp/class093/tests.cpp) 实际跑了这些检查（`g++ -std=c++17 -O2 -Wall` 编译 0 warning，运行输出 `all pass`）：

1. **跳跃游戏 II**
   - 样例 `{2,3,1,1,4} -> 2`、`{2,3,0,1,4} -> 2`、`{0} -> 0`；
   - 3000 组随机（`n <= 60`，`nums[i] >= 1` 保证可达）与 `O(n^2)` 正向 dp 暴力对拍；
   - 1000 组含 0 的随机数据，先由暴力判可达再对拍；
   - 边界：10000 个 1 → 9999；首元素 10000 其余 0 → 1。
2. **灌溉花园**
   - 样例 `n=5, ranges={3,4,1,1,0,0} -> 1`、全 0 → `-1`；
   - 4000 组随机（`n <= 7`，`ranges[i] <= 3`）与「枚举水龙头子集 + 区间合并判覆盖」暴力对拍；
   - 边界：`n=10000` 全半径 1 → 5000（水龙头 1,3,5,...，验证每两步推进一次）；`ranges[0]=n` → 1；全 0 → -1；`n=0` → 0。
3. **字符串转化**
   - 样例 `"aabcc"/"ccdee" -> true`、`"leetcode"/"codeleet" -> false`、相同串 → true；
   - `str2` 用满 26 种字母且两串不等 → false；
   - 4000 组随机（字母表 a/b/c，长度 1~4）与 BFS 暴力对拍。**注意**：BFS 必须留一个中转字母（本测试用 a~d 四个字母），否则像 `"cbca" -> "cacb"` 这种需要交换的合法案例会被误判为 false——这是写暴力时踩到的坑，已在测试里修正；
   - 边界：长度 10000 的「全 a vs a/b 交替」→ false（映射冲突）；a/b 交替 vs c/d 交替 → true；全 a vs 全 a → true。
4. **过河问题**
   - `n=1 -> 5`、`{1,2} -> 2`、`{1,2,3} -> 6`、`{1,2,3,4} -> 11`；
   - 1500 组随机（`n <= 8`，时间 1~20）与 Dijkstra 暴力对拍（状态 = 西岸人员集合 + 船的位置，转移 = 选 1 或 2 人划船）；
   - 边界 1：`n=100000`、每人 `1e7`，答案 `(2n-3)*1e7 = 1999970000000`，验证 `long long` 必需（`int` 会溢出）；
   - 边界 2：`n=100000`、1 与 1e7 交替，只检查结果为正（覆盖大输入的排序与 dp 不越界）。
5. **超级洗衣机**
   - 样例 `{1,0,5} -> 3`、`{0,3,0} -> 2`、`{0,2,0} -> -1`、`{7} -> 0`；
   - 600 组随机（`n <= 5`，值 0~3，含不能整除的情况）与 BFS 暴力对拍（状态 = 各机器件数向量，转移 = 每台「不送/送左/送右」的 3^n 枚举，同时结算）；
   - 边界 1：10000 台全 100000 → 0；
   - 边界 2：20 组 `n=10000`、值 0~1e5（补最后一台使总和整除）与独立公式 `max(max|前缀失衡|, max(arr[i]-avg))` 交叉验证。

另外，5 个实现文件的 `main` 都用样例手跑过：跳跃 2、水龙头 1、转化 true/false、过河 11、洗衣机 3/2/-1。

## 本集小结

1. 本集五题的选择规则分别是：
   - 跳跃游戏 II：维护「本层最右」和「下一层最右」，跨层就加一步；
   - 灌溉花园：先把区间按左端点归并成 `right[]`，再做同样的分层扫描，走不动就 `-1`；
   - 字符串转化：`str2` 不能占满 26 个字母 + 每个源字母的目标必须唯一；
   - 过河：按最慢的两个人归纳，只有「最快摆渡」和「两个最快配合」两种转移；
   - 超级洗衣机：每个切口的净流量与单台机器的吞吐取最大，两边都缺时相加。
2. 两题共享同一个骨架（`cur / next` 分层推进），这是「区间覆盖最少段数」的通用写法，值得背下来。
3. 判定类题目（字符串转化）不要模拟过程，先找必要条件的封闭性。
4. C++ 移植的两个实坑：P1809 的答案到 `2e12`，原版 `int` 必炸，已改 `long long` 并标注；写字符串转化的 BFS 暴力时，字母表必须留一个空位才和题意等价。