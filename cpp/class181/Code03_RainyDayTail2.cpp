// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code03_RainyDayTail2
// 题目：雨天的尾巴（树上差分 + 线段树合并，求每点出现次数最多的数字）· 洛谷 P4556
//   1 <= n、m、v <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4556
// 原文件  ：src/class181/Code03_RainyDayTail2.java（作者 C++ 版，整段以注释形式保存）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code03_RainyDayTail2.cpp
// 说明    ：与 1 号文件逻辑完全一样，dfs 与自底向上合并都用递归（作者原版写法）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_RainyDayTail2 {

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

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            swap(a, b);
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

    static void calc(int u, int fa) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                calc(v, u);
                root[u] = merge(1, MAXV, root[u], root[v]);
            }
        }
        if (maxCnt[root[u]] == 0) {
            ans[u] = 0;
        } else {
            ans[u] = query(1, MAXV, root[u]);
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code03_RainyDayTail2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::dfs(1, 0);
    for (int i = 1, x, y, v; i <= C::m; i++) {
        cin >> x >> y >> v;
        int lca = C::getLca(x, y);
        int lcafa = C::stjump[lca][0];
        C::root[x] = C::add(v, 1, 1, C::MAXV, C::root[x]);
        C::root[y] = C::add(v, 1, 1, C::MAXV, C::root[y]);
        C::root[lca] = C::add(v, -1, 1, C::MAXV, C::root[lca]);
        C::root[lcafa] = C::add(v, -1, 1, C::MAXV, C::root[lcafa]);
    }
    C::calc(1, 0);
    for (int i = 1; i <= C::n; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
