// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code01_LongestPathTree2
// 题目：最长道路tree（BZOJ P2870）
//   一共 n 个点，每个点给定点权，n-1 条边构成一棵树。
//   树上一条链的指标 = 链的节点数 × 链上点权的最小值，打印最大指标。
//   1 <= n <= 5 * 10^4
// 题目链接：https://hydro.ac/p/bzoj-P2870
// 原文件  ：src/class187/Code01_LongestPathTree2.java
//           （原文件里整段是注释掉的 C++ 代码，这里整理成可编译的 .cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LongestPathTree2.cpp -o Code01_2
// 说明    ：这就是作者的 C++ 版：和 Code01_LongestPathTree1 逻辑完全一样，
//           但递归函数不做迭代化（rebuild / getSize / dfs 全用递归），
//           因为 C++ 的栈够深，链状树 5*10^4 层也扛得住。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Node {
    int edge, minv;
};

bool NodeCmp(const Node& x, const Node& y) {
    return x.minv < y.minv;
}

const int MAXN = 100001;
int n, cntn;
int arr[MAXN];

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

// 重心边两侧收集的信息
Node larr[MAXN];
int cntl;

Node rarr[MAXN];
int cntr;

ll ans;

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

// 三度化重构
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
                arr[add] = arr[u];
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

// 收集一侧的 (从端点出发的距离, 路径上的最小值)
void dfs(int u, int fa, int edge, int minv, int op) {
    if (op == 0) {
        larr[++cntl] = { edge, minv };
    } else {
        rarr[++cntr] = { edge, minv };
    }
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa && !vis[e >> 1]) {
            dfs(v, u, edge + weight2[e], min(minv, arr[v]), op);
        }
    }
}

void calc(int edge) {
    cntl = cntr = 0;
    int v1 = to2[edge];
    int v2 = to2[edge ^ 1];
    dfs(v1, 0, 0, arr[v1], 0);
    dfs(v2, 0, weight2[edge], arr[v2], 1);
    sort(larr + 1, larr + cntl + 1, NodeCmp);
    sort(rarr + 1, rarr + cntr + 1, NodeCmp);
    ll maxEdge = 0;
    for (int i = cntl, j = cntr; i >= 1; i--) {
        while (j >= 1 && rarr[j].minv >= larr[i].minv) {
            maxEdge = max(maxEdge, (ll) rarr[j].edge);
            j--;
        }
        if (j < cntr) {
            ans = max(ans, (ll) larr[i].minv * (maxEdge + larr[i].edge + 1));
        }
    }
    maxEdge = 0;
    for (int i = cntr, j = cntl; i >= 1; i--) {
        while (j >= 1 && larr[j].minv >= rarr[i].minv) {
            maxEdge = max(maxEdge, (ll) larr[j].edge);
            j--;
        }
        if (j < cntl) {
            ans = max(ans, (ll) rarr[i].minv * (maxEdge + rarr[i].edge + 1));
        }
    }
}

// 边分治主过程
void solve(int u) {
    int edge = getCentroidEdge(u, 0);
    if (edge > 0) {
        vis[edge >> 1] = true;
        calc(edge);
        solve(to2[edge]);
        solve(to2[edge ^ 1]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i];
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        addEdge1(u, v, 1);
        addEdge1(v, u, 1);
    }
    cntn = n;
    cnt2 = 1;
    rebuild(1, 0);
    solve(1);
    cout << ans << '\n';
    return 0;
}
