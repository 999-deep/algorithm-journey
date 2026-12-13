// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code05_MinimumTotalDistanceTraveled
// 题目：最小移动总距离（LeetCode 2463）
//   所有工厂和机器人都分布在 x 轴上
//   factory[i][0] 为 i 号工厂的位置，factory[i][1] 为容量
//   robot[j] 为第 j 个机器人的位置，机器人到工厂的距离为位置差的绝对值
//   机器人可以去往任何工厂修理，但不能超过工厂容量，数据保证都能修好
//   返回所有机器人移动的最小总距离
// 题目链接：https://leetcode.cn/problems/minimum-total-distance-traveled/
// 原文件  ：src/class130/Code05_MinimumTotalDistanceTraveled.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MinimumTotalDistanceTraveled.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把类名改成 Solution（函数名 minimumTotalDistance 不变）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MinimumTotalDistanceTraveled {

    static const long long NA = LLONG_MAX;

    static const int MAXN = 101;
    static const int MAXM = 101;

    inline static int n, m;

    // 工厂下标从 1 开始，fac[i][0] 表示位置，fac[i][1] 表示容量
    inline static int fac[MAXN][2];

    // 机器人下标从 1 开始，rob[i] 表示位置
    inline static int rob[MAXM];

    // dp[i][j] : 1...i 工厂去修理 1...j 号机器人，最短总距离是多少
    inline static long long dp[MAXN][MAXM];

    // 前缀和数组
    inline static long long sum[MAXM];

    // 单调队列
    inline static int queue[MAXM];

    inline static int l, r;

    static void build(vector<vector<int>>& factory, vector<int>& robot) {
        // 工厂和机器人都根据所在位置排序
        sort(factory.begin(), factory.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[0] < b[0]; });
        sort(robot.begin(), robot.end());
        n = (int)factory.size();
        m = (int)robot.size();
        // 让工厂和机器人的下标都从 1 开始
        for (int i = 1; i <= n; i++) {
            fac[i][0] = factory[i - 1][0];
            fac[i][1] = factory[i - 1][1];
        }
        for (int i = 1; i <= m; i++) {
            rob[i] = robot[i - 1];
        }
        // dp 初始化：0 个工厂修 j 个机器人（j >= 1）不可行
        for (int j = 1; j <= m; j++) {
            dp[0][j] = NA;
        }
        // dp[i][0] 恒为 0（一个机器人都不修），上面循环不会写到它
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 0;
        }
    }

    // 最优解 O(n * m)
    // 其他题解都没有达到这个最优复杂度
    static long long minimumTotalDistance(vector<int>& robot, vector<vector<int>>& factory) {
        build(factory, robot);
        for (int i = 1, cap; i <= n; i++) {
            // i 号工厂的容量
            cap = fac[i][1];
            // sum[j] 表示
            // 1 号机器人去往 i 号工厂的距离
            // 2 号机器人去往 i 号工厂的距离
            // ...
            // j 号机器人去往 i 号工厂的距离
            // 上面全加起来，也就是前缀和的概念
            for (int j = 1; j <= m; j++) {
                sum[j] = sum[j - 1] + dist(i, j);
            }
            l = r = 0;
            for (int j = 1; j <= m; j++) {
                dp[i][j] = dp[i - 1][j];
                if (value(i, j) != NA) {
                    // 维护 value 的单调递增
                    while (l < r && value(i, queue[r - 1]) >= value(i, j)) {
                        r--;
                    }
                    queue[r++] = j;
                }
                // 窗口大小是 cap，j - cap 过期（queue 里存的是「从第几个机器人开始归 i 号工厂」）
                if (l < r && queue[l] == j - cap) {
                    l++;
                }
                if (l < r) {
                    dp[i][j] = min(dp[i][j], value(i, queue[l]) + sum[j]);
                }
            }
        }
        return dp[n][m];
    }

    // i 号工厂和 j 号机器人的距离
    static long long dist(int i, int j) {
        return llabs((long long)fac[i][0] - rob[j]);
    }

    // i 号工厂从 j 号机器人开始负责的指标
    // 真的可行，返回指标的值
    // 如果不可行，返回 NA
    static long long value(int i, int j) {
        if (dp[i - 1][j - 1] == NA) {
            return NA;
        }
        return dp[i - 1][j - 1] - sum[j - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // 本地测试入口：按 LeetCode 的入参顺序读
    // n 个工厂（位置 容量），m 个机器人位置
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int fn, rn;
    cin >> fn >> rn;
    vector<vector<int>> factory(fn, vector<int>(2));
    for (int i = 0; i < fn; i++) {
        cin >> factory[i][0] >> factory[i][1];
    }
    vector<int> robot(rn);
    for (int i = 0; i < rn; i++) {
        cin >> robot[i];
    }
    cout << Code05_MinimumTotalDistanceTraveled::minimumTotalDistance(robot, factory) << "\n";
    return 0;
}
#endif