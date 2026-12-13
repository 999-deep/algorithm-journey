// ============================================================
// 第 199 集【必备】基环树 · Code07_ShortestDistance_java_1
// 题目：最短距离（洛谷 P4949）
//   图有 n 个点、n 条无向边，带边权，是一棵基环树。
//   m 个操作：1 x y 把第 x 条边权改成 y；2 x y 查 x、y 最短路。
//   1 <= n <= 10^5+6，1 <= m <= 1e5，0 <= 边权 <= 5000
// 题目链接：https://www.luogu.com.cn/problem/P4949
// 原文件  ：src/class199/Code07_ShortestDistance_java_1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_ShortestDistance_java_1.cpp -o Code07j
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           巧妙解法：只断掉环上一条边 skipEdge 变成树，树链剖分 +
//           树状数组，答案 = min(不走环边, 绕 node1 一侧, 绕 node2 一侧)。
//           dfs1/dfs2/dfs3 递归，链状基环树 n=1e5 深，保留原写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_ShortestDistance_java_1 {

    static const int MAXN = 100007;

    inline static int n, m;
    inline static int u[MAXN];
    inline static int v[MAXN];
    inline static int w[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int cntd;
    inline static int node1, node2, skipEdge;

    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];

    inline static int tree[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static void dfs1(int u) {
        dfn[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                dfs1(v);
            } else if (dfn[u] < dfn[v]) {
                node1 = u;
                node2 = v;
                skipEdge = (e + 1) >> 1;
            }
        }
    }

    static void dfs2(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if ((e + 1) >> 1 != skipEdge && v != f) {
                dfs2(v, u);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    static void dfs3(int u, int t) {
        top[u] = t;
        dfn[u] = ++cntd;
        if (son[u] != 0) {
            dfs3(son[u], t);
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if ((e + 1) >> 1 != skipEdge && v != fa[u] && v != son[u]) {
                dfs3(v, v);
            }
        }
    }

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int i, int v) {
        while (i <= n) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    static int query(int i) {
        int ans = 0;
        while (i >= 1) {
            ans += tree[i];
            i -= lowbit(i);
        }
        return ans;
    }

    static int sum(int l, int r) {
        if (l > r) {
            return 0;
        }
        return query(r) - query(l - 1);
    }

    static void prepare() {
        dfs1(1);
        cntd = 0;
        dfs2(1, 0);
        dfs3(1, 1);
        for (int i = 1; i <= n; i++) {
            if (i != skipEdge) {
                add(max(dfn[u[i]], dfn[v[i]]), w[i]);
            }
        }
    }

    static void setEdge(int edge, int val) {
        if (edge != skipEdge) {
            add(max(dfn[u[edge]], dfn[v[edge]]), val - w[edge]);
        }
        w[edge] = val;
    }

    static int jump(int x, int y) {
        int ans = 0;
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) {
                ans += sum(dfn[top[y]], dfn[y]);
                y = fa[top[y]];
            } else {
                ans += sum(dfn[top[x]], dfn[x]);
                x = fa[top[x]];
            }
        }
        if (dfn[x] < dfn[y]) {
            ans += sum(dfn[x] + 1, dfn[y]);
        } else {
            ans += sum(dfn[y] + 1, dfn[x]);
        }
        return ans;
    }

    static int getDistance(int x, int y) {
        int p1 = jump(x, y);
        int p2 = jump(x, node1) + w[skipEdge] + jump(node2, y);
        int p3 = jump(x, node2) + w[skipEdge] + jump(node1, y);
        return min(p1, min(p2, p3));
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_ShortestDistance_java_1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::u[i] >> C::v[i] >> C::w[i];
        C::addEdge(C::u[i], C::v[i]);
        C::addEdge(C::v[i], C::u[i]);
    }
    C::prepare();
    for (int i = 1, op, x, y; i <= C::m; i++) {
        cin >> op >> x >> y;
        if (op == 1) {
            C::setEdge(x, y);
        } else {
            cout << C::getDistance(x, y) << '\n';
        }
    }
    return 0;
}
#endif