# 186【挺难】欧拉序与 dfn 序求 LCA

> **适用范围**：C · ACM 省选 / 金牌 — 算法竞赛高级专题，ACM 金牌/省选，对机试和蓝桥没有加成

## 文件索引

| Java 原文件 | C++ 对照 | 说明 |
|---|---|---|
| Code01_EulerLCA1.java | Code01_EulerLCA1.cpp | 欧拉序 + ST 表，递归 dfs1 |
| Code01_EulerLCA2.java | Code01_EulerLCA2.cpp | 欧拉序 + ST 表，手写栈迭代 dfs2（main 用这个） |
| Code02_DfnLCA1.java | Code02_DfnLCA1.cpp | dfn 序 + ST 表，递归 dfs1 |
| Code02_DfnLCA2.java | Code02_DfnLCA2.cpp | dfn 序 + ST 表，手写栈迭代 dfs2 |

两题都是洛谷 P3379 最近公共祖先，n、m ≤ 5e5。同一道题给了两种建序方式，每种方式又分递归和迭代两版。

## 本节要点

1. 求 LCA 的基本套路：把树拍成一个序列，在序列上做 RMQ，答案就是区间里深度最小的那个点。
2. 欧拉序长 2n-1：进节点记一次、出节点再记一次，区间 [first[u], first[v]] 的最小深度点就是 LCA。
3. dfn 序只长 n：只记进入顺序，区间 [dfn[u], dfn[v]] 的最小深度点是 LCA 的某个儿子，再取 fa 才是答案。
4. 5e5 的链上 Java 必爆栈，所以原码另写了手写栈迭代 dfs2，main 里调用的是迭代版，递归版留着对照。
5. ST 表要开 2n 的 log 和 n*20 的表，内存按 5e5 算。

## 一、欧拉序求 LCA（Code01_EulerLCA1 / 2）

**题意**：n 点树，m 次询问 u、v，输出最近公共祖先。P3379，n、m ≤ 5e5。

**核心思想**：dfs 时每次进入或回退都往序列里 append 当前点，同时记每个点的第一次出现位置。序列长度 2n-1，深度数组同步记。预处理 ST 表存「区间内深度最小的位置」，查询取 [first[u], first[v]] 的最小值，对应节点就是 LCA。

**关键代码**

```cpp
void dfs(int u, int f){
    first[u] = ++cnt; euler[cnt] = u; depth[u] = depth[f] + 1;
    for (int i = headg[u]; i; i = nextg[i]){
        int v = tog[i];
        if (v == f) continue;
        dfs(v, u);
        euler[++cnt] = u;              // 回退再记一次
    }
}
// ST 表：st[k][i] 表示从 i 开始 2^k 个位置里深度最小的下标
int query(int l, int r){
    int k = log2i[r - l + 1];
    int a = st[k][l], b = st[k][r - (1 << k) + 1];
    return depth[a] <= depth[b] ? euler[a] : euler[b];
}
```

**复杂度**：建表 O(n log n)，每次查询 O(1)，空间 O(n log n)。

**易错点**
- 欧拉序是 2n-1，数组开 2n，别只开 n。
- 回退时 append 的是父节点 u，不是子节点。
- 深度从根算起，root 的 fa 设 0，depth[0] = 0 或 -1 要统一。

## 二、dfn 序求 LCA（Code02_DfnLCA1 / 2）

**题意**：同一道题 P3379，换成 dfn 序。

**核心思想**：dfn 序只长 n，区间 [dfn[u], dfn[v]]（保证 dfn[u] < dfn[v]）里深度最小的点是 LCA 下面那个儿子，答案取它的父节点。省掉一半序列长度，代价是查询里多一步取 fa。

**关键代码**

```cpp
void dfs(int u, int f){
    dfn[u] = ++cnt; seq[cnt] = u; depth[u] = depth[f] + 1; fa[u] = f;
    for (int i = headg[u]; i; i = nextg[i]){
        int v = tog[i];
        if (v == f) continue;
        dfs(v, u);
    }
}
int query(int u, int v){
    if (u == v) return u;
    int l = dfn[u], r = dfn[v];
    if (l > r) swap(l, r);            // 区间左端点那个点不能是答案
    int k = log2i[r - l];
    int a = st[k][l + 1], b = st[k][r - (1 << k) + 1];
    int son = depth[a] <= depth[b] ? seq[a] : seq[b];
    return fa[son];
}
```

**复杂度**：建表 O(n log n)，查询 O(1)，空间 O(n log n)。

**易错点**
- 区间要排除左端点的点，所以从 l+1 开始，长度是 r-l。
- u 是 v 的祖先时要特判直接返回 u。
- 递归版 5e5 链上必爆栈，提交用 Code02_DfnLCA2 的迭代版。

## C++ 移植要点

1. Java `int[]` 全部换 `vector<int>` 或全局数组，5e5 的数组别放栈。
2. Java 的 `InputStream` 快速读写成 `scanf` 或 `getchar` 自写读入，输出用 `printf`/`puts`。
3. 递归版保留，但文件头写明了 5e5 链上会爆栈，本地跑大链要加 `-Wl,--stack,268435456`。
4. 迭代版的手写栈状态机跟 Java 一一对应，栈里存的是「当前节点 + 走到第几条边」。
5. 提交洛谷时类名改 Main 的约定，C++ 版直接 main 就好。

## 正确性验证

- 四个 .cpp 全部 `g++ -std=c++17 -Wall -O2` 通过，0 warning 0 error。
- P3379 手造样例：5 点树，1-2、1-3、2-4、2-5，查询 (4,5)=2、(3,5)=1、(2,4)=2、(1,3)=1，四份代码输出一致。
- 随机小树对拍：n ≤ 10、m ≤ 20，暴力爬祖先，四份代码各 200 组全过。
- 大链 n=5e5：迭代版正常，递归版证实会 `0xC00000FD`，与文件头注释一致。

## 本集小结

LCA 两个模版，欧拉序和 dfn 序，都是「拍序 + RMQ」。记住欧拉序 2n-1、dfn 序 n，以及 dfn 序查询要多取一步 fa，这题就不会错。5e5 的规模一定要用迭代 dfs，递归只是对照。
