// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code04_PopularCow1
// 题目：受欢迎的牛 · 洛谷 P2341 [USACO03FALL] Popular Cows
//   n 只牛、m 条喜欢关系（有向、可传递），每只牛喜欢自己。
//   被所有牛喜欢的牛叫明星，打印明星的数量。
// 题目链接：https://www.luogu.com.cn/problem/P2341
// 原文件  ：src/class189/Code04_PopularCow1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PopularCow1.cpp -o Code04_PopularCow1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 受欢迎的牛
// 1 <= n <= 10^4
// 1 <= m <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P2341

struct Code04_PopularCow1 {

    static const int MAXN = 10001;

    static const int MAXM = 50001;

    inline static int n, m;

    // 存下每条边，缩点的时候还要再扫一遍
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccSiz[MAXN];
    inline static int sccCnt;

    // 每个分量的出度
    inline static int outdegree[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版，n = 10^4 在 C++ 下不爆栈
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                sccSiz[sccCnt]++;
            } while (pop != u);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_PopularCow1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
        C::addEdge(C::a[i], C::b[i]);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    // 缩点后统计出度：只有唯一一个出度为 0 的分量，
    // 它里面所有牛才是明星
    for (int i = 1; i <= C::m; i++) {
        int scc1 = C::belong[C::a[i]];
        int scc2 = C::belong[C::b[i]];
        if (scc1 != scc2) {
            C::outdegree[scc1]++;
        }
    }
    int num = 0, siz = 0;
    for (int i = 1; i <= C::sccCnt; i++) {
        if (C::outdegree[i] == 0) {
            num++;
            siz = C::sccSiz[i];
        }
        if (num > 1) {
            siz = 0;
            break;
        }
    }
    cout << siz << '\n';
    return 0;
}
#endif