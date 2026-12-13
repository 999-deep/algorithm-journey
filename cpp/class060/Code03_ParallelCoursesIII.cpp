// ============================================================
// 第 060 集【必备】拓扑排序的扩展技巧  ·  Code03_ParallelCoursesIII
// 题目：并行课程 III（LeetCode 2050）
//   n 门课（1..n），relations[j] = [p, q] 表示 p 是 q 的先修课；
//   time[i] 是第 i+1 门课要花几个月，可同时上任意多门课，
//   求上完所有课的最少月份数（先修关系保证是 DAG）。
// 题目链接：https://leetcode.cn/problems/parallel-courses-iii/
// 原文件  ：src/class060/Code03_ParallelCoursesIII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ParallelCoursesIII.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把结构体名 Code03_ParallelCoursesIII 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 并行课程 III
// 给你一个整数 n ，表示有 n 节课，课程编号从 1 到 n
// 同时给你一个二维整数数组 relations ，
// 其中 relations[j] = [prevCoursej, nextCoursej]
// 表示课程 prevCoursej 必须在课程 nextCoursej 之前 完成（先修课的关系）
// 同时给你一个下标从 0 开始的整数数组 time
// 其中 time[i] 表示完成第 (i+1) 门课程需要花费的 月份 数。
// 请你根据以下规则算出完成所有课程所需要的 最少 月份数：
// 如果一门课的所有先修课都已经完成，你可以在 任意 时间开始这门课程。
// 你可以 同时 上 任意门课程 。请你返回完成所有课程所需要的 最少 月份数。
// 注意：测试数据保证一定可以完成所有课程（也就是先修课的关系构成一个有向无环图）

// 保留原 Java 类名
struct Code03_ParallelCoursesIII {

    static int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        // 点 : 1....n
        vector<vector<int>> graph(n + 1);
        vector<int> indegree(n + 1, 0);
        for (auto& edge : relations) {
            graph[edge[0]].push_back(edge[1]);
            indegree[edge[1]]++;
        }
        vector<int> queue(n);
        int l = 0;
        int r = 0;
        for (int i = 1; i <= n; i++) {
            if (indegree[i] == 0) {
                queue[r++] = i;
            }
        }
        vector<int> cost(n + 1, 0);
        int ans = 0;
        while (l < r) {
            int cur = queue[l++];
            // 1 : time[0]
            // x : time[x-1]
            cost[cur] += time[cur - 1];
            ans = max(ans, cost[cur]);
            for (int next : graph[cur]) {
                // next 必须等 cur 做完才能开始，所以把「最早可开工时刻」往大推
                cost[next] = max(cost[next], cost[cur]);
                if (--indegree[next] == 0) {
                    queue[r++] = next;
                }
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：n m / m 行 p q / n 个 time 值
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> relations(m, vector<int>(2));
    for (int i = 0; i < m; i++) cin >> relations[i][0] >> relations[i][1];
    vector<int> time(n);
    for (int i = 0; i < n; i++) cin >> time[i];
    cout << Code03_ParallelCoursesIII::minimumTime(n, relations, time) << '\n';
    return 0;
}
#endif