# 078【必备】树型dp-上

> 视频：[算法讲解078（B站 · 左程云）](https://www.bilibili.com/video/BV1194y1J7ud)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 区间 DP、树形 DP、状压 DP、数位 DP、DP 优化枚举，是蓝桥 A 组国赛的门槛，机试很少考这么深

本集是树型 dp 的入门篇。PPT 给的定位很明确：前置是讲解 017/018/036/037（二叉树基础）、059（建图、链式前向星）、060（DAG 上的动态规划）；树型 dp 里「换根 dp」那部分留到【扩展】，下节课讲 dfn 序。

树型 dp 之所以比一般 dp 好写，是因为**依赖关系几乎总是父依赖子**：从根往下递归，子树算完把信息交回来，父亲整合一次就完事。PPT 把套路总结成四步，本集七道题全是这四步的重复：

1. 分析「父树要得到答案，需要子树的哪些信息」；
2. 把子树信息的**全集**定义成递归返回值（本集一律是一个 `Info` 结构）；
3. 递归让左右子树分别返回全集信息；
4. 整合子树信息，得到父树的全集信息并返回。

本集最容易错的地方不是递归，而是**信息定义得不全**：比如只返回「是不是 BST」而不返回 max/min，父亲就没法判断自己能不能接上；只返回高度而不返回直径，直径就得再遍历一遍。七道题的差别，本质就是 `Info` 里装什么。

**先学什么**：[017 递归遍历](../notes/class017.html)、[018 迭代遍历](../notes/class018.html)、[036 二叉树高频题（上）](../notes/class036.html)、[037 二叉树高频题（下）](../notes/class037.html)、[059 链式前向星](../notes/class059.html)和 [060 DAG 上的动态规划](../notes/class060.html)。

## 题目目录

- [题目1 最大 BST 子树（LeetCode 333）](#problem-code01_largestbstsubtree)
- [题目2 二叉搜索子树的最大键值和（LeetCode 1373）](#problem-code02_maximumsumbst)
- [题目3 二叉树的直径（LeetCode 543）](#problem-code03_diameterofbinarytree)
- [题目4 在二叉树中分配硬币（LeetCode 979）](#problem-code04_distributecoins)
- [题目5 没有上司的舞会（洛谷 P1352）](#problem-code05_dancing)
- [题目6 监控二叉树（LeetCode 968）](#problem-code06_binarytreecameras)
- [题目7 路径总和 III（LeetCode 437）](#problem-code07_pathsumiii)

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| 题目1 最大 BST 子树 | LeetCode 333（会员） | [Code01_LargestBstSubtree.cpp](../cpp/class078/Code01_LargestBstSubtree.cpp) | LeetCode 函数 `largestBSTSubtree(root)`；demo main 读 `n` + n 行 `val left right`（1 基下标，0 为空） |
| 题目1 补 牛客版（同题，带建树） | 牛客 | [Code01_LargestBstSubtreeNowcoder.cpp](../cpp/class078/Code01_LargestBstSubtreeNowcoder.cpp) | ACM：`n root`，随后 n 行 `fa left right`，点权 = 编号；输出一个整数 |
| 题目2 二叉搜索子树的最大键值和 | LeetCode 1373 | [Code02_MaximumSumBst.cpp](../cpp/class078/Code02_MaximumSumBst.cpp) | LeetCode 函数 `maxSumBST(root)`；demo main 同上 |
| 题目3 二叉树的直径 | LeetCode 543 | [Code03_DiameterOfBinaryTree.cpp](../cpp/class078/Code03_DiameterOfBinaryTree.cpp) | LeetCode 函数 `diameterOfBinaryTree(root)`；demo main 同上 |
| 题目4 在二叉树中分配硬币 | LeetCode 979 | [Code04_DistributeCoins.cpp](../cpp/class078/Code04_DistributeCoins.cpp) | LeetCode 函数 `distributeCoins(root)`；demo main 同上 |
| 题目5 没有上司的舞会 | 洛谷 P1352 | [Code05_Dancing.cpp](../cpp/class078/Code05_Dancing.cpp) | ACM：多组 `n` + n 个快乐值 + n-1 行 `low high`，读到 EOF，每组一行答案 |
| 题目6 监控二叉树 | LeetCode 968 | [Code06_BinaryTreeCameras.cpp](../cpp/class078/Code06_BinaryTreeCameras.cpp) | LeetCode 实例方法 `minCameraCover(root)`；demo main 同上 |
| 题目7 路径总和 III | LeetCode 437 | [Code07_PathSumIII.cpp](../cpp/class078/Code07_PathSumIII.cpp) | LeetCode 函数 `pathSum(root, targetSum)`；demo main 读 `n target` + n 行 |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class078/tests.cpp) | `#define NO_MAIN` 后 include 本集全部 cpp，跑暴力对拍 + 大数据边界 |

约定：原 Java 类名一律保留成同名 `struct`；`TreeNode` 定义在各自 `struct` 内部（8 个文件被 `tests.cpp` 一起 include 时不会重定义，提交单题时把内层 `TreeNode` 换成平台的即可）；每个 cpp 的 `main` 都包在 `#ifndef NO_MAIN` 里。

---

<span id="problem-code01_largestbstsubtree"></span>

## 一、Code01：最大 BST 子树（LeetCode 333）

**题目**：给定二叉树，返回节点数最多的那棵 BST 子树的节点数。注意「子树」必须包含节点的全部后代，不能只挑一条连通的分支。

**关键观察**（按原作者代码顺序）：

1. 先问：父节点要判断「我这一整棵是不是 BST」，需要子树给什么？——需要**左子树的最大值**（我必须比它大）、**右子树的最小值**（我必须比它小），还需要「左右本身是不是 BST」。再加上答案要的「这棵子树里最大的 BST 子树大小」，一共 4 个信息。
2. 于是 `Info` 就定成 `{max, min, isBst, maxBstSize}`，`f(x)` 返回「以 x 为头的整棵子树」的这 4 个信息。空指针返回 `(MIN, MAX, true, 0)`：布尔给 true，是一棵合法的空 BST；max 给负无穷、min 给正无穷，这样父节点做 `infol.max < x.val < infor.min` 时，空孩子永远不会卡住判断。这个「哨兵」写法是整个解法的关键，原始 Java 注释里的「左 4信息 / 右 4信息 / x 整合出4信息返回」说的就是这一步。
3. 整合：`max = max(x.val, 左max, 右max)`，`min = min(x.val, 左min, 右min)`，这两个是纯统计，跟是不是 BST 无关——**哪怕子树不是 BST，max/min 也必须照实返回**，否则上层没法判断。
4. `isBst = 左isBst && 右isBst && 左max < x.val && x.val < 右min`。注意只比较「左子树最大值」和「右子树最小值」，不是只跟左右孩子比：这样才等价于「左子树所有值都小、右子树所有值都大」。
5. 答案：`isBst` 时 `maxBstSize = 左size + 右size + 1`；否则 `maxBstSize = max(左maxBstSize, 右maxBstSize)`。这一步不能写成「max + 1」，因为当前树不是 BST 时，答案只能来自左右两边。

**状态定义**：`f(x).max/min` = 以 x 为头的子树里的最大值/最小值；`isBst` = 整棵子树是否严格 BST；`maxBstSize` = 子树内最大 BST 子树的大小。

**转移**：见上面第 3、4、5 步。

**边界与易错**：
- max/min 必须用 `long long`（对应 Java 的 `long`）：空孩子的哨兵是 ±无穷，如果节点值正好是 `INT_MIN`，用 int 的哨兵会让 `infol.max < x.val` 这类比较失真。本题节点值在 int 范围内，long 只是给哨兵留位置。
- 重复值不算 BST。题目定义是「小于」，所以 `左max < x.val` 是严格小于，测试里专门造了全等值的链，答案只能是 1。
- 「子树必须包含所有后代」意味着不能取「某节点 + 一条分支」这种连通块，必须是整棵子树。暴力对拍时也只枚举「以某节点为根的全部后代」。

**牛客版**（[Code01_LargestBstSubtreeNowcoder.cpp](../cpp/class078/Code01_LargestBstSubtreeNowcoder.cpp)）：算法一字不改，只多一个建树 `main`。输入是 `n root`，然后 n 行 `fa left right`；节点权值**就是编号**（`new TreeNode(i)`），所以树的形状和权值是绑定的，`root` 不一定是 1。建树时先把 1..n 全部 new 出来，再按行连边，最后从 `arr[root]` 开始算。

**自测**：demo main 跑 LeetCode 333 的样例树 `[10,5,15,1,8,null,7]`，输入 `7` / `10 2 3` / `5 4 5` / `15 0 6` / `1 0 0` / `8 0 0` / `7 0 0`，输出 `3`（以 5 为根的 `[5,1,8]`）；牛客版同一棵树输入 `3 2` / `2 1 3` / `1 0 0` / `3 0 0`，输出 `3`。本次已编译并运行，两版一致；`tests.cpp` 另有 400 棵随机树对拍与 1 万点链，见文末验证记录。

**复杂度**：每个节点访问一次，时间 O(n)，递归栈空间 O(h)（h 为树高）。

---

<span id="problem-code02_maximumsumbst"></span>

## 二、Code02：二叉搜索子树的最大键值和（LeetCode 1373）

**题目**：返回任意 BST 子树的键值和的最大值；空树和为 0。

**关键观察**（按原作者代码顺序）：

1. 和题目1 是同一个骨架，`Info` 前四个字段完全一样（max、min、isBst），只是把「大小」换成「和」：多一个 `sum`，答案字段从 `maxBstSize` 换成 `maxBstSum`。
2. `sum = 左sum + 右sum + x.val` 是纯统计，不管是不是 BST 都要算对，因为父节点可能整棵是 BST，需要用到它。
3. `maxBstSum` 先继承 `max(左maxBstSum, 右maxBstSum)`，然后**如果** `isBst`，再用 `sum` 去更新它（`max(maxBstSum, sum)`）。原作者特意没写成「isBst ? sum : max(...)」，因为即使当前是 BST，左右子树里也可能藏着更大的 BST 和，两者都要考虑。
4. 这里 `max/min/sum` 用 `int` 就够，原因写在原注释里：题目规定节点值在 `[-4×10^4, 4×10^4]`，最坏全树求和也就 4×10^4 × 4×10^4 = 1.6×10^9，没超 int。空孩子哨兵直接用 `Integer.MIN_VALUE / MAX_VALUE`，因为节点值撞不到这两个边界。
5. 答案的下界：`maxBstSum` 初值 0（空树），所以**全是负数时答案是 0**，不是最大的那个负数。这一点和题目1（一定 ≥1）不同，很容易在自测时写错期望值。

**状态定义**：`sum` = 子树键值和；`maxBstSum` = 子树内最大 BST 键值和（可为 0）。

**转移**：`maxBstSum = max(左, 右)`，若 `isBst` 再 `max(·, sum)`。

**边界与易错**：
- 全负答案是 0；单点负值节点（如 -5）的答案也是 0。测试里专门验证了这条。
- int 够用是**题目数据范围**给的，不是通用结论；换成节点值 1e9 的题就必须上 long long。
- BST 判定仍要严格小于，重复值不算。

**自测**：demo main 跑 `[2,1,3]`（输入 `3` / `2 2 3` / `1 0 0` / `3 0 0`），输出 `6`；单点 `[-5]`（输入 `1` / `-5 0 0`）输出 `0`——这条专抓「全负时误取最大负数」。本次已运行，与手算一致。

**复杂度**：O(n) 时间，O(h) 栈空间。

---

<span id="problem-code03_diameterofbinarytree"></span>

## 三、Code03：二叉树的直径（LeetCode 543）

**题目**：直径 = 任意两节点间最长路径的**边数**，路径可以不经过根。

**关键观察**（按原作者代码顺序）：

1. 父节点要算答案，需要知道：左子树内部的直径（可能答案根本不在我这层）、右子树内部的直径，以及左右子树的高度（路径从我这里拐弯时，长度 = 左高 + 右高）。
2. 所以 `Info = {diameter, height}`，`height` 是节点数意义的高度（叶子为 1，空为 0）。
3. `f(x)`：`height = max(左height, 右height) + 1`；`diameter = max(左diameter, 右diameter, 左height + 右height)`。三者取 max 缺一不可——只算「左高+右高」就是错的，因为最长路径可能整条都在左子树里。
4. 空节点返回 `(0, 0)`。单节点返回 `(0, 1)`：高度 1、直径 0（没有边），两个口径不要混。

**状态定义**：`height` = 以 x 为头的子树高度（节点数）；`diameter` = 子树内最长路径边数。

**转移**：`height = max(hL, hR) + 1`；`diameter = max(dL, dR, hL + hR)`。

**边界与易错**：
- 直径按**边数**算，不是节点数；`hL + hR` 正好是边数（两段各是节点数高度，减掉的 1 相互抵消）。
- 必须和左右子树的 diameter 取 max，否则「最长路径不过根」的情况会漏。
- 空树直径 0，单点也是 0。

**自测**：demo main 跑 `[1,2,3,4,5]`（输入 `5` / `1 2 3` / `2 4 5` / `3 0 0` / `4 0 0` / `5 0 0`），输出 `3`（4→2→1 与 4→2→5 各 3 条边）；单点树输出 `0`。本次已运行。

**复杂度**：O(n) 时间，O(h) 栈空间。

---

<span id="problem-code04_distributecoins"></span>

## 四、Code04：在二叉树中分配硬币（LeetCode 979）

**题目**：n 个节点共 n 枚硬币，每次沿边移动一枚，求让每点恰好 1 枚的最少移动次数。

**关键观察**（按原作者代码顺序）：

1. 关键观察：把「子树」看成一个整体，它内部有 `cnt` 个节点、`sum` 枚硬币。要让子树内部每点 1 枚，它必须从父边净流入（或净流出）`|cnt - sum|` 枚——**这 |差值| 枚硬币无论怎么调度，都得跨过这条边一次**，所以这条边的贡献是确定的。
2. 于是 `Info = {cnt, sum, move}`：`cnt` 节点数、`sum` 硬币数、`move` 子树内部已经花掉的移动次数。
3. 整合：`cnts = 左cnt + 右cnt + 1`；`sums = 左sum + 右sum + x.val`；`moves = 左move + 右move + |左cnt - 左sum| + |右cnt - 右sum|`。当前节点自己的收支不用单独算，它会通过「它到父亲那条边」的差值体现出来。
4. 根节点没有父边，所以 `f(root).move` 就是答案，不需要再加 `|cnt-sum|`（根的差值一定是 0，因为整棵树 n 点 n 币）。

**状态定义**：见上。

**转移**：见上；每条子边贡献 `|cnt - sum|`。

**边界与易错**：
- 不要去模拟移动。这题的正解是「每条边的流量下界」，模拟既慢又难保证最优。
- 差值要取绝对值，多币和少币都要跨边。
- 答案上界：100 个点的链、100 枚硬币全在根上时是 0+1+…+99 = 4950，int 完全够；但写 `long long` 更保险。

**自测**：demo main 跑 `[3,0,0]`（输入 `3` / `3 2 3` / `0 0 0` / `0 0 0`），输出 `2`（根上多出的 2 枚各走一条边）；`[0,3,0]` 输出 `3`。本次已运行，与 LeetCode 样例一致。

**复杂度**：O(n) 时间，O(h) 栈空间。

---

<span id="problem-code05_dancing"></span>

## 五、Code05：没有上司的舞会（洛谷 P1352）

**题目**：n 个职员构成一棵树，每人有快乐值；选了某人就**不能选他的直接上司**，求最大快乐值之和。

**关键观察**（按原作者代码顺序）：

1. 这是最标准的「选 / 不选」树型 dp，和讲解 037 的树形打家劫舍是同一题。对以 u 为头的子树，只需要两个值：u 来、u 不来。
2. `no[u]`：u 不来的情况下，整棵子树的最大快乐值；`yes[u]`：u 来的情况下，整棵子树的最大快乐值。
3. 转移：u 不来，每个孩子来不来都行，`no[u] += max(no[v], yes[v])`；u 来，孩子一律不能来，`yes[u] += no[v]`。初值 `no[u] = 0, yes[u] = nums[u]`。
4. 建图用**链式前向星**（讲解 059 的内容）：`head[]` 存第一条边，`next[]` 串兄弟边，`to[]` 存终点。输入给的是 `low high`（下属、上司），所以要 `addEdge(high, low)`，并把 `boss[low] = false`。
5. 找根：`boss[i]` 仍为 true 的那个点就是校长（没有上司的人）。从根跑一次 `f`，答案 `max(no[h], yes[h])`。
6. 多组数据：每组都要重新 `build(n)`——`boss` 全部置 true、`head` 全部置 0、`cnt` 置 1。少重置一个数组就是 WA。

**状态定义**：`yes[u] / no[u]` 如上。

**转移**：`no[u] = Σ max(no[v], yes[v])`，`yes[u] = nums[u] + Σ no[v]`。

**边界与易错**：
- 输入顺序是「下属 上司」，边要反着加。
- 快乐值可以为负；全负时答案是 0（一个人都不请），这由 `no[u]=0` 的初值自然保证。
- 多组数据必须清 `boss`、`head`、`cnt`；`nums/no/yes` 会被覆盖，不用清。
- C++ 里成员数组叫 `next` 是合法的（会遮蔽 `std::next`），但成员函数里就别再写 `std::next` 了。

**自测**：洛谷 P1352 样例（7 个点、快乐值全 1、边 `1 3` / `2 3` / `6 4` / `7 4` / `4 5` / `3 5`）输出 `5`；同一份输入连读两组，输出两行 `5`。本次已运行，多组重置正确。

**复杂度**：O(n) 时间（每条边一次），空间 O(n)。

---

<span id="problem-code06_binarytreecameras"></span>

## 六、Code06：监控二叉树（LeetCode 968）

**题目**：摄像头能覆盖父、自身、直接孩子，求覆盖所有节点的最少摄像头数。

**关键观察**（按原作者代码顺序）：

1. 递归的前提假设写在原注释里，很关键：**假设 x 上方一定有父亲**。在这个假设下，以 x 为头的子树要全被覆盖且用最少摄像头，x 只有三种状态：
   - `0`：x 无覆盖（x 下方都已被覆盖，等父亲来盖它）；
   - `1`：x 已被覆盖，且 x 上没摄像头（是被孩子盖的）；
   - `2`：x 已被覆盖，且 x 上有摄像头。
2. 空节点返回 `1`：空节点当作「已被覆盖、且不需要我放相机」，这样叶子节点的两个孩子都是 1，叶子就会返回 0（等父亲盖），不会在叶子下面瞎放相机。
3. 整合（贪心）：
   - 只要有一个孩子是 0（孩子没被盖），x **必须**放相机，`ans++`，返回 2——因为孩子的父亲只有 x，错过就再也盖不到了；
   - 两个孩子都是 1（都被盖了，但都不是相机盖的），x 现在没人盖，返回 0，把希望留给父亲；
   - 其余情况（至少一个孩子是 2），x 已经被孩子的相机盖住，返回 1。
4. 主函数：`f(root)` 若返回 0，说明根没人盖（根没有父亲），再补一个相机 `ans++`。

**状态定义**：返回值 0/1/2 如上；`ans` 是过程中放置的相机总数。

**转移**：见第 3 步，三个分支覆盖了全部组合。

**边界与易错**：
- 空节点返回 1 而不是 0，否则每个叶子下面都会被逼着放相机。
- 判断顺序不能反：先看孩子有没有 0（必须放），再看是不是两个 1（返回 0），最后才是返回 1。
- 根节点返回 0 时要补一个，这是「假设上方有父亲」在根上的唯一例外。
- 原方法是**实例方法**（`ans` 是实例字段），C++ 里保留成非静态成员函数，`ans` 用 `inline static`，每次调用先清零。

**自测**：demo main 跑「根 + 两个叶子」的三点树（输入 `3` / `0 2 3` / `0 0 0` / `0 0 0`），输出 `1`（根放一个相机即可）；单点树输出 `1`。本次已运行。

**复杂度**：O(n) 时间，O(h) 栈空间。

---

<span id="problem-code07_pathsumiii"></span>

## 七、Code07：路径总和 III（LeetCode 437）

**题目**：统计节点值之和等于 `targetSum` 的路径条数，路径必须向下，起点终点任意。

**关键观察**（按原作者代码顺序）：

1. 暴力是「每个点当起点往下走」，O(n²)；正解是把「根到当前点的前缀和」搬进来：设 `sum` 是根一路加到 x 的和，那么以 x 结尾、和为 target 的路径，起点就是那个前缀和等于 `sum - target` 的祖先。
2. 所以用一个哈希表 `presum` 记「当前递归栈上出现过的前缀和 → 次数」。进入 x 时：`sum += x.val`；`ans += presum[sum - target]`；`presum[sum]++`；递归左右；退出时 `presum[sum]--`（回溯，保证表里只有当前这条根到 x 的链）。
3. 初值 `presum[0] = 1`：这样「从根开始的路径」也能被统计到——根的前缀和本身就是 `sum`，`sum - target = 0` 时正好命中。
4. `sum` 用 `long`（C++ 里 `long long`）：节点值可正可负，路径和可能超出 int；`target` 也可能是负数，所以不能滑窗。

**状态定义**：`sum` = 根到当前节点的前缀和；`presum[k]` = 当前栈上前缀和等于 k 的节点个数；`ans` = 全局计数。

**转移**：`ans += presum.count(sum - target) ? presum[sum-target] : 0`；`presum[sum]++`；递归；`presum[sum]--`。

**边界与易错**：
- 退出时必须把 `presum[sum]` 减回去，否则兄弟子树会看到不属于自己的祖先前缀和。
- 节点值可以为负，`presum` 的键必须允许负数，不能用数组下标。
- `target` 为 0 时，`sum - 0 = sum` 会统计「长度为 0 的路径」吗？不会——因为先查表再把自己加进去，查的时候 `sum` 还没入表（除非有祖先前缀和相同，那才是真正合法的非空路径）。
- 用 `unordered_map<long long,int>`；`getOrDefault` 用 `count` 判断，别直接 `[]` 访问（会插入 0 键，虽然结果不错但会污染表）。

**自测**：LeetCode 437 样例 `[10,5,-3,3,2,null,11,3,-2,null,1]`、`targetSum = 8`（输入 `11 8` + 11 行节点），输出 `3`。本次已运行，与官方样例一致。

**复杂度**：O(n) 时间（哈希表均摊 O(1)），O(n) 空间。

---

## C++ 移植要点

- **哨兵**：Java 的 `Long.MIN_VALUE / Long.MAX_VALUE` 对应 `LLONG_MIN / LLONG_MAX`；`Integer.MIN_VALUE / MAX_VALUE` 对应 `INT_MIN / INT_MAX`。用哪个取决于原注释里对数据范围的论证，不要一律上 long long。
- **TreeNode 归属**：原 Java 每题都有一个 `public static class TreeNode`（注释「不要提交这个类」）。C++ 里放进各自 `struct` 内部，`tests.cpp` 同时 include 八个文件也不会冲突；单独提交 LeetCode 时把 `struct` 改名 `Solution`、用平台给的 `TreeNode` 即可。
- **`Info` 结构**：Java 的 `new Info(a,b,c,d)` 改成构造函数初始化列表，字段名、顺序保持原样。
- **哈希表**：`HashMap<Long,Integer>` → `unordered_map<long long,int>`；`getOrDefault(k,0)` → `count(k) ? m[k] : 0`；`put(k, get(k)-1)` → `m[k] = m[k] - 1`（保留 0 值条目，和 Java 行为一致）。
- **链式前向星**：`head/next/to/cnt` 用 `inline static` 数组；`Arrays.fill(a, 1, n+1, v)` → `fill(a+1, a+n+1, v)`。
- **输入输出**：`StreamTokenizer` / `BufferedReader` → `cin` + `ios::sync_with_stdio(false)`；多组数据的 `while (in.nextToken() != TT_EOF)` → `while (cin >> n)`。Code05 的输入输出量最大，这样写足够快。
- **递归深度**：递归深度等于树高。本集测试里最长的链是 1 万点，在 w64devkit 默认栈下能过；如果遇到 4×10^4 的单链且栈较小，需要 `-Wl,--stack,16777216` 或改成显式栈迭代——这是 C++ 相对 Java 唯一需要留心的地方。
- **`#ifndef NO_MAIN`**：所有 `main` 都包起来，`tests.cpp` 里 `#define NO_MAIN` 后 include，既能单文件编译自测，又能整体对拍。
- **`max`/`min` 命名**：原代码里有局部变量 `max`、`min`，C++ 中只要调用时写 `std::max` / `std::min` 就不会被局部名影响；`Info` 的字段名保持 `max/min` 不变。

<details>
<summary>编译、自测与验证记录</summary>


[tests.cpp](../cpp/class078/tests.cpp) 用固定种子（78078）跑，实际执行的检查：

1. **Code01**：400 棵随机树（节点值 -8..8）与「枚举每个节点、中序判 BST、取最大 size」的暴力对拍；120 棵随机 BST 形状的树答案必须等于节点数；1 万点升序右斜链 / 降序左斜链答案 10000；5000 点全等值链答案 1；牛客版另跑 200 棵随机树 + 1 万点链，并用样例输入手测 `main`（`3 2 / 2 1 3 / ...` → 3）。
2. **Code02**：400 棵随机树与暴力（枚举子树求和）对拍；120 棵 BST 形状树与「整棵树求和」对拍；1 万点升序链答案 `10000×10001/2`；14 层满树全 1 答案 1；单点负值答案 0（空树更大）。
3. **Code03**：400 棵随机树与「全点对距离（爬父亲求 LCA）」暴力对拍；1 万点链答案 9999；12 层满树答案 22。
4. **Code04**：300 棵 ≤5 点的小树用 **BFS 枚举所有硬币分布**求精确最少步数（状态数 ≤ C(9,4)=126），与递归解对拍；60 棵 ≤200 点的树与「迭代后序 + 显式父指针」的独立实现交叉验证；100 点链、100 枚硬币全在根上时答案 4950。
5. **Code05**：300 组 ≤12 点随机树与 2^n 枚举子集对拍；全负树内部值检查（`no=0, yes=-5`）与答案 0；6000 点单链全 1 答案 3000；6000 点菊花全 1 答案 5999；洛谷样例输出 5。
6. **Code06**：300 棵 ≤15 点树与 2^n 枚举摄像头集合对拍；300 棵 ≤300 点树与**独立的三状态树形 DP**（`d0/d1/d2`，与贪心完全不同的写法）对拍；满二叉树 1..4 层用枚举、5..10 层用 DP；1000 点链答案 334（= ⌈1000/3⌉，路径最小支配数）。
7. **Code07**：400 棵随机树（值 -4..4、target -5..5）与「每个起点向下累加」的暴力对拍；1000 点全 1 链在 target=1/1000/0/1001 下分别为 1000/1/0/0；1023 点满树 target=3 与暴力一致。
8. **编译**：8 个 cpp 逐个 `g++ -std=c++17 -O2 -Wall` 编译，0 error、0 warning；`tests.cpp` 同样编译并运行，输出 `all pass`。

</details>

## 本集小结

七个题共用一套骨架，区别只在 `Info` 里装什么：

| 题目 | Info 里装的信息 | 关键一步 |
| --- | --- | --- |
| 最大 BST 子树 | max、min、isBst、size | 用「左max / 右min」判 BST，空树用 ±∞ 哨兵 |
| 最大键值和 BST | max、min、sum、isBst、maxSum | maxSum 先取左右最大，isBst 时再用 sum 更新 |
| 直径 | diameter、height | 三者取 max：左直径、右直径、左高+右高 |
| 分配硬币 | cnt、sum、move | 每条子边贡献 abs(cnt − sum) |
| 没有上司的舞会 | yes、no（两个数组） | 不来 → 孩子随意；来 → 孩子必不来 |
| 监控二叉树 | 返回值 0/1/2 | 有孩子为 0 就必须放相机；根返回 0 再补一个 |
| 路径总和 III | 前缀和哈希表 + 回溯 | 以 x 结尾的条数 = `presum[sum-target]` |

一句话：**树型 dp 的难点从来不是递归，而是「信息够不够」和「边界（空节点/根节点）怎么定义」**。把这两个想清楚，代码就是一次后序遍历。