// ============================================================
// 第 192 集【挺难】边双缩点的更多题  ·  Code04_GodCheat1
// 题目：神会作弊（java 版）· 洛谷 P2783
//   无向图，重边只算一次；边双缩点后两点在同一分量里距离记为 1，
//   否则距离是树上简单路径的点数；q 次询问打印距离的二进制形式。
// 题目链接：https://www.luogu.com.cn/problem/P2783
// 原文件  ：src/class192/Code04_GodCheat1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_GodCheat1.cpp -o Code04_1
// 说明    ：先排序去重（重边会让 tarjan 判错），再边双缩点 + 倍增 LCA。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 神会作弊
// 给定一张无向图，一共n个点、m条边，保证所有点连通，两点间出现重边只连一次
// 边双连通分量缩点后，如果点x和点y属于同一个边双连通分量，认为两点距离是1
// 如果不属于同一个边双连通分量，距离为缩点后的树上，两点简单路径上的节点个数
// 一共有q条查询，格式 x y : 计算点x和点y的距离，打印距离的二进制形式
// 1 <= n <= 10000
// 1 <= m <= 50000

// 保留原 Java 类名
struct Code04_GodCheat1 {

    struct Edge {
        int u, v;
    };

    static bool EdgeCmp(Edge e1, Edge e2) {
        if (e1.u != e2.u) {
            return e1.u < e2.u;
        }
        return e1.v < e2.v;
    }

    static const int MAXN = 10001;

    static const int MAXM = 50001;

    static const int MAXP = 15;

    inline static int n, m, q;

    inline static Edge edgeArr[MAXM];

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
    inline static int ebccCnt;

    inline static int dep[MAXN];
    inline static int stjump[MAXN][MAXP];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 排序 + 去重，保证同一条无向边只建一次（重边会让边双判断出错）
    static void buildGraph() {
        sort(edgeArr + 1, edgeArr + m + 1, EdgeCmp);
        int k = 1;
        for (int i = 2; i <= m; i++) {
            if (edgeArr[k].u != edgeArr[i].u || edgeArr[k].v != edgeArr[i].v) {
                edgeArr[++k].u = edgeArr[i].u;
                edgeArr[k].v = edgeArr[i].v;
            }
        }
        for (int i = 1; i <= k; i++) {
            addEdge(edgeArr[i].u, edgeArr[i].v);
            addEdge(edgeArr[i].v, edgeArr[i].u);
        }
        m = k;
    }

    // 递归深度最坏 10^4，安全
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
            int ebcc1 = belong[edgeArr[i].u];
            int ebcc2 = belong[edgeArr[i].v];
            if (ebcc1 != ebcc2) {
                addEdge(ebcc1, ebcc2);
                addEdge(ebcc2, ebcc1);
            }
        }
    }

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            swap(a, b);
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    static int getDist(int x, int y) {
        return dep[x] + dep[y] - 2 * dep[getLca(x, y)];
    }

    // 对应 java 的 Integer.toBinaryString
    static string toBinaryString(int x) {
        if (x == 0) {
            return "0";
        }
        string s;
        while (x > 0) {
            s.push_back((x & 1) ? '1' : '0');
            x >>= 1;
        }
        reverse(s.begin(), s.end());
        return s;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_GodCheat1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        // 统一成 (小, 大)，方便排序去重
        C::edgeArr[i].u = min(u, v);
        C::edgeArr[i].v = max(u, v);
    }
    C::buildGraph();
    C::tarjan(1, 0);
    C::condense();
    C::dfs(1, 0);
    cin >> C::q;
    for (int i = 1, x, y; i <= C::q; i++) {
        cin >> x >> y;
        x = C::belong[x];
        y = C::belong[y];
        // 树上路径的点数 = 边数 + 1
        cout << C::toBinaryString(C::getDist(x, y) + 1) << '\n';
    }
    return 0;
}
#endif