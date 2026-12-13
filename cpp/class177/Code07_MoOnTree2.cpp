// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code07_MoOnTree2
// 题目：树上莫队入门题（路径不同颜色数，作者提供的 C++ 版本）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code07_MoOnTree1 完全一样，输入输出用 cin / cout。
//   作者原版数组名是 nxt；本仓库统一用 next_（避开 std::next）。
//   1 <= n <= 4 * 10^4，1 <= m <= 10^5，1 <= 颜色值 <= 2 * 10^9
// 题目链接：https://www.luogu.com.cn/problem/SP10707
//           https://www.spoj.com/problems/COT2/
// 原文件  ：src/class177/Code07_MoOnTree2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MoOnTree2.cpp -o Code07_MoOnTree2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树上莫队入门题，C++版
// 一共有n个节点，每个节点给定颜色值，给定n-1条边，所有节点连成一棵树
// 一共有m条查询，格式 u v : 打印点u到点v的简单路径上，有几种不同的颜色
// 1 <= n <= 4 * 10^4
// 1 <= m <= 10^5
// 1 <= 颜色值 <= 2 * 10^9
// 测试链接 : https://www.luogu.com.cn/problem/SP10707
// 测试链接 : https://www.spoj.com/problems/COT2/

struct Code07_MoOnTree2 {

    struct Query {
        int l, r, lca, id;
    };

    static const int MAXN = 40001;

    static const int MAXM = 100001;

    static const int MAXP = 20;

    inline static int n, m;

    inline static int color[MAXN];

    inline static int sorted[MAXN];

    inline static int cntv;

    inline static Query query[MAXM];

    inline static int head[MAXN];

    inline static int to[MAXN << 1];

    inline static int next_[MAXN << 1];

    inline static int cntg;

    inline static int dep[MAXN];

    inline static int seg[MAXN << 1];

    inline static int st[MAXN];

    inline static int ed[MAXN];

    inline static int stjump[MAXN][MAXP];

    inline static int cntd;

    inline static int bi[MAXN << 1];

    inline static bool vis[MAXN];

    inline static int cnt[MAXN];

    inline static int kind;

    inline static int ans[MAXM];

    static void addEdge(int u, int v) {
        next_[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static int kth(int num) {
        int left = 1, right = cntv, mid, ret = 0;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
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
        return a.r < b.r;
    }

    static void invert(int node) {
        int val = color[node];
        if (vis[node]) {
            if (--cnt[val] == 0) {
                kind--;
            }
        } else {
            if (++cnt[val] == 1) {
                kind++;
            }
        }
        vis[node] = !vis[node];
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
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
            if (uvlca > 0) {
                invert(uvlca);
            }
            ans[id] = kind;
            if (uvlca > 0) {
                invert(uvlca);
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = color[i];
        }
        sort(sorted + 1, sorted + n + 1);
        cntv = 1;
        for (int i = 2; i <= n; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= n; i++) {
            color[i] = kth(color[i]);
        }
        int blen = (int) sqrt(cntd);
        for (int i = 1; i <= cntd; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_MoOnTree2;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::color[i];
    }
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    C::dfs(1, 0);
    for (int i = 1, u, v, uvlca; i <= C::m; i++) {
        cin >> u >> v;
        if (C::st[v] < C::st[u]) {
            swap(u, v);
        }
        uvlca = C::lca(u, v);
        if (u == uvlca) {
            C::query[i].l = C::st[u];
            C::query[i].r = C::st[v];
            C::query[i].lca = 0;
        } else {
            C::query[i].l = C::ed[u];
            C::query[i].r = C::st[v];
            C::query[i].lca = uvlca;
        }
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
