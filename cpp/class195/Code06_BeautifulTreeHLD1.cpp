// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code06_BeautifulTreeHLD1
// 题目：美丽的树（Codeforces 1904F / 洛谷 CF1904F）
//   n 个点的树，1 为根。要给出 1~n 的一个排列（值互不相同）满足 m 条关系：
//     1 a b c：a~b 路径上最小值必须是 c 这个点
//     2 a b c：a~b 路径上最大值必须是 c 这个点
//   （保证 c 在 a~b 路径上）。有解输出任意一组合法赋值，无解输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/CF1904F
// 原文件  ：src/class195/Code06_BeautifulTreeHLD1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_BeautifulTreeHLD1.cpp -o Code06_1
// 说明    ：值小 -> 值大建一条有向边（关系图必须无环，拓扑序即赋值）。
//           「路径最小值是 c」= c 到路径其余部分各连一条 c->x（c 比它们都小）
//           「路径最大值是 c」= 其余部分各连一条 x->c。
//           路径拆成 O(log n) 个连续 dfs 序区间，用树链剖分 + 线段树优化建图：
//           出树（点->区间，子->父）给 rangeToX 用；入树（区间->点，父->子）给 xToRange 用。
//           【递归深度】dfs1/dfs2 在链状树上深度 O(n)，原 java 就是递归，
//           这里保留递归不改迭代；若评测栈小需自行改迭代或调大栈。
//           拓扑时只有真实点(u<=n)才赋值，ans[seg[u]] = ++val。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 读写工具类（照原 java 的 FastReader 转写）
struct FastReader {
    static const int SZ = 1 << 16;
    char buffer[SZ];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int)fread(buffer, 1, SZ, stdin);
            ptr = 0;
            if (len <= 0) {
                return -1;
            }
        }
        return (unsigned char)buffer[ptr++];
    }

    int nextInt() {
        int c;
        do {
            c = readByte();
        } while (c <= ' ' && c != -1);
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c > ' ' && c != -1) {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

struct Code06_BeautifulTreeHLD1 {

    static const int MAXN = 200001;
    static const int MAXT = MAXN * 10;
    static const int MAXE = MAXN * 50;
    static inline int n, m;

    // 原始的树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    static inline int cnt1;

    // 关系图，x -> y 表示 x 的值严格小于 y 的值
    inline static int indegree[MAXT];
    inline static int head2[MAXT];
    inline static int next2[MAXE];
    inline static int to2[MAXE];
    static inline int cnt2;

    // 线段树优化建图，出树和入树
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    static inline int rootOut, rootIn;
    static inline int cntt;

    // 树链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];
    inline static int dfn[MAXN];
    inline static int seg[MAXN];
    static inline int cntd;

    // 拓扑排序
    inline static int que[MAXT];
    inline static int ans[MAXN];

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v) {
        indegree[v]++;
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        head2[u] = cnt2;
    }

    // 出树：子 -> 父，表示「点集能走到这个区间节点」
    static int buildOut(int l, int r) {
        int rt;
        if (l == r) {
            rt = l;
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = buildOut(l, mid);
            rs[rt] = buildOut(mid + 1, r);
            addEdge2(ls[rt], rt);
            addEdge2(rs[rt], rt);
        }
        return rt;
    }

    // 入树：父 -> 子，表示「这个区间节点能走到点集」
    static int buildIn(int l, int r) {
        int rt;
        if (l == r) {
            rt = l;
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = buildIn(l, mid);
            rs[rt] = buildIn(mid + 1, r);
            addEdge2(rt, ls[rt]);
            addEdge2(rt, rs[rt]);
        }
        return rt;
    }

    // 点 jobx -> 区间 [jobl, jobr]，走入树
    static void xToRange(int jobx, int jobl, int jobr, int l, int r, int i) {
        if (jobl > jobr) {
            return;
        }
        if (jobl <= l && r <= jobr) {
            addEdge2(jobx, i);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                xToRange(jobx, jobl, jobr, l, mid, ls[i]);
            }
            if (jobr > mid) {
                xToRange(jobx, jobl, jobr, mid + 1, r, rs[i]);
            }
        }
    }

    // 区间 [jobl, jobr] -> 点 jobx，走出树
    static void rangeToX(int jobl, int jobr, int jobx, int l, int r, int i) {
        if (jobl > jobr) {
            return;
        }
        if (jobl <= l && r <= jobr) {
            addEdge2(i, jobx);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                rangeToX(jobl, jobr, jobx, l, mid, ls[i]);
            }
            if (jobr > mid) {
                rangeToX(jobl, jobr, jobx, mid + 1, r, rs[i]);
            }
        }
    }

    // 递归求重儿子
    static void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head1[u], v; e > 0; e = next1[e]) {
            v = to1[e];
            if (v != f) {
                dfs1(v, u);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    // 递归分配 dfs 序，重链连续
    static void dfs2(int u, int t) {
        top[u] = t;
        dfn[u] = ++cntd;
        seg[cntd] = u;
        if (son[u] == 0) {
            return;
        }
        dfs2(son[u], t);
        for (int e = head1[u], v; e > 0; e = next1[e]) {
            v = to1[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    // 一段连续 dfs 序区间上的关系
    static void pathSet(int op, int x, int y, int z) {
        if (op == 1) {
            // 最小值是 z：z -> 其余所有点
            if (x <= z && z <= y) {
                xToRange(z, x, z - 1, 1, n, rootIn);
                xToRange(z, z + 1, y, 1, n, rootIn);
            } else {
                xToRange(z, x, y, 1, n, rootIn);
            }
        } else {
            // 最大值是 z：其余所有点 -> z
            if (x <= z && z <= y) {
                rangeToX(x, z - 1, z, 1, n, rootOut);
                rangeToX(z + 1, y, z, 1, n, rootOut);
            } else {
                rangeToX(x, y, z, 1, n, rootOut);
            }
        }
    }

    // 树链剖分把 a~b 路径拆成若干连续区间
    static void link(int op, int a, int b, int c) {
        while (top[a] != top[b]) {
            if (dep[top[a]] < dep[top[b]]) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            pathSet(op, dfn[top[a]], dfn[a], dfn[c]);
            a = fa[top[a]];
        }
        pathSet(op, min(dfn[a], dfn[b]), max(dfn[a], dfn[b]), dfn[c]);
    }

    static bool topo() {
        int qi = 1, qsiz = 0;
        for (int i = 1; i <= cntt; i++) {
            if (indegree[i] == 0) {
                que[++qsiz] = i;
            }
        }
        int val = 0;
        while (qi <= qsiz) {
            int u = que[qi++];
            if (u <= n) {
                ans[seg[u]] = ++val;
            }
            for (int e = head2[u]; e > 0; e = next2[e]) {
                int v = to2[e];
                if (--indegree[v] == 0) {
                    que[++qsiz] = v;
                }
            }
        }
        return qsiz == cntt;
    }

};

#ifndef NO_MAIN
int main() {
    FastReader in;
    using C = Code06_BeautifulTreeHLD1;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::cntt = C::n;
    C::rootOut = C::buildOut(1, C::n);
    C::rootIn = C::buildIn(1, C::n);
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    C::dfs1(1, 0);
    C::dfs2(1, 1);
    for (int i = 1, op, a, b, c; i <= C::m; i++) {
        op = in.nextInt();
        a = in.nextInt();
        b = in.nextInt();
        c = in.nextInt();
        C::link(op, a, b, c);
    }
    bool check = C::topo();
    if (check) {
        for (int i = 1; i <= C::n; i++) {
            cout << C::ans[i] << " ";
        }
        cout << '\n';
    } else {
        cout << -1 << '\n';
    }
    return 0;
}
#endif