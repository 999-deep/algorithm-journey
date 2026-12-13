// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code08_CandyPark2
// 题目：糖果公园（作者提供的 C++ 版本，树上带修莫队）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code08_CandyPark1 完全一样，区别是：作者 C++ 版用递归 dfs，
//   java 版怕爆栈另写了迭代版 dfs2；输入输出用 cin / cout。
//   1 <= n、m、q <= 10^5，1 <= v[i]、w[i] <= 1e6
// 题目链接：https://www.luogu.com.cn/problem/P4074
// 原文件  ：src/class177/Code08_CandyPark2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_CandyPark2.cpp -o Code08_CandyPark2
//           大数组多（约 20MB 级），Windows 下再加 "-Wl,--stack,268435456"
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 糖果公园，C++版
// 一共有n个公园，给定n-1条边，所有公园连成一棵树，c[i]为i号公园的糖果型号
// 一共有m种糖果，v[y]表示y号糖果的美味指数，给定长度为n的数组w，用于计算愉悦值
// 假设游客当前遇到了y号糖果，并且是第x次遇到，那么愉悦值会增加 v[y] * w[x]
// 随着游客遇到各种各样的糖果，愉悦值会不断上升，接下来有q条操作，操作类型如下
// 操作 0 x y : 第x号公园的糖果型号改成y
// 操作 1 x y : 游客从点x出发走过简单路径到达y，依次遇到每个公园的糖果，打印最终的愉悦值
// 1 <= n、m、q <= 10^5
// 1 <= v[i]、w[i] <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P4074

struct Code08_CandyPark2 {

    struct Query {
        int l, r, t, lca, id;
    };

    struct Update {
        int pos, val;
    };

    static const int MAXN = 100001;

    static const int MAXP = 20;

    inline static int n, m, q;

    inline static int v[MAXN];

    inline static int w[MAXN];

    inline static int c[MAXN];

    inline static int head[MAXN];

    inline static int to[MAXN << 1];

    inline static int next_[MAXN << 1];

    inline static int cntg;

    inline static Query query[MAXN];

    inline static Update update[MAXN];

    inline static int cntq, cntu;

    inline static int dep[MAXN];

    inline static int seg[MAXN << 1];

    inline static int st[MAXN];

    inline static int ed[MAXN];

    inline static int stjump[MAXN][MAXP];

    inline static int cntd;

    inline static int bi[MAXN << 1];

    inline static bool vis[MAXN];

    inline static int cnt[MAXN];

    inline static long long happy;

    inline static long long ans[MAXN];

    static void addEdge(int u, int v) {
        next_[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        seg[++cntd] = u;
        st[u] = cntd;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u], v; e > 0; e = next_[e]) {
            v = to[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
        seg[++cntd] = u;
        ed[u] = cntd;
    }

    static int lca(int a, int b) {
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

    static bool QueryCmp(Query& a, Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        if (bi[a.r] != bi[b.r]) {
            return bi[a.r] < bi[b.r];
        }
        return a.t < b.t;
    }

    static void invert(int node) {
        int candy = c[node];
        if (vis[node]) {
            happy -= 1LL * v[candy] * w[cnt[candy]--];
        } else {
            happy += 1LL * v[candy] * w[++cnt[candy]];
        }
        vis[node] = !vis[node];
    }

    static void moveTime(int tim) {
        int pos = update[tim].pos;
        int oldVal = c[pos];
        int newVal = update[tim].val;
        if (vis[pos]) {
            invert(pos);
            c[pos] = newVal;
            update[tim].val = oldVal;
            invert(pos);
        } else {
            c[pos] = newVal;
            update[tim].val = oldVal;
        }
    }

    static void compute() {
        int winl = 1, winr = 0, wint = 0;
        for (int i = 1; i <= cntq; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int jobt = query[i].t;
            int uvlca = query[i].lca;
            int id = query[i].id;
            while (winl > jobl) {
                invert(seg[--winl]);
            }
            while (winr < jobr) {
                invert(seg[++winr]);
            }
            while (winl < jobl) {
                invert(seg[winl++]);
            }
            while (winr > jobr) {
                invert(seg[winr--]);
            }
            while (wint < jobt) {
                moveTime(++wint);
            }
            while (wint > jobt) {
                moveTime(wint--);
            }
            if (uvlca > 0) {
                invert(uvlca);
            }
            ans[id] = happy;
            if (uvlca > 0) {
                invert(uvlca);
            }
        }
    }

    static void prapare() {
        int blen = max(1, (int) pow(cntd, 2.0 / 3.0));
        for (int i = 1; i <= cntd; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + cntq + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_CandyPark2;
    cin >> C::n >> C::m >> C::q;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::v[i];
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::w[i];
    }
    for (int i = 1, lu, lv; i < C::n; i++) {
        cin >> lu >> lv;
        C::addEdge(lu, lv);
        C::addEdge(lv, lu);
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::c[i];
    }
    C::dfs(1, 0);
    for (int i = 1, op, x, y; i <= C::q; i++) {
        cin >> op >> x >> y;
        if (op == 0) {
            C::cntu++;
            C::update[C::cntu].pos = x;
            C::update[C::cntu].val = y;
        } else {
            if (C::st[x] > C::st[y]) {
                swap(x, y);
            }
            int xylca = C::lca(x, y);
            if (x == xylca) {
                C::query[++C::cntq].l = C::st[x];
                C::query[C::cntq].r = C::st[y];
                C::query[C::cntq].t = C::cntu;
                C::query[C::cntq].lca = 0;
                C::query[C::cntq].id = C::cntq;
            } else {
                C::query[++C::cntq].l = C::ed[x];
                C::query[C::cntq].r = C::st[y];
                C::query[C::cntq].t = C::cntu;
                C::query[C::cntq].lca = xylca;
                C::query[C::cntq].id = C::cntq;
            }
        }
    }
    C::prapare();
    C::compute();
    for (int i = 1; i <= C::cntq; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
