// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code03_CactusLongestRoute1
// 题目：仙人掌最长路线 · 洛谷 P6335
//   给定 n 个点、m 条边的仙人掌（保证是仙人掌），路线可以从任意城市出发，
//   但必须在 1 号点结束；点可以重复经过，边不能重复经过，求最长路线的边数。
//   1 <= n <= 10^4，1 <= m <= 2*10^4。
// 题目链接：https://www.luogu.com.cn/problem/P6335
// 原文件  ：src/class200/Code03_CactusLongestRoute1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CactusLongestRoute1.cpp -o Code03_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           原 java 只有递归版（n <= 10^4，深度够用），这一份保留类结构。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_CactusLongestRoute1 {

    static const int MAXN = 10001;
    static const int MAXM = 20001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int top;

    inline static int cycle[MAXN];

    // f[u] : 以 u 为头的子仙人掌中，从 u 出发并最终回到 u，能走过的最大边数
    inline static int f[MAXN];

    // g[u] : 以 u 为头的子仙人掌中，从 u 出发，终点任意，能走过的最大边数
    inline static int g[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    static int dpOnCycle(int u, int v) {
        int siz = 0;
        int pop;
        do {
            pop = sta[top--];
            cycle[++siz] = pop;
        } while (pop != v);
        // best 表示：这个环上任选一个点作为最后出去的位置，
        // 从 u 沿两侧之一走到它，能够得到的不回到 u 的最大边数
        int best = 0;
        int sum = 1;
        for (int i = 1; i <= siz; i++) {
            best = max(best, sum + g[cycle[i]]);
            sum += f[cycle[i]] + 1;
        }
        // u 下方可能有多个环，所以新增此时的 sum
        f[u] += sum;
        int otherSide = sum;
        for (int i = 1; i <= siz; i++) {
            otherSide -= f[cycle[i]] + 1;
            best = max(best, otherSide + g[cycle[i]]);
        }
        return best - sum;
    }

    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        // f[u] 表示从 u 出发并最终回到 u 的最大边数
        // delta 为了计算 g[u] = f[u] + delta
        // 表示额外选择一条最后不回到 u 的出口路线，能带来的最大增量
        int delta = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                } else if (low[v] > dfn[u]) {
                    // 割边：走过去还能再回来，f[u] 吃下整棵子树，delta 记下「只走一半」
                    top--;
                    delta = max(delta, g[v] + 1);
                } else {
                    delta = max(delta, dpOnCycle(u, v));
                }
            } else if (dfn[v] < dfn[u]) {
                low[u] = min(low[u], dfn[v]);
            }
        }
        g[u] = f[u] + delta;
    }

    static void solve() {
        cin >> n >> m;
        cntg = 1;
        for (int i = 1, u, v; i <= m; i++) {
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }
        tarjan(1, 0);
        cout << g[1] << '\n';
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code03_CactusLongestRoute1::solve();
    return 0;
}