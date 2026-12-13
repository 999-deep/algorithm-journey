// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code07_MiningFarm1
// 题目：矿场搭建 · 洛谷 P3225 [HNOI2012] 矿场搭建
//   n 个地点（至少 2 个）、m 条双向道路，图连通。
//   地震会震毁一个地点，该点的道路和救援点一起失效；
//   其余地点的人要能走到救援点。可以在任意地点设救援点。
//   求最少救援点数，以及达到该数量的方案数（无序集合）。
// 题目链接：https://www.luogu.com.cn/problem/P3225
// 原文件  ：src/class193/Code07_MiningFarm1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MiningFarm1.cpp -o Code07_1
// 说明    ：ACM 模式，提交时类名改 Main。多组数据，读到 m = 0 结束。
//           输出格式严格是 "Case x: ans1 ans2"。
//           n <= 1000，递归深度最多 1000，安全。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_MiningFarm1 {

    static const int MAXN = 1001;

    static const int MAXM = 1001;

    inline static int t, n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static bool cutVertex[MAXN];
    inline static int vbccSiz[MAXN];
    inline static int vbccArr[MAXN << 1];
    inline static int vbccl[MAXN];
    inline static int vbccr[MAXN];
    inline static int idx;
    inline static int vbccCnt;

    inline static long long ans1, ans2;

    static void prepare() {
        cntg = cntd = top = idx = vbccCnt = 0;
        for (int i = 1; i < MAXN; i++) {
            head[i] = dfn[i] = low[i] = 0;
            cutVertex[i] = false;
        }
        n = 0;
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，Tarjan 同时求割点和点双
    static void tarjan(int u, bool root) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        int son = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                son++;
                tarjan(v, false);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    if (!root || son >= 2) {
                        cutVertex[u] = true;
                    }
                    vbccCnt++;
                    vbccSiz[vbccCnt] = 1;
                    vbccArr[++idx] = u;
                    vbccl[vbccCnt] = idx;
                    int pv;
                    do {
                        pv = sta[top--];
                        vbccSiz[vbccCnt]++;
                        vbccArr[++idx] = pv;
                    } while (pv != v);
                    vbccr[vbccCnt] = idx;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 统计答案
    // 整张图一个点双（没有割点）：必须在里面选两个点，C(n,2) 种
    // 否则：每个只含一个割点的叶子块里，必须选一个非割点；
    //       含两个及以上割点的块不用选，靠别的块兜底
    static void compute() {
        if (vbccCnt == 1) {
            ans1 = 2;
            ans2 = (long long) n * (n - 1) / 2;
        } else {
            ans1 = 0;
            ans2 = 1;
            for (int i = 1; i <= vbccCnt; i++) {
                int siz = vbccSiz[i], cut = 0;
                for (int j = vbccl[i]; j <= vbccr[i]; j++) {
                    if (cutVertex[vbccArr[j]]) {
                        cut++;
                    }
                }
                if (cut == 1) {
                    ans1 += 1;
                    ans2 = ans2 * (siz - 1);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_MiningFarm1;
    C::t = 0;
    cin >> C::m;
    while (C::m != 0) {
        C::prepare();
        for (int i = 1, u, v; i <= C::m; i++) {
            cin >> u >> v;
            C::n = max(C::n, u);
            C::n = max(C::n, v);
            C::addEdge(u, v);
            C::addEdge(v, u);
        }
        C::tarjan(1, true);
        C::compute();
        cout << "Case " << (++C::t) << ": " << C::ans1 << " " << C::ans2 << "\n";
        cin >> C::m;
    }
    return 0;
}
#endif