// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code08_Candy1
// 题目：糖果 · 洛谷 P3275 [SCOI2011] 糖果
//   n 个人每人至少 1 颗糖，k 条要求，5 种：
//   1 u v : x[u] == x[v]     2 u v : x[u] <  x[v]
//   3 u v : x[u] >= x[v]     4 u v : x[u] >  x[v]
//   5 u v : x[u] <= x[v]
//   无法满足输出 -1，否则输出最少需要的糖果总数。n、k <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P3275
// 原文件  ：src/class190/Code08_Candy1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Candy1.cpp -o Code08
// 说明    ：这是差分约束，但边权只有 0/1，缩点后 DAG 上直接 DP 就行，
//          比 SPFA 求最长路稳得多（负环/正环判不出来，就换成「SCC 内出现 1 权边」判无解）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code08_Candy1 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;
    inline static int n, k, m;

    // 原图边表：a[i] -> b[i]，边权 c[i]（0 表示 >=，1 表示 >）
    inline static int a[MAXM];
    inline static int b[MAXM];
    inline static int c[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int weight[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccSiz[MAXN];
    inline static int sccCnt;

    inline static int indegree[MAXN];
    inline static long long dp[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stackArr[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int uu, int st, int ee) {
        stackArr[stacksize][0] = uu;
        stackArr[stacksize][1] = st;
        stackArr[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stackArr[stacksize][0];
        status = stackArr[stacksize][1];
        e = stackArr[stacksize][2];
    }

    static void addEdge(int uu, int v, int w) {
        nxt[++cntg] = head[uu];
        to[cntg] = v;
        weight[cntg] = w;
        head[uu] = cntg;
    }

    // 递归版，java 会爆栈，C++ 深链也要加大栈
    static void tarjan1(int uu) {
        dfn[uu] = low[uu] = ++cntd;
        sta[++top] = uu;
        for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[uu] = min(low[uu], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[uu] = min(low[uu], dfn[v]);
                }
            }
        }
        if (dfn[uu] == low[uu]) {
            sccCnt++;
            sccSiz[sccCnt] = 0;
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
                sccSiz[sccCnt]++;
            } while (popv != uu);
        }
    }

    // 迭代版
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    sccSiz[sccCnt] = 0;
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                        sccSiz[sccCnt]++;
                    } while (popv != u);
                }
            }
        }
    }

    // 缩点：SCC 内部出现「严格大于」的边就无解（同一个 SCC 里大家必须相等）
    static bool condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            int w = c[i];
            if (scc1 == scc2 && w > 0) {
                return false;
            }
            if (scc1 != scc2) {
                indegree[scc2]++;
                addEdge(scc1, scc2, w);
            }
        }
        return true;
    }

    static long long dpOnDAG() {
        for (int uu = sccCnt; uu > 0; uu--) {
            if (indegree[uu] == 0) {
                // 没有人约束的 SCC，每个人都拿 1 颗糖就够了
                dp[uu] = 1;
            }
            for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
                int v = to[ee];
                int w = weight[ee];
                dp[v] = max(dp[v], dp[uu] + w);
            }
        }
        long long ans = 0;
        for (int i = 1; i <= sccCnt; i++) {
            ans += dp[i] * sccSiz[i];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_Candy1;
    cin >> C::n >> C::k;
    C::m = 0;
    for (int i = 1, op, uu, vv; i <= C::k; i++) {
        cin >> op >> uu >> vv;
        if (op == 1) {
            C::a[++C::m] = uu; C::b[C::m] = vv; C::c[C::m] = 0;
            C::a[++C::m] = vv; C::b[C::m] = uu; C::c[C::m] = 0;
        } else if (op == 2) {
            C::a[++C::m] = uu; C::b[C::m] = vv; C::c[C::m] = 1;
        } else if (op == 3) {
            C::a[++C::m] = vv; C::b[C::m] = uu; C::c[C::m] = 0;
        } else if (op == 4) {
            C::a[++C::m] = vv; C::b[C::m] = uu; C::c[C::m] = 1;
        } else {
            C::a[++C::m] = uu; C::b[C::m] = vv; C::c[C::m] = 0;
        }
    }
    for (int i = 1; i <= C::m; i++) {
        C::addEdge(C::a[i], C::b[i], C::c[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);
            C::tarjan2(i);
        }
    }
    bool check = C::condense();
    if (!check) {
        cout << -1 << '\n';
    } else {
        long long ans = C::dpOnDAG();
        cout << ans << '\n';
    }
    return 0;
}
#endif