// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code05_Passage1
// 题目：通道（洛谷 P4220 / LOJ 2339）
//   三棵树 t1、t2、t3 都有 n 个节点，各自给定 n-1 条边以及每条边的边权，
//   边权没有负数。点对 (x,y) 要求两点必须不同，
//   两点在树上的距离就是简单路径上边权的累加和，
//   在 t1、t2、t3 的距离分别记为 dis1(x,y)、dis2(x,y)、dis3(x,y)，
//   打印最大的 dis1(x,y) + dis2(x,y) + dis3(x,y)。
//   2 <= n <= 10^5，0 <= 边权 <= 10^12
// 题目链接：https://www.luogu.com.cn/problem/P4220
// 原文件  ：src/class187/Code05_Passage1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Passage1.cpp -o Code05_1
// 说明    ：java 这份逻辑一定对，但要过题得把一堆递归改成迭代，作者索性没改；
//           C++ 版（Code05_Passage2）递归直接能过，两份逻辑完全一样。
//           递归深度 O(n)，满数据请加 -Wl,--stack,268435456。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 做法：t1 上边分治，t2 上做 DFS 合并，t3 上靠 RMQ 求 LCA 算距离。
// 关键结论：一组点的「最远点对」只需要维护直径端点；
//          合并两堆点时，新直径必然来自两堆原来直径端点的 6 种组合。
// 每个点 x 在 t2 里的贡献是 dep2[x]，在边分树上按层记 val = 到重心距离 + dep2[x]，
// 合并时加上 -2*dep2(lca2) 就凑出 dis2(x,y)。
struct Code05_Passage1 {

    inline static const int MAXN = 100001;
    inline static const int MAXM = MAXN << 1;
    inline static const int MAXP = 20;
    inline static const int MAXT = MAXN * 20;
    inline static const ll INF = 1LL << 60;
    inline static int n, cntn;

    // t1 原树
    inline static int head0[MAXN];
    inline static int next0[MAXN << 1];
    inline static int to0[MAXN << 1];
    inline static ll weight0[MAXN << 1];
    inline static int cnt0;

    // t1 三度化之后的树
    inline static int head1[MAXM];
    inline static int next1[MAXM << 1];
    inline static int to1[MAXM << 1];
    inline static ll weight1[MAXM << 1];
    inline static int cnt1;

    // t2
    inline static int head2[MAXN];
    inline static int next2[MAXN << 1];
    inline static int to2[MAXN << 1];
    inline static ll weight2[MAXN << 1];
    inline static int cnt2;

    // t3
    inline static int head3[MAXN];
    inline static int next3[MAXN << 1];
    inline static int to3[MAXN << 1];
    inline static ll weight3[MAXN << 1];
    inline static int cnt3;

    inline static ll dep2[MAXN];
    inline static ll dist3[MAXN];

    inline static bool vis[MAXM];
    inline static int siz[MAXM];

    // t3 的 dfn 序 + RMQ 求 LCA
    inline static int dfn[MAXN];
    inline static int lg2[MAXN];
    inline static int rmq[MAXN][MAXP];
    inline static int cntd;

    // 可持久化边分树：每层存「直径的两个端点 + 端点对应的 val」
    inline static int up[MAXN];
    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int lx[MAXT];
    inline static int ly[MAXT];
    inline static ll lxv[MAXT];
    inline static ll lyv[MAXT];
    inline static int rx[MAXT];
    inline static int ry[MAXT];
    inline static ll rxv[MAXT];
    inline static ll ryv[MAXT];
    inline static int cntt;

    inline static ll ans;

    static void addEdge0(int u, int v, ll w) {
        next0[++cnt0] = head0[u];
        to0[cnt0] = v;
        weight0[cnt0] = w;
        head0[u] = cnt0;
    }

    static void addEdge1(int u, int v, ll w) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        weight1[cnt1] = w;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v, ll w) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        weight2[cnt2] = w;
        head2[u] = cnt2;
    }

    static void addEdge3(int u, int v, ll w) {
        next3[++cnt3] = head3[u];
        to3[cnt3] = v;
        weight3[cnt3] = w;
        head3[u] = cnt3;
    }

    // t2 上到树头 1 的距离
    static void dfsTree2(int u, int fa, ll dep) {
        dep2[u] = dep;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dfsTree2(v, u, dep + weight2[e]);
            }
        }
    }

    // t1 三度化
    static void rebuildTree1(int u, int fa) {
        int last = 0;
        for (int e = head0[u]; e > 0; e = next0[e]) {
            int v = to0[e];
            ll w = weight0[e];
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
                rebuildTree1(v, u);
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

    // 重心边一侧往下走，给每个原始点续一个节点
    static void dfsTree1(int u, int fa, ll path, int op) {
        if (u <= n) {
            if (up[u] == 0) {
                up[u] = ++cntt;
                root[u] = cntt;
            }
            int cur = up[u];
            int nxt = ++cntt;
            ll val = path + dep2[u];
            if (op == 0) {
                ls[cur] = nxt;
                lx[cur] = ly[cur] = u;
                lxv[cur] = lyv[cur] = val;
            } else {
                rs[cur] = nxt;
                rx[cur] = ry[cur] = u;
                rxv[cur] = ryv[cur] = val;
            }
            up[u] = nxt;
        }
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (v != fa && !vis[e >> 1]) {
                dfsTree1(v, u, path + weight1[e], op);
            }
        }
    }

    static void solveTree1(int u) {
        int edge = getCentroidEdge(u, 0);
        if (edge > 0) {
            vis[edge >> 1] = true;
            int v1 = to1[edge];
            int v2 = to1[edge ^ 1];
            dfsTree1(v1, 0, 0, 0);
            dfsTree1(v2, 0, weight1[edge], 1);
            solveTree1(v1);
            solveTree1(v2);
        }
    }

    // t3 上 dfn 小的那个就是祖先（RMQ 取 min dfn）
    static int getUp(int x, int y) {
        return dfn[x] < dfn[y] ? x : y;
    }

    static void dfsTree3(int u, int fa, ll dist) {
        dfn[u] = ++cntd;
        rmq[dfn[u]][0] = fa;
        dist3[u] = dist;
        for (int e = head3[u]; e > 0; e = next3[e]) {
            int v = to3[e];
            if (v != fa) {
                dfsTree3(v, u, dist + weight3[e]);
            }
        }
    }

    static void rmqTree3() {
        dfsTree3(1, 0, 0);
        for (int i = 2; i <= n; i++) {
            lg2[i] = lg2[i >> 1] + 1;
        }
        for (int pre = 0, cur = 1; cur <= lg2[n]; pre++, cur++) {
            for (int i = 1; i + (1 << cur) - 1 <= n; i++) {
                rmq[i][cur] = getUp(rmq[i][pre], rmq[i + (1 << pre)][pre]);
            }
        }
    }

    static int lcaTree3(int x, int y) {
        if (x == y) {
            return x;
        }
        x = dfn[x];
        y = dfn[y];
        if (x > y) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        x++;
        int k = lg2[y - x + 1];
        return getUp(rmq[x][k], rmq[y - (1 << k) + 1][k]);
    }

    static ll getDist3(int x, int y) {
        return dist3[x] + dist3[y] - dist3[lcaTree3(x, y)] * 2;
    }

    // x、y 的真实距离（x==y 就是 0；否则 dis3 + 两边的 val 修正）
    static ll getDist(int x, int y, ll xv, ll yv) {
        if (x == y) {
            return 0;
        }
        return getDist3(x, y) + xv + yv;
    }

    inline static int a, b, c, d;
    inline static ll av, bv, cv, dv;

    static void getInfo(int i, int j, int iop, int jop) {
        if (iop == 0) {
            a = lx[i]; b = ly[i]; av = lxv[i]; bv = lyv[i];
        } else {
            a = rx[i]; b = ry[i]; av = rxv[i]; bv = ryv[i];
        }
        if (jop == 0) {
            c = lx[j]; d = ly[j]; cv = lxv[j]; dv = lyv[j];
        } else {
            c = rx[j]; d = ry[j]; cv = rxv[j]; dv = ryv[j];
        }
    }

    // 跨重心边：一边取一条直径端点、另一边取一条直径端点，4 种组合
    static ll bestCross(int i, int j, int iop, int jop) {
        getInfo(i, j, iop, jop);
        ll p1 = getDist(a, c, av, cv);
        ll p2 = getDist(a, d, av, dv);
        ll p3 = getDist(b, c, bv, cv);
        ll p4 = getDist(b, d, bv, dv);
        return max(max(p1, p2), max(p3, p4));
    }

    inline static int x, y;
    inline static ll xv, yv;
    inline static ll bestDist;

    static void better(int curx, int cury, ll curxv, ll curyv) {
        if (curx == 0 || cury == 0) {
            return;
        }
        ll curDist = getDist(curx, cury, curxv, curyv);
        if (curDist > bestDist) {
            x = curx; y = cury; xv = curxv; yv = curyv;
            bestDist = curDist;
        }
    }

    // 合并两堆点的直径：原两堆直径 + 两两组合，共 6 种候选
    static void mergeInfo(int i, int j, int op) {
        getInfo(i, j, op, op);
        x = y = 0;
        xv = yv = 0;
        bestDist = -INF;
        better(a, b, av, bv);
        better(c, d, cv, dv);
        better(a, c, av, cv);
        better(a, d, av, dv);
        better(b, c, bv, cv);
        better(b, d, bv, dv);
        if (op == 0) {
            lx[i] = x; ly[i] = y; lxv[i] = xv; lyv[i] = yv;
        } else {
            rx[i] = x; ry[i] = y; rxv[i] = xv; ryv[i] = yv;
        }
    }

    static int mergeTree(int i, int j, ll add) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        if (ls[i] > 0 && rs[j] > 0) {
            ans = max(ans, bestCross(i, j, 0, 1) + add);
        }
        if (rs[i] > 0 && ls[j] > 0) {
            ans = max(ans, bestCross(i, j, 1, 0) + add);
        }
        mergeInfo(i, j, 0);
        mergeInfo(i, j, 1);
        ls[i] = mergeTree(ls[i], ls[j], add);
        rs[i] = mergeTree(rs[i], rs[j], add);
        return i;
    }

    static void compute(int u, int fa) {
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                compute(v, u);
                root[u] = mergeTree(root[u], root[v], -dep2[u] * 2);
            }
        }
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Passage1;
    cin >> C::n;
    int u, v;
    ll w;
    for (int i = 1; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge0(u, v, w);
        C::addEdge0(v, u, w);
    }
    for (int i = 1; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge2(u, v, w);
        C::addEdge2(v, u, w);
    }
    for (int i = 1; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge3(u, v, w);
        C::addEdge3(v, u, w);
    }
    C::cntn = C::n;
    C::cnt1 = 1;
    C::ans = -C::INF;
    C::dfsTree2(1, 0, 0);
    C::rebuildTree1(1, 0);
    C::solveTree1(1);
    C::rmqTree3();
    C::compute(1, 0);
    cout << C::ans << '\n';
    return 0;
}
