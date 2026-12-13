// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code04_Fantasy2
// 题目：幻想乡战略游戏（洛谷 P3345）
// 说明：同一道题的「C++ 直译版」——全局数组 + cin/cout + 递归 dfs1/dfs2，
//       和 Code04_Fantasy1（struct 封装 + FastReader + 迭代栈）对照着看。
// 题目链接：https://www.luogu.com.cn/problem/P3345
// 原文件  ：src/class185/Code04_Fantasy2.java（原作者的 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Fantasy2.cpp -o Code04_Fantasy2
//           深链数据加 "-Wl,--stack,268435456"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
int n, m;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int weight[MAXN << 1];
int cent[MAXN << 1];
int cntg;

int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top_[MAXN];
int dist[MAXN];

bool vis[MAXN];
int centfa[MAXN];

long long sum[MAXN];
long long addCost[MAXN];
long long minusCost[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

void dfs1(int u, int f, int dis) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    dist[u] = dis;
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (v != f) {
            dfs1(v, u, dis + w);
        }
    }
    for (int ei = head[u], v; ei; ei = nxt[ei]) {
        v = to[ei];
        if (v != f) {
            siz[u] += siz[v];
            if (son[u] == 0 || siz[son[u]] < siz[v]) {
                son[u] = v;
            }
        }
    }
}

void dfs2(int u, int t) {
    top_[u] = t;
    if (son[u] == 0) {
        return;
    }
    dfs2(son[u], t);
    for (int e = head[u], v; e; e = nxt[e]) {
        v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
}

int getLca(int a, int b) {
    while (top_[a] != top_[b]) {
        if (dep[top_[a]] <= dep[top_[b]]) {
            b = fa[top_[b]];
        } else {
            a = fa[top_[a]];
        }
    }
    return dep[a] <= dep[b] ? a : b;
}

int getDist(int x, int y) {
    return dist[x] + dist[y] - (dist[getLca(x, y)] << 1);
}

void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f && !vis[v]) {
            getSize(v, u);
            siz[u] += siz[v];
        }
    }
}

int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != f && !vis[v] && siz[v] > half) {
                f = u;
                u = v;
                find = false;
                break;
            }
        }
    }
    return u;
}

void centroidTree(int u, int f) {
    centfa[u] = f;
    vis[u] = true;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!vis[v]) {
            int nextCent = getCentroid(v, u);
            cent[e] = nextCent;
            centroidTree(nextCent, u);
        }
    }
}

void add(int x, int v) {
    sum[x] += v;
    for (int cur = x, f = centfa[cur]; f > 0; cur = f, f = centfa[cur]) {
        int d = getDist(x, f);
        sum[f] += v;
        addCost[f] += 1LL * v * d;
        minusCost[cur] += 1LL * v * d;
    }
}

long long query(int x) {
    long long ans = addCost[x];
    for (int cur = x, f = centfa[cur]; f > 0; cur = f, f = centfa[cur]) {
        int d = getDist(x, f);
        ans += addCost[f];
        ans -= minusCost[cur];
        ans += (sum[f] - sum[cur]) * d;
    }
    return ans;
}

long long compute(int u) {
    long long ans = query(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (query(v) < ans) {
            return compute(cent[e]);
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, u, v, w; i < n; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    dfs1(1, 0, 0);
    dfs2(1, 1);
    int root = getCentroid(1, 0);
    centroidTree(root, 0);
    for (int i = 1, x, v; i <= m; i++) {
        cin >> x >> v;
        add(x, v);
        cout << compute(root) << '\n';
    }
    return 0;
}
