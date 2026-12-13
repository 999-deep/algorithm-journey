// ============================================================
// 第 202 集【挺难】动态树LCT · Code04_TreeDyeing1
// 题目：树点涂色 · 洛谷 P3703 [SDOI2017]
//   n 个点的树，1 号是根，初始所有点颜色互不相同。路径权值 = 路径上颜色数。
//     1 x     把根到 x 的路径整体染成一种没用过的新颜色
//     2 x y   查询 x~y 的路径权值
//     3 x     在 x 子树里选一个点，使「该点到根的路径权值」最大，输出这个最大值
// 题目链接：https://www.luogu.com.cn/problem/P3703
// 原文件  ：src/class202/Code04_TreeDyeing1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TreeDyeing1.cpp -o Code04
// 说明    ：ACM 模式，提交时把类名改成 Main。本文件由 java 版逐行转写。
//            关键：把「同色段」看成 LCT 的实链，access 换 preferred child 的同时
//            用线段树在子树区间上做 +1 / -1，把颜色数变成「到根的权值和」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_TreeDyeing1 {

    static constexpr int MAXN = 100001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    // 树链剖分
    inline static int pa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];
    inline static int dfn[MAXN];
    inline static int seg[MAXN];
    inline static int cntd;

    // 辅助 splay（实链 = 一段同色路径）
    inline static int fa[MAXN];
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int mostl[MAXN]; // 子树里最靠左（最靠上）的节点

    // 线段树，维护 dfn 区间上的最大值
    inline static int maxVal[MAXN << 2];
    inline static int addTag[MAXN << 2];

    // 递归改迭代需要的显式栈
    inline static int stau[MAXN];
    inline static int staf[MAXN];
    inline static int stat[MAXN];
    inline static int stae[MAXN];
    inline static int stacksize, u, f, t, e;

    static void push(int u, int f, int t, int e) {
        stau[stacksize] = u;
        staf[stacksize] = f;
        stat[stacksize] = t;
        stae[stacksize] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stau[stacksize];
        f = staf[stacksize];
        t = stat[stacksize];
        e = stae[stacksize];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，留着对照，main 里用的是下面的迭代版
    static void dfs1(int u, int f) {
        pa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head[u], v; e != 0; e = nxt[e]) {
            v = to[e];
            if (v != f) {
                dfs1(v, u);
                siz[u] += siz[v];
                if (siz[v] > siz[son[u]]) {
                    son[u] = v;
                }
            }
        }
    }

    // 递归版，同上
    static void dfs2(int u, int t) {
        top[u] = t;
        dfn[u] = ++cntd;
        seg[cntd] = u;
        if (son[u] != 0) {
            dfs2(son[u], t);
        }
        for (int e = head[u], v; e != 0; e = nxt[e]) {
            v = to[e];
            if (v != pa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    // 树剖 dfs1 的迭代版：n 到 1e5，链状树递归会炸栈
    static void dfs3(int cur, int father) {
        stacksize = 0;
        push(cur, father, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                // 第一次访问这个点：初始化，再从第一条边开始扫
                pa[u] = f;
                dep[u] = dep[f] + 1;
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                // 先把自己压回去（下次接着扫下一条边），再压儿子
                push(u, f, 0, e);
                if (to[e] != f) {
                    push(to[e], u, 0, -1);
                }
            } else {
                // 儿子都处理完了，汇总重儿子
                for (int ei = head[u], v; ei != 0; ei = nxt[ei]) {
                    v = to[ei];
                    if (v != f) {
                        siz[u] += siz[v];
                        if (siz[v] > siz[son[u]]) {
                            son[u] = v;
                        }
                    }
                }
            }
        }
    }

    // 树剖 dfs2 的迭代版
    static void dfs4(int cur, int curt) {
        stacksize = 0;
        push(cur, 0, curt, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                // 进入 u：定 dfn，再把重儿子和自己（续扫轻儿子）压栈
                top[u] = t;
                dfn[u] = ++cntd;
                seg[cntd] = u;
                if (son[u] != 0) {
                    push(u, 0, t, -2); // -2 表示「重新从 head 扫轻儿子」
                    push(son[u], 0, t, -1);
                }
                continue;
            } else if (e == -2) {
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, 0, t, e);
                if (to[e] != pa[u] && to[e] != son[u]) {
                    push(to[e], 0, to[e], -1);
                }
            }
        }
    }

    static int lca(int x, int y) {
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) {
                y = pa[top[y]];
            } else {
                x = pa[top[x]];
            }
        }
        return dep[x] < dep[y] ? x : y;
    }

    static void up(int x) {
        mostl[x] = ls[x] == 0 ? x : mostl[ls[x]];
    }

    static bool isroot(int x) {
        return ls[fa[x]] != x && rs[fa[x]] != x;
    }

    static int lr(int x) {
        return ls[fa[x]] == x ? 0 : 1;
    }

    static void rotate(int x) {
        int f = fa[x], g = fa[f];
        if (lr(x) == 0) {
            ls[f] = rs[x];
            if (ls[f] != 0) {
                fa[ls[f]] = f;
            }
            rs[x] = f;
        } else {
            rs[f] = ls[x];
            if (rs[f] != 0) {
                fa[rs[f]] = f;
            }
            ls[x] = f;
        }
        if (!isroot(f)) {
            if (lr(f) == 0) {
                ls[g] = x;
            } else {
                rs[g] = x;
            }
        }
        fa[f] = x;
        fa[x] = g;
        up(f);
        up(x);
    }

    static void splay(int x) {
        while (!isroot(x)) {
            int f = fa[x];
            if (!isroot(f)) {
                if (lr(x) == lr(f)) {
                    rotate(f);
                } else {
                    rotate(x);
                }
            }
            rotate(x);
        }
    }

    static void upSeg(int i) {
        maxVal[i] = max(maxVal[i << 1], maxVal[i << 1 | 1]);
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            maxVal[i] = dep[seg[l]];
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            upSeg(i);
        }
    }

    static void lazy(int i, int v) {
        maxVal[i] += v;
        addTag[i] += v;
    }

    static void down(int i) {
        if (addTag[i] != 0) {
            lazy(i << 1, addTag[i]);
            lazy(i << 1 | 1, addTag[i]);
            addTag[i] = 0;
        }
    }

    static void add(int jobl, int jobr, int jobv, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            lazy(i, jobv);
        } else {
            down(i);
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                add(jobl, jobr, jobv, l, mid, i << 1);
            }
            if (jobr > mid) {
                add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
            }
            upSeg(i);
        }
    }

    static int query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return maxVal[i];
        }
        down(i);
        int mid = (l + r) >> 1;
        int ans = 0;
        if (jobl <= mid) {
            ans = max(ans, query(jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            ans = max(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return ans;
    }

    // 以 x 为根的子树，所有点的点权加上 v
    static void add(int x, int v) {
        add(dfn[x], dfn[x] + siz[x] - 1, v, 1, n, 1);
    }

    // 根节点到 x 的路径涂新颜色：改写 access，换 preferred child 时
    // 旧的那截子树颜色数整体 +1，新接上的那截整体 -1
    static void access(int x) {
        for (int y = 0; x != 0; y = x, x = fa[x]) {
            splay(x);
            if (rs[x] != 0) {
                add(mostl[rs[x]], 1);
            }
            if (y != 0) {
                add(mostl[y], -1);
            }
            rs[x] = y;
            up(x);
        }
    }

    static int pathQuery(int x, int y) {
        int xylca = lca(x, y);
        int a = query(dfn[x], dfn[x], 1, n, 1);
        int b = query(dfn[y], dfn[y], 1, n, 1);
        int c = query(dfn[xylca], dfn[xylca], 1, n, 1);
        return a + b - (2 * c) + 1;
    }

    static int subtreeQuery(int x) {
        return query(dfn[x], dfn[x] + siz[x] - 1, 1, n, 1);
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_TreeDyeing1;
    cin >> C::n >> C::m;
    for (int i = 1, x, y; i < C::n; i++) {
        cin >> x >> y;
        C::addEdge(x, y);
        C::addEdge(y, x);
    }
    // 原 java 里递归版 dfs1/dfs2 被注释掉了，n=1e5 的链会爆栈
    C::dfs3(1, 0);
    C::dfs4(1, 1);
    C::build(1, C::n, 1);
    for (int i = 1; i <= C::n; i++) {
        C::fa[i] = C::pa[i];
        C::mostl[i] = i;
    }
    for (int i = 1, op, x, y; i <= C::m; i++) {
        cin >> op >> x;
        if (op == 1) {
            C::access(x);
        } else if (op == 2) {
            cin >> y;
            cout << C::pathQuery(x, y) << '\n';
        } else {
            cout << C::subtreeQuery(x) << '\n';
        }
    }
    return 0;
}
#endif