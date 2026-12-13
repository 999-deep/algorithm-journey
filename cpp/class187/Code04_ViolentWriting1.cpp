// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code04_ViolentWriting1
// 题目：暴力写挂（洛谷 P4565 / LOJ 2553）
//   两棵树 t1、t2 都有 n 个节点，都以 1 号节点作为树头，
//   各自给定 n-1 条边以及每条边的边权，边权可能为负数。
//   在 t1 中 x 到树头的距离记为 dis1(x)，在 t2 中记为 dis2(x)；
//   lca1 是 t1 上的 LCA，lca2 是 t2 上的 LCA。
//   点对 (x,y)（要求 x <= y）的指标 =
//       dis1(x) + dis1(y) - dis1(lca1(x, y)) - dis2(lca2(x, y))
//   打印这个指标的最大值。1 <= n <= 366666
// 题目链接：https://www.luogu.com.cn/problem/P4565
// 原文件  ：src/class187/Code04_ViolentWriting1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_ViolentWriting1.cpp -o Code04_1
// 说明    ：java 这份逻辑一定对，但要过题得把一堆递归改成迭代，作者索性没改；
//           C++ 版（Code04_ViolentWriting2）递归直接能过。两份逻辑完全一样。
//           注意：compute/dfs/mergeTree 都是递归，链状树深度可达 n，
//           Windows 默认 1MB 栈跑满数据会爆，提交时用 -Wl,--stack,268435456。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 做法（边分树 + 可持久化线段树合并）：
// 1）t1 三度化后做边分治，每个点得到一条 01 串（每层往重心边哪一侧走）
// 2）把这些点按「01 串」建成可持久化线段树（边分树），t2 上做 DFS 合并
// 3）合并两棵边分树时，一个在左一个在右才构成跨重心边的点对，
//    用 lmax/rmax（到重心边两端的最大距离）直接更新答案
// 4）全程算的是 2 倍答案，最后 >> 1 输出
struct Code04_ViolentWriting1 {

    inline static const int MAXN = 366667;
    inline static const int MAXM = MAXN << 1;
    inline static const int MAXT = 10000001;
    inline static const ll INF = 1LL << 50;
    inline static int n, cntn;

    // 原树 t1
    inline static int head0[MAXN];
    inline static int next0[MAXN << 1];
    inline static int to0[MAXN << 1];
    inline static int weight0[MAXN << 1];
    inline static int cnt0;

    // 三度化之后的 t1
    inline static int head1[MAXM];
    inline static int next1[MAXM << 1];
    inline static int to1[MAXM << 1];
    inline static int weight1[MAXM << 1];
    inline static int cnt1;

    // t2
    inline static int head2[MAXN];
    inline static int next2[MAXN << 1];
    inline static int to2[MAXN << 1];
    inline static int weight2[MAXN << 1];
    inline static int cnt2;

    inline static ll dis1[MAXN];

    inline static bool vis[MAXM];
    inline static int siz[MAXM];

    // 可持久化边分树
    inline static int up[MAXN];
    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static ll lmax[MAXT];
    inline static ll rmax[MAXT];
    inline static int cntt;

    inline static ll ans;

    static void addEdge0(int u, int v, int w) {
        next0[++cnt0] = head0[u];
        to0[cnt0] = v;
        weight0[cnt0] = w;
        head0[u] = cnt0;
    }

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

    // t1 上点 x 到树头 1 的距离
    static void getDist(int u, int fa, ll dist1) {
        dis1[u] = dist1;
        for (int e = head0[u]; e > 0; e = next0[e]) {
            int v = to0[e];
            if (v != fa) {
                getDist(v, u, dist1 + weight0[e]);
            }
        }
    }

    // 三度化，虚边权 0
    static void rebuild(int u, int fa) {
        int last = 0;
        for (int e = head0[u]; e > 0; e = next0[e]) {
            int v = to0[e];
            int w = weight0[e];
            if (v != fa) {
                if (last == 0) {
                    last = u;
                    addEdge1(u, v, w);
                    addEdge1(v, u, w);
                } else {
                    int add = ++cntn;
                    addEdge1(last, add, 0);
                    addEdge1(add, last, 0);
                    addEdge1(add, v, w);
                    addEdge1(v, add, w);
                    last = add;
                }
                rebuild(v, u);
            }
        }
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (v != fa && !vis[e >> 1]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroidEdge(int u, int fa) {
        getSize(u, fa);
        int total = siz[u];
        int half = total >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head1[u]; e > 0; e = next1[e]) {
                int v = to1[e];
                if (v != fa && !vis[e >> 1] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        int best = 0, edge = 0;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            if (!vis[e >> 1]) {
                int v = to1[e];
                int sub = v == fa ? (total - siz[u]) : siz[v];
                if (sub > best) {
                    best = sub;
                    edge = e;
                }
            }
        }
        return edge;
    }

    // 重心边一侧往下走，给每个原始点续一个节点，值 = dis1[u] + 到重心的距离
    static void dfs(int u, int fa, ll path, int op) {
        if (u <= n) {
            if (up[u] == 0) {
                up[u] = ++cntt;
                root[u] = cntt;
            }
            int cur = up[u];
            int nxt = ++cntt;
            if (op == 0) {
                ls[cur] = nxt;
                lmax[cur] = dis1[u] + path;
            } else {
                rs[cur] = nxt;
                rmax[cur] = dis1[u] + path;
            }
            up[u] = nxt;
        }
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (v != fa && !vis[e >> 1]) {
                dfs(v, u, path + weight1[e], op);
            }
        }
    }

    static void solve(int u) {
        int edge = getCentroidEdge(u, 0);
        if (edge > 0) {
            vis[edge >> 1] = true;
            int v1 = to1[edge];
            int v2 = to1[edge ^ 1];
            dfs(v1, 0, 0, 0);
            dfs(v2, 0, weight1[edge], 1);
            solve(v1);
            solve(v2);
        }
    }

    // 合并两棵边分树：只有一边走左一边走右才产生跨重心边的点对
    static int mergeTree(int x, int y, ll add) {
        if (x == 0 || y == 0) {
            return x + y;
        }
        ans = max(ans, max(lmax[x] + rmax[y], lmax[y] + rmax[x]) + add);
        lmax[x] = max(lmax[x], lmax[y]);
        rmax[x] = max(rmax[x], rmax[y]);
        ls[x] = mergeTree(ls[x], ls[y], add);
        rs[x] = mergeTree(rs[x], rs[y], add);
        return x;
    }

    // t2 上自底向上合并，add = -2*dis2(lca2)
    static void compute(int u, int fa, ll dist2) {
        ans = max(ans, (dis1[u] - dist2) * 2);
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                compute(v, u, dist2 + weight2[e]);
                root[u] = mergeTree(root[u], root[v], -dist2 * 2);
            }
        }
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_ViolentWriting1;
    cin >> C::n;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge0(u, v, w);
        C::addEdge0(v, u, w);
    }
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge2(u, v, w);
        C::addEdge2(v, u, w);
    }
    for (int i = 1; i < C::MAXT; i++) {
        C::lmax[i] = C::rmax[i] = -C::INF;
    }
    C::cntn = C::n;
    C::cnt1 = 1;
    C::ans = -C::INF;
    C::getDist(1, 0, 0);
    C::rebuild(1, 0);
    C::solve(1);
    C::compute(1, 0, 0);
    cout << (C::ans >> 1) << '\n';
    return 0;
}
