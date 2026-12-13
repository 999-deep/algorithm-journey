// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code03_AtmTree2
// 题目：Atm的树（洛谷 P10604）
// 说明：同一道题的「C++ 直译版」——全局数组 + cin/cout + 递归，
//       和 Code03_AtmTree1（struct 封装 + FastReader）对照着看。
// 题目链接：https://www.luogu.com.cn/problem/P10604
// 原文件  ：src/class185/Code03_AtmTree2.java（原作者的 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AtmTree2.cpp -o Code03_AtmTree2
//           深链数据加 "-Wl,--stack,268435456"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20001;
const int MAXP = 18;
const int MAXT = 1000001;
int n, k, sumw;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int weight[MAXN << 1];
int cntg;

int dep[MAXN];
int dist[MAXN];
int stjump[MAXN][MAXP];

bool vis[MAXN];
int siz[MAXN];
int centfa[MAXN];

int addTree[MAXN];
int minusTree[MAXN];
int ls[MAXT];
int rs[MAXT];
int sum0[MAXT];
int cntt;

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

void dfs(int u, int fa, int dis) {
    dep[u] = dep[fa] + 1;
    dist[u] = dis;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (v != fa) {
            dfs(v, u, dis + w);
        }
    }
}

int getLca(int a, int b) {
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

int getDist(int x, int y) {
    return dist[x] + dist[y] - (dist[getLca(x, y)] << 1);
}

void getSize(int u, int fa) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa && !vis[v]) {
            getSize(v, u);
            siz[u] += siz[v];
        }
    }
}

int getCentroid(int u, int fa) {
    getSize(u, fa);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v] && siz[v] > half) {
                fa = u;
                u = v;
                find = false;
                break;
            }
        }
    }
    return u;
}

void centroidTree(int u, int fa) {
    centfa[u] = fa;
    vis[u] = true;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!vis[v]) {
            centroidTree(getCentroid(v, u), u);
        }
    }
}

int add0(int jobi, int jobv, int l, int r, int i) {
    if (i == 0) {
        i = ++cntt;
    }
    if (l == r) {
        sum0[i] += jobv;
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            ls[i] = add0(jobi, jobv, l, mid, ls[i]);
        } else {
            rs[i] = add0(jobi, jobv, mid + 1, r, rs[i]);
        }
        sum0[i] = sum0[ls[i]] + sum0[rs[i]];
    }
    return i;
}

int query0(int jobl, int jobr, int l, int r, int i) {
    if (i == 0) {
        return 0;
    }
    if (jobl <= l && r <= jobr) {
        return sum0[i];
    }
    int mid = (l + r) >> 1;
    int ans = 0;
    if (jobl <= mid) {
        ans += query0(jobl, jobr, l, mid, ls[i]);
    }
    if (jobr > mid) {
        ans += query0(jobl, jobr, mid + 1, r, rs[i]);
    }
    return ans;
}

void add(int x, int v) {
    addTree[x] = add0(0, v, 0, sumw, addTree[x]);
    for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
        int d = getDist(x, fa);
        addTree[fa] = add0(d, v, 0, sumw, addTree[fa]);
        minusTree[cur] = add0(d, v, 0, sumw, minusTree[cur]);
    }
}

int query(int x, int limit) {
    int ans = query0(0, limit, 0, sumw, addTree[x]);
    for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
        int d = getDist(x, fa);
        if (limit - d >= 0) {
            ans += query0(0, limit - d, 0, sumw, addTree[fa]);
            ans -= query0(0, limit - d, 0, sumw, minusTree[cur]);
        }
    }
    return ans;
}

int compute0(int x) {
    int ans = 0;
    int l = 0, r = sumw, mid;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (query(x, mid) >= k) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> k;
    k++;
    for (int i = 1, u, v, w; i < n; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
        sumw += w;
    }
    dfs(1, 0, 0);
    centroidTree(getCentroid(1, 0), 0);
    for (int i = 1; i <= n; i++) {
        add(i, 1);
    }
    for (int i = 1; i <= n; i++) {
        cout << compute0(i) << '\n';
    }
    return 0;
}
