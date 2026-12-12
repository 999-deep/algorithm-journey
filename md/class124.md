# 124【扩展】Morris遍历

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树上差分、LCA、Morris 遍历，A 组国赛偏难部分

本集把「二叉树的三种序遍历」从递归 / 栈的 `O(树高)` 额外空间，压到 **`O(1)` 额外空间**，
做法是利用叶子节点本来就空着的 `right` 指针临时指回祖先（课上叫「线索」），遍历完再拆掉。
全套代码在 `cpp/class124/`，五道题各一个 cpp，另有 `tests.cpp` 做对拍与大边界。

前置知识：讲解 017（递归遍历）、讲解 018（非递归遍历）。

## 文件索引

| 题目 | 平台 / 题号 | C++ 文件 | 输入输出 |
| --- | --- | --- | --- |
| Morris 遍历实现先序、中序 | LeetCode 144 / 94 | [Code01_MorrisPreorderInorder.cpp](../cpp/class124/Code01_MorrisPreorderInorder.cpp) | LeetCode 模式，传 `TreeNode*`，返回 `vector<int>` |
| Morris 遍历实现后序 | LeetCode 145 | [Code02_MorrisPostorder.cpp](../cpp/class124/Code02_MorrisPostorder.cpp) | LeetCode 模式，同上 |
| Morris 遍历判断搜索二叉树 | LeetCode 98 | [Code03_MorrisCheckBST.cpp](../cpp/class124/Code03_MorrisCheckBST.cpp) | LeetCode 模式，返回 `bool` |
| Morris 遍历求二叉树最小高度 | LeetCode 111 | [Code04_MorrisMinimumDepth.cpp](../cpp/class124/Code04_MorrisMinimumDepth.cpp) | LeetCode 模式，返回 `int` |
| Morris 遍历求两个节点的最低公共祖先 | LeetCode 236 | [Code05_MorrisLCS.cpp](../cpp/class124/Code05_MorrisLCS.cpp) | LeetCode 模式，返回 `TreeNode*` |
| 对拍 / 边界测试 | — | [tests.cpp](../cpp/class124/tests.cpp) | `#define NO_MAIN` 后 include 全部 cpp |

本集五道题都是 **LeetCode 模式**（原 java 里只有 `static` 方法、没有 `main`），
所以 cpp 里没有 `main`，也不需要 `#ifndef NO_MAIN` 包（无 main 可包）；
编译检查用 `-c`：

```powershell
$env:Path="C:\Users\16581\Desktop\deeoseek\toolchain\w64devkit\bin;"+$env:Path
$env:TEMP="C:\Users\16581\Desktop\deeoseek\toolchain\tmp"; $env:TMP=$env:TEMP
cd "C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class124"
g++ -std=c++17 -O2 -Wall -c Code01_MorrisPreorderInorder.cpp -o Code01.o   # 其余四个同理
g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe "-Wl,--stack,268435456"
.\tests.exe
```

提交 LeetCode 时把 `struct CodeXX_XXX` 改名 `Solution`，方法签名保持原样即可。
`TreeNode` 在原 java 里是每个类的内部类，这里同样做成**嵌套结构体**
（`Code01_MorrisPreorderInorder::TreeNode`），这样 `tests.cpp` 同时 include 五个 cpp 时不会重定义。

---

## 0. Morris 遍历的骨架（本集所有题共用）

课上强调的理解核心只有一句：

> **没有左子树的节点只到达一次，有左子树的节点会到达两次。**

「第几次到达」不用额外空间记，而是用**左子树最右节点（mostRight）的右指针状态**来标记：
右指针为空 = 第一次来；右指针指回 `cur` = 第二次来。

过程（`cur` 从 `head` 出发，`cur == nullptr` 停止）：

1. `mostRight = cur.left`；
2. 若 `cur` 没有左孩子：`cur` 向右移动（这个点只到达这一次）；
3. 若 `cur` 有左孩子，找到 `cur` 左子树的最右节点 `mostRight`：
   - A. `mostRight.right == null`：让 `mostRight.right = cur`，然后 `cur` 向左移动（**第一次到达**）；
   - B. `mostRight.right == cur`：让 `mostRight.right = null`，然后 `cur` 向右移动（**第二次到达**）。

```cpp
while (cur != nullptr) {
    mostRight = cur->left;
    if (mostRight != nullptr) {
        while (mostRight->right != nullptr && mostRight->right != cur) {
            mostRight = mostRight->right;
        }
        if (mostRight->right == nullptr) {   // 第一次到达
            mostRight->right = cur;
            cur = cur->left;
            continue;
        } else {                             // 第二次到达
            mostRight->right = nullptr;
        }
    }
    // 走到这里：cur 没有左树（唯一一次到达），或 cur 是第二次到达
    cur = cur->right;
}
```

**为什么是 `O(n)`**：每个节点的左树右边界被走两遍（找 mostRight 一遍、拆指针时又走一遍），
每条边最多被走常数次，总代价仍然是 `O(n)`；`mostRight`、`cur`、`pre` 都是常数个指针，
额外空间 `O(1)`。

**为什么能还原**：第一次到达时挂上的 `mostRight.right = cur`，一定会在第二次到达同一棵
左子树的右边界处被拆掉；所以遍历结束时树的形状和开始时完全一致。`tests.cpp` 里
每个随机用例都对比了遍历前后的结构签名，专门盯这一点。

**重要提醒（PPT 原文意思）**：递归遍历每个节点能到 **3 次**（进、左子树回来、右子树回来），
所以能收集左右子树信息再整合；Morris 每个节点最多到 **2 次**，信息整合能力弱于递归。
「必须回到一个节点 3 次」的问题用 Morris 做不了，哪些题能做得具体分析——这也是本集
只挑了 5 道题的原因。

---

## 1. Morris 实现先序、中序（LeetCode 144 / 94）

### 题目描述

返回二叉树的先序 / 中序序列，要求额外空间 `O(1)`（递归和显式栈都是 `O(树高)`）。

### 思路推导

先序和中序的差别，只在**在哪个时刻收集 `cur->val`**：

- **先序**：第一次到达 `cur` 就收集。有左树时是「A 分支」那一次；没有左树的节点只有
  一次到达，也在那时收集。
- **中序**：第二次到达 `cur` 时才收集。有左树时是「B 分支」拆完指针之后；没有左树的节点
  同样在唯一一次到达时收集。

代码结构就是把骨架中 `continue` 前后的位置利用起来：

```cpp
// 先序：第一次到达（A 分支）里收集
if (mostRight->right == nullptr) {   // 第一次到达
    ans.push_back(cur->val);
    mostRight->right = cur;
    cur = cur->left;
    continue;
}
...
} else {                             // cur 无左树
    ans.push_back(cur->val);
}
```

```cpp
// 中序：从 A 分支 continue 掉，剩下能走到 ans.push_back 的位置正好是「第二次到达 / 只到一次」
if (mostRight->right == nullptr) {
    mostRight->right = cur;
    cur = cur->left;
    continue;                        // 第一次到达不收集
} else {
    mostRight->right = nullptr;      // 第二次到达，拆指针
}
ans.push_back(cur->val);             // 中序在这里收集
cur = cur->right;
```

### 状态定义

- `cur`：当前到达的节点；
- `mostRight`：`cur` 左子树的最右节点（`cur` 无左树时无意义）；
- `ans`：收集结果的数组；
- 树上被临时改写的是 `mostRight->right`，它编码「cur 是第几次被到达」。

### 转移

- `mostRight.right == null` → 置 `mostRight.right = cur`，`cur = cur.left`（第一次到达，先序此时输出）；
- `mostRight.right == cur` → 置 `mostRight.right = null`，`cur = cur.right`（第二次到达，中序此时输出）；
- `cur.left == null` → 直接输出（先序 / 中序都要），`cur = cur.right`。

### 复杂度

时间 `O(n)`，额外空间 `O(1)`（不计返回数组）。

### 易错点

- 找 mostRight 的循环条件必须是 `mostRight->right != nullptr && mostRight->right != cur`，
  少写后半个条件会在第二次到达时顺着线索绕圈，死循环。
- 先序在「A 分支」收集后必须 `continue`，否则会重复输出。
- 中序的收集语句要放在 `if (mostRight != nullptr)` 的**外面**——无左树的节点只到一次，
  也得输出。

---

## 2. Morris 实现后序（LeetCode 145）

### 题目描述

返回后序序列，依旧 `O(1)` 额外空间。难点：后序要在「左右都处理完」才输出根，而 Morris
到每个点最多两次，第二次到达时右子树**还没处理**。

### 思路推导

课上给的技巧是：**第二次到达 `cur` 时，逆序收集 `cur.left` 这棵子树的右边界**；
整个 Morris 循环结束后，再逆序收集**整棵树的右边界**。

为什么这样就等于后序？把后序序列按「每个节点作为某棵左子树的右边界成员」分组：
一个节点 `x`，如果它是某个祖先 `cur` 的左子树右边界上的点，那么在后序里 `x` 恰好出现在
`cur` 被访问之前；而「右边界从上到下」的顺序正好是后序的**逆序**。所以「沿 right 指针
翻转成链表 → 顺着读 → 再翻回来」就得到这一段的后序。

```cpp
} else {                                 // 第二次到达
    mostRight->right = nullptr;
    collect(cur->left, ans);              // 逆序收集 cur 左树的右边界
}
...
collect(head, ans);                       // 循环结束，收整棵树的右边界
```

`collect` / `reverse` 就是单链表翻转（把 `right` 当 `next`）：

```cpp
static void collect(TreeNode* head, vector<int>& ans) {
    TreeNode* tail = reverse(head);
    for (TreeNode* cur = tail; cur != nullptr; cur = cur->right) {
        ans.push_back(cur->val);
    }
    reverse(tail);                        // 必须翻回去，否则树被破坏
}
```

### 状态定义

- 同骨架的 `cur` / `mostRight`；
- `collect(head)`：把以 `head` 开头的右边界链逆序输出；
- `reverse(from)`：翻转 `right` 指针方向，返回新的头（原尾）。

### 转移

- 第一次到达：挂线索、向左走，不收集；
- 第二次到达：拆线索，`collect(cur->left)`；
- 循环结束：`collect(head)`。

### 复杂度

每个右边界被翻转两次、读一次，`O(n)`；额外空间 `O(1)`（翻转是原地改指针，没有栈）。

### 易错点

- `collect` 里翻转后一定要再 `reverse(tail)` 翻回来，不然树结构永久损坏，后面所有判断全错。
- 第二次到达时收集的是 `cur->left`，不是 `cur`；`cur` 自己属于**上一层**的右边界。
- 最后那次 `collect(head)` 不能忘，否则整棵树最右侧的一条链（最右路径）全部丢失。

---

## 3. Morris 判断搜索二叉树（LeetCode 98）

### 题目描述

判断二叉树是否为严格 BST：左子树所有值 `<` 根，右子树所有值 `>` 根。

### 思路推导

BST 的等价条件是「**中序序列严格递增**」。既然第 1 题已经能用 Morris 拿到中序，
这里只要在中序输出的位置改成「和上一个节点比大小」即可，不需要真的存序列。

维护 `pre` 指向中序里的前一个节点：中序访问到 `cur` 时，若 `pre != nullptr && pre->val >= cur->val`，
说明不是严格递增，`ans = false`（注意**不能提前 return**，因为线索还没拆完，提前退出会把树弄坏；
课上代码就是走完整趟再返回）。

### 状态定义

- `pre`：中序序列中 `cur` 的前一个节点；
- `ans`：是否仍然是合法 BST，初值 `true`。

### 转移

- 中序访问到 `cur`：`if (pre != nullptr && pre->val >= cur->val) ans = false;` 然后 `pre = cur`；
- 指针操作与第 1 题中序完全相同。

### 复杂度

时间 `O(n)`，额外空间 `O(1)`（比「递归传上下界」少一个递归栈）。

### 易错点

- `>=` 而不是 `>`：BST 不允许重复值，相等也要判错。
- 提前 `return false` 会留下没拆的线索指针，调用方再遍历这棵树就死循环；要么走完再返回，
  要么返回前先把树修复。
- `pre` 初值必须是 `nullptr`，不能拿 `head` 初始化（第一个节点没有前驱）。

---

## 4. Morris 求二叉树最小深度（LeetCode 111）

### 题目描述

最小深度 = 根到**最近叶子**的节点数；空树为 0。

### 思路推导

递归写法要自底向上汇总，Morris 到不了第三次，所以换个角度：**Morris 遍历过程中维护
「当前节点所在层数」`preLevel`**，一旦遇到叶子就更新答案。

`preLevel` 的维护是本集最绕的地方，课上逐帧图解过：

- `cur` 没有左树：`cur` 是沿着 `right` 下来的，层数 `+1`，即 `preLevel++`；
- `cur` 有左树且是**第一次**到达：马上要往左走，层数 `+1`，即 `preLevel++`；
- `cur` 有左树且是**第二次**到达：刚才在左子树里绕了一圈，现在要回到 `cur` 再往右走。
  从左子树最右节点回到 `cur`，要退 `rightLen` 层，所以 `preLevel -= rightLen`。
  这里的 `rightLen` 就是找 mostRight 时数的「`cur.left` 到 mostRight 这条右边界有几个节点」。

```cpp
if (mostRight->right == nullptr) {       // 第一次到达
    preLevel++;
    mostRight->right = cur;
    cur = cur->left;
    continue;
} else {                                 // 第二次到达
    if (mostRight->left == nullptr) {    // mostRight 自己就是叶子
        ans = min(ans, preLevel);
    }
    preLevel -= rightLen;
    mostRight->right = nullptr;
}
```

为什么叶子在 mostRight 处判？因为「左子树里最靠右的叶子」正好是这条右边界的末端；
只有 `mostRight->left == nullptr`（且它没有右孩子，右指针是指回 cur 的线索）时它才是真叶子。

最后别忘了**整棵树的最右路径**：循环结束后沿 `right` 走到底得到 `rightLen`，
若末端节点没有左孩子（是叶子），也用它更新 `ans`。空树单独返回 0。

### 状态定义

- `preLevel`：当前 `cur` 所在层数（根为 1）；
- `rightLen`：`cur.left` 到 mostRight 的右边界节点个数；
- `ans`：目前见到的最小叶子深度，初值 `INT_MAX`。

### 转移

- 无左树：`preLevel++`，向右；
- 第一次到达：`preLevel++`，挂线索向左；
- 第二次到达：若 mostRight 是叶子则更新 `ans`，`preLevel -= rightLen`，拆线索向右。

### 复杂度

时间 `O(n)`，额外空间 `O(1)`。

### 易错点

- `rightLen` 每次都要重置为 1（它统计的是本次 `cur` 的右边界）。
- 求 `rightLen` 的循环里 `rightLen++` 与 `mostRight = mostRight->right` 顺序不能乱。
- 忘记收尾的整棵最右路径：比如纯右斜树，唯一叶子就是最右节点，不补这一段会返回 `INT_MAX`。
- 判叶子用 `mostRight->left == nullptr`；此时 `mostRight->right` 是指回 `cur` 的线索，
  不能拿它判空。

---

## 5. Morris 求两个节点的最低公共祖先（LeetCode 236）

### 题目描述

给定二叉树和树中两个**不同**节点 `o1`、`o2`（保证都在树里），返回最近公共祖先。

### 思路推导

这是本集最难的，思路分三层：

1. **先排除「一个是另一个的祖先」**。在 `o1` 的左右子树里用 Morris 先序找 `o2`，
   找到就说明 `o2` 在 `o1` 下面，答案是 `o1`；对 `o2` 同理。这一步之后，`o1`、`o2`
   一定分居某个节点的两侧。
2. **找分叉点**。Morris 中序里，`o1`、`o2` 的 LCA 就是「中序中夹在两者之间、且第二次被
   到达的那个节点」。所以沿 Morris 走，第二次回到 `cur` 时检查：
   `left`（当前已经确定在左侧的那个点）是否在 `cur` 左子树的右边界上（`rightCheck`）。
   如果是，再检查 `left->right` 子树里有没有另一个点——有，说明两者被 `cur` 分开，
   `cur` 就是 LCA，答案是 `left`。
3. **收尾**。Morris 结束时若还没定下 `lca`，那么最后一个 `left` 一定是答案。

关键的一句（原注释，课上重点图解）：

> 为什么此时检查的是 `left` 而不是 `cur`？因为 `cur` 右树上的某些右指针可能没有恢复回来，
> 需要等右指针恢复回来之后检查才不出错，所以此时检查的是 `left` 而不是 `cur`。

`preOrder(head, o1, o2)` 也是一个 Morris 先序：谁先被先序遇到就返回谁；`rightCheck`
就是顺着 `right` 走一遍右边界找 `target`。三者都是 `O(1)` 空间。

```cpp
if (lca == nullptr) {
    if (rightCheck(cur->left, left)) {              // left 在 cur 左树的右边界上
        if (preOrder(left->right, o1, o2) != nullptr) {
            lca = left;                             // 两者被分开，left 就是 LCA
        }
        left = cur;
    }
}
...
return lca != nullptr ? lca : left;                 // 最后一个 left 兜底
```

### 状态定义

- `left`：初始为整棵树先序里先遇到的那个点（`preOrder(head, o1, o2)`），之后随遍历右移，
  表示「目前判断位于左侧的候选」；
- `lca`：已确定的答案，`nullptr` 表示还没找到；
- `cur` / `mostRight`：Morris 骨架的两个指针。

### 转移

- 第二次到达 `cur` 且 `lca == nullptr`：若 `left` 在 `cur` 左树右边界上，则检查
  `left->right` 里是否有另一个点，有则 `lca = left`；无论是否命中都 `left = cur`。

### 复杂度

`preOrder` / `rightCheck` 是 `O(子树大小)`，但整体仍然是 `O(n)`：每次 `rightCheck`
只在第二次到达时做一次，摊还是常数级；空间 `O(1)`。

### 易错点

- 第 1 步的「祖先判断」必须先做，否则一般情形下 `o2` 在 `o1` 子树里时答案会算错。
- 第二次到达时检查的是 `left`，不是 `cur`（右指针可能没恢复）。
- 不能用 `preOrder(left, ...)` 代替 `preOrder(left->right, ...)`，否则会把 `left` 自己算进去。
- 最后一定要 `lca != nullptr ? lca : left`，漏掉兜底会在「两者正好落在整棵树最右边界」
  这类形状上返回空。

---

## C++ 移植要点

1. **`TreeNode` 的归属**：原 java 里每个类都有内部类 `TreeNode`，C++ 里如果都定义成全局
   `struct TreeNode`，`tests.cpp` 一次 include 五个 cpp 就会重定义。这里统一做成
   **各外层 struct 的嵌套类型**，类型名分别是 `Code01_...::TreeNode` 等，互不干扰；
   原 java 的「不提交这个类」注释保留。
2. **`List<Integer>` → `vector<int>`**：返回类型改为 `vector<int>`，收集参数改成
   `vector<int>&`（原 java 传 `List` 引用就地追加），避免拷贝。
3. **`Integer.MAX_VALUE` → `INT_MAX`**：`<bits/stdc++.h>` 已含 `<climits>`；`Math.min` → `std::min`。
4. **`null` → `nullptr`**：全篇指针判空统一用 `nullptr`，不用 `NULL`。
5. **`boolean` → `bool`**，`public static` 方法 → `static` 成员函数，类名保留原样
   （`struct Code01_MorrisPreorderInorder`），提交 LeetCode 时改 `Solution`。
6. **没有 `main`**：五道题都是 LeetCode 模式，编译验证用 `-c`（只编译不链接），
   验证入口在 `tests.cpp`。`tests.cpp` 里 `#define NO_MAIN` 后 include 全部 cpp；
   本集 cpp 无 main，`NO_MAIN` 实际不产生影响，保留是为了和全仓库模板一致。
7. **递归深度**：`tests.cpp` 的暴力参照是递归的，20 万节点链会爆默认 8MB 栈，
   所以链接时加 `-Wl,--stack,268435456`（PowerShell 里整个参数要加引号，
   否则逗号会被当成数组分隔符）。
8. **原版没有需要修的 bug**：五个实现的行为与 java 逐行一致（仅做上述类型替换）。

## 正确性验证

`tests.cpp` 实际跑的内容，输出 `all pass (5719 checks)`：

1. **先序 / 中序（400 组随机树，节点数 0~39，含值域只有 3 的重复值用例）**：
   与递归 `bPre` / `bIn` 逐元素比对；同时比对 `preorderTraversal` / `inorderTraversal`
   两个包装方法；并用结构签名 `sig()` 检查 `morris`、`morrisPreorder`、`morrisInorder`
   跑完后树被完整还原。
2. **后序（400 组随机树）**：与递归 `bPost` 比对，同样检查树还原（`collect` 翻回来没漏）。
3. **判 BST（500 组随机树 + 100 组构造的合法 BST）**：随机树用中序严格递增做暴力参照，
   值域取 5（大量重复）和 200 两种；合法 BST 用随机插入顺序构造，必须判 `true`。
   每次都检查树还原。
4. **最小深度（500 组随机树 + 长度 1~12 的纯左链）**：与 BFS 暴力 `bMinDepth` 比对；
   纯左链最小深度必须等于链长（唯一叶子在最底下）；空树返回 0。
5. **LCA（400 组随机树，随机取两个不同节点 + 100 组「根与任意节点」）**：
   与递归 `bLca` 比对指针身份，检查树还原；根与任意点的答案必须是根。
6. **最大数据边界（20 万节点，全部用已知答案核对，避开递归爆栈）**：
   - 纯右链：先序 `0..N-1`、中序 `0..N-1`、后序 `N-1..0`，最小深度 `N`，判 BST 为 `true`；
     LCA(`nodes[1000]`, `nodes[N-1]`) 必须是 `nodes[1000]`（祖先情形）。
   - 纯左链：先序 `0..N-1`、中序 `N-1..0`、后序 `N-1..0`，最小深度 `N`，判 BST 为 `false`
     （严格递减）。
   - 梳子（10 万右链节点各挂一个左叶子，共 20 万点）：最小深度必须是 2（每个右链节点
     都有左叶子），后序长度必须是 20 万。
   - 每个大用例之后都用 `checkNoCycle` 做 `O(n)` 结构检查（无环 + 节点数正确），
     确认 20 万节点的线索全部拆干净。

## 本集小结

- Morris 遍历的收益是**把额外空间从 `O(树高)` 压到 `O(1)`**，代价是要临时改写 `right` 指针，
  逻辑比递归脆弱得多——写错一处就是死循环或树损坏。工程上内存极紧、或者面试里想加分时值得用。
- 三种序的收集时机：**先序在第一次到达、中序在第二次到达（或只到一次）、后序在第二次到达时
  逆序收集左子树右边界 + 收尾收整棵右边界**。后者的链表翻转 `collect` 是本集的招牌技巧。
- 用 Morris 解题的通用套路：先把问题翻译成「中序 / 先序上的某个判断」，
  再把判断塞进骨架的对应位置，尽量只用常数个 `pre` / 计数器之类的状态。
- 但要清楚它的天花板：递归能到每个节点 3 次、Morris 只能到 2 次，**必须三次信息整合的问题
  Morris 做不了**。本集的判 BST（中序递增）、最小深度（维护层数）、LCA（找分叉点）
  都属于「信息能在两次到达里凑出来」的类型。
- `O(1)` 空间不代表代码简单：`preLevel` 的加减、`left` 的右移、`collect` 的翻回，
  每个都是「差一个指针就全错」的地方，`tests.cpp` 里对「遍历后树是否还原」的检查
  就是专门抓这类错误的。