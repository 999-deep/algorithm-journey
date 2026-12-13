// ============================================================
// 第 195 集【挺难】线段树优化建图  ·  Code07_BeautifulTreeST1
// 题目：美丽的树（Codeforces 1904F / 洛谷 CF1904F）
//   n 个点的树，1 为根。要给出 1~n 的一个排列（值互不相同）满足 m 条关系：
//     1 a b c：a~b 路径上最小值必须是 c 这个点
//     2 a b c：a~b 路径上最大值必须是 c 这个点
//   （保证 c 在 a~b 路径上）。有解输出任意一组合法赋值，无解输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/CF1904F
// 原文件  ：src/class195/Code07_BeautifulTreeST1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_BeautifulTreeST1.cpp -o Code07_1
// 说明    ：用「树上倍增」代替线段树优化建图（上一份 Code06 是树链剖分）。
//           倍增表带两层图：stout（2^p 段 -> 上层，出）和 stin（上层 -> 2^p 段，入）。
//           这样一条路径可以拆成 O(log n) 个倍增段，直接连边。
//           「最小值是 c」= 用 c 去连两段 a->near(a,c)、b->near(b,c) 的入表；
//           「最大值是 c」= 用两段出表连到 c。
//           【递归深度】build 递归深度 O(n)（链），原 java 就是递归；
//           这里保留递归不改迭代，栈小时需自行处理。
//           下标压平：idx(u,p) = u*MAXP+p，节省空间也省 vector。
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

struct Code07_BeautifulTreeST1 {

    static const int MAXN = 200001;
    static const int MAXT = MAXN * 41;
    static const int MAXE = MAXN * 201;
    static const int MAXP = 17;
    static const int MAXK = MAXN * MAXP;
    static inline int n, m;

    // 原树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    static inline int cnt1;

    // 关系图
    inline static int indegree[MAXT];
    inline static int head2[MAXT];
    inline static int next2[MAXE];
    inline static int to2[MAXE];
    static inline int cnt2;

    // 树上倍增
    inline static int dep[MAXN];
    inline static int dfn[MAXN];
    inline static int siz[MAXN];
    inline static int stjump[MAXK];
    static inline int cntd;

    // 倍增优化建图，出表和入表
    inline static int stout[MAXK];
    inline static int stin[MAXK];
    static inline int cntt;

    // 拓扑排序
    inline static int que[MAXT];
    inline static int ans[MAXN];

    static int idx(int u, int p) {
        return u * MAXP + p;
    }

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

    static void build(int u, int fa) {
        dep[u] = dep[fa] + 1;
        dfn[u] = ++cntd;
        siz[u] = 1;
        stjump[idx(u, 0)] = fa;
        stout[idx(u, 0)] = ++cntt;
        addEdge2(u, cntt);
        addEdge2(fa, cntt);
        stin[idx(u, 0)] = ++cntt;
        addEdge2(cntt, u);
        addEdge2(cntt, fa);
        for (int p = 1; p < MAXP; p++) {
            stjump[idx(u, p)] = stjump[idx(stjump[idx(u, p - 1)], p - 1)];
            stout[idx(u, p)] = ++cntt;
            addEdge2(stout[idx(u, p - 1)], cntt);
            addEdge2(stout[idx(stjump[idx(u, p - 1)], p - 1)], cntt);
            stin[idx(u, p)] = ++cntt;
            addEdge2(cntt, stin[idx(u, p - 1)]);
            addEdge2(cntt, stin[idx(stjump[idx(u, p - 1)], p - 1)]);
        }
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (v != fa) {
                build(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static bool isAncestor(int a, int b) {
        return dfn[a] <= dfn[b] && dfn[b] < dfn[a] + siz[a];
    }

    static int kthAncestor(int x, int k) {
        for (int p = 0; p < MAXP; p++) {
            if (((k >> p) & 1) != 0) {
                x = stjump[idx(x, p)];
            }
        }
        return x;
    }

    // x 往 y 的方向走一步
    static int nearest(int x, int y) {
        if (isAncestor(y, x)) {
            return kthAncestor(x, dep[x] - dep[y] - 1);
        } else {
            return stjump[idx(y, 0)];
        }
    }

    // 路径 x~y 上所有点 -> c
    static void pathOut(int x, int y, int c) {
        if (dep[x] < dep[y]) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        addEdge2(y, c);
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[idx(x, p)]] >= dep[y]) {
                addEdge2(stout[idx(x, p)], c);
                x = stjump[idx(x, p)];
            }
        }
        if (x == y) {
            return;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[idx(x, p)] != stjump[idx(y, p)]) {
                addEdge2(stout[idx(x, p)], c);
                addEdge2(stout[idx(y, p)], c);
                x = stjump[idx(x, p)];
                y = stjump[idx(y, p)];
            }
        }
        addEdge2(stout[idx(x, 0)], c);
    }

    // c -> 路径 x~y 上所有点
    static void pathIn(int x, int y, int c) {
        if (dep[x] < dep[y]) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        addEdge2(c, y);
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[idx(x, p)]] >= dep[y]) {
                addEdge2(c, stin[idx(x, p)]);
                x = stjump[idx(x, p)];
            }
        }
        if (x == y) {
            return;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[idx(x, p)] != stjump[idx(y, p)]) {
                addEdge2(c, stin[idx(x, p)]);
                addEdge2(c, stin[idx(y, p)]);
                x = stjump[idx(x, p)];
                y = stjump[idx(y, p)];
            }
        }
        addEdge2(c, stin[idx(x, 0)]);
    }

    // 最小值是 c：c 到 a、b 两段（都不含 c）
    static void pathMin(int a, int b, int c) {
        if (a != c) {
            pathIn(a, nearest(a, c), c);
        }
        if (b != c) {
            pathIn(b, nearest(b, c), c);
        }
    }

    // 最大值是 c：a、b 两段（都不含 c）到 c
    static void pathMax(int a, int b, int c) {
        if (a != c) {
            pathOut(a, nearest(a, c), c);
        }
        if (b != c) {
            pathOut(b, nearest(b, c), c);
        }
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
                ans[u] = ++val;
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
    using C = Code07_BeautifulTreeST1;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::cntt = C::n;
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    C::build(1, 1);
    for (int i = 1, op, a, b, c; i <= C::m; i++) {
        op = in.nextInt();
        a = in.nextInt();
        b = in.nextInt();
        c = in.nextInt();
        if (op == 1) {
            C::pathMin(a, b, c);
        } else {
            C::pathMax(a, b, c);
        }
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