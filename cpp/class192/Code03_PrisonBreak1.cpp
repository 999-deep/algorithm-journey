// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code03_PrisonBreak1
// 题目：越狱老虎桥（java 版）· 洛谷 P5234
//   无向图每条边有「破坏花费」；敌人会在任意两点间加一条不可破坏的边，
//   你要只破坏一条边就把图拆成两个连通区，问最坏情况下至少准备多少钱。
// 题目链接：https://www.luogu.com.cn/problem/P5234
// 原文件  ：src/class192/Code03_PrisonBreak1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_PrisonBreak1.cpp -o Code03_1
// 说明    ：边双缩点 + 二分答案 + 树上直径。无解打印 -1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 越狱老虎桥
// 给定一张无向图，一共n个点、m条边，保证所有点连通
// 每条边给定边权，表示破坏这条边需要花费的钱数
// 敌人可能在任意两点之间新增一条边，新增的这条边无法被破坏
// 敌人新增一条边之后，你的目标是只破坏一条边，就让图变成两个连通区
// 你不知道敌人会选择哪两个端点来新增这条边，你需要尽可能的做好准备
// 假设遭遇最差情况，打印你至少准备多少钱才能完成目标，无法完成目标打印-1
// 1 <= n <= 5 * 10^5
// 1 <= m <= 10^6
// 1 <= 边权 <= 10^5

// 保留原 Java 类名
struct Code03_PrisonBreak1 {

    static const int MAXN = 500001;

    static const int MAXM = 1000001;

    inline static int n, m, maxv;

    inline static int a[MAXM];
    inline static int b[MAXM];
    inline static int c[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int weight[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int ebccCnt;

    inline static int dist[MAXN];
    inline static int diameter;
    inline static int edgeCnt;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 递归深度最坏 5*10^5，本地跑大数据请加 -Wl,--stack=268435456
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        if (dfn[u] == low[u]) {
            ebccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = ebccCnt;
            } while (pop != u);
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
            int w = c[i];
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2, w);
                addEdge(ebcc2, ebcc1, w);
            }
        }
    }

    // limit 是准备的钱：花费 <= limit 的割边算「可拆」记 1，否则记 0
    // 敌人新增一条边 = 在树上圈出一条路径，路径上的割边都拆不动了
    // 所以只有当「可拆边」不全在同一条路径上（diameter < edgeCnt）才稳赢
    static void dpOnTree(int u, int fa, int limit) {
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dpOnTree(v, u, limit);
                int w = weight[e] <= limit ? 1 : 0;
                edgeCnt += w;
                diameter = max(diameter, dist[u] + dist[v] + w);
                dist[u] = max(dist[u], dist[v] + w);
            }
        }
    }

    static bool check(int limit) {
        for (int i = 1; i <= ebccCnt; i++) {
            dist[i] = 0;
        }
        diameter = edgeCnt = 0;
        dpOnTree(1, 0, limit);
        return diameter < edgeCnt;
    }

    // 二分钱数：check 单调（钱越多可拆边越多），找最小可行值
    static int compute() {
        int l = 1, r = maxv, mid, ans = -1;
        while (l <= r) {
            mid = (l + r) / 2;
            if (check(mid)) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_PrisonBreak1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    C::maxv = 0;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> C::c[i];
        C::addEdge(C::a[i], C::b[i], 0);
        C::addEdge(C::b[i], C::a[i], 0);
        C::maxv = max(C::maxv, C::c[i]);
    }
    C::tarjan(1, 0);
    C::condense();
    cout << C::compute() << '\n';
    return 0;
}
#endif