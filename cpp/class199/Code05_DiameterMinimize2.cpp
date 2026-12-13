// ============================================================
// 第 199 集【必备】基环树 · Code05_DiameterMinimize2
// 题目：树直径最小化 · 王国道路（CF835F）/ 快餐店（洛谷 P1399）
//   原文件是作者给的 C++ 版（整段注释），逻辑与 java 版完全一致，
//   这里原样放开、补齐头文件。这一版找环只用递归 dfs，
//   手写栈版（dfs2）见 Code05_DiameterMinimize1.cpp。
// 题目链接：https://codeforces.com/problemset/problem/835/F
// 题目链接：https://www.luogu.com.cn/problem/P1399
// 原文件  ：src/class199/Code05_DiameterMinimize2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DiameterMinimize2.cpp -o Code05b
// 说明    ：ACM 模式；递归深度最坏 O(n)，n=2e5 的链要加 -Wl,--stack。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int MAXN = 200001;
int n;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int weight[MAXN << 1];
int cntg;

int dfn[MAXN];
int cntd;

int fromNode[MAXN];
int fromWeight[MAXN];
bool cycle[MAXN];
int arr[MAXN];
int val[MAXN];
int cnta;

ll dist[MAXN];
ll diameter;

ll height[MAXN];

ll preMax[MAXN];
ll preDiameter[MAXN];

ll sufMax[MAXN];
ll sufDiameter[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            fromNode[v] = u;
            fromWeight[v] = weight[e];
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            cycle[u] = true;
            arr[++cnta] = u;
            val[cnta] = weight[e];
            for (int i = v; i != u; i = fromNode[i]) {
                cycle[i] = true;
                arr[++cnta] = i;
                val[cnta] = fromWeight[i];
            }
        }
    }
}

void dpOnTree(int u, int fa) {
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (v != fa && !cycle[v]) {
            dpOnTree(v, u);
            diameter = max(diameter, dist[u] + dist[v] + w);
            dist[u] = max(dist[u], dist[v] + w);
        }
    }
}

ll dpOnCycle() {
    ll best = 0;
    ll sum = 0;
    for (int i = 1; i <= cnta; i++) {
        preMax[i] = max(preMax[i - 1], height[i] + sum);
        preDiameter[i] = max(preDiameter[i - 1], sum + height[i] + best);
        best = max(best, height[i] - sum);
        sum += val[i];
    }
    sufMax[cnta] = height[cnta] + val[cnta];
    sufDiameter[cnta] = height[cnta];
    best = height[cnta] - val[cnta];
    sum = val[cnta] + val[cnta - 1];
    for (int i = cnta - 1; i >= 1; i--) {
        sufMax[i] = max(sufMax[i + 1], height[i] + sum);
        sufDiameter[i] = max(sufDiameter[i + 1], sum + height[i] + best);
        best = max(best, height[i] - sum);
        sum += val[i - 1];
    }
    ll ans = LLONG_MAX;
    for (int i = 1; i < cnta; i++) {
        ans = min(ans, max(preMax[i] + sufMax[i + 1], max(preDiameter[i], sufDiameter[i + 1])));
    }
    ans = min(ans, preDiameter[cnta]);
    return ans;
}

ll compute() {
    dfs(1);
    ll ans1 = 0;
    for (int i = 1; i <= cnta; i++) {
        diameter = 0;
        dpOnTree(arr[i], 0);
        ans1 = max(ans1, diameter);
        height[i] = dist[arr[i]];
    }
    ll ans2 = dpOnCycle();
    return max(ans1, ans2);
}

#ifndef NO_MAIN
int main() {
    scanf("%d", &n);
    for (int i = 1, u, v, w; i <= n; i++) {
        scanf("%d%d%d", &u, &v, &w);
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    ll ans = compute();

    // 王国道路，CF835F，使用如下打印
    printf("%lld\n", ans);

    // 快餐店，洛谷P1399，使用如下打印
    // printf("%.1f\n", (double)ans / 2.0);

    return 0;
}
#endif