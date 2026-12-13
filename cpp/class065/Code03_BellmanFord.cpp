// ============================================================
// 第 065 集【必备】A星、Floyd、Bellman-Ford与SPFA  ·  Code03_BellmanFord
// 题目：K 站中转内最便宜的航班 · LeetCode 787
//   给定 n 个城市和航班数组 flights[i] = [from, to, price]，
//   求从 src 到 dst、最多经过 k 站中转的最便宜价格，不存在返回 -1。
// 题目链接：https://leetcode.cn/problems/cheapest-flights-within-k-stops/
// 原文件  ：src/class065/Code03_BellmanFord.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_BellmanFord.cpp -o Code03
// 说明    ：LeetCode 模式（方法题，无输入），提交时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Bellman-Ford算法应用（不是模版）
// k站中转内最便宜的航班
// 有 n 个城市通过一些航班连接。给你一个数组 flights
// 其中 flights[i] = [fromi, toi, pricei]
// 表示该航班都从城市 fromi 开始，以价格 pricei 抵达 toi。
// 现在给定所有的城市和航班，以及出发城市 src 和目的地 dst，你的任务是找到出一条最多经过 k 站中转的路线
// 使得从 src 到 dst 的 价格最便宜 ，并返回该价格。 如果不存在这样的路线，则输出 -1。
// 测试链接 : https://leetcode.cn/problems/cheapest-flights-within-k-stops/

// 保留原 Java 类名（提交 LeetCode 时把类名改成 Solution）
struct Code03_BellmanFord {

    // Bellman-Ford算法
    // 针对此题改写了松弛逻辑，课上讲了细节
    static int findCheapestPrice(int n, const vector<vector<int>>& flights, int start, int target, int k) {
        vector<int> cur(n, INT_MAX);
        cur[start] = 0;
        for (int i = 0; i <= k; i++) {
            // 必须是 cur 的副本：这一轮只能从「上一轮的结果」出发松弛，
            // 否则同一条路径会在同一轮里被连走多条边，等价于放开了中转次数限制
            vector<int> next = cur;
            for (const vector<int>& edge : flights) {
                // a -> b , w
                if (cur[edge[0]] != INT_MAX) {
                    next[edge[1]] = min(next[edge[1]], cur[edge[0]] + edge[2]);
                }
            }
            cur = next;
        }
        return cur[target] == INT_MAX ? -1 : cur[target];
    }

};

// 说明：本文件是 LeetCode 的方法题，Java 原版没有 main。
// 为了让每个 cpp 都能单独编译，这里补一个本地自测入口（同样放在 NO_MAIN 里）。
// 本地验证的完整对拍见同目录 tests.cpp（用暴力枚举所有简单路径）。

#ifndef NO_MAIN
// 本地自测：n e / e 行 (u v w) / src dst k
int main() {
    int n, e;
    if (!(cin >> n >> e)) return 0;
    vector<vector<int>> flights(e, vector<int>(3));
    for (int i = 0; i < e; i++) {
        cin >> flights[i][0] >> flights[i][1] >> flights[i][2];
    }
    int src, dst, k;
    cin >> src >> dst >> k;
    cout << Code03_BellmanFord::findCheapestPrice(n, flights, src, dst, k) << '\n';
    return 0;
}
#endif