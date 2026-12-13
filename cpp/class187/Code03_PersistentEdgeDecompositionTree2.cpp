// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code03_PersistentEdgeDecompositionTree2
// 题目：可持久化边分树（CF757G / 洛谷 CF757G）
//   n 个点的树，n-1 条带权边；arr[1..n] 是点编号的一个排列。
//   q 次操作（强制在线，参数要异或上一次答案的低 30 位）：
//     1 x y z : 打印 arr[x..y] 中每个点到 z 的简单路径距离之和
//     2 x     : 交换 arr[x] 和 arr[x+1]
//   1 <= n、q <= 2 * 10^5
// 题目链接：https://codeforces.com/problemset/problem/757/G
// 原文件  ：src/class187/Code03_PersistentEdgeDecompositionTree2.java
//           （原文件里整段是注释掉的 C++ 代码，这里整理成可编译的 .cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PersistentEdgeDecompositionTree2.cpp -o Code03_2
// 说明    ：作者的 C++ 版，和 java 版逻辑完全一样。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 400001;
const int MAXT = MAXN * 30;
int n, q, cntn;

// 原树
int head1[MAXN];
int next1[MAXN << 1];
int to1[MAXN << 1];
int weight1[MAXN << 1];
int cnt1;

// 三度化之后的树
int head2[MAXN];
int next2[MAXN << 1];
int to2[MAXN << 1];
int weight2[MAXN << 1];
int cnt2;

bool vis[MAXN];
int siz[MAXN];

int up[MAXN];
int root[MAXN];
int ls[MAXT];
int rs[MAXT];
int lcnt[MAXT];
int rcnt[MAXT];
ll lsum[MAXT];
ll rsum[MAXT];
int cntt;

int arr[MAXN];
int pre[MAXN];

void addEdge1(int u, int v, int w) {
    next1[++cnt1] = head1[u];
    to1[cnt1] = v;
    weight1[cnt1] = w;
    head1[u] = cnt1;
}

void addEdge2(int u, int v, int w) {
    next2[++cnt2] = head2[u];
    to2[cnt2] = v;
    weight2[cnt2] = w;
    head2[u] = cnt2;
}

// 三度化
void rebuild(int u, int fa) {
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

void getSize(int u, int fa) {
    siz[u] = 1;
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa && !vis[e >> 1]) {
            getSize(v, u);
            siz[u] += siz[v];
        }
    }
}

int getCentroidEdge(int u, int fa) {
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
            int sub = (v == fa ? (total - siz[u]) : siz[v]);
            if (sub > best) {
                best = sub;
                edge = e;
            }
        }
    }
    return edge;
}

// 往下走，给每个原始点续一个新节点
void dfs(int u, int fa, ll dist, int op) {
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

// 边分治
void solve(int u) {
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

// 可持久化相加
int add(int p, int i) {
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

ll query(int p1, int p2, int i) {
    if (ls[i] == 0 && rs[i] == 0) {
        return 0;
    } else if (ls[i] > 0) {
        return query(ls[p1], ls[p2], ls[i]) + rsum[p2] - rsum[p1] + lsum[i] * (rcnt[p2] - rcnt[p1]);
    } else {
        return query(rs[p1], rs[p2], rs[i]) + lsum[p2] - lsum[p1] + rsum[i] * (lcnt[p2] - lcnt[p1]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }
    for (int i = 1, u, v, w; i < n; i++) {
        cin >> u >> v >> w;
        addEdge1(u, v, w);
        addEdge1(v, u, w);
    }
    cntn = n;
    cnt2 = 1;
    rebuild(1, 0);
    solve(1);
    for (int i = 1; i <= n; i++) {
        pre[i] = add(pre[i - 1], root[arr[i]]);
    }
    ll mask = (1LL << 30) - 1;
    ll lastAns = 0;
    ll a, b, c;
    int op, x, y, z, tmp;
    for (int i = 1; i <= q; i++) {
        cin >> op;
        if (op == 1) {
            cin >> a >> b >> c;
            a ^= lastAns;
            b ^= lastAns;
            c ^= lastAns;
            x = (int) a;
            y = (int) b;
            z = (int) c;
            lastAns = query(pre[x - 1], pre[y], root[z]);
            cout << lastAns << '\n';
            lastAns &= mask;
        } else {
            cin >> a;
            a ^= lastAns;
            x = (int) a;
            tmp = arr[x];
            arr[x] = arr[x + 1];
            arr[x + 1] = tmp;
            pre[x] = add(pre[x - 1], root[arr[x]]);
        }
    }
    return 0;
}
