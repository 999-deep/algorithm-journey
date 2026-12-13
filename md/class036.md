# 036【必备】二叉树高频题目-上-不含树型dp

> 视频：[算法讲解036（B站 · 左程云）](https://www.bilibili.com/video/BV1Rp4y1g7ys)

> **适用范围**：A · 考研机试 / 蓝桥 B 组省赛 — 语言、链表、栈队列、二叉树、排序、位运算、递归、前缀和一类的基础课，机试和蓝桥 B 组都直接考

**本集解决什么**

二叉树高频题的上半场，全是**不碰树型 dp** 的题：层序、锯齿层序、最大特殊宽度、最大/最小深度、两种序列化、先序+中序建树、完全二叉树判定、完全二叉树节点个数。

真正要带走的东西只有三样：**一次处理一层的 BFS 模板**、**递归带区间参数**、**用完全二叉树的编号/高度性质把 O(n) 压到 O(log²n)**。

**先学什么**

PPT 原话：

> 讲解013-队列用数组实现、讲解017~018-二叉树入门内容

对应到课程：[013 队列和栈-链表、数组实现](../notes/class013.html)、[017 二叉树及其三种序的递归实现](../notes/class017.html)、[018 二叉树遍历的非递归实现和复杂度分析](../notes/class018.html)。

PPT 的「特别说明」也一并记下：这一期和下一期都不含树型 dp；树型 dp 放在【必备】动态规划章节，换根 dp 和 AVL 的左旋右旋放在【扩展】。所以这一集看到「递归」别往 dp 上想，就是纯遍历。

## 题目目录

- [Code01：二叉树的层序遍历](#p1)
- [Code02：二叉树的锯齿形层序遍历](#p2)
- [Code03：二叉树的最大特殊宽度（两版）](#p3)
- [Code04：二叉树的最大、最小深度](#p4)
- [Code05：先序序列化与反序列化](#p5)
- [Code06：按层序列化与反序列化](#p6)
- [Code07：先序与中序构造二叉树](#p7)
- [Code08：验证完全二叉树](#p8)
- [Code09：完全二叉树的节点个数](#p9)

**文件**

| 题号 | C++ 文件 | 对应 OJ |
| --- | --- | --- |
| Code01 | [Code01_LevelOrderTraversal.cpp](../cpp/class036/Code01_LevelOrderTraversal.cpp) | LeetCode 102 |
| Code02 | [Code02_ZigzagLevelOrderTraversal.cpp](../cpp/class036/Code02_ZigzagLevelOrderTraversal.cpp) | LeetCode 103 |
| Code03 | [Code03_WidthOfBinaryTree1.cpp](../cpp/class036/Code03_WidthOfBinaryTree1.cpp)、[Code03_WidthOfBinaryTree2.cpp](../cpp/class036/Code03_WidthOfBinaryTree2.cpp) | LeetCode 662 |
| Code04 | [Code04_DepthOfBinaryTree.cpp](../cpp/class036/Code04_DepthOfBinaryTree.cpp) | LeetCode 104 / 111 |
| Code05 | [Code05_PreorderSerializeAndDeserialize.cpp](../cpp/class036/Code05_PreorderSerializeAndDeserialize.cpp) | LeetCode 297 |
| Code06 | [Code06_LevelorderSerializeAndDeserialize.cpp](../cpp/class036/Code06_LevelorderSerializeAndDeserialize.cpp) | LeetCode 297 |
| Code07 | [Code07_PreorderInorderBuildBinaryTree.cpp](../cpp/class036/Code07_PreorderInorderBuildBinaryTree.cpp) | LeetCode 105 |
| Code08 | [Code08_CompletenessOfBinaryTree.cpp](../cpp/class036/Code08_CompletenessOfBinaryTree.cpp) | LeetCode 958 |
| Code09 | [Code09_CountCompleteTreeNodes.cpp](../cpp/class036/Code09_CountCompleteTreeNodes.cpp) | LeetCode 222 |

全部是 LeetCode 接口题，原 Java 没有读输入的 `main`，每个 cpp 的 `main` 只是自测样例。提交时把最外层结构体改成 `Solution`，方法名按题面改。

---

## 一、Code01：二叉树的层序遍历 {#p1}

**关键观察**

按层收集，靠 BFS。但「普通 BFS」和「一次处理一层」是两种写法：前者给每个节点额外记层号，后者在每轮循环开始时数一下队列里还剩多少个，这一批就是同一层。

**状态与不变量**

- 数组队列 `queue[MAXN]` + 双指针 `l`（队头，下一个出队）、`r`（队尾，下一个空位），队列内容恒为区间 `[l, r)`。
- `levelOrder2` 每轮开头 `size = r - l`，此时队列里**恰好是当前一整层**；循环弹 `size` 个，弹完队列里恰好是下一整层。

**关键一步**

```cpp
while (l < r) {
    int size = r - l;              // 当前层节点数，先固定住
    vector<int> list;
    for (int i = 0; i < size; i++) {
        TreeNode *cur = queue[l++];
        list.push_back(cur->val);
        if (cur->left) queue[r++] = cur->left;
        if (cur->right) queue[r++] = cur->right;
    }
    ans.push_back(list);
}
```

`size` 必须在 for 之前取，循环中 `r` 会变大，拿 `r - l` 当条件就变成「一直处理到队列空」。

**边界与易错**

- 空树返回空 `vector`，不要返回 `{{}}`。
- 固定数组容量 `MAXN = 2001`，对应节点数 ≤ 2000；题目数据更大要改这个值。
- 类里有个同名数组成员 `queue`，`levelOrder1` 里要用 `std::queue` 必须写全名，否则被成员名遮蔽。
- `levelOrder1` 的 `unordered_map<TreeNode*, int>` 用节点指针当 key，节点生命周期内有效；只适合当理解版，不推荐提交。

**自测**

本次跑了 LeetCode 示例 `[3,9,20,null,null,15,7]`，层序输出三行 `3 / 9 20 / 15 7`；随机 300 轮与「先序 DFS 按深度收集」对拍，另测空树、单节点、2000 节点右链、1023 节点满树，`Code01 ok`。

**复杂度**

时间 O(n)；空间 O(宽)，队列最坏 O(n)。

---

## 二、Code02：二叉树的锯齿形层序遍历 {#p2}

**关键观察**

层序结果不变，只是偶数层正着收集、奇数层倒着收集。既然队列里当前层就是连续区间 `[l, r-1]`，倒着收集只要从 `r-1` 往 `l` 走，**不要真的反转数组**。

**状态与不变量**

- 与 Code01 相同的数组队列和 `[l, r)` 区间。
- `reverse` 布尔量：`false` 表示这一层从左到右，`true` 表示从右到左；每层结束翻转。
- 不变量：收集阶段只读 `[l, r)`，不移动 `l`；扩展阶段才 `l++` 并把孩子放到 `r`。

**关键一步**

```cpp
for (int i = reverse ? r - 1 : l, j = reverse ? -1 : 1, k = 0; k < size; i += j, k++) {
    list.push_back(queue[i]->val);
}
for (int i = 0; i < size; i++) {
    TreeNode *cur = queue[l++];
    if (cur->left) queue[r++] = cur->left;
    if (cur->right) queue[r++] = cur->right;
}
reverse = !reverse;
```

两个循环分开：先按方向读完整层，再统一扩展。合在一起写，`r` 一变，倒序读的边界就乱了。

**边界与易错**

- 空树返回空。
- 倒序读的下标是 `r-1 ... l`，不是 `r ... l`（`r` 是空位）。
- 每层收集和扩展各做 `size` 次，别用 `l < r` 当循环条件。
- 固定数组 `MAXN = 2001`，与 Code01 同样的容量限制。

**自测**

本次跑了同一棵 `[3,9,20,null,null,15,7]`，输出 `3 / 20 9 / 15 7`；随机 300 轮与「层序后按层反转」对拍，另测 1023 满树第 2、3 层的方向，`Code02 ok`。

**复杂度**

时间 O(n)；空间 O(宽)。

---

## 三、Code03：二叉树的最大特殊宽度（两版） {#p3}

**关键观察**

「特殊宽度」把空节点也算进位置：按完全二叉树的编号，根为 1，左孩子 `2i`、右孩子 `2i+1`。每一层的宽度 = 该层**最右编号 − 最左编号 + 1**。BFS 时把编号和节点一起入队即可。

**状态与不变量**

- `nq[]` 存节点指针，`iq[]` 存对应的堆式编号，`l/r` 是队列区间。
- 不变量：进入 `while` 时 `[l, r)` 恰好是同一层，且按从左到右排列；`nq[r-1]` 是该层最右节点，`nq[l]` 是最左。
- 编号类型：Java 版用 `long`，C++ 对照版用 `unsigned long long`；链状树下编号按 2 的深度次方增长。

**关键一步**

```cpp
while (l < r) {
    int size = r - l;
    ans = max(ans, (int)(iq[r - 1] - iq[l] + 1));   // 先算这一层宽度
    for (int i = 0; i < size; i++) {
        TreeNode *node = nq[l];
        long long id = iq[l++];
        if (node->left)  { nq[r] = node->left;  iq[r++] = id * 2; }
        if (node->right) { nq[r] = node->right; iq[r++] = id * 2 + 1; }
    }
}
```

宽度必须在扩展**之前**算，扩展后 `r` 已经指向下一层，`iq[r-1]` 就不是本层最右了。

**边界与易错**

- 空树：Java 原版直接解引用 `root` 会崩，C++ 两版都补了 `root == nullptr` 返回 0。
- 单节点宽度是 1，`ans` 初值取 1。
- 深链编号指数增长：60 层右链编号到 `2^60` 量级，`long long` 还装得下；再深会有符号溢出（UB），C++ 版用 `ULL` 回绕后差值仍按无符号算，但别依赖这个。
- 固定数组 `MAXN = 3001`，节点数更多要改。
- 差值 `iq[r-1] - iq[l] + 1` 可能超过 `int`，最后才转 `int`；题目保证答案在 `int` 内。

**自测**

本次两版跑同一棵 `[1,3,2,5,3,null,9]` 都输出 `4`；随机 400 轮与「`__int128` 编号逐层取极值」的独立暴力对拍，另测 60 节点右链（宽度 1）、1023 满树（宽度 512），两版都 `Code03 ok`。

**复杂度**

时间 O(n)；空间 O(宽)。

---

## 四、Code04：二叉树的最大、最小深度 {#p4}

**关键观察**

最大深度是「根到最远叶子」，直接 `1 + max(左, 右)`。最小深度是「根到最近**叶子**」，不能简单取 `1 + min(左, 右)`：只有一个孩子时，空的那边不是叶子，会把答案错算成 1。

**状态与不变量**

- `maxDepth(root)`：空树 0，否则 `1 + max(maxDepth(left), maxDepth(right))`。
- `minDepth(root)`：空树 0；叶子返回 1；非叶子只递归**存在**的孩子，不存在的方向保持 `INT_MAX`，最后 `min + 1`。

**关键一步**

```cpp
int ldeep = INT_MAX, rdeep = INT_MAX;
if (root->left)  ldeep = minDepth(root->left);
if (root->right) rdeep = minDepth(root->right);
return min(ldeep, rdeep) + 1;
```

用 `INT_MAX` 当「这个方向没有孩子」的哨兵，`min` 自然忽略它。

**边界与易错**

- 空树最小深度是 0，不是 1。
- 单节点是叶子，返回 1。
- 只有右孩子的树，最小深度是 2；写成 `1 + min(0, ...)` 会得到 1。
- 深链递归深度 = 树高，2000 层没问题；再深要防爆栈（Java 会 `StackOverflowError`）。
- `minDepth` 在原 Java 里是实例方法，C++ 也保留为非静态成员，调用要先建对象。

**自测**

本次跑了 `[3,9,20,null,null,15,7]`，最大深度 `3`、最小深度 `2`；随机 400 轮与暴力对拍，另测空树、单节点、只有右孩子、2000 节点右链（最大深度 2000），`Code04 ok`。

**复杂度**

时间 O(n)；空间 O(h)，递归栈。

---

## 五、Code05：先序序列化与反序列化 {#p5}

**关键观察**

序列化要能唯一还原，就必须把**空位置**也写出来。先序写成 `值,`、空写 `#,`，反序列化按同样的先序递归消费：读一个 token，是 `#` 返回空，否则建节点，再递归左、右。

中序遍历**不行**：下面两棵补空后的中序都是 `{#,1,#,2,#}`，无法区分。

```text
  2        1
 /          \
1            2
```

**状态与不变量**

- 序列化字符串里，每个节点/空位后都跟一个逗号；空树是 `#,`。
- 反序列化用队列（或下标指针）按先序消费；递归函数 `g()` 每调用一次消费一个 token。
- 不变量：`g()` 返回时，队列里剩下的 token 恰好是「当前子树之后」的部分。

**关键一步**

```cpp
void f(TreeNode *root, string &builder) {
    if (!root) { builder.append("#,"); return; }
    builder.append(to_string(root->val) + ",");
    f(root->left, builder);
    f(root->right, builder);
}

TreeNode *g(queue<string> &vals) {
    string cur = vals.front(); vals.pop();
    if (cur == "#") return nullptr;
    TreeNode *head = new TreeNode(stoi(cur));
    head->left = g(vals);
    head->right = g(vals);
    return head;
}
```

**边界与易错**

- 空树序列化是 `#,`，反序列化 `#,` 得空树；别把空串当空树。
- 负数、0 都要能解析，`stoi` 支持负号；手写解析时要单独处理 `-`。
- C++ 的 `split` 要模拟 Java `String.split(",")` 丢掉末尾空串的语义，否则最后一个 `#` 后会多一个空 token。
- 递归深度 = 树高，300 节点链没问题；更深的链要防爆栈。
- LeetCode 不允许用外部成员变量传下标，所以 Java 版用队列；C++ 版同样用 `queue<string>`。

**自测**

本次跑了 `[1,2,3,null,null,4,5]`，序列化为 `1,2,#,#,3,4,#,#,5,#,#,`，反序列化再序列化结果一致；随机 300 轮往返比对结构，另测空树、负数、300 节点链，`Code05 ok`。

**复杂度**

时间 O(n)；空间 O(n)（字符串 + 递归栈）。

---

## 六、Code06：按层序列化与反序列化 {#p6}

**关键观察**

按层写：根先写，然后 BFS，每弹出一个节点就写它的**左右两个孩子各一个 token**，空写 `#`。这样每个非空节点在序列里都恰好贡献两个子位置，反序列化按同样顺序每弹一个节点消费两个 token 即可。

**状态与不变量**

- 序列化：`builder` 先放根值，`que` 放已写值但还没写孩子的节点。
- 反序列化：`nodes` 是 token 数组，`index` 指向下一个未消费 token；`que` 放已建好、还没配孩子的节点。
- 不变量：队列里每个节点在序列中都已经有值，且它的两个孩子 token 还没被消费。

**关键一步**

```cpp
TreeNode *cur = que.front(); que.pop();
cur->left  = generate(nodes[index++]);
cur->right = generate(nodes[index++]);
if (cur->left)  que.push(cur->left);
if (cur->right) que.push(cur->right);
```

**边界与易错**

- 空树序列化是空串（不是 `#,`），反序列化空串返回空；两题的约定不同，别和 Code05 混。
- 最后一层的空孩子也会被写进序列，所以 token 数约 `2n+1`，空间 O(n)。
- 反序列化时 `index` 不能越界：合法输入的最后两个 token 一定是 `#,#`，但自己造数据要保证。
- 300 节点右链会写很多 `#`，字符串长度仍是 O(n)。
- 同样用固定 `queue` 时要注意容量。

**自测**

本次跑了 `[1,2,3,null,null,4,5]`，序列化为 `1,2,3,#,#,4,5,#,#,#,#,`，往返再序列化一致；随机 300 轮结构比对，另测空串、负数、300 节点链，`Code06 ok`。

**复杂度**

时间 O(n)；空间 O(n)。

---

## 七、Code07：先序与中序构造二叉树 {#p7}

**关键观察**

先序的第一个元素是根；在中序里找到这个根的位置 `k`，`k` 左边是左子树的中序、右边是右子树的中序。左子树的节点数 = `k - l2`，于是先序里也能切出左右两段。用哈希表把「值 → 中序下标」预处理成 O(1)。

**状态与不变量**

- `map: 值 -> 中序下标`，题目保证值互不相同。
- 递归参数：先序区间 `[l1, r1]`、中序区间 `[l2, r2]`，两个区间长度相等。
- 不变量：`pre[l1]` 就是当前子树的根；`in[k] == pre[l1]`；左子树大小 = `k - l2`。

**关键一步**

```cpp
int k = map[pre[l1]];
head->left  = f(pre, l1 + 1,            l1 + k - l2, in, l2,     k - 1, map);
head->right = f(pre, l1 + k - l2 + 1,   r1,          in, k + 1, r2,    map);
```

先序左段的右端是 `l1 + (k - l2)`，因为左子树一共 `k - l2` 个节点；右段起点再 +1。

**边界与易错**

- 空序列返回空树；两个数组长度不一致返回空（题目保证一致，但自己写要防）。
- `l1 == r1` 时只剩一个节点，直接返回，不再查 map（其实查了也对，但省一次）。
- 值必须互不相同，否则 `map` 只能存一个下标，切分就错。
- 递归深度 = 树高，200 节点左链深度 200 没问题；极端深链要防爆栈。
- C++ 用 `unordered_map<int,int>`；`map[pre[l1]]` 在 key 一定存在时可用，但严格写法用 `find`。

**自测**

本次跑了 `pre = [3,9,20,15,7]`、`in = [9,3,15,20,7]`，输出根和左右孩子 `3 9 20`；随机 300 轮「建随机树 → 取先序/中序 → 重建 → 比结构和序列」，另测空输入、长度不一致、200 节点左链，`Code07 ok`。

**复杂度**

时间 O(n)；空间 O(n)（哈希表 + 递归栈）。

---

## 八、Code08：验证完全二叉树 {#p8}

**关键观察**

完全二叉树 = 除最后一层外全满，最后一层节点全部靠左连续。BFS 时只需要盯两件事：

1. 任何节点**有右孩子却没有左孩子** → 直接 false；
2. 一旦遇到「孩子不双全」的节点，它后面出现的所有节点都必须是叶子。

**状态与不变量**

- 数组队列 + `l/r`。
- `leaf`：是否已经遇到过孩子不双全的节点。
- 不变量：`leaf == true` 之后，队列里再弹出的节点不能有任何孩子。

**关键一步**

```cpp
if ((h->left == nullptr && h->right != nullptr) ||
    (leaf && (h->left != nullptr || h->right != nullptr))) {
    return false;
}
if (h->left)  queue[r++] = h->left;
if (h->right) queue[r++] = h->right;
if (h->left == nullptr || h->right == nullptr) leaf = true;
```

注意 `leaf` 要在处理完当前节点的孩子之后再置位：当前节点自己「不双全」是合法的，它的孩子才必须全空。

**边界与易错**

- 空树算完全二叉树，返回 true。
- `leaf` 置位时机：如果先置位再判断当前节点，当前节点有左孩子也会被误杀。
- 固定数组 `MAXN = 101`，对应题目节点数 ≤ 100；节点更多要改，否则越界。
- 「有左无右」是合法的（最后一层靠左），只有「有右无左」才非法。

**自测**

本次跑了 6 节点完全树，输出 `true`；随机 400 轮与「堆式编号：节点数 == 最大编号」的暴力对拍，另测空树、100/63 节点完全树、有右无左、左侧缺洞、叶子层右凸，`Code08 ok`。

**复杂度**

时间 O(n)；空间 O(宽)。

---

## 九、Code09：完全二叉树的节点个数 {#p9}

**关键观察**

普通数节点是 O(n)。利用完全二叉树：设整棵树高度为 `h`（从根往下最左路径的层数），看**右子树的最左节点**扎到第几层：

- 扎到 `h`：说明左子树是满的（高度 `h - level`），右子树不满，答案 = 左满 + 根 + 递归右；
- 没扎到 `h`：说明右子树是满的（高度 `h - level - 1`），左子树不满，答案 = 右满 + 根 + 递归左。

**状态与不变量**

- `h` 是**整棵树**的高度，全程不变；`level` 是当前节点所在层（根为 1）。
- `mostLeft(cur, level)` 从 `cur` 一路向左，返回能扎到的最深层号。
- 不变量：`cur` 这棵子树一定是完全二叉树；`level == h` 时它是叶子。

**关键一步**

```cpp
if (level == h) return 1;
if (mostLeft(cur->right, level + 1) == h) {
    return (1 << (h - level)) + f(cur->right, level + 1, h);
} else {
    return (1 << (h - level - 1)) + f(cur->left, level + 1, h);
}
```

`1 << (h - level)` 是「根 + 满的左子树」的节点数：左子树高度 `h-level`，满节点数 `2^(h-level)-1`，再加根。

**边界与易错**

- `level == h` 必须直接返回 1，否则会去访问空孩子的 `mostLeft`。
- 空树返回 0。
- `1 << k` 用 `int`，`k` 不能超过 30；题目节点数在 `int` 范围内，安全。
- 递归只往一边走，深度 O(log n)，不会爆栈。
- `mostLeft` 每次 O(log n)，一共 O(log n) 层，总时间 O(log²n)。

**自测**

本次跑了 6 节点完全树，输出 `6`；随机 400 轮按堆式编号构造完全树并与暴力节点数对拍，另测 65535（2¹⁶−1 满树）、100000 节点完全树、单节点，`Code09 ok`。

**复杂度**

时间 O(log²n)；空间 O(log n)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java | C++ |
| --- | --- | --- |
| 空节点 | `null` | `nullptr`，结构体指针不会自动置空，构造函数要初始化 |
| 固定队列 | `TreeNode[] queue = new TreeNode[MAXN]` | `inline static TreeNode *queue[MAXN]`，C++17 才允许类内 inline 定义 |
| 字符串拼接 | `StringBuilder` | `std::string`，大量拼接注意预留容量 |
| 拆分 | `String.split(",")` 丢末尾空串 | 手写 `split` 要模拟同样语义 |
| 字符串转数字 | `Integer.valueOf` | `std::stoi`，负数也能解析 |
| 递归深度 | 太深抛 `StackOverflowError` | 直接爆栈崩溃，深链要加 `-Wl,--stack,...` 或改迭代 |
| 长整型 | `long` 有符号 | 可用 `long long` / `unsigned long long`，溢出行为不同 |
| 提交形态 | 顶层 `class Solution` | 顶层 `class Solution`，嵌套的 `TreeNode` 不要重复提交 |
| 哈希表 | `HashMap` 允许 null 键值 | `unordered_map` 不允许，查找用 `find` |
| 移位 | `1 << k` 是 int | 同样 int，k 过大是 UB |

---

<details>
<summary>编译、自测与验证记录（点开）</summary>

编译环境：`../toolchain/w64devkit/bin/g++.exe`，`-std=c++17 -O2 -Wall`，`TMP=tmpdir/tmp`。本集没有超大数组，未额外加 `-Wl,--stack`。

```text
$ for f in cpp/class036/*.cpp; do g++ -std=c++17 -O2 -Wall "$f" -o "tmpdir/c036_$(basename "$f" .cpp).exe"; done
=== Code01_LevelOrderTraversal.cpp              exit=0
=== Code02_ZigzagLevelOrderTraversal.cpp       exit=0
=== Code03_WidthOfBinaryTree1.cpp              exit=0
=== Code03_WidthOfBinaryTree2.cpp              exit=0
=== Code04_DepthOfBinaryTree.cpp               exit=0
=== Code05_PreorderSerializeAndDeserialize.cpp exit=0
=== Code06_LevelorderSerializeAndDeserialize.cpp exit=0
=== Code07_PreorderInorderBuildBinaryTree.cpp  exit=0
=== Code08_CompletenessOfBinaryTree.cpp        exit=0
=== Code09_CountCompleteTreeNodes.cpp          exit=0
=== tests.cpp                                  exit=0
```

无 warning 输出。

各 demo 的本次真实输出（同一棵 `[3,9,20,null,null,15,7]` 或题面示例）：

```text
# Code01
3
9 20
15 7

# Code02
3
20 9
15 7

# Code03_1 / Code03_2
4
4

# Code04
3
2

# Code05（序列化 + 反序列化后再序列化）
1,2,#,#,3,4,#,#,5,#,#,
1,2,#,#,3,4,#,#,5,#,#,

# Code06
1,2,3,#,#,4,5,#,#,#,#,
1,2,3,#,#,4,5,#,#,#,#,

# Code07
3 9 20

# Code08
true

# Code09
6
```

`tests.cpp` 用 `#define NO_MAIN` 把 10 个实现全部 include，固定种子 `mt19937 rng(20261211)`，逐题对拍：

```text
Code01 ok
Code02 ok
Code03 ok
Code04 ok
Code05 ok
Code06 ok
Code07 ok
Code08 ok
Code09 ok
all pass
exit=0
```

覆盖范围：

- Code01 / Code02：各 300 轮随机树（n ≤ 60）与 DFS 收集对拍；空树、单节点、2000 节点右链（固定数组容量边界）、1023 节点满树。
- Code03：400 轮随机树（n ≤ 40）与 `__int128` 编号暴力对拍，两版都测；样例宽度 4、60 节点右链宽度 1、满树宽度 512。
- Code04：400 轮随机树与暴力最大/最小深度对拍；空树、单节点、只有右孩子、2000 节点右链。
- Code05 / Code06：各 300 轮随机树往返比对结构，再比对「反序列化后重新序列化」的字符串；空树/空串、负数、300 节点链。
- Code07：300 轮随机树取先序+中序后重建，比对结构与两序；空输入、长度不一致、200 节点左链。
- Code08：400 轮随机树（n ≤ 100）与「堆式编号 节点数==最大编号」暴力对拍；100/63/6 节点完全树、有右无左、左侧缺洞、叶子层右凸。
- Code09：400 轮按堆式编号构造完全树并与暴力节点数对拍；65535 满树、100000 节点完全树、单节点。

待核实：

- Code03 的 C++ 对照版在原 Java 文件里是整段注释，注释版没有空树判断；本仓库实现补了 `root == nullptr`，与 Java 版行为一致，但和注释原文不完全相同。
- Code01/02 固定数组 `MAXN = 2001`、Code03 `MAXN = 3001`、Code08 `MAXN = 101` 都是按课程数据规模写死的；LeetCode 官方约束下够用，超出要改。
- Code09 的 `1 << k` 在节点数接近 `INT_MAX` 时会溢出，课程/题目范围内安全，未改写成 `1LL << k`。
- 题号（LC 102/103/662/104/111/297/105/958/222）沿用原 Java 注释，未联网复核。

</details>
