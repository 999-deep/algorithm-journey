// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code07_MilitaryCamp1
// 题目：建造军营（java 版）· 洛谷 P8867 [NOIP2022] 建造军营
//   选至少一座城市建军营、选一些道路派兵；敌人炸掉任意一条没兵的路后，
//   任意两座军营仍要连通。求方案数 mod 1e9+7。
// 题目链接：https://www.luogu.com.cn/problem/P8867
// 原文件  ：src/class192/Code07_MilitaryCamp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MilitaryCamp1.cpp -o Code07_1
// 说明    ：边双缩点 + 树上依赖 DP。原 java 保留递归/迭代两套，
//          main 里走迭代版（n = 5*10^5，递归会爆栈）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 建造军营
// 一共n个城市、m条道路，道路是无向边，保证所有城市连通
// 你可以选择任何城市，在城市内建造军营，至少要选一座城市
// 你可以选择任何道路，在道路上派兵看守，也可以一条都不选
// 选择的城市集合 + 选择的道路集合，被认为是一种方案
// 敌人会袭击任意一条道路，如果有兵看守就不会被切断，否则会被切断
// 敌人袭击之后，如果造成任意两座军营无法连通，那么算你失败
// 确保不会失败的情况下，计算方案数，答案对 1000000007 取余
// 1 <= n <= 5 * 10^5
// 1 <= m <= 10^6

// 保留原 Java 类名
struct Code07_MilitaryCamp1 {

    static const int MAXN = 500001;

    static const int MAXM = 1000001;

    static const int MOD = 1000000007;

    inline static int n, m;

    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int ebccSiz[MAXN];
    inline static int ebccCnt;

    // power2[i] = 2的i次方
    inline static long long power2[MAXM];

    // dp[u] : 子树u上，原图的点可以考虑造军营，至少造一个
    //         从所造军营到u的割边都派兵，其他割边随意，这样的方案数
    inline static long long dp[MAXN];

    // bridge[u] : 子树u上割边的数量
    inline static int bridge[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][5];
    inline static int u, preEdge, status, fa, e;
    inline static int stacksize;

    static void push(int u, int preEdge, int status, int fa, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = preEdge;
        stack[stacksize][2] = status;
        stack[stacksize][3] = fa;
        stack[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        preEdge = stack[stacksize][1];
        status = stack[stacksize][2];
        fa = stack[stacksize][3];
        e = stack[stacksize][4];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版（n 很大时会爆栈，仅为对照保留）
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
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            ebccSiz[ebccCnt] = 0;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = ebccCnt;
                ebccSiz[ebccCnt]++;
            } while (pop != u);
        }
    }

    // 迭代版：status = -1 刚进点，0/1 表示从子节点/回边返回
    static void tarjan2(int node, int pree) {
        stacksize = 0;
        push(node, pree, -1, 0, -1);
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
                } else {
                    low[u] = min(low[u], dfn[v]);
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
            } else {
                if (dfn[u] == low[u]) {
                    ebccCnt++;
                    ebccSiz[ebccCnt] = 0;
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = ebccCnt;
                        ebccSiz[ebccCnt]++;
                    } while (pop != u);
                }
            }
        }
    }

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= ebccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int ebcc1 = belong[a[i]];
            int ebcc2 = belong[b[i]];
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2);
                addEdge(ebcc2, ebcc1);
            }
        }
    }

    // 递归版（n 很大时会爆栈，仅为对照保留）
    static void dpOnTree1(int u, int fa) {
        // 情况1，不考虑下方的节点，在u自己的边双连通分量里，选点造军营
        dp[u] = power2[ebccSiz[u]] - 1;
        bridge[u] = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dpOnTree1(v, u);
                // 情况2，之前部分的方案数 * 子树v完全不造军营时割边的自由发挥 * u到v的割边自由发挥
                // 情况3，之前部分完全不造军营时割边的自由发挥 * 子树v的方案数
                // 情况4，之前部分的方案数 * 子树v的方案数
                dp[u] = (dp[u] * power2[bridge[v]] * 2 % MOD
                        + power2[bridge[u]] * dp[v] % MOD
                        + dp[u] * dp[v] % MOD)
                        % MOD;
                bridge[u] += bridge[v] + 1;
            }
        }
    }

    // 迭代版：先把所有儿子跑完，再在 u 上把儿子的贡献合并
    static void dpOnTree2(int cur, int father) {
        stacksize = 0;
        push(cur, 0, 0, father, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dp[u] = power2[ebccSiz[u]] - 1;
                bridge[u] = 0;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                // 还有边没看：先把自己压回去，再压儿子（v == fa 就不压，等于跳过）
                push(u, 0, 0, fa, e);
                int v = to[e];
                if (v != fa) {
                    push(v, 0, 0, u, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != fa) {
                        dp[u] = (dp[u] * power2[bridge[v] + 1] % MOD
                                + power2[bridge[u]] * dp[v] % MOD
                                + dp[u] * dp[v] % MOD) % MOD;
                        bridge[u] += bridge[v] + 1;
                    }
                }
            }
        }
    }

    static long long compute() {
        power2[0] = 1;
        for (int i = 1; i <= m; i++) {
            power2[i] = power2[i - 1] * 2 % MOD;
        }
        // dpOnTree1(1, 0);
        dpOnTree2(1, 0);
        int total = bridge[1];
        // 军营全在 1 号分部时，整棵树的割边都随便
        long long ans = dp[1];
        // 军营最高点在 i 号分部：它上面的割边必须派兵，其余随便
        for (int i = 2; i <= ebccCnt; i++) {
            ans = (ans + dp[i] * power2[total - bridge[i] - 1] % MOD) % MOD;
        }
        // 树外的边（边双内部的边）全部随意
        ans = ans * power2[m - total] % MOD;
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_MilitaryCamp1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
        C::addEdge(C::b[i], C::a[i]);
    }
    // C::tarjan1(1, 0);
    C::tarjan2(1, 0);
    C::condense();
    cout << C::compute() << '\n';
    return 0;
}
#endif