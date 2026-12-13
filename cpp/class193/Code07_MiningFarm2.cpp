// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code07_MiningFarm2
// 题目：矿场搭建 · 洛谷 P3225 [HNOI2012] 矿场搭建
//   与 Code07_MiningFarm1 同一题，这里是原作者给的 C++ 版。
// 题目链接：https://www.luogu.com.cn/problem/P3225
// 原文件  ：src/class193/Code07_MiningFarm2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MiningFarm2.cpp -o Code07_2
// 说明    ：ACM 模式，提交时类名改 Main。多组数据，读到 m = 0 结束。
//           答案用 long long：方案数最坏 C(1000,2) 级别，int 不会溢出
//           但乘法中间量按 long long 走更稳。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 保留原 Java 类名
struct Code07_MiningFarm2 {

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

    inline static ll ans1, ans2;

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

    static void compute() {
        if (vbccCnt == 1) {
            ans1 = 2;
            ans2 = 1LL * n * (n - 1) / 2;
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
    using C = Code07_MiningFarm2;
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