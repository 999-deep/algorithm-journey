// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code04_LastStoneWeightII
// 题目：最后一块石头的重量 II（LeetCode 1049）
//   每回合选两块石头粉碎，x<=y 时剩 y-x；求最后剩下的最小可能重量。
// 题目链接：https://leetcode.cn/problems/last-stone-weight-ii/
// 原文件  ：src/class073/Code04_LastStoneWeightII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LastStoneWeightII.cpp -o Code04
// 说明    ：LeetCode 模式。提交时把类名 Code04_LastStoneWeightII 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_LastStoneWeightII {

    static int lastStoneWeightII(vector<int>& nums) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }
        // nums中随意选择数字
        // 累加和一定要 <= sum / 2
        // 又尽量接近
        // 注：原 Java 写作 int near = near(nums, sum / 2);
        //     Java 的变量名和方法名不冲突，C++ 里 int near = near(...) 会让初始值里的
        //     near 解析成刚声明的变量，所以这里的局部变量改名为 best（方法名 near 保留）。
        int best = near(nums, sum / 2);
        return sum - best - best;
    }

    // 非负数组nums中，子序列累加和不超过t，但是最接近t的累加和是多少
    // 01背包问题(子集累加和尽量接近t) + 空间压缩
    static int near(const vector<int>& nums, int t) {
        vector<int> dp(t + 1, 0);
        for (int num : nums) {
            for (int j = t; j >= num; j--) {
                // dp[i][j] = Math.max(dp[i-1][j], dp[i-1][j-nums[i]]+nums[i])
                dp[j] = max(dp[j], dp[j - num] + num);
            }
        }
        return dp[t];
    }
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main。这里补一个最小自测入口。
int main() {
    vector<int> stones = {2, 7, 4, 1, 8, 1};
    cout << Code04_LastStoneWeightII::lastStoneWeightII(stones) << '\n';
    return 0;
}
#endif