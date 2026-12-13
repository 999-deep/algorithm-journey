// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code02_PickMushroom1
// 题目：采蘑菇 · 洛谷 P2656
//   有向图，每条边有两种权：初始收益 init、恢复系数 rec（0~0.8，一位小数）。
//   重复走一条边，收益依次是 init、init*rec、init*rec^2 ... 直到 0。
//   给定起点 s，找一条从 s 出发的路径，使收益累加和最大。
// 题目链接：https://www.luogu.com.cn/problem/P2656
// 原文件  ：src/class190/Code02_PickMushroom1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PickMushroom1.cpp -o Code02
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          java 版给了递归 tarjan1 和迭代 tarjan2 两套，java 递归会爆栈，
//          main 里用 tarjan2；C++ 递归深度 8*10^4 也可能超过 Windows 的 1MB 栈，
//          所以默认也走迭代版，递归版只作对照（要跑得加 -Wl,--stack,67108864）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_PickMushroom1 {

    static const int MAXN = 80001;
    static const int MAXM = 200001;
    static const int INF = 1000000001;
    inline static int n, m, s;

    // 原图边表：a[i] -> b[i]，初始收益 init[i]，恢复系数 recover[i]（乘 10 存整数）
    inline static int a[MAXM];
    inline static int b[MAXM];
    inline static int init[MAXM];
    inline static int recover[MAXM];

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
    inline static int sccCnt;

    inline static int sum[MAXN];
    inline static int dp[MAXN];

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

    // 递归版，java 会爆栈，C++ 一般能过（Windows 上深链要自己加大栈）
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
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
            } while (popv != uu);
        }
    }

    // 迭代版：status = -1 刚进点，0 从儿子回来，1 走一条已经访问过的边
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
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                    } while (popv != u);
                }
            }
        }
    }

    // 缩点：SCC 内部的边，把所有能拿的收益按等比数列全加进 sum；
    // SCC 之间的边只保留初始收益（走过一次之后不会回头重复走）。
    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 > 0 && scc2 > 0) {
                int val = init[i];
                int rec = recover[i];
                if (scc1 == scc2) {
                    while (val > 0) {
                        sum[scc1] += val;
                        val = val * rec / 10;
                    }
                } else {
                    addEdge(scc1, scc2, val);
                }
            }
        }
    }

    static int dpOnDAG() {
        for (int uu = 1; uu <= sccCnt; uu++) {
            dp[uu] = -INF;
        }
        dp[belong[s]] = sum[belong[s]];
        for (int uu = sccCnt; uu > 0; uu--) {
            for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
                int v = to[ee];
                int w = weight[ee];
                dp[v] = max(dp[v], dp[uu] + w + sum[v]);
            }
        }
        int ans = 0;
        for (int uu = 1; uu <= sccCnt; uu++) {
            ans = max(ans, dp[uu]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_PickMushroom1;
    cin >> C::n >> C::m;
    double rec;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> C::init[i];
        cin >> rec;
        C::recover[i] = (int)(rec * 10);
        C::addEdge(C::a[i], C::b[i], 0);
    }
    cin >> C::s;
    // C::tarjan1(C::s);
    C::tarjan2(C::s);
    C::condense();
    int ans = C::dpOnDAG();
    cout << ans << '\n';
    return 0;
}
#endif