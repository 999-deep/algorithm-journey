// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code06_NetworkOfSchools1
// 题目：校园网络 · 洛谷 P2812 校园网络【[USACO]Network of Schools加强版】
//   n 个节点、有向边，输入按点给出邻接表（每行以 0 结尾）。
//   第一问：至少几个节点投放消息，能让所有节点收到；
//   第二问：至少加几条边，能让任意两点互相传递消息。
// 题目链接：https://www.luogu.com.cn/problem/P2812
// 原文件  ：src/class189/Code06_NetworkOfSchools1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_NetworkOfSchools1.cpp -o Code06_NetworkOfSchools1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 校园网络
// 1 <= n <= 10^4
// 1 <= m <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P2812

struct Code06_NetworkOfSchools1 {

    static const int MAXN = 100001;

    static const int MAXM = 500001;

    inline static int n, m;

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
    inline static int sccCnt;

    inline static int outdegree[MAXN];
    inline static int indegree[MAXN];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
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
            } while (pop != u);
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_NetworkOfSchools1;
    cin >> C::n;
    C::m = 0;
    for (int i = 1, x; i <= C::n; i++) {
        cin >> x;
        while (x != 0) {
            C::m++;
            C::a[C::m] = i;
            C::b[C::m] = x;
            C::addEdge(C::a[C::m], C::b[C::m]);
            cin >> x;
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::tarjan(i);
        }
    }
    if (C::sccCnt == 1) {
        // 整张图本来就强连通：一个点发消息就够，也不用加边
        cout << "1" << '\n';
        cout << "0" << '\n';
    } else {
        for (int i = 1; i <= C::m; i++) {
            int scc1 = C::belong[C::a[i]];
            int scc2 = C::belong[C::b[i]];
            if (scc1 != scc2) {
                C::outdegree[scc1]++;
                C::indegree[scc2]++;
            }
        }
        int outZero = 0;
        int inZero = 0;
        for (int i = 1; i <= C::sccCnt; i++) {
            if (C::outdegree[i] == 0) {
                outZero++;
            }
            if (C::indegree[i] == 0) {
                inZero++;
            }
        }
        // 第一问 = 入度为 0 的分量数；第二问 = max(入零, 出零)
        cout << inZero << '\n';
        cout << max(outZero, inZero) << '\n';
    }
    return 0;
}
#endif