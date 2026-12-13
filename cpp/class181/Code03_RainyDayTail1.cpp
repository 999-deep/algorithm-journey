// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code03_RainyDayTail1
// 题目：雨天的尾巴（树上差分 + 线段树合并，求每点出现次数最多的数字）· 洛谷 P4556
//   n 个节点的树，m 条路径 x y v：x 到 y 路径上每个点都收到一个数字 v
//   打印第 i 号点上收到次数最多的数字；并列取最小的；从没收到过打印 0
//   1 <= n、m、v <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4556
// 原文件  ：src/class181/Code03_RainyDayTail1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code03_RainyDayTail1.cpp
// 说明    ：ACM 模式，提交时把类名改成 Main。原 java 的 dfs1/calc1 会爆栈，主流程走
//           迭代 dfs2/calc2，与 java main 一致；递归版见 Code03_RainyDayTail2.cpp。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 雨天的尾巴
// 每个点开一棵动态开点的权值线段树，维护「数字 -> 出现次数」和区间最大词频。
// 一条路径 x-y 上的点统一 +1：树上差分
//   root[x] += 1, root[y] += 1, root[lca] -= 1, root[father(lca)] -= 1
// 再自底向上把儿子的树并进父亲，并完父亲这棵树就是「整棵子树的标记和」，
// 也就是这个点被多少条路径覆盖过；根节点的最大词频对应的数字就是答案。
struct Code03_RainyDayTail1 {

    static const int MAXN = 100001;

    static const int MAXV = 100000;

    static const int MAXT = MAXN * 50;

    static const int MAXP = 20;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dep[MAXN];
    inline static int stjump[MAXN][MAXP];

    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int maxCnt[MAXT];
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
        maxCnt[i] = max(maxCnt[ls[i]], maxCnt[rs[i]]);
    }

    static int add(int jobi, int jobv, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
        }
        if (l == r) {
            maxCnt[rt] += jobv;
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
            maxCnt[t1] += maxCnt[t2];
        } else {
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        return t1;
    }

    // 最大词频在左就进左，保证并列时拿到更小的数字
    static int query(int l, int r, int i) {
        if (l == r) {
            return l;
        }
        int mid = (l + r) >> 1;
        if (maxCnt[ls[i]] >= maxCnt[rs[i]]) {
            return query(l, mid, ls[i]);
        } else {
            return query(mid + 1, r, rs[i]);
        }
    }

    // 递归版，java 会爆栈，C++ 可以通过
    static void calc1(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                calc1(v, u);
                root[u] = merge(1, MAXV, root[u], root[v]);
            }
        }
        if (maxCnt[root[u]] == 0) {
            ans[u] = 0;
        } else {
            ans[u] = query(1, MAXV, root[u]);
        }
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
                        root[u] = merge(1, MAXV, root[u], root[v]);
                    }
                }
                if (maxCnt[root[u]] == 0) {
                    ans[u] = 0;
                } else {
                    ans[u] = query(1, MAXV, root[u]);
                }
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
    using C = Code03_RainyDayTail1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    // dfs1(1, 0);
    C::dfs2();
    for (int i = 1; i <= C::m; i++) {
        int x = in.nextInt();
        int y = in.nextInt();
        int v = in.nextInt();
        int lca = C::getLca(x, y);
        int lcafa = C::stjump[lca][0];
        C::root[x] = C::add(v, 1, 1, C::MAXV, C::root[x]);
        C::root[y] = C::add(v, 1, 1, C::MAXV, C::root[y]);
        C::root[lca] = C::add(v, -1, 1, C::MAXV, C::root[lca]);
        C::root[lcafa] = C::add(v, -1, 1, C::MAXV, C::root[lcafa]);
    }
    // calc1(1, 0);
    C::calc2();
    for (int i = 1; i <= C::n; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
