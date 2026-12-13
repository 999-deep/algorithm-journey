// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code02_CactusAddEdge1
// 题目：仙人掌加边方案数 · 洛谷 P3687
//   给定 n 个点、m 条边的无向连通图（无自环无重边），可以再加入若干条新边，
//   要求加完仍是仙人掌，且不许加成自环或二元环。允许一条边都不加。
//   求方案数 mod 998244353，多组数据。1 <= n <= 5*10^5，1 <= m <= 10^6。
// 题目链接：https://www.luogu.com.cn/problem/P3687
// 原文件  ：src/class200/Code02_CactusAddEdge1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CactusAddEdge1.cpp -o Code02_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           本文件是迭代版 tarjan2 + 迭代版 dpOnTree2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_CactusAddEdge1 {

    static const int MAXN = 500001;
    static const int MAXM = 1000001;
    static const int MOD = 998244353;

    inline static int t, n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    // 这条边是否属于某个环（环上的边加边时要特殊处理）
    inline static bool cycleEdge[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    inline static int fromEdge[MAXN];
    inline static int cycleCnt[MAXN];

    inline static bool vis[MAXN];

    // f[i] : 点周围有 i 个方向，两个方向可以配对（配对后不可再用），
    //        方向也可以不配对，总的配对方法数
    inline static long long f[MAXN];

    // dp[u] : u 周围的每个支路配对或者不配对，形成的方案数
    // 两个支路配对是指，各自选出一个端点然后连边
    // 如果 u 是根，认为上方没有支路
    // 如果 u 不是根，认为上方有支路，内有一个点
    inline static long long dp[MAXN];

    // 递归改迭代需要的栈
    inline static int stau[MAXN];
    inline static int stap[MAXN];
    inline static int stas[MAXN];
    inline static int staf[MAXN];
    inline static int stae[MAXN];
    inline static int u, preEdge, status, fa, e;
    inline static int stacksiz;

    static void push(int u, int preEdge, int status, int fa, int e) {
        stau[stacksiz] = u;
        stap[stacksiz] = preEdge;
        stas[stacksiz] = status;
        staf[stacksiz] = fa;
        stae[stacksiz] = e;
        stacksiz++;
    }

    static void pop() {
        stacksiz--;
        u = stau[stacksiz];
        preEdge = stap[stacksiz];
        status = stas[stacksiz];
        fa = staf[stacksiz];
        e = stae[stacksiz];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        cycleEdge[cntg] = false;
        head[u] = cntg;
    }

    // 递归版
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v, e);
                fromEdge[v] = e;
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                    cycleCnt[u]++;
                } else if (low[v] > dfn[u]) {
                    top--;
                } else {
                    // 环顶 u 到 v 这条回路，把环上的边全标记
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

    // 迭代版
    static void tarjan2(int node, int pree) {
        stacksiz = 0;
        push(node, pree, -1, 0, -1);
        int v;
        while (stacksiz > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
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
                } else {
                    if (dfn[v] < dfn[u]) {
                        fromEdge[v] = e;
                        low[u] = min(low[u], dfn[v]);
                        cycleCnt[u]++;
                    }
                }
                e = nxt[e];
            }
            if ((e ^ 1) == preEdge) {
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, preEdge, 0, 0, e);
                    push(v, e, -1, 0, -1);
                } else {
                    push(u, preEdge, 1, 0, e);
                }
            }
        }
    }

    // 递归版：拆掉环边之后剩的是一片森林，在森林上做「支路配对」计数
    static void dpOnTree1(int u, int fa) {
        vis[u] = true;
        long long ans = 1;
        int direction = fa == 0 ? 0 : 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !cycleEdge[e]) {
                dpOnTree1(v, u);
                ans = ans * dp[v] % MOD;
                direction++;
            }
        }
        dp[u] = ans * f[direction] % MOD;
    }

    // 迭代版
    static void dpOnTree2(int cur, int father) {
        stacksiz = 0;
        push(cur, 0, 0, father, -1);
        while (stacksiz > 0) {
            pop();
            if (e == -1) {
                vis[u] = true;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, 0, 0, fa, e);
                int v = to[e];
                if (v != fa && !cycleEdge[e]) {
                    push(v, 0, 0, u, -1);
                }
            } else {
                long long ans = 1;
                int direction = fa == 0 ? 0 : 1;
                // 注意：这里的 e 是新的局部变量，原 java 也是这么遮蔽成员 e 的
                for (int e = head[u]; e > 0; e = nxt[e]) {
                    int v = to[e];
                    if (v != fa && !cycleEdge[e]) {
                        ans = ans * dp[v] % MOD;
                        direction++;
                    }
                }
                dp[u] = ans * f[direction] % MOD;
            }
        }
    }

    static void prepare() {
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

    static void solve() {
        cin >> t;
        for (int c = 1; c <= t; c++) {
            cin >> n >> m;
            prepare();
            for (int i = 1, u, v; i <= m; i++) {
                cin >> u >> v;
                addEdge(u, v);
                addEdge(v, u);
            }
            tarjan2(1, 0);
            bool check = true;
            for (int i = 1; i <= n; i++) {
                if (cycleCnt[i] >= 2) {
                    check = false;
                    break;
                }
            }
            if (check) {
                long long ans = 1;
                for (int i = 1; i <= n; i++) {
                    if (!vis[i]) {
                        dpOnTree2(i, 0);
                        ans = ans * dp[i] % MOD;
                    }
                }
                cout << ans << '\n';
            } else {
                cout << 0 << '\n';
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_CactusAddEdge1::solve();
    return 0;
}