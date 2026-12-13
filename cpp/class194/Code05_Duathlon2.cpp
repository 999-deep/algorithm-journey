// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code05_Duathlon2
// 题目：铁人两项 · 洛谷 P4630（同一题的 C++ 版，原 java 里整段注释的版本）
//   统计三元组 (a,b,c)：三点不同，且有一条 a 经 b 到 c 的不重复点路径。
//   1 <= n <= 1e5，1 <= m <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/P4630
// 原文件  ：src/class194/Code05_Duathlon2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Duathlon2.cpp -o Code05_Duathlon2
// 说明    ：作者提供的 C++ 提交版，只有递归写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 100001;
const int MAXM = 200001;
int n, m, cntn;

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

int deg[MAXN << 1];
int siz[MAXN << 1];
int total;
ll ans;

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
    total++;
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
                deg[cntn]++;
                int pop;
                do {
                    pop = sta[top--];
                    addEdge2(cntn, pop);
                    addEdge2(pop, cntn);
                    deg[cntn]++;
                } while (pop != v);
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}

void dpOnTree(int u, int fa) {
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa) {
            dpOnTree(v, u);
            if (u <= n) {
                ans += 1LL * siz[v] * (total - siz[v] - 1);
            } else {
                ans += 1LL * siz[v] * (deg[u] - 2) * (total - siz[v]);
            }
            siz[u] += siz[v];
        }
    }
    siz[u] += u <= n ? 1 : 0;
    if (u <= n) {
        ans += 1LL * (siz[u] - 1) * (total - siz[u]);
    } else {
        ans += 1LL * siz[u] * (deg[u] - 2) * (total - siz[u]);
    }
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
    for (int i = 1; i <= n; i++) {
        if (dfn[i] == 0) {
            total = 0;
            tarjan(i);
            dpOnTree(i, 0);
        }
    }
    cout << ans << "\n";
    return 0;
}
#endif