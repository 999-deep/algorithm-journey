// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code03_PersistentEdgeDecompositionTree1
// 题目：可持久化边分树（CF757G / 洛谷 CF757G）
//   n 个点的树，n-1 条带权边；arr[1..n] 是点编号的一个排列。
//   q 次操作（强制在线，参数要异或上一次答案的低 30 位）：
//     1 x y z : 打印 arr[x..y] 中每个点到 z 的简单路径距离之和
//     2 x     : 交换 arr[x] 和 arr[x+1]
//   1 <= n、q <= 2 * 10^5
// 题目链接：https://codeforces.com/problemset/problem/757/G
// 原文件  ：src/class187/Code03_PersistentEdgeDecompositionTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PersistentEdgeDecompositionTree1.cpp -o Code03_1
// 说明    ：边分树本身就是一棵「01 串」树（每个点从根往下走，左右对应重心边两侧），
//           每个点对应一条长度为 O(log n) 的路径；把这些路径做成可持久化线段树，
//           前缀版就能回答「区间内所有点到 z 的距离和」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Code03_PersistentEdgeDecompositionTree1 {

    inline static const int MAXN = 400001;
    inline static const int MAXT = MAXN * 30;
    inline static int n, q, cntn;

    // 原树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    inline static int weight1[MAXN << 1];
    inline static int cnt1;

    // 三度化之后的树
    inline static int head2[MAXN];
    inline static int next2[MAXN << 1];
    inline static int to2[MAXN << 1];
    inline static int weight2[MAXN << 1];
    inline static int cnt2;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // 可持久化边分树：up[u] 是点 u 当前所在层的节点，root[u] 是点 u 那条链的头
    inline static int up[MAXN];
    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int lcnt[MAXT];   // 左子树里挂了多少个原始点
    inline static int rcnt[MAXT];
    inline static ll lsum[MAXT];    // 这些点到「本层重心边左端点」的距离和
    inline static ll rsum[MAXT];
    inline static int cntt;

    inline static int arr[MAXN];
    inline static int pre[MAXN];    // 前缀版：pre[i] = pre[i-1] + 点 arr[i] 那条链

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

    // 三度化
    static void rebuild(int u, int fa) {
        int last = 0;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            int w = weight1[e];
            if (v != fa) {
                if (last == 0) {
                    last = u;
                    addEdge2(u, v, w);
                    addEdge2(v, u, w);
                } else {
                    int add = ++cntn;
                    addEdge2(last, add, 0);
                    addEdge2(add, last, 0);
                    addEdge2(add, v, w);
                    addEdge2(v, add, w);
                    last = add;
                }
                rebuild(v, u);
            }
        }
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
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
            for (int e = head2[u]; e > 0; e = next2[e]) {
                int v = to2[e];
                if (v != fa && !vis[e >> 1] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        int best = 0, edge = 0;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            if (!vis[e >> 1]) {
                int v = to2[e];
                int sub = v == fa ? (total - siz[u]) : siz[v];
                if (sub > best) {
                    best = sub;
                    edge = e;
                }
            }
        }
        return edge;
    }

    // 从重心边的一侧往下走，给每个原始点续上一个新节点（可持久化：每层只新建一个点）
    // op == 0 走左边（挂到 ls），op == 1 走右边
    static void dfs(int u, int fa, ll dist, int op) {
        if (u <= n) {
            if (up[u] == 0) {
                up[u] = ++cntt;
                root[u] = cntt;
            }
            int cur = up[u];
            int nxt = ++cntt;
            if (op == 0) {
                ls[cur] = nxt;
                lsum[cur] = dist;
                lcnt[cur] = 1;
            } else {
                rs[cur] = nxt;
                rsum[cur] = dist;
                rcnt[cur] = 1;
            }
            up[u] = nxt;
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa && !vis[e >> 1]) {
                dfs(v, u, dist + weight2[e], op);
            }
        }
    }

    // 边分治：每一层顺便把「这一层的 01 位」写进每个点的可持久化链里
    static void solve(int u) {
        int edge = getCentroidEdge(u, 0);
        if (edge > 0) {
            vis[edge >> 1] = true;
            int v1 = to2[edge];
            int v2 = to2[edge ^ 1];
            dfs(v1, 0, 0, 0);
            dfs(v2, 0, weight2[edge], 1);
            solve(v1);
            solve(v2);
        }
    }

    // 两棵边分树相加（可持久化，不改 p 和 i）
    static int add(int p, int i) {
        if (p == 0 || i == 0) {
            return p + i;
        }
        int rt = ++cntt;
        ls[rt] = ls[p];
        rs[rt] = rs[p];
        lcnt[rt] = lcnt[p] + lcnt[i];
        rcnt[rt] = rcnt[p] + rcnt[i];
        lsum[rt] = lsum[p] + lsum[i];
        rsum[rt] = rsum[p] + rsum[i];
        if (ls[i] > 0) {
            ls[rt] = add(ls[rt], ls[i]);
        } else {
            rs[rt] = add(rs[rt], rs[i]);
        }
        return rt;
    }

    // p1 是区间左端点的前缀版、p2 是右端点的；i 是 z 的边分树
    // 每走到一层：如果不是同一个方向，就加上「另一边所有人的距离和」+「这边的个数 * 当前距离」
    static ll query(int p1, int p2, int i) {
        if (ls[i] == 0 && rs[i] == 0) {
            return 0;
        } else if (ls[i] > 0) {
            return query(ls[p1], ls[p2], ls[i]) + rsum[p2] - rsum[p1] + lsum[i] * (rcnt[p2] - rcnt[p1]);
        } else {
            return query(rs[p1], rs[p2], rs[i]) + lsum[p2] - lsum[p1] + rsum[i] * (lcnt[p2] - lcnt[p1]);
        }
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_PersistentEdgeDecompositionTree1;
    cin >> C::n >> C::q;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge1(u, v, w);
        C::addEdge1(v, u, w);
    }
    C::cntn = C::n;
    C::cnt2 = 1;
    C::rebuild(1, 0);
    C::solve(1);
    for (int i = 1; i <= C::n; i++) {
        C::pre[i] = C::add(C::pre[i - 1], C::root[C::arr[i]]);
    }
    ll mask = (1LL << 30) - 1;
    ll lastAns = 0;
    ll a, b, c;
    int op, x, y, z, tmp;
    for (int i = 1; i <= C::q; i++) {
        cin >> op;
        if (op == 1) {
            cin >> a >> b >> c;
            a ^= lastAns;
            b ^= lastAns;
            c ^= lastAns;
            x = (int) a;
            y = (int) b;
            z = (int) c;
            lastAns = C::query(C::pre[x - 1], C::pre[y], C::root[z]);
            cout << lastAns << '\n';
            lastAns &= mask;
        } else {
            cin >> a;
            a ^= lastAns;
            x = (int) a;
            tmp = C::arr[x];
            C::arr[x] = C::arr[x + 1];
            C::arr[x + 1] = tmp;
            C::pre[x] = C::add(C::pre[x - 1], C::root[C::arr[x]]);
        }
    }
    return 0;
}
