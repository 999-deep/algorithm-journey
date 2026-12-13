// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code02_CutEdge2
// 题目：查找网络中的关键连接（作者给出的 C++ 版）· LeetCode 1192
//   图有 n 个点（编号 0~n-1）、m 条边，保证连通，可能有重边和自环，
//   返回所有割边，每条割边用两个端点表示，顺序任意。
// 题目链接：https://leetcode.cn/problems/critical-connections-in-a-network/
// 原文件  ：src/class191/Code02_CutEdge2.java（原文件内容就是注释着的 C++，
//           这里把它恢复成可编译的 .cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CutEdge2.cpp -o Code02_2
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 割边模版题2，作者 C++ 版
struct Code02_CutEdge2 {

    static const int MAXN = 100001;
    static const int MAXM = 100001;

    inline static int n, m;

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

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_CutEdge2;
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