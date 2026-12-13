// ============================================================
// 第 199 集【必备】基环树 · Code07_ShortestDistance_java_2
// 题目：最短距离（洛谷 P4949）
//   图有 n 个点、n 条无向边，带边权，是一棵基环树。
//   m 个操作：1 x y 把第 x 条边权改成 y；2 x y 查 x、y 最短路。
//   1 <= n <= 10^5+6，1 <= m <= 1e5，0 <= 边权 <= 5000
// 题目链接：https://www.luogu.com.cn/problem/P4949
// 原文件  ：src/class199/Code07_ShortestDistance_java_2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_ShortestDistance_java_2.cpp -o Code07j2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           好想的解法：每个环上点带着分树做树链剖分（dfn 1..n），
//           环上的边额外编号（dfn n+1..cntd），全塞进一个树状数组。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_ShortestDistance_java_2 {

    static const int MAXN = 100007;

    inline static int n, m;
    inline static int u[MAXN];
    inline static int v[MAXN];
    inline static int w[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    // 基环树找环
    inline static int dfn[MAXN];
    inline static int cntd;
    inline static int from[MAXN];
    inline static bool cycle[MAXN];
    inline static int arr[MAXN];
    inline static int cnta;

    // 环上的边，确定归属，不是环上的边，这个信息没用
    inline static int cycleEdgeTo[MAXN];
    // 环上的点依次分配编号，继续cntd自增获得编号
    inline static int cycleId[MAXN];
    // 记录每个节点属于哪棵分树，分树的头一定是环上节点
    inline static int belong[MAXN];

    // 树链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];

    // 所有分树节点的dfn序号范围[1, n]
    // 环上节点会额外再次编号，范围[n+1, cntd]
    inline static int tree[MAXN << 1];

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
                from[v] = u;
                cycleEdgeTo[(e + 1) >> 1] = v;
                dfs1(v);
            } else if (dfn[u] < dfn[v]) {
                cycleEdgeTo[(e + 1) >> 1] = u;
                cycle[u] = true;
                arr[++cnta] = u;
                for (int i = v; i != u; i = from[i]) {
                    cycle[i] = true;
                    arr[++cnta] = i;
                }
            }
        }
    }

    static void dfs2(int u, int f, int h) {
        belong[u] = h;
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if (!cycle[v] && v != f) {
                dfs2(v, u, h);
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
            if (!cycle[v] && v != fa[u] && v != son[u]) {
                dfs3(v, v);
            }
        }
    }

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int i, int v) {
        while (i <= cntd) {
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

    static int edgeToNode(int i) {
        if (cycle[u[i]] && cycle[v[i]]) {
            return cycleId[cycleEdgeTo[i]];
        } else {
            return max(dfn[u[i]], dfn[v[i]]);
        }
    }

    static void prepare() {
        dfs1(1);
        cntd = 0;
        for (int i = 1; i <= cnta; i++) {
            dfs2(arr[i], 0, arr[i]);
            dfs3(arr[i], arr[i]);
        }
        for (int i = 1; i <= cnta; i++) {
            cycleId[arr[i]] = ++cntd;
        }
        for (int i = 1; i <= n; i++) {
            add(edgeToNode(i), w[i]);
        }
    }

    static void setEdge(int edge, int val) {
        add(edgeToNode(edge), val - w[edge]);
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
        if (belong[x] == belong[y]) {
            return jump(x, y);
        } else {
            int a = min(cycleId[belong[x]], cycleId[belong[y]]);
            int b = max(cycleId[belong[x]], cycleId[belong[y]]);
            int p1 = sum(a, b - 1);
            int p2 = sum(n + 1, cntd) - p1;
            return jump(x, belong[x]) + jump(y, belong[y]) + min(p1, p2);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_ShortestDistance_java_2;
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