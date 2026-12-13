// ============================================================
// 079【必备】树型dp-下  ·  Code01_MinimumFuelCost
// 题目：到达首都的最少油耗
//   一棵 n 个节点的树，0 是首都，每个城市一个代表、一辆车（seats 个座位）
//   代表可以拼车，相邻城市之间一辆车油耗 1 升，求所有代表到首都的最少总油耗
// 题目链接：https://leetcode.cn/problems/minimum-fuel-cost-to-report-to-the-capital/
// 原文件  ：src/class079/Code01_MinimumFuelCost.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumFuelCost.cpp -o Code01
// 提交 LeetCode 时把类名 Code01_MinimumFuelCost 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_MinimumFuelCost {

    // 原方法 minimumFuelCost(int[][] roads, int seats)
    // C++ 里用 vector 代替二维数组；返回值是 long long（Java 的 long）
    static long long minimumFuelCost(vector<vector<int>>& roads, int seats) {
        int n = (int)roads.size() + 1;
        vector<vector<int>> graph(n);
        for (vector<int>& r : roads) {
            graph[r[0]].push_back(r[1]);
            graph[r[1]].push_back(r[0]);
        }
        vector<int> size(n);
        vector<long long> cost(n);
        f(graph, seats, 0, -1, size, cost);
        return cost[0];
    }

    // 根据图，当前来到u，u的父节点是p
    // 遍历完成后，请填好size[u]、cost[u]
    static void f(const vector<vector<int>>& graph, int seats, int u, int p, vector<int>& size, vector<long long>& cost) {
        size[u] = 1;
        for (int v : graph[u]) {
            if (v != p) {
                f(graph, seats, v, u, size, cost);

                size[u] += size[v];
                cost[u] += cost[v];
                // a/b向上取整，可以写成(a+b-1)/b
                // (size[v]+seats-1) / seats = size[v] / seats 向上取整
                cost[u] += (size[v] + seats - 1) / seats;
            }
        }
    }
};

#ifndef NO_MAIN
// 输入：n（节点数），随后 n-1 行边，最后一行 seats
int main() {
    int n;
    while (scanf("%d", &n) == 1) {
        vector<vector<int>> roads(n - 1, vector<int>(2));
        for (int i = 0; i < n - 1; i++) {
            scanf("%d %d", &roads[i][0], &roads[i][1]);
        }
        int seats;
        scanf("%d", &seats);
        printf("%lld\n", Code01_MinimumFuelCost::minimumFuelCost(roads, seats));
    }
    return 0;
}
#endif