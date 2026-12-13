# 163【挺难】树上启发式合并的原理和相关题目

> 视频：[算法讲解163（B站 · 左程云）](https://www.bilibili.com/video/BV1ujo6YCEjt)

> **适用范围**：本文件是「按课重写」的笔记，对应当前目录下 `zuo-src/algorithm-journey-main/src/class163/` 的 7 道题与 `cpp/class163/` 的 16 份实现（每题 1~3 版）。**这节默认你会重链剖分（161）和 dfs 遍历**，讲的是它往上再走一步：让重儿子的统计结果「留着自己用」，轻儿子的统计「用完就扔」，于是整棵树的信息统计摊还到 O(n log n)。题目 7 只借用它的「合并」思想，不是 dsu on tree 的遍历过程。

**本集解决什么**：一次性解决「子树信息统计」这一大类——**没有修改、查询全在子树上**的题，都可以用一套 `dfs(u, keep)` 模板，把每个子树的答案在 O(n log n) 里全都算出来，而不必每个子树都从头遍历一遍（那样是 O(n²)）。

**本集概览**：7 道题是一条线往下走的。

- 题目 1 是模板本身（子树不同颜色数），把 `dfs(u, keep)` 的六步走一遍。
- 题目 2、3 换统计量：题目 2 统计「每种颜色的出现次数」，题目 3 统计「最大出现次数 + 颜色值之和」；题目 2 还演示了递归版爆栈后怎么手写栈改成迭代。
- 题目 4、5 把「查询」挂到节点上：题目 4 按深度存名字集合，题目 5 按深度存节点个数（配合倍增求 k 级祖先）。
- 题目 6 是最难的一道：维护的是「异或掩码 → 最大深度」，每个点还要枚举 22 个 bit。
- 题目 7 换赛道：动态森林上路径第 k 小，靠「小树并入大树」的启发式合并做到强制在线。

**先学什么**：PPT 第 1 页原话——「前置知识：讲解161 - 树链剖分之重链剖分；讲解118 - 树上倍增和LCA，本节课题目5需要；讲解118 - dfs递归函数改迭代的技巧，本节课题目2需要，C++的同学不需要；讲解158 - 可持久化线段树的相关题目，其中的题目4，本节课题目7需要」。

- [161 树链剖分-上：重链剖分模版](../notes/class161.html) —— 全集的底座，本集只需要其中的 `siz[] / son[]`（重儿子），`dfn / top` 都用不上。
- [118 树上问题专题1-树上倍增和LCA-上](../notes/class118.html) —— 题目 5 的 k 级祖先、题目 7 的 LCA 都靠 `stjump[u][p]`；同集里「dfs 递归改迭代」的技巧是题目 2 迭代版的写法来源。
- [110 线段树专题1-线段树原理和代码详解](../notes/class110.html) —— 题目 7 的可持久化线段树就是它的「加版本」版。
- [158 可持久化线段树解决区间查询问题](../notes/class158.html) —— 题目 7 直接用它，其中的题目 4 就是「树上路径第 k 小」。

## 题目目录

- [U41492 树上数颜色：dsu on tree 模板](#p1)
- [P9233 颜色平衡树：判「每种颜色次数都相同」](#p2)
- [CF600E Lomsat gelral：最大出现次数 + 颜色值之和](#p3)
- [CF246E Blood Cousins Return：按深度存不同名字](#p4)
- [CF208E Blood Cousins：k 级表亲数量](#p5)
- [CF741D 重排回文路径：异或掩码 + 最大深度](#p6)
- [P3302 森林：动态连边 + 路径第 k 小](#p7)

**文件**：

| 文件 | 原题 | 模式 |
|------|------|------|
| [Code01_DsuOnTree1.cpp](../cpp/class163/Code01_DsuOnTree1.cpp) / [2](../cpp/class163/Code01_DsuOnTree2.cpp) / [3](../cpp/class163/Code01_DsuOnTree3.cpp) | U41492 树上数颜色 | dsu on tree 模板；`cancel` 两种写法 |
| [Code02_ColorBanlance1.cpp](../cpp/class163/Code02_ColorBanlance1.cpp) / [2](../cpp/class163/Code02_ColorBanlance2.cpp) / [3](../cpp/class163/Code02_ColorBanlance3.cpp) | P9233 颜色平衡树 | 递归版 / 手写栈迭代版 |
| [Code03_LomsatGelral1.cpp](../cpp/class163/Code03_LomsatGelral1.cpp) / [2](../cpp/class163/Code03_LomsatGelral2.cpp) | CF600E Lomsat gelral | 继承重儿子的 ans/maxCnt |
| [Code04_DifferntName1.cpp](../cpp/class163/Code04_DifferntName1.cpp) / [2](../cpp/class163/Code04_DifferntName2.cpp) | CF246E Blood Cousins Return | 森林 + 深度集合 |
| [Code05_BloodCousins1.cpp](../cpp/class163/Code05_BloodCousins1.cpp) / [2](../cpp/class163/Code05_BloodCousins2.cpp) | CF208E Blood Cousins | 森林 + 倍增 k 级祖先 |
| [Code06_RearrangePalindrome1.cpp](../cpp/class163/Code06_RearrangePalindrome1.cpp) / [2](../cpp/class163/Code06_RearrangePalindrome2.cpp) | CF741D 重排回文路径 | 掩码 + `maxdep[]` |
| [Code07_Forest1.cpp](../cpp/class163/Code07_Forest1.cpp) / [2](../cpp/class163/Code07_Forest2.cpp) | P3302 [SDOI2013] 森林 | 可持久化线段树 + 小树并入大树 |
| [tests.cpp](../cpp/class163/tests.cpp) | —— | 进程内对拍：题 1、2、3、7 的暴力校验 |

---

## 一、Code01：U41492 树上数颜色（dsu on tree 模板）

**关键观察**：每个节点问的都是「以它为头的子树」，而且没有修改。于是答案可以「借」：**重儿子的统计结果原封保留，轻儿子用完就清空**。子树大小 >= 一半的那个孩子（重儿子）被保留，它那一大坨信息不用重算；重算只发生在轻儿子身上，而一个节点每被重算一次，它所在的集合大小至少翻倍，所以每个点最多被算 O(log n) 次，总计 O(n log n)。

**状态与不变量**：`colorCnt[c]` 是「当前统计集合里颜色 c 的出现次数」，`diffColors` 是出现次数 > 0 的颜色种数。进入 `dfs(u, keep)` 时集合里没有子树 u 的节点；`keep == 1` 返回时集合恰好是子树 u，`keep == 0` 返回时集合恰好是空。

**关键一步**（六步的顺序不能换：轻儿子 → 重儿子 → 自己 → 重扫轻儿子 → 记答案 → 按 keep 决定撤不撤）：

```cpp
void dfs2(int u, int keep) {
	// 1. 轻儿子：算完就撤
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, 0);
		}
	}
	// 2. 重儿子：算完保留
	if (son[u] != 0) {
		dfs2(son[u], 1);
	}
	// 3. 自己
	if (++colorCnt[arr[u]] == 1) {
		diffColors++;
	}
	// 4. 轻儿子整棵子树重新贡献一遍（改成 effect，不再递归 dfs2）
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			effect(v);
		}
	}
	// 5. 记答案
	ans[u] = diffColors;
	// 6. u 是轻儿子就撤干净，是重儿子就留着给父亲用
	if (keep == 0) {
		cancel(u);
	}
}
```

**为什么按这几版演进**：三版算法完全一样，差在 `cancel` 怎么写。第 1 版老老实实 `--colorCnt`、减到 0 就 `diffColors--`；第 2、3 版把它简化成「**直接把颜色计数置 0、diffColors 直接置 0**」——因为轻儿子全部撤完之后全局统计一定是空的（所有节点都是从轻儿子那一侧进去的），所以不需要逐个减。第 3 版是作者写在 java 文件里、整段被注释掉的 C++ 原文，原样放开。

**边界与易错**：

1. 判断「轻儿子」必须写 `v != fa[u] && v != son[u]`，只写 `v != son[u]` 会把父亲当成轻儿子又扫一遍。
2. `init()` 要在读入 `n` 之后调用（它把整张表 memset 一遍）。
3. 第 2 版的 `cancel` 把 `colorCnt[arr[u]] = 0` 置零而不是减一，它依赖「撤完的子树在这个集合里只贡献这一种颜色的一份」，所以 `cancel` 只能用在「整棵子树一起撤」的场合，别拿它去撤单个点。
4. 递归三层 `dfs1 / dfs2 / effect / cancel`，1e5 的链就是 1e5 层，本机不加 `-Wl,--stack,268435456` 直接栈溢出。
5. 输入是三段：`n`、`n-1` 条边、`n` 个颜色、`m`、`m` 个查询（查询一行一个）。

**自测**：`4 / 1 2 / 2 3 / 2 4 / 1 2 3 2 / 3 / 1 / 2 / 4` → `3 2 1`（子树 1 有颜色 {1,2,3}，子树 2 有 {2,3}，子树 4 只有 {2}）。本次已运行，三版输出一致；`tests.cpp` 里 300 组随机树与暴力对拍、全同色链（答案全 1）、n=1 均通过，`check.py` 里三版互拍 30 组通过。

**复杂度**：时间 O(n log n)——每个点只在自己是轻儿子时被 effect/cancel，最多 log n 次；空间 O(n)。

---

## 二、Code02：P9233 颜色平衡的子树

**关键观察**：判断「子树里每种颜色的节点数都相同」不要去枚举所有颜色。设子树里出现最多的次数是 k、达到 k 的颜色有 c 种，那么 `k * c == siz[u]` 就等价于「所有颜色次数都相等」——因为 `k*c` 是所有颜色次数之和，而它等于子树大小，说明没有哪个颜色的次数低于 k。所以维护两张表：`colorCnt[c]` 是颜色 c 的次数，`colorNum[k]` 是「次数恰好为 k 的颜色有几种」，`colorNum` 的 `size()` 就是 c。

**关键一步**（每次 `colorCnt` 变一下，`colorNum` 就要从旧桶挪到新桶）：

```cpp
// effect：颜色 c 的次数从 old 变成 old+1，桶要从 old 挪到 old+1
colorCnt[color]++;
colorNum[colorCnt[color] - 1]--;
colorNum[colorCnt[color]]++;
// 判平衡
if (colorCnt[color[u]] * colorNum[colorCnt[color[u]]] == siz[u]) {
	ans++;
}
```

`cancel` 是反向的：`colorCnt[color]--;` 之后 `colorNum[colorCnt[color] + 1]--;` 再 `colorNum[colorCnt[color]]++;`。

**为什么按这几版演进**：三版是同一套逻辑的三种落地。第 1 版是普通递归；但作者在 java 注释里写明「树的深度太大递归爆栈，有两个测试用例过不去」，于是第 2 版把 `dfs1 / effect / cancel / dfs2` 四个递归全改成**手写栈**——`stack1[MAXN][2]` 存 `(节点, 当前边)`，`stack2[MAXN][3]` 存 `(节点, keep, 阶段)`，阶段用 `-1`（首次到达）`> 0`（正在扫轻儿子）`0`（轻儿子扫完，该扫重儿子）`-2`（重儿子扫完，做合并）标记；第 3 版又是作者注释里的 C++ 原文。

**边界与易错**：

1. 输入是 `n` 行「颜色 父亲」，1 号的父亲是 0；边是**有向**的父→子，所以 `dfs1` 里不用判父亲。
2. `colorNum` 的下标是「出现次数」，上界是 `siz[u] <= n`，别按颜色值开。
3. 只有「轻儿子撤完，全局为空」这一点成立，第 1 版 `cancel` 才能逐点减；这一条和第 1 题同源。
4. 迭代版 `size1 / size2` 必须在函数内部清零，不能放 `init()`——每层调用都从空栈开始。
5. 递归版在 C++ 里加上 `-Wl,--stack,268435456` 能过；如果评测机栈限制不给改，直接交第 2 版更稳。
6. 答案是「整棵树里有多少个这样的子树」，输出只有一个数。

**自测**：`4 / 1 0 / 1 1 / 2 1 / 1 2` → `3`。节点 1（颜色 1）下面挂 2（颜色 1）、3（颜色 2），2 下面挂 4（颜色 1）：子树 2 是「两个颜色 1」，子树 3、4 都是单色，三个都平衡；子树 1 里颜色 1 出现 3 次、颜色 2 出现 1 次，不平衡。本次已运行，递归版与迭代版都输出 3；`tests.cpp` 里迭代版 300 组随机树与暴力对拍、n=1 通过，`check.py` 里三版互拍 30 组通过。

**复杂度**：时间 O(n log n)，空间 O(n)。

---

## 三、Code03：CF600E Lomsat gelral（主导颜色累加和）

**关键观察**：要的是「出现次数最多的那些颜色的值之和」。如果每个子树都从零开始数，就得在 dsu on tree 的框架里**额外维护一个「当前最大值 + 当前和」**。而重儿子的 `ans` 和 `maxCnt` 已经算好了，直接继承过来当基线，再把 u 自己和各轻儿子补进去，补的时候用同一个比较逻辑：等于最大值就加上这个颜色值，大于就替换。

**关键一步**（重儿子已经算好，继承它的两个值再往里补）：

```cpp
maxCnt[u] = maxCnt[son[u]];
ans[u] = ans[son[u]];
colorCnt[color[u]]++;
if (colorCnt[color[u]] == maxCnt[u]) {
	ans[u] += color[u];              // 并列最大，各加一次
} else if (colorCnt[color[u]] > maxCnt[u]) {
	maxCnt[u] = colorCnt[color[u]];  // 换庄家
	ans[u] = color[u];
}
```

同样这段逻辑也是 `effect(u, h)` 的循环体，`h` 表示「把子树 u 数进谁的口袋」。

**为什么按这几版演进**：第 1 版是 java 正文，第 2 版是作者在同一文件里注释掉的 C++ 原文，逻辑逐行相同，只是 C++ 版省掉了类包装。两版都留了 `#ifndef NO_MAIN`，好让 `tests.cpp` 直接 include 进来对拍。

**边界与易错**：

1. 输入顺序和题 1 不一样：`n`、`n` 个颜色、`n-1` 条边（题 1 是先边后颜色），照抄模板会读错。
2. `ans` 必须是 `long long`：1e5 种颜色、每种值 1e5，全并列最大时和是 `n(n+1)/2 ≈ 5e9`，`int` 直接溢出。
3. `cancel` 把 `colorCnt[color[u]]` 和 `maxCnt[u]` 都**置 0**，不是减一——这也是「整棵子树一起撤」那个前提。
4. `son[u] == 0` 时 `maxCnt[0]`、`ans[0]` 必须都是 0，靠全局数组天然为 0 当哨兵。
5. 输出 1~n 每个子树的答案，空格分隔，末尾空格无妨。
6. 颜色值到 1e5，`colorCnt` 开 `1e5+1`。

**自测**：官方样例 `4 / 1 2 3 4 / 1 2 / 2 3 / 2 4` → `10 9 3 4`。节点 2 下面挂 3、4，子树 2 里 2、3、4 各一次，三种都是主导颜色，和 = 2+3+4 = 9；子树 1 是 1+2+3+4 = 10；叶子 3、4 各是 3、4。本次已运行，两版都与官方样例一致；`tests.cpp` 里 300 组随机树与暴力对拍、全同色链（答案全等于该颜色值）、n=1 通过，`check.py` 里两版互拍 30 组通过。

**复杂度**：时间 O(n log n)，空间 O(n)。

---

## 四、Code04：CF246E Blood Cousins Return（不同名字数量）

**关键观察**：查询是 `(x, k)`：子树 x 里、到 x 距离为 k 的节点中，不同名字有几个。距离 k 就是「深度 = `dep[x] + k`」。所以把统计容器按深度切：`depSet[d]` 是一个集合，装当前统计集合里深度为 d 的所有名字 id；`depSet[d].size()` 就是这一层的不同名字数。名字是字符串，先压成整数 id（`unordered_map<string,int>`），集合才存得下。

**关键一步**（查询挂在节点上，算到 u 时顺手回答）：

```cpp
for (int i = headq[u]; i > 0; i = nextq[i]) {
	ans[ansiq[i]] = sizeOfDeep(dep[u] + kq[i]);
}
```

`sizeOfDeep(deep)` 里要先判 `deep > n` 返回 0——查询层的深度可能超出树高。

**为什么按这几版演进**：第 2 版是作者注释里的 C++ 原文（保留 `<bits/stdc++.h>` 和 `unordered_map`），第 1 版是把它拆开、补上 `init()` 与 `NO_MAIN` 的版本，方便 `tests.cpp` 复用。算法一致。

**边界与易错**：

1. 这是**森林**：父亲编号 0 表示树头，每个 root 分别 `dfs1` 和 `dfs2`。
2. `depSet` 是 `vector<unordered_set<int>>`，必须在 `dfs2` 之前 `resize(n+1)`，否则下标一写就崩。
3. `dep` 从 1 起（`dep[u] = dep[f] + 1`，根的 f 是 0），所以「深度 = dep[u]+k」不会出现 0 层。
4. `effect` 里 `addId` 只插不重（集合天然去重），`cancel` 是对称的 `removeId`。
5. 名字重复很常见，`getNameId` 必须「见过就返回旧 id」，不能每次 `size()+1`。
6. 输出是按**查询输入顺序**，所以要 `ans[ansiq[i]]` 存，最后按 i 输出。

**自测**：官方样例 `6 / pasha 0 / gerald 1 / gerald 1 / valera 2 / igor 3 / olesya 1 / 5 / 1 1 / 1 2 / 1 3 / 3 1 / 6 1` → `2 2 0 1 0`。本次已运行，两版都与官方样例一致；`check.py` 里两版 30 组随机森林与暴力对拍通过（这题没进 `tests.cpp`）。

**复杂度**：时间 O(n log n)（哈希按期望算），空间 O(n)。

---

## 五、Code05：CF208E Blood Cousins（k 级表亲数量）

**关键观察**：PPT 上那句话是全部——「节点 u 的 k 级表亲数量 = 节点 u 的 k 级祖先的 k 级后代数量 − 1」。于是分两步：先用倍增把 `(x, k)` 换成祖先 `a`（没有祖先就直接 0，查询都不挂），然后把查询挂到 `a` 上，问「子树 a 里深度 = `dep[a] + k` 的节点有几个」。统计容器只要 `depCnt[d]` 一张表。

**关键一步**（读入时就把问题挂到「k 级祖先」头上，输出时再减掉 x 自己）：

```cpp
int kAncestor(int u, int k) {
	for (int p = MAXP - 1; p >= 0; p--) {
		if (k >= (1 << p)) {
			k -= (1 << p);
			u = stjump[u][p];
		}
	}
	return u;
}
// 读入时就把问题挂到祖先头上，输出时减掉 x 自己
if (kfather != 0) {
	addQuestion(kfather, i, k);
}
printf("%d\n", ans[i] == 0 ? 0 : ans[i] - 1);
```

**为什么按这几版演进**：第 2 版是作者注释里的 C++ 原文，第 1 版补了 `init()` / `NO_MAIN`。`init()` 里必须连 `stjump` 一起 memset，因为倍增的越界位置靠 0 号节点兜底。

**边界与易错**：

1. 输入只有父亲编号（0 是树头），成森林，多 root 各跑一遍。
2. `MAXP = 20` 够 1e5（`2^17 > 1e5`），但 `stjump` 的第二维要 `MAXP`，`p` 从 1 到 `MAXP-1` 递推。
3. `ans[i]-1` 里的「1」就是 x 自己，它一定在那一层，所以 `ans[i]` 不会平白为 0；为 0 只说明这个查询根本没挂上（祖先不存在）。
4. 查询的 `k` 是「向上走几步」，和「向下第几层」是同一个 k；挂到 a 上问 `dep[a]+k` 层。
5. 输出按查询顺序，每个一行。

**自测**：官方样例 `6 / 0 1 1 0 4 4 / 7 / 1 1 / 1 2 / 2 1 / 2 2 / 4 1 / 5 1 / 6 1` → `0 0 1 0 0 1 1`。本次已运行，两版都与官方样例一致；`check.py` 里两版 30 组随机森林与暴力对拍通过（这题没进 `tests.cpp`）。

**复杂度**：预处理 O(n log n)（倍增表），每个查询 O(log n) 求祖先 + O(1) 回答，统计部分 O(n log n)；空间 O(n log n)。

---

## 六、Code06：CF741D 重排回文路径

**关键观察**：一串字符能重排成回文，等价于「至多一个字符出现奇数次」。把 22 种字符映射到 22 个 bit，路径的奇偶性就是异或：设 `eor[u]` = 根到 u 路径上所有边字符的异或掩码，那么 a 到 b 路径的掩码是 `eor[a] ^ eor[b]`，它 popcount ≤ 1 就说明能重排成回文。于是「找最长」变成「在同一掩码集合里找深度差最大的一对」：维护 `maxdep[mask]` = 当前统计集合里掩码为 mask 的点的最大深度，长度用 `maxdep[...] + dep[x] - 2*dep[u]`（u 是配对的 LCA）。

**关键一步**：dfs2 里答案有四个来源，顺序很关键——先继承儿子，再拿「当前点」配**已经保留着的重儿子那坨**，然后才把当前点写进 `maxdep`，最后拿每个轻儿子去配「已经遍历过的部分」（先更新答案、再 effect 进去）。

```cpp
// 当前点 + 重儿子树上的任意一点
if (maxdep[eor[u]] != 0) {
	ans[u] = std::max(ans[u], maxdep[eor[u]] - dep[u]);
}
for (int i = 0; i < MAXV; i++) {   // 允许差一个 bit（那个出现奇数次的字符）
	if (maxdep[eor[u] ^ (1 << i)] != 0) {
		ans[u] = std::max(ans[u], maxdep[eor[u] ^ (1 << i)] - dep[u]);
	}
}
maxdep[eor[u]] = std::max(maxdep[eor[u]], dep[u]);
// 轻儿子树上的任意一点，配遍历过的部分
for (int e = head[u]; e > 0; e = nxt[e]) {
	if (to[e] != son[u]) { answerFromLight(to[e], u); effect(to[e]); }
}
```

`answerFromLight(light, u)` 就是把子树 light 里每个点拿去和 `maxdep` 配对（同掩码 + 22 种单 bit 差），配完不写进去；写完答案之后再 `effect` 才是「并入已遍历部分」。

**为什么按这几版演进**：第 2 版是作者注释里的 C++ 原文，第 1 版补了 `init()` / `NO_MAIN`，并把读入换成照搬 Java 的 `FastReader`（`fread` 64KB 缓冲 + `nextChar` 取 token 最后一个字节）。算法一致。

**边界与易错**：

1. `maxdep` 大小是 `1 << 22 = 4194304` 个 int，整整 16MB，**只能放全局**；`init()` 里也要 memset，别忘了它。
2. `cancel` 是把子树每个点的 `maxdep[eor[u]]` 置 0，不是减一（同一掩码可能有多个深度）。
3. `dep` 从 1 起（根是 1），长度公式就是纯深度差；如果从 0 起，边界点的长度会差 1。
4. 掩码下标 `eor ^ (1<<i)` 最大仍小于 `1<<22`，不会越界；`MAXV = 22` 别写成 26（字符只到 v）。
5. 输入是 `n` 之后 i=2..n 每行「父亲 字符」，边是父→子有向边，`dfs1` 不用判父。
6. 输出 1~n 每个子树的答案，答案至少是 0（单点没有路径）。
7. n = 5e5，整套结构数组加 16MB 的 `maxdep` 约 30MB，全局静态够用。

**自测**：官方样例 `4 / 1 s / 2 a / 3 s` → `3 1 1 0`（根到 3 的路径 "sas" 已是回文，长度 3；节点 2 下面只有一条 "a"，长度 1）。本次已运行，两版都与官方样例一致；`check.py` 里两版 30 组随机树与暴力对拍通过（这题没进 `tests.cpp`）。

**复杂度**：时间 O(22 · n log n)（每个被 effect 的点要枚举 22 个 bit），空间 O(n + 2^22)。

---

## 七、Code07：P3302 [SDOI2013] 森林（动态连边 + 路径第 k 小）

**关键观察**：这题**不用** dsu on tree 的遍历过程，用的是它的「合并」思想。路径第 k 小靠可持久化线段树：每个点以「它到根的路径」建一个版本 `root[u]`，那么路径 (x,y) 上的值集合 = `root[x] + root[y] - root[lca] - root[fa[lca]]`，在四棵线段树上同时走就能求第 k 小（这是 [158](../notes/class158.html) 的题目 4）。难点在 `L x y` 连边后**版本要重建**：不能整棵树重来（那就是 O(n) 一次），只把**小的那棵树**整个重 dfs 一遍，挂到大的那棵树下面——每个点最多被「重挂」log n 次，于是总代价 O(n log² n)。强制在线也不怕，因为重建是即时的。

**关键一步**：

```cpp
void connect(int x, int y) {
	addEdge(x, y);
	addEdge(y, x);
	int fx = treeHead[x], fy = treeHead[y];
	if (setSiz[fx] >= setSiz[fy]) {
		dfs2(y, x, fx);   // y 那棵树小，整棵重挂到 x 下面
	} else {
		dfs2(x, y, fy);
	}
}
// 查询：四版本差分
int lsize = siz[ls[u]] + siz[ls[v]] - siz[ls[lcaNode]] - siz[ls[lcafa]];
```

`insert(jobi, l, r, i)` 是从旧版本 `i` 复制一个节点、`siz+1`，再往左/右递归；点权要先离散化（排序去重 → 二分查排名），查询结果用 `sortedArr[i]` 还原成原值。

**为什么按这几版演进**：第 1 版是 java 正文（java 里 `dfs1` 递归会爆栈，所以预处理走迭代版 `dfs2`）；第 2 版是作者注释里的 C++ 原文，`dfs` 保持递归——C++ 栈够，能过。两版算法完全一致，只是「建版本」那段是递归还是手写栈。

**边界与易错**：

1. 首行是 `testcase n m t`，作者只把它读掉、**实际只处理一组**；如果哪天真有多组数据，得外面再套一层并每组 `init()`（见文末待核实）。
2. 强制在线：`x`、`y`、`k` 三个都要 `^ lastAns`，`L` 操作只 xor 前两个。
3. `MAXT = MAXN * 110 ≈ 8.8e6`，`ls/rs/siz` 三个 int 数组约 100MB；实测 n=8e4 的链只用了 138.9 万个节点，余量很足但别再多开一份。
4. `root[0] = 0` 是空树，`insert` 从 `root[fa]` 复制，所以根的版本就是从空树插一个点。
5. 连边后 `treeHead`、`setSiz` 要跟着更新（`dfs2/dfs1` 里做），不然下次合并会算错大小。
6. 迭代版 `dfs2` 用 `push/pop` 模拟，`edge == -1` 表示「刚到这个点，还没扫边」，此时建版本、填倍增表。
7. `k` 保证不超过路径点数，所以查询不会落到空孩子上。

**自测**：`1 4 2 3 / 0 2 3 4 / 1 2 / 2 3 / Q 1 3 1 / L 1 4 / Q 1 4 2` → `0`、`4`。初始是链 1-2-3，路径 1~3 的权值是 `{0,2,3}`，第 1 小是 0（`lastAns=0`，所以后面的参数不用 xor）;连上 1-4 之后路径 1~4 只有 `{0,4}` 两个点，第 2 小是 4。本次已运行，两版输出一致；`tests.cpp` 里 300 组随机森林（含随机 L 与 Q）与 BFS 暴力对拍、n=1、长链同值通过，`check.py` 里两版互拍 30 组通过。

**复杂度**：建版本与合并 O(n log² n)（每个点最多被重挂 log n 次，每次 insert O(log n)）；每次查询 O(log n)（LCA 倍增也是 O(log n)）；空间 O(n log n + MAXT)。

---

## Java 与 C++ 的差异（只列会影响写错的）

| 点 | Java | C++ | 说明 |
|----|------|-----|------|
| 递归深度 | 默认栈小，题目 2 直接爆栈 | 默认 8MB，仍要 `-Wl,--stack,268435456` | 题 2 给了手写栈迭代版，C++ 递归版加栈参数也能过 |
| 静态大数组 | `new int[MAXN]` 放堆里 | 全局数组 | 题 6 的 `maxdep` 有 16MB、题 7 的线段树有 100MB，必须全局 |
| 名字冲突 | 无 | `left/right`、`stack`、`sorted`、`lca` 全是 lib 里的名字 | 本集把它们改成 `ls/rs`、`stk`、`sortedArr`、`lca_` 才算干净 |
| 计数类型 | `long` | `long long` | 题 3 的累加和会到 5e9 |
| 名字压缩 | `HashMap<String,Integer>` | `unordered_map<string,int>` | 题 4 的单次查询复杂度是期望 O(1)，别用 `map` |
| 输入 | 自写 `Kattio` / `FastReader` | 关同步 `cin`，或照搬 `FastReader`（`fread`） | 题 6、7 的输入量大，用 `fread` 更稳 |
| 多组复用 | 类成员天然新建 | 手写 `init()` 全表 memset | 本集所有文件都抽了 `init()`，`tests.cpp` 靠它反复跑 |
| 测试复用 | 无 | `#ifndef NO_MAIN` 包住 `main` | `tests.cpp` 用 `#define NO_MAIN` + namespace 把实现 include 进来对拍 |

## 编译、自测与验证记录（点开）

<details>
<summary>编译、自测与验证记录（点开）</summary>

- 编译：16 个 cpp 全部用 `-std=c++17 -O2 -Wall "-Wl,--stack,268435456"` 编过，**16/16 成功，0 error 0 warning**；`tests.cpp` 另加 `-Wextra` 也是 0 warning。命令：`$env:TMP="C:\Users\16581\Desktop\deeoseek\cxx-notes\tmpdir\tmp"; ..\..\..\toolchain\w64devkit\bin\g++.exe -std=c++17 -O2 -Wall "-Wl,--stack,268435456" cpp\class163\Code01_DsuOnTree1.cpp -o cpp\class163\bin\Code01_DsuOnTree1.exe`。
- 进程内对拍（`cpp/class163/tests.cpp`，本次实跑，2.07s）：

```
== class163 进程内测试与对拍 ==
随机小数据对拍：300 个用例组 × 300 轮，4800 项检查，失败 0 项
节点池实测（题目7，n=80000 链）：cntt=1388923 / MAXT=8800110，diff=79997
  线段树三数组 100.7 MB，整个程序静态数组粗算约 102.8 MB
总检查项 4823，失败 0 项
ALL PASS
```

- 进程级差分（`cpp/class163/bin/check.py`，本次实跑，21.3s）：7 道题各 30 组随机小数据，每题的所有版本互相对拍 + 与 Python 暴力比对，**总检查项 505，失败 0 项，PASS**。极限数据耗时（n 到 5e5）：

```
Code01_DsuOnTree1  0.121s   Code02_ColorBanlance1  0.126s   Code03_LomsatGelral1  0.103s
Code01_DsuOnTree2  0.113s   Code02_ColorBanlance2  0.089s   Code03_LomsatGelral2  0.103s
Code01_DsuOnTree3  0.127s   Code02_ColorBanlance3  0.116s
Code04_DifferntName1  0.157s   Code05_BloodCousins1  0.076s   Code06_RearrangePalindrome1  0.451s
Code04_DifferntName2  0.140s   Code05_BloodCousins2  0.086s   Code06_RearrangePalindrome2  0.299s
Code07_Forest1  0.069s         Code07_Forest2  0.110s
```

- 官方样例（`cpp/class163/bin/run_samples.py`，本次实跑）：题 3/4/5/6 共 **14 组全部通过**——CF600E 两组、CF741D 两组、CF246E 两组、CF208E 一组，每组的两个版本都跑。样例原文：
  - CF600E：`4 / 1 2 3 4 / 1 2 / 2 3 / 2 4` → `10 9 3 4`
  - CF246E：`6 / pasha 0 / gerald 1 / gerald 1 / valera 2 / igor 3 / olesya 1 / 5 / 1 1 / 1 2 / 1 3 / 3 1 / 6 1` → `2 2 0 1 0`
  - CF208E：`6 / 0 1 1 0 4 4 / 7 / 1 1 / 1 2 / 2 1 / 2 2 / 4 1 / 5 1 / 6 1` → `0 0 1 0 0 1 1`
  - CF741D：`4 / 1 s / 2 a / 3 s` → `3 1 1 0`
- 手搓自测（本次实跑，均一致）：题 1 `4 / 1 2 / 2 3 / 2 4 / 1 2 3 2 / 3 / 1 / 2 / 4` → `3 2 1`；题 2 `4 / 1 0 / 1 1 / 2 1 / 1 2` → `3`；题 7 `1 4 2 3 / 0 2 3 4 / 1 2 / 2 3 / Q 1 3 1 / L 1 4 / Q 1 4 2` → `0 4`。
- **未在洛谷/Codeforces 提交**：本机只做了样例、对拍与压力测试，没有提交记录。
- 待核实：
  1. 题 1（U41492）、题 2（P9233）、题 7（P3302）的官方样例没抓到本地（洛谷返回 302，需登录），这三题只有对拍与手搓自测，没有「官方样例通过」这层保证。
  2. 题 7 首行的 `testcase`：作者代码读掉但只处理一组；若洛谷数据真有多组，需要外层循环 + 每组 `init()`。当前实现按单组处理，与作者一致。
  3. 题 2 的递归版在洛谷是否因栈限制过不去，本机无法验证（本机能加 `-Wl,--stack`）；作者原话是 java 有两组过不去，给出的迭代版是保险。
  4. 题 6 的 `maxdep` 固定 16MB，若评测机内存限制极紧（64MB 级）需要重算；本机粗算整套静态数组约 30MB。

</details>
