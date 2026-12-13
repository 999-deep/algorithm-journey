// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code02_CactusAddEdge2
// 题目：仙人掌加边方案数 · 洛谷 P3687
// 与 Code02_CactusAddEdge1 同题同算法，这份是「递归 tarjan + 递归树形 dp」
// 的全局数组写法（原 java 注释里给出的 C++ 参考实现）。
// 思路：先 tarjan 把环边标出来、并判断是不是仙人掌（一个点最多当一个环的
//       非环顶节点）；再把环边删掉，剩下的森林上做配对计数：
//       dp[u] = f[方向数] * Π dp[儿子]。
// 题目链接：https://www.luogu.com.cn/problem/P3687
// 原文件  ：src/class200/Code02_CactusAddEdge2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CactusAddEdge2.cpp -o Code02_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           递归深度 O(n)，n = 5*10^5 时会爆 C++ 默认栈；
//           要在这种规模跑必须换 Code02_CactusAddEdge1 的迭代版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 500001;
const int MAXM = 1000001;
const int MOD = 998244353;
int t, n, m;

int head[MAXN];
int nxt[MAXM << 1];
int to[MAXM << 1];
bool cycleEdge[MAXM << 1];
int cntg;

int dfn[MAXN];
int low[MAXN];
int cntd;
int sta[MAXN];
int top;

int fromEdge[MAXN];
int cycleCnt[MAXN];

bool vis[MAXN];
ll f[MAXN];
ll dp[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    cycleEdge[cntg] = false;
    head[u] = cntg;
}

void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) {
            continue;
        }
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan(v, e);
            fromEdge[v] = e;
            if (low[v] < dfn[u]) {
                low[u] = min(low[u], low[v]);
                cycleCnt[u]++;
            } else if (low[v] > dfn[u]) {
                top--;
            } else {
                int pop;
                int edge = fromEdge[u];
                cycleEdge[edge] = cycleEdge[edge ^ 1] = true;
                do {
                    pop = sta[top--];
                    edge = fromEdge[pop];
                    cycleEdge[edge] = cycleEdge[edge ^ 1] = true;
                } while (pop != v);
            }
        } else if (dfn[v] < dfn[u]) {
            fromEdge[v] = e;
            low[u] = min(low[u], dfn[v]);
            cycleCnt[u]++;
        }
    }
}

void dpOnTree(int u, int fa) {
    vis[u] = true;
    ll ans = 1;
    int direction = fa == 0 ? 0 : 1;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (v != fa && !cycleEdge[e]) {
            dpOnTree(v, u);
            ans = ans * dp[v] % MOD;
            direction++;
        }
    }
    dp[u] = ans * f[direction] % MOD;
}

void prepare() {
    f[0] = f[1] = 1;
    f[2] = 2;
    for (int i = 3; i <= n; i++) {
        f[i] = (f[i - 1] + f[i - 2] * (i - 1)) % MOD;
    }
    for (int i = 1; i <= n; i++) {
        head[i] = dfn[i] = low[i] = fromEdge[i] = cycleCnt[i] = 0;
        vis[i] = false;
        dp[i] = 0;
    }
    cntg = 1;
    cntd = top = 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t;
    for (int c = 1; c <= t; c++) {
        cin >> n >> m;
        prepare();
        for (int i = 1, u, v; i <= m; i++) {
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }
        tarjan(1, 0);
        bool check = true;
        for (int i = 1; i <= n; i++) {
            if (cycleCnt[i] >= 2) {
                check = false;
                break;
            }
        }
        if (check) {
            ll ans = 1;
            for (int i = 1; i <= n; i++) {
                if (!vis[i]) {
                    dpOnTree(i, 0);
                    ans = ans * dp[i] % MOD;
                }
            }
            cout << ans << "\n";
        } else {
            cout << 0 << "\n";
        }
    }
    return 0;
}