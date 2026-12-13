// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code04_LoveRunning1
// 题目：天天爱跑步（树上差分 + 两棵线段树分别合并）· 洛谷 P1600
//   n 个点的树，每个点有一个观察员，观测时刻 w[i]
//   m 个跑步者，路线 x y，出发时刻 0，从 x 跑到 y，过一条边耗时 1 秒
//   某跑步者到达 i 号点的时刻 == w[i] 时才会被 i 号点的观察员看到
//   打印每个点的观察员能看到多少人，一共 n 条打印
//   1 <= n、m、w[i] <= 3 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P1600
// 原文件  ：src/class181/Code04_LoveRunning1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code04_LoveRunning1.cpp
// 说明    ：ACM 模式，提交时把类名改成 Main。原 java 的 dfs1/calc1 会爆栈，主流程走
//           迭代 dfs2/calc2；递归版见 Code04_LoveRunning2.cpp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 天天爱跑步
// 一条 x -> y 的路线被 lca 切成两段，两段各自满足一个只和 depth 有关的等式：
//   上坡段（x 到 lca）：在点 u 时 t = dep[x] - dep[u]，
//       被看到 <=> dep[u] + w[u] == dep[x]，用 rtUp 按 dep[x] 计数；
//   下坡段（lca 到 y）：在点 u 时 t = dep[x] + dep[u] - 2*dep[lca]，
//       被看到 <=> dep[u] - w[u] == 2*dep[lca] - dep[x]，用 rtDown 按右端常量计数。
// 两棵树都做树上差分（起点 +1、lca 的父亲 / lca 各 -1），再自底向上合并。
struct Code04_LoveRunning1 {

    static const int MAXN = 300001;

    static const int MAXT = MAXN * 50;

    static const int MAXP = 20;

    inline static int n, m;
    inline static int w[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dep[MAXN];
    inline static int stjump[MAXN][MAXP];

    inline static int rtUp[MAXN];
    inline static int rtDown[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int sum[MAXT];
    inline static int cntt;

    inline static int ans[MAXN];

    // 递归改迭代需要
    inline static int ufe[MAXN][3];
    inline static int stacksize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stacksize][0] = u;
        ufe[stacksize][1] = f;
        ufe[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = ufe[stacksize][0];
        f = ufe[stacksize][1];
        e = ufe[stacksize][2];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，java 会爆栈，C++ 可以通过
    static void dfs1(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
    }

    // dfs1 改迭代
    static void dfs2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dep[u] = dep[f] + 1;
                stjump[u][0] = f;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            int tmp = a;
            a = b;
            b = tmp;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    static void up(int i) {
        sum[i] = sum[ls[i]] + sum[rs[i]];
    }

    static int add(int jobi, int jobv, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
        }
        if (l == r) {
            sum[rt] += jobv;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = add(jobi, jobv, l, mid, ls[rt]);
            } else {
                rs[rt] = add(jobi, jobv, mid + 1, r, rs[rt]);
            }
            up(rt);
        }
        return rt;
    }

    static int merge(int l, int r, int t1, int t2) {
        if (t1 == 0 || t2 == 0) {
            return t1 + t2;
        }
        if (l == r) {
            sum[t1] += sum[t2];
        } else {
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        return t1;
    }

    static int query(int jobi, int l, int r, int i) {
        if (jobi < l || jobi > r || i == 0) {
            return 0;
        }
        if (l == r) {
            return sum[i];
        }
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            return query(jobi, l, mid, ls[i]);
        } else {
            return query(jobi, mid + 1, r, rs[i]);
        }
    }

    // 递归版，java 会爆栈，C++ 可以通过
    static void calc1(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                calc1(v, u);
                rtUp[u] = merge(1, n, rtUp[u], rtUp[v]);
                rtDown[u] = merge(-n, n, rtDown[u], rtDown[v]);
            }
        }
        ans[u] = query(dep[u] + w[u], 1, n, rtUp[u]) + query(dep[u] - w[u], -n, n, rtDown[u]);
    }

    // calc1 改迭代
    static void calc2() {
        stacksize = 0;
        push(1, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f) {
                        rtUp[u] = merge(1, n, rtUp[u], rtUp[v]);
                        rtDown[u] = merge(-n, n, rtDown[u], rtDown[v]);
                    }
                }
                ans[u] = query(dep[u] + w[u], 1, n, rtUp[u]) + query(dep[u] - w[u], -n, n, rtDown[u]);
            }
        }
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c != -1 && c <= ' ');
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c != -1 && c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code04_LoveRunning1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        C::w[i] = in.nextInt();
    }
    // dfs1(1, 0);
    C::dfs2();
    for (int i = 1; i <= C::m; i++) {
        int x = in.nextInt();
        int y = in.nextInt();
        int lca = C::getLca(x, y);
        int lcafa = C::stjump[lca][0];
        C::rtUp[x] = C::add(C::dep[x], 1, 1, C::n, C::rtUp[x]);
        C::rtUp[lcafa] = C::add(C::dep[x], -1, 1, C::n, C::rtUp[lcafa]);
        C::rtDown[y] = C::add(2 * C::dep[lca] - C::dep[x], 1, -C::n, C::n, C::rtDown[y]);
        C::rtDown[lca] = C::add(2 * C::dep[lca] - C::dep[x], -1, -C::n, C::n, C::rtDown[lca]);
    }
    // calc1(1, 0);
    C::calc2();
    for (int i = 1; i <= C::n; i++) {
        printf("%d ", C::ans[i]);
    }
    printf("\n");
    return 0;
}
#endif
