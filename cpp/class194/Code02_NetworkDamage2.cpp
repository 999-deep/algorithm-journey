// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code02_NetworkDamage2
// 题目：通讯网破坏 · 洛谷 P3854（同一题的 C++ 版，原 java 里整段注释的版本）
//   无向连通图，q 次询问 x y z：删掉点 z 后 x、y 是否连通，连通 yes 否则 no。
//   1 <= n <= 2e4，1 <= m <= 1e5，1 <= q <= 1e5
// 题目链接：https://www.luogu.com.cn/problem/P3854
// 原文件  ：src/class194/Code02_NetworkDamage2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NetworkDamage2.cpp -o Code02_NetworkDamage2
// 说明    ：作者提供的 C++ 提交版，只有递归写法；n 只有 2e4，递归不会爆栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20001;
const int MAXM = 100001;
const int MAXP = 18;
int n, m, q, cntn;

int head1[MAXN];
int next1[MAXM << 1];
int to1[MAXM << 1];
int cnt1;

int head2[MAXN << 1];
int next2[MAXM << 2];
int to2[MAXM << 2];
int cnt2;

int dfn[MAXN];
int low[MAXN];
int cntd;

int sta[MAXN];
int top;

int dep[MAXN << 1];
int stjump[MAXN << 1][MAXP];

void addEdge1(int u, int v) {
    next1[++cnt1] = head1[u];
    to1[cnt1] = v;
    head1[u] = cnt1;
}

void addEdge2(int u, int v) {
    next2[++cnt2] = head2[u];
    to2[cnt2] = v;
    head2[u] = cnt2;
}

void tarjan(int u) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head1[u]; e > 0; e = next1[e]) {
        int v = to1[e];
        if (dfn[v] == 0) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                cntn++;
                addEdge2(cntn, u);
                addEdge2(u, cntn);
                int pop;
                do {
                    pop = sta[top--];
                    addEdge2(cntn, pop);
                    addEdge2(pop, cntn);
                } while (pop != v);
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa) {
            dfs(v, u);
        }
    }
}

int getLca(int x, int y) {
    if (dep[x] < dep[y]) {
        swap(x, y);
    }
    for (int p = MAXP - 1; p >= 0; p--) {
        if (dep[stjump[x][p]] >= dep[y]) {
            x = stjump[x][p];
        }
    }
    if (x == y) {
        return x;
    }
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[x][p] != stjump[y][p]) {
            x = stjump[x][p];
            y = stjump[y][p];
        }
    }
    return stjump[x][0];
}

int getDist(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[getLca(x, y)];
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    cntn = n;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge1(u, v);
        addEdge1(v, u);
    }
    tarjan(1);
    dfs(1, 0);
    cin >> q;
    for (int i = 1, x, y, z; i <= q; i++) {
        cin >> x >> y >> z;
        if (getDist(x, y) == getDist(x, z) + getDist(y, z)) {
            cout << "yes" << "\n";
        } else {
            cout << "no" << "\n";
        }
    }
    return 0;
}
#endif