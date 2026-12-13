// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code03_PathProblem2
// 题目：路径问题 · ABC318 G（同一题的 C++ 版，原 java 里整段注释的版本）
//   无向连通图，无重边无自环，给 a、b、c，问能否从 a 经 b 到 c 且不重复经过点。
//   1 <= n、m <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/AT_abc318_g
//           https://atcoder.jp/contests/abc318/tasks/abc318_g
// 原文件  ：src/class194/Code03_PathProblem2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PathProblem2.cpp -o Code03_PathProblem2
// 说明    ：作者提供的 C++ 提交版，逻辑和 _1 完全一样（只有递归写法）。
//           n=2e5 的链在 Linux 上递归还行，本地 Windows 跑大数据加大栈。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200001;
const int MAXM = 200001;
int n, m, a, b, c, cntn;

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
int fa[MAXN << 1];
bool flag[MAXN << 1];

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

void dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    fa[u] = f;
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != f) {
            dfs(v, u);
        }
    }
}

bool check() {
    for (int e = head2[b]; e > 0; e = next2[e]) {
        int v = to2[e];
        flag[v] = true;
    }
    while (a != c) {
        if (dep[a] < dep[c]) {
            swap(a, c);
        }
        a = fa[a];
        if (flag[a]) {
            return true;
        }
    }
    return false;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> a >> b >> c;
    cntn = n;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge1(u, v);
        addEdge1(v, u);
    }
    tarjan(1);
    dfs(1, 0);
    cout << (check() ? "Yes" : "No") << "\n";
    return 0;
}
#endif