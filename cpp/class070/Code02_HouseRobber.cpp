// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  Code02_HouseRobber
// 题目：打家劫舍（LeetCode 198）
//   给定一个数组，随意选择数字，不能选相邻的数字，返回能得到的最大累加和。
// 题目链接：https://leetcode.cn/problems/house-robber/
// 原文件  ：src/class070/Code02_HouseRobber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_HouseRobber.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 数组中不能选相邻元素的最大累加和
// 给定一个数组，可以随意选择数字
// 但是不能选择相邻的数字，返回能得到的最大累加和
// 测试链接 : https://leetcode.cn/problems/house-robber/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_HouseRobber {

    // 动态规划
    static int rob1(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums[0];
        }
        if (n == 2) {
            return max(nums[0], nums[1]);
        }
        // dp[i] : nums[0...i]范围上可以随意选择数字，但是不能选相邻数，能得到的最大累加和
        vector<int> dp(n);
        dp[0] = nums[0];
        dp[1] = max(nums[0], nums[1]);
        for (int i = 2; i < n; i++) {
            dp[i] = max(dp[i - 1], max(nums[i], dp[i - 2] + nums[i]));
        }
        return dp[n - 1];
    }

    // 空间压缩
    static int rob2(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums[0];
        }
        if (n == 2) {
            return max(nums[0], nums[1]);
        }
        int prepre = nums[0];
        int pre = max(nums[0], nums[1]);
        for (int i = 2, cur; i < n; i++) {
            cur = max(pre, max(nums[i], prepre + nums[i]));
            prepre = pre;
            pre = cur;
        }
        return pre;
    }

};

#ifndef NO_MAIN
// 本地自测：n，然后 n 个数
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << Code02_HouseRobber::rob1(nums) << ' '
         << Code02_HouseRobber::rob2(nums) << '\n';
    return 0;
}
#endif