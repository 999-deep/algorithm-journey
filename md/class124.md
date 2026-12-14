# 124【扩展】Morris遍历

> 视频：[算法讲解124（B站 · 左程云）](https://www.bilibili.com/video/BV1Yt421K7Yu)

> **适用范围**：B · 蓝桥 A 组省赛·国赛 / 研究生组 — 树上差分、LCA、Morris 遍历等进阶树问题

## 本集解决什么

`O(1)` 额外空间遍历二叉树：把叶子节点的空右指针改成回到祖先的"回边"，走完再把指针恢复。

## 先学什么

- 第 122 集：二叉树递归序、前中后序遍历。
- 指针：知道"改一条指针再改回来"的代价。

## 题目目录

1. [前序遍历：first arrival 收集](#p1)
2. [中序遍历：second arrival 收集](#p2)
3. [后序遍历：逆序收集右边界](#p3)
4. [验证 BST：Morris 中序必须严格递增](#p4)
5. [最小深度：Morris 顺带记层数](#p5)
6. [最近公共祖先：Morris 下的 LCA](#p6)

## 文件索引

| 题 | C++ 文件 |
| --- | --- |
| 前序 + 中序（LeetCode 144 / 94） | [`Code01_MorrisPreorderInorder.cpp`](../cpp/class124/Code01_MorrisPreorderInorder.cpp) |
| 后序（LeetCode 145） | [`Code02_MorrisPostorder.cpp`](../cpp/class124/Code02_MorrisPostorder.cpp) |
| 验证 BST（LeetCode 98） | [`Code03_MorrisCheckBST.cpp`](../cpp/class124/Code03_MorrisCheckBST.cpp) |
| 最小深度（LeetCode 111） | [`Code04_MorrisMinimumDepth.cpp`](../cpp/class124/Code04_MorrisMinimumDepth.cpp) |
| 最近公共祖先（LeetCode 236） | [`Code05_MorrisLCS.cpp`](../cpp/class124/Code05_MorrisLCS.cpp) |
| 验证（暴力对拍 + 大题压力） | [`tests.cpp`](../cpp/class124/tests.cpp) |

五个实现文件都是 LeetCode 提交格式：没有 `main`，编译时用 `-c` 只做语法检查，正确性交给 `tests.cpp`。

## 一、前序遍历（first arrival 收集）

**题目**：返回二叉树先序序列，不允许用栈/队列/递归（要求 `O(1)` 额外空间）。

**为什么有两版**：`morrisPreorder` 和 `morrisInorder` 是同一套骨架，区别只在"什么时候收集"。把两个版本放在一起对照，能看出 Morris 的核心是"到达次数"而不是"遍历顺序"。

**关键观察**：

- 有左树的节点会被访问**两次**：第一次是从上往下经过它，第二次是从左子树最右节点沿回边回来。
- 没有左树的节点只被访问**一次**，而且这次访问就相当于"左子树为空、可以结算"。
- 先序 = 第一次到达就收集；中序 = 第二次到达才收集。

**关键一步**：在第一次到达 `cur` 时，找到左树最右节点 `mostRight`，把 `mostRight->right` 指向 `cur`（造回边），然后 `cur = cur->left` 继续往下。这一步就是 Morris 全部的空间来源——回边借的是本来就为空的右指针。

**边界与易错**：

- 找 `mostRight` 的循环条件必须是 `while (mostRight->right != nullptr && mostRight->right != cur)`：第二次到达时右指针已经指向 `cur`，不加第二个条件会绕圈死循环。
- 第二次到达必须把 `mostRight->right` 恢复成 `nullptr`，否则树被改坏，后续遍历/判题都会错。
- 先序里没有左树的分支也要收集（`else` 里的 `push_back`），漏掉就少一半节点。
- 空树直接返回空数组，`while (cur != nullptr)` 天然处理。

**自测**：拿同一棵树分别跑递归先序和 `morrisPreorder` 比对，再单独构造一条全右链（所有节点都没有左树，只被访问一次）和一条左偏链（回边最密集）。

**复杂度**：每次沿右链找 `mostRight` 的步数与树高有关，但每条边在整趟遍历里最多被走两遍，总时间 `O(n)`；额外空间 `O(1)`（只用了两个指针），返回数组不算。代价是常数约为递归的 2 倍。

## 二、中序遍历（second arrival 收集）

**题目**：返回二叉树中序序列，同样要求 `O(1)` 额外空间。

**为什么有两版**：和先序共用骨架，正是为了说明"先序 = 第一次到达收、中序 = 第二次到达收"这个二分法。

**关键观察**：

- 有左树的节点，第二次到达时左子树已经全部走完，此时 `cur` 才是中序该输出的位置。
- 没有左树的节点，第一次到达就等于中序位置（左边没东西可走）。
- 所以中序的收集点在 `if` 的两个分支之外、`cur = cur->right` 之前。

**关键一步**：把收集动作放在"左树已处理完"之后——即 `mostRight->right != nullptr` 的第二次到达分支之后、向右走之前。代码里就是 `mostRight->right = nullptr;` 之后统一 `ans.push_back(cur->val)`。

**边界与易错**：

- 中序不能在第一次到达时收集（那是先序），位置放错整棵树顺序就变了。
- 有左树的分支里 `continue` 之后才轮到收集，别把 `push_back` 写在 `if` 里面。
- 恢复回边和收集的先后无所谓，但都要在 `cur = cur->right` 之前完成。

**自测**：同一棵树跑递归中序对比；再测单节点、空树、全左链、全右链四种形状。

**复杂度**：`O(n)` 时间、`O(1)` 额外空间，同先序。

## 三、后序遍历（逆序收集右边界）

**题目**：返回二叉树后序序列，要求 `O(1)` 额外空间。

**为什么有两版**：后序比前/中序多一层结构——要用到"右边界逆序"这个技巧，所以单独成文。

**关键观察**：

- 后序 = 左、右、根。Morris 里每个能二次到达的 `cur`，它的左子树已经走完，但 `cur` 自己还没到输出时机。
- 把 `cur` 左子树的**右边界**（从 `cur->left` 一路沿 right 走到底）逆序输出，恰好就是这批节点的后序。
- 循环结束后，整棵树的右边界还没输出，要再补一次。

**关键一步**：第二次到达 `cur` 时调用 `collect(cur->left, ans)`：先用 `reverse` 把这条右边界像单链表一样翻过来，顺序输出，再翻回去。收尾时 `collect(head, ans)`。

**边界与易错**：

- `collect` 里必须"翻过去再翻回来"，只翻不回会让树的右指针全断。
- 收尾的 `collect(head, ans)` 不能省，否则最右那条链上的节点全丢。
- 空树时 `collect(nullptr, ans)` 安全（`reverse(nullptr)` 返回 `nullptr`，循环不执行）。
- `collect` 和 `reverse` 都只动 right 指针，别顺手改 left。

**自测**：递归后序对比，重点构造"根只有右孩子"的链（收尾全靠 `collect(head)`）和"根只有左孩子"的树。

**复杂度**：`O(n)` 时间（每条右边界翻两次，总长仍是 `O(n)`），`O(1)` 额外空间。

## 四、验证 BST（Morris 中序必须严格递增）

**题目**：判断一棵二叉树是否二叉搜索树。

**为什么有两版**：BST 的判定天然依赖中序，而 Morris 中序不用栈，正好把空间再压到 `O(1)`，这一版是对"中序"的直接应用。

**关键观察**：

- BST 等价于中序序列**严格单调递增**。
- 只拿相邻两个节点比就行：中序里 `pre` 和 `cur` 相邻，`pre->val >= cur->val` 即不合法。
- 严格：相等也不行，所以是 `>=` 而不是 `>`。

**关键一步**：在 Morris 中序的收集位置（第二次到达之后 / 无左树时）做 `if (pre != nullptr && pre->val >= cur->val) ans = false;`，然后 `pre = cur`。

**边界与易错**：

- 不能只在"第一次到达的节点"上比较，必须用中序位置。
- 不要用 `INT_MIN` 当初始 `pre`：节点值可能正好等于 `INT_MIN`，用 `pre` 指针 + null 判断最稳。
- 早退不安全：就算已经 `ans = false`，指针仍要全部恢复，否则树坏掉；代码里是继续走完。
- 单节点、空树返回 `true`。

**自测**：构造合法 BST、左大（`[2,1,3]` 变 `[2,3,1]`）、右小、左右相等四种；再测纯链（BST 链合法、非 BST 链非法）。

**复杂度**：`O(n)` 时间、`O(1)` 额外空间。

## 五、最小深度（Morris 顺带记层数）

**题目**：求根到最近叶子的节点数，要求 `O(1)` 额外空间。

**为什么有两版**：这题说明 Morris 遍历不只拿来数顺序——只要在遍历中维护"当前层数"，就能顺带算深度，是 Morris 的进阶用法。

**关键观察**：

- Morris 的"层数"没有递归栈可依，只能自己维护：往下走（第一次到达 + 进左树，或无左树往右）`preLevel++`，第二次回到 `cur` 时层数要退回 `preLevel - rightLen`。
- 一棵子树的最右节点如果是叶子，它的深度就是候选答案；**叶子判定是 `mostRight->left == nullptr`**，不是看 right（right 是回边）。
- 只有能二次到达的 `cur` 才会触发这个检查，因为只有它的左树最深节点可能被回到。
- 整棵树最右的那条链永远不会被"二次到达"，循环结束后要单独再数一遍。

**关键一步**：第二次到达 `cur` 时，`if (mostRight->left == nullptr) ans = min(ans, preLevel);` 然后 `preLevel -= rightLen;` 并把回边恢复。循环结束再沿 `head` 的 right 走到底得 `rightLen`，若终点无左孩子则 `ans = min(ans, rightLen)`。

**边界与易错**：

- 叶子判定写成 `mostRight->right == nullptr` 就全错——第二次到达时 right 正指向 `cur`。
- `rightLen` 每次进左树分支都要重置为 1，漏了层数会漂。
- 收尾的整树右边界不补，只有右孩子的树会返回 `INT_MAX`。
- 空树返回 0；单节点返回 1。
- `INT_MAX` 在 C++ 里来自 `<climits>`（`bits/stdc++.h` 已包含）。

**自测**：链（答案 = 节点数）、完全二叉树、只有左孩子/只有右孩子的树、单节点、空树，全部和递归 `minDepth` 对拍。

**复杂度**：`O(n)` 时间、`O(1)` 额外空间；`rightLen` 的累加与每层退出相互抵消，总量仍是 `O(n)`。

## 六、最近公共祖先（Morris 下的 LCA）

**题目**：给定二叉树和树中两个不同节点 `o1`、`o2`，求它们的最近公共祖先，要求 `O(1)` 额外空间。

**为什么有两版**：Morris 版 LCA 是本集最难的一题，涉及"回边还没恢复时不能检查右树"的时序陷阱，需要单独展开。

**关键观察**：

- 如果 `o2` 在 `o1` 的左/右子树里，答案就是 `o1`；对称地 `o1` 在 `o2` 子树里则答案是 `o2`。这两条先用一趟先序判掉。
- 否则两者分居某条"从 root 往下的路径"两侧，答案在 Morris 中序遍历的某个"需要二次到达"的位置上。
- 用 `left = preOrder(head, o1, o2)` 先找到先序里更早出现的那个（记为 `left`），它和答案在同一侧。
- 当某次第二次到达 `cur` 时，如果 `left` 落在 `cur` 左树的右边界上（`rightCheck(cur->left, left)`），且 `preOrder(left->right)` 能在 `left` 右树里找到另一个节点，那么 `left` 就是答案。

**关键一步**：时序——第二次到达 `cur` 时，`cur` **右树**的回边还没恢复，所以此时只能检查 `left`，不能检查 `cur`；代码里 `if (preOrder(left->right, o1, o2) != nullptr) lca = left;` 然后 `left = cur;` 把待检查点交给 `cur`，等后续第二次到达时 `cur` 的右树已经干净了。

**边界与易错**：

- 千万别在第二次到达 `cur` 时直接检查 `cur->right`：那条链上可能还有指向别处的回边，`preOrder` 会把错误节点当成目标。
- 循环结束时若 `lca` 仍为空，最后一个 `left` 一定是答案，`return lca != nullptr ? lca : left;` 不能少。
- `preOrder` 只在 `ans == nullptr` 时收集，找到第一个就停（但 Morris 仍要走完以恢复指针）。
- `o1 == o2` 题目保证不会出现；若出现需另行约定。
- 输入节点是树上真实节点，不要用值比较，用指针比较。

**自测**：两节点在同一子树（答案 = 祖先）、分居左右子树（答案 = 根）、`o1` 是 `o2` 祖先、整棵树是一条链，四类各构造几棵，和递归 LCA 全量对拍（`tests.cpp` 里用 400~500 棵小随机树 + `n = 1..12` 全形状 + 长度为 200000 的链、100000 齿的梳子做压力）。

**复杂度**：`preOrder` 每次 `O(n)`，最多调用 3 次；主遍历 `O(n)`；总时间 `O(n)`，额外空间 `O(1)`。

## 七、Java 与 C++ 差异

- `TreeNode` 做成嵌套 `struct`（`Code01_MorrisPreorderInorder::TreeNode`）。C++ 没有包隔离，多个 cpp 同时 include 进 `tests.cpp` 时，顶层同名 `TreeNode` 会重定义。
- `Integer.MAX_VALUE` → `INT_MAX`；`null` → `nullptr`；`ArrayList<Integer>` → `vector<int>`。
- 方法全部 `static`；LeetCode 提交时把外层 `struct CodeNN_xxx` 改名为 `Solution` 即可。
- 都是 LeetCode 模式无 `main`：用 `g++ -c` 做编译检查，用 `tests.cpp` 做正确性验证。

## 验证记录

见文末 details。

<details>
<summary>编译与测试输出（真实运行，2026 年，桌面 cxx-notes 目录）</summary>

环境：Windows + `w64devkit` 自带 `g++`（C++17），`-Wall` 全开。

**五个实现文件只做编译检查**（LeetCode 模式，无 `main`）：

```powershell
$env:TMP="$PWD\tmpdir\tmp"
foreach ($f in Get-ChildItem cpp\class124\*.cpp) {
  if ($f.BaseName -eq "tests") { continue }
  ..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall -c $f.FullName -o "tmpdir\$($f.BaseName).o"
}
```

结果：5 个文件全部 0 error、0 warning。

**验证程序**：

```powershell
..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall cpp\class124\tests.cpp -o tmpdir\class124_tests.exe
tmpdir\class124_tests.exe
```

输出：

```text
all pass (5719 checks)
```

`exit=0`，耗时 0.48 秒。没有大数组/无递归栈，不需要 `--stack` 参数。

**`tests.cpp` 覆盖了什么**（5719 个断言）：

- 400 棵随机小树对拍：先序 / 中序与递归遍历逐项比对；400 棵对拍后序。
- 500 棵树对拍 BST 判定、100 棵树对拍最小深度、500 棵树对拍 LCA。
- `n = 1..12` 的链、梳子、完全树穷举形状，覆盖"只有左孩子 / 只有右孩子 / 单节点"。
- 200000 长右链、200000 长左链、100000 齿梳子：跑完每个算法后都用 `checkNoCycle` 走一遍全树，确认 200000/200000/200000 个节点都在、**右指针全部恢复成 `nullptr`**（Morris 没留下回边、没破坏树）。

</details>
