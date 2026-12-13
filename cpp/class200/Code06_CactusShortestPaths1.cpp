// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code06_CactusShortestPaths1
// 题目：仙人掌最短路 · 洛谷 P5236
//   给定带权仙人掌（无自环无重边），q 次询问 x y，求两点的最短路距离。
//   1 <= n、q <= 10^4，1 <= m <= 2*10^4，边权 <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P5236
// 原文件  ：src/class200/Code06_CactusShortestPaths1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CactusShortestPaths1.cpp -o Code06_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           圆方树 + 树链剖分求 LCA；LCA 是方点时要在环上取较短的一侧。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code06_CactusShortestPaths1 {

    static const int MAXN = 50001;

    inline static int n, m, q, cntn;

    // 原图
    inline static int head1[MAXN];
    inline static int next1[MAXN];
    inline static int to1[MAXN];
    inline static int weight1[MAXN];
    inline static int cnt1;

    // 圆方树，单向边（父亲 -> 儿子）
    inline static int head2[MAXN];
    inline static int next2[MAXN];
    inline static int to2[MAXN];
    inline static int weight2[MAXN];
    inline static int cnt2;

    // tarjan 算法求圆方树
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int stasiz;

    // 环的信息
    inline static int fromWeight[MAXN];
    inline static int cycleLen[MAXN];
    inline static int cycleSum[MAXN];

    // 树链剖分
    // len[u] : 圆方树上从根到 u 的长度
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int len[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];

    static void addEdge1(int u, int v, int w) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        weight1[cnt1] = w;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v, int w) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        weight2[cnt2] = w;
        head2[u] = cnt2;
    }

    // 把「环顶 u 到 v 的这段环」缩成一个方点 cntn
    static void cycleLink(int u, int v) {
        cntn++;
        cycleSum[cntn] = fromWeight[u];
        addEdge2(u, cntn, 0);
        int tmp = stasiz;
        int pop;
        do {
            pop = sta[tmp--];
            cycleLen[pop] = cycleSum[cntn];
            cycleSum[cntn] += fromWeight[pop];
        } while (pop != v);
        do {
            pop = sta[stasiz--];
            // 方点到环上每个圆点：走环的较短一侧
            addEdge2(cntn, pop, min(cycleLen[pop], cycleSum[cntn] - cycleLen[pop]));
        } while (pop != v);
    }

    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++stasiz] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to1[e];
            int w = weight1[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                fromWeight[v] = w;
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                } else if (low[v] > dfn[u]) {
                    stasiz--;
                    addEdge2(u, v, w);
                } else {
                    cycleLink(u, v);
                }
            } else if (dfn[v] < dfn[u]) {
                fromWeight[v] = w;
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // dfs1 求 fa / dep / siz / len / 重儿子
    static void dfs1(int u, int f, int l) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        len[u] = l;
        for (int e = head2[u], v; e > 0; e = next2[e]) {
            v = to2[e];
            // 因为是单向边，所以不用判断 v != f，但这里保留模版写法
            if (v != f) {
                dfs1(v, u, len[u] + weight2[e]);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    static void dfs2(int u, int t) {
        top[u] = t;
        if (son[u] != 0) {
            dfs2(son[u], t);
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            // 因为是单向边，所以不用判断 v != fa[u]，但这里保留模版写法
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    static int lca(int a, int b) {
        while (top[a] != top[b]) {
            if (dep[top[a]] <= dep[top[b]]) {
                b = fa[top[b]];
            } else {
                a = fa[top[a]];
            }
        }
        return dep[a] <= dep[b] ? a : b;
    }

    // x 往上走到方点 square 的下面一层，返回那个儿子
    static int find(int x, int square) {
        int pre = 0;
        while (top[x] != top[square]) {
            pre = top[x];
            x = fa[pre];
        }
        return x == square ? pre : son[square];
    }

    static int query(int x, int y) {
        int ans = 0;
        int xylca = lca(x, y);
        if (xylca <= n) {
            // LCA 是圆点：都在树上，直接算
            ans = len[x] + len[y] - (len[xylca] << 1);
        } else {
            // LCA 是方点：两个点分别挂在环的两个位置 fx、fy
            int fx = find(x, xylca);
            int fy = find(y, xylca);
            ans = len[x] + len[y] - len[fx] - len[fy];
            int small = min(cycleLen[fx], cycleLen[fy]);
            int big = max(cycleLen[fx], cycleLen[fy]);
            // 环上有两条路：沿环走 (big - small)，或者走剩下的一段
            ans += min(big - small, cycleSum[xylca] - (big - small));
        }
        return ans;
    }

    static void solve() {
        cin >> n >> m >> q;
        cntn = n;
        cnt1 = 1;
        for (int i = 1, u, v, w; i <= m; i++) {
            cin >> u >> v >> w;
            addEdge1(u, v, w);
            addEdge1(v, u, w);
        }
        for (int i = 1; i <= n; i++) {
            if (dfn[i] == 0) {
                tarjan(i, 0);
            }
        }
        dfs1(1, 0, 0);
        dfs2(1, 1);
        for (int i = 1, x, y; i <= q; i++) {
            cin >> x >> y;
            cout << query(x, y) << '\n';
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code06_CactusShortestPaths1::solve();
    return 0;
}