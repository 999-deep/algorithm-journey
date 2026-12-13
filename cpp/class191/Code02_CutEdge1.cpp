// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code02_CutEdge1
// 题目：查找网络中的关键连接（找出所有割边，返回每条割边的两个端点）· LeetCode 1192
//   图有 n 个点（编号 0~n-1）、m 条边，保证连通，可能有重边和自环，
//   返回所有割边，每条割边用两个端点表示，顺序任意。
// 题目链接：https://leetcode.cn/problems/critical-connections-in-a-network/
// 原文件  ：src/class191/Code02_CutEdge1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CutEdge1.cpp -o Code02
// 说明    ：LeetCode 模式（方法题）。原 java 里是 Code02_CutEdge1.Solution，
//           提交时把结构体名改成 Solution，只提交 criticalConnections 所在的类。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 割边模版题2：LeetCode 1192 关键连接
// 测试链接 : https://leetcode.cn/problems/critical-connections-in-a-network/
struct Code02_CutEdge1 {

    static const int MAXN = 100001;
    static const int MAXM = 100001;

    inline static int n, m;

    // 存题目给的原始边（1 基），最后按它把答案还原成 0 基
    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static bool cutEdge[MAXM];

    // 多组数据/多次调用时清干净，1..n 段头指针和 dfn、low 必须归零
    static void prepare() {
        cntg = 1;
        cntd = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = dfn[i] = low[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            cutEdge[i] = false;
        }
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版 tarjan，n、m <= 10^5，一条链上递归深度也能到 10^5，
    // 本地 Windows 默认 1MB 栈会爆，评测机（Linux，栈更大）是够的
    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                low[u] = min(low[u], low[v]);
                // low[v] > dfn[u]：v 这一侧回不到 u 及以上，这条边是割边
                if (low[v] > dfn[u]) {
                    cutEdge[e >> 1] = true;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    static vector<vector<int>> criticalConnections(int nodeCnt, vector<vector<int>>& connections) {
        n = nodeCnt;
        m = (int)connections.size();
        prepare();
        for (int i = 1; i <= m; i++) {
            a[i] = connections[i - 1][0] + 1;
            b[i] = connections[i - 1][1] + 1;
            addEdge(a[i], b[i]);
            addEdge(b[i], a[i]);
        }
        tarjan(1, 0);
        vector<vector<int>> ans;
        for (int i = 1; i <= m; i++) {
            if (cutEdge[i]) {
                ans.push_back({a[i] - 1, b[i] - 1});
            }
        }
        return ans;
    }

};

// 原 java 是 LeetCode 方法题，没有 main。
// 这里补一个本地自测入口：读 n m，再读 m 行 0 基的 u v，输出每条割边的两个端点。
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_CutEdge1;
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> connections(m, vector<int>(2));
    for (int i = 0; i < m; i++) {
        cin >> connections[i][0] >> connections[i][1];
    }
    vector<vector<int>> ans = C::criticalConnections(n, connections);
    for (const vector<int>& p : ans) {
        cout << p[0] << " " << p[1] << '\n';
    }
    return 0;
}
#endif