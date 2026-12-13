// ============================================================
// 第 059 集【必备】建图、链式前向星、拓扑排序  ·  Code02_TopoSortDynamicLeetcode
// 题目：课程表 II（拓扑排序模版，邻接表建图 / 动态方式）
//   共 numCourses 门课（0..numCourses-1），prerequisites[i] = [ai, bi] 表示学 ai 前必须先学 bi。
//   返回一种学完所有课的拓扑顺序；有环（不可能学完）则返回空数组。
// 题目链接：https://leetcode.cn/problems/course-schedule-ii/
// 原文件  ：src/class059/Code02_TopoSortDynamicLeetcode.java
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code02_TopoSortDynamicLeetcode.cpp
// 说明    ：LeetCode 模式，没有 main。提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 拓扑排序模版（Leetcode）
// 邻接表建图（动态方式）
// 课程表II
// 现在你总共有 numCourses 门课需要选，记为 0 到 numCourses - 1
// 给你一个数组 prerequisites ，其中 prerequisites[i] = [ai, bi]
// 表示在选修课程 ai 前 必须 先选修 bi
// 例如，想要学习课程 0 ，你需要先完成课程 1 ，我们用一个匹配来表示：[0,1]
// 返回你为了学完所有课程所安排的学习顺序。可能会有多个正确的顺序
// 你只要返回 任意一种 就可以了。如果不可能完成所有课程，返回 一个空数组

// 保留原 Java 类名
struct Code02_TopoSortDynamicLeetcode {

    static vector<int> findOrder(int numCourses, const vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph;
        // 0 ~ n-1
        for (int i = 0; i < numCourses; i++) {
            graph.push_back({});
        }
        // 入度表
        vector<int> indegree(numCourses, 0);
        for (const auto& edge : prerequisites) {
            graph[edge[1]].push_back(edge[0]);
            indegree[edge[0]]++;
        }
        vector<int> queue(numCourses, 0);
        int l = 0;
        int r = 0;
        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0) {
                queue[r++] = i;
            }
        }
        int cnt = 0;
        while (l < r) {
            int cur = queue[l++];
            cnt++;
            for (int next : graph[cur]) {
                if (--indegree[next] == 0) {
                    queue[r++] = next;
                }
            }
        }
        return cnt == numCourses ? queue : vector<int>();
    }
};
