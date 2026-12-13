// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code02_TwoCityScheduling
// 题目：两地调度（Two City Scheduling）
//   公司计划面试 2n 个人，costs[i]=[aCosti, bCosti] 表示第 i 人
//   飞往 a / b 市的费用，要求每个城市都有 n 人抵达，求最低总费用。
// 题目链接：https://leetcode.cn/problems/two-city-scheduling/
// 原文件  ：src/class089/Code02_TwoCityScheduling.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TwoCityScheduling.cpp -o Code02
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code02_TwoCityScheduling 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TwoCityScheduling {

    // 先假设所有人都去 a 市，总费用 sum
    // 再把第 i 个人改派到 b 市的代价是 costs[i][1]-costs[i][0]
    // 必须正好改派 n/2 个人，改派代价最小的 n/2 个即可
    static int twoCitySchedCost(vector<vector<int>>& costs) {
        int n = costs.size();
        vector<int> arr(n);
        int sum = 0;
        for (int i = 0; i < n; i++) {
            arr[i] = costs[i][1] - costs[i][0];
            sum += costs[i][0];
        }
        sort(arr.begin(), arr.end());
        int m = n / 2;
        for (int i = 0; i < m; i++) {
            sum += arr[i];
        }
        return sum;
    }
};

#ifndef NO_MAIN
int main() {
    int n;  // 人数（题目里是 2n，这里直接读总人数）
    while (cin >> n) {
        vector<vector<int>> costs(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            cin >> costs[i][0] >> costs[i][1];
        }
        cout << Code02_TwoCityScheduling::twoCitySchedCost(costs) << "\n";
    }
    return 0;
}
#endif