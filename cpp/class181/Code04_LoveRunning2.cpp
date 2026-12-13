// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code04_LoveRunning2
// 题目：天天爱跑步（树上差分 + 两棵线段树分别合并）· 洛谷 P1600
//   1 <= n、m、w[i] <= 3 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P1600
// 原文件  ：src/class181/Code04_LoveRunning2.java（作者 C++ 版，整段以注释形式保存）
// 编译    ：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" Code04_LoveRunning2.cpp
// 说明    ：与 1 号文件逻辑完全一样，dfs 与自底向上合并都用递归（作者原版写法）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_LoveRunning2 {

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
        for (int e = head[u]; e; e = nxt[e]) {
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

    static void calc(int u, int fa) {
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                calc(v, u);
                rtUp[u] = merge(1, n, rtUp[u], rtUp[v]);
                rtDown[u] = merge(-n, n, rtDown[u], rtDown[v]);
            }
        }
        ans[u] = query(dep[u] + w[u], 1, n, rtUp[u]) + query(dep[u] - w[u], -n, n, rtDown[u]);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code04_LoveRunning2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::w[i];
    }
    C::dfs(1, 0);
    for (int i = 1, x, y; i <= C::m; i++) {
        cin >> x >> y;
        int lca = C::getLca(x, y);
        int lcafa = C::stjump[lca][0];
        C::rtUp[x] = C::add(C::dep[x], 1, 1, C::n, C::rtUp[x]);
        C::rtUp[lcafa] = C::add(C::dep[x], -1, 1, C::n, C::rtUp[lcafa]);
        C::rtDown[y] = C::add(2 * C::dep[lca] - C::dep[x], 1, -C::n, C::n, C::rtDown[y]);
        C::rtDown[lca] = C::add(2 * C::dep[lca] - C::dep[x], -1, -C::n, C::n, C::rtDown[lca]);
    }
    C::calc(1, 0);
    for (int i = 1; i <= C::n; i++) {
        cout << C::ans[i] << ' ';
    }
    return 0;
}
#endif
