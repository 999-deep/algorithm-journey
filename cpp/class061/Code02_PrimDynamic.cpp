// ============================================================
// 第 061 集【必备】最小生成树  ·  Code02_PrimDynamic
// 题目：Prim 算法模版（洛谷 P3366）· 动态空间实现
//   n 个点、m 条无向边，求最小生成树权值；图不连通输出 orz
// 题目链接：https://www.luogu.com.cn/problem/P3366
// 原文件  ：src/class061/Code02_PrimDynamic.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PrimDynamic.cpp -o Code02_PrimDynamic
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 时间复杂度O(n + m) + O(m * log m)
struct Code02_PrimDynamic {

    // 与 main 原来那段核心过程相同：graph[u] 里存 {到达的点, 花费}
    static string compute(int n, const vector<vector<pair<int, int>>>& graph) {
        // 原 Java 的 record 是 int[]{到达的节点, 到达的花费}，堆按 record[1] 排序；
        // C++ 这里用 pair<花费, 到达的节点> + greater，等价于「按花费的小根堆」
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
        // int[] record
        // record[0] : 到达的节点
        // record[1] : 到达的花费
        for (const auto& edge : graph[1]) {
            heap.push({edge.second, edge.first});
        }
        // 哪些节点已经发现过了
        vector<bool> set(n + 1, false);
        int nodeCnt = 1;
        set[1] = true;
        int ans = 0;
        while (!heap.empty()) {
            auto [cost, next] = heap.top();
            heap.pop();
            if (!set[next]) {
                nodeCnt++;
                set[next] = true;
                ans += cost;
                for (const auto& e : graph[next]) {
                    heap.push({e.second, e.first});
                }
            }
        }
        return nodeCnt == n ? to_string(ans) : string("orz");
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    while (cin >> n) {
        // graph[0] 是空表，节点编号 1..n
        vector<vector<pair<int, int>>> graph(n + 1);
        cin >> m;
        for (int i = 0, u, v, w; i < m; i++) {
            cin >> u >> v >> w;
            graph[u].push_back({v, w});
            graph[v].push_back({u, w});
        }
        cout << Code02_PrimDynamic::compute(n, graph) << '\n';
    }
    return 0;
}
#endif