// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code08_RoundTable1
// 题目：圆桌骑士 · 洛谷 SP2878 / SPOJ KNIGHTS
//   n 个骑士、m 对厌恶关系（无向）。圆桌上相邻的两人不能互相厌恶，
//   参会人数必须是大于 1 的奇数。问有多少骑士无论怎么安排都进不了圆桌。
// 题目链接：https://www.luogu.com.cn/problem/SP2878
//           https://www.spoj.com/problems/KNIGHTS/
// 原文件  ：src/class193/Code08_RoundTable1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_RoundTable1.cpp -o Code08_1
// 说明    ：ACM 模式，提交时类名改 Main。多组数据，读到 n = m = 0 结束。
//           图是"补图"：能相邻的骑士之间连边；答案是补图里
//           不在任何奇环上的点数。逐点双染色判奇环。
//           n <= 1000，递归深度最多 1000，安全。
//           注意：hate 是 n×n 的 bool，全局 1MB，别放栈上。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code08_RoundTable1 {

    static const int MAXN = 1001;

    static const int MAXM = 1000001;

    inline static int n, m;

    inline static bool hate[MAXN][MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int vbccArr[MAXN << 1];
    inline static int vbccl[MAXN];
    inline static int vbccr[MAXN];
    inline static int idx;
    inline static int vbccCnt;

    inline static bool curVbcc[MAXN];
    inline static int color[MAXN];
    inline static bool ok[MAXN];

    static void prepare() {
        cntg = cntd = top = idx = vbccCnt = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = dfn[i] = low[i] = 0;
            ok[i] = false;
            for (int j = 1; j <= n; j++) {
                hate[i][j] = false;
            }
        }
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // Tarjan 求点双（这里不判割点，只要块）
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    vbccCnt++;
                    vbccArr[++idx] = u;
                    vbccl[vbccCnt] = idx;
                    int pv;
                    do {
                        pv = sta[top--];
                        vbccArr[++idx] = pv;
                    } while (pv != v);
                    vbccr[vbccCnt] = idx;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // u 当前节点，c 当前颜色（只有 1 和 2）
    // 返回这个点双里是否发现了奇数长度的环
    static bool oddLoop(int u, int c) {
        color[u] = c;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (curVbcc[v]) {
                if (color[v] == c) {
                    return true;
                }
                if (color[v] == 0 && oddLoop(v, c == 1 ? 2 : 1)) {
                    return true;
                }
            }
        }
        return false;
    }

    // 逐个点双染色：有奇环 => 块里所有人都能上桌
    static int compute() {
        for (int i = 1; i <= vbccCnt; i++) {
            for (int j = vbccl[i]; j <= vbccr[i]; j++) {
                curVbcc[vbccArr[j]] = true;
                color[vbccArr[j]] = 0;
            }
            bool check = oddLoop(vbccArr[vbccl[i]], 1);
            for (int j = vbccl[i]; j <= vbccr[i]; j++) {
                curVbcc[vbccArr[j]] = false;
                ok[vbccArr[j]] = ok[vbccArr[j]] | check;
            }
        }
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (!ok[i]) {
                ans++;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_RoundTable1;
    cin >> C::n >> C::m;
    while (C::n != 0 || C::m != 0) {
        C::prepare();
        for (int i = 1, u, v; i <= C::m; i++) {
            cin >> u >> v;
            C::hate[u][v] = true;
            C::hate[v][u] = true;
        }
        // 建补图：不互相厌恶的骑士之间才是"可以相邻"
        for (int u = 1; u <= C::n; u++) {
            for (int v = u + 1; v <= C::n; v++) {
                if (!C::hate[u][v]) {
                    C::addEdge(u, v);
                    C::addEdge(v, u);
                }
            }
        }
        for (int i = 1; i <= C::n; i++) {
            if (C::dfn[i] == 0) {
                C::tarjan(i);
            }
        }
        int ans = C::compute();
        cout << ans << "\n";
        cin >> C::n >> C::m;
    }
    return 0;
}
#endif