// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code03_TrappingRainWater
// 题目：接雨水（Trapping Rain Water）
//   给定 n 个非负整数表示宽度为 1 的柱子高度
//   求下雨之后柱子之间能接住多少雨水
// 题目链接：https://leetcode.cn/problems/trapping-rain-water/
// 原文件  ：src/class050/Code03_TrappingRainWater.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TrappingRainWater.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把想交的那个版本改名为 trap，另一个删掉或改名。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_TrappingRainWater {

    // 辅助数组的解法（不是最优解）
    // 时间复杂度O(n)，额外空间复杂度O(n)
    // 提交时改名为trap
    static int trap1(vector<int>& nums) {
        int n = (int)nums.size();
        if (n == 0) return 0;
        vector<int> lmax(n), rmax(n);
        lmax[0] = nums[0];
        // 0~i范围上的最大值，记录在lmax[i]
        for (int i = 1; i < n; i++) {
            lmax[i] = max(lmax[i - 1], nums[i]);
        }
        rmax[n - 1] = nums[n - 1];
        // i~n-1范围上的最大值，记录在rmax[i]
        for (int i = n - 2; i >= 0; i--) {
            rmax[i] = max(rmax[i + 1], nums[i]);
        }
        int ans = 0;
        //   x              x
        //   0 1 2 3...n-2 n-1
        for (int i = 1; i < n - 1; i++) {
            ans += max(0, min(lmax[i - 1], rmax[i + 1]) - nums[i]);
        }
        return ans;
    }

    // 双指针的解法（最优解）
    // 时间复杂度O(n)，额外空间复杂度O(1)
    // 提交时改名为trap
    // 关键：i 位置的水量只由「左侧最大」和「右侧最大」中较小的那个决定，
    //       谁小就结算谁那一侧，因为较小的一侧的对面的最大值已经确定够用了。
    static int trap2(vector<int>& nums) {
        int n = (int)nums.size();
        if (n < 3) return 0;   // 原 Java 用 nums.length-2 自然退化成空循环，这里显式挡一下更清楚
        int l = 1, r = n - 2, lmax = nums[0], rmax = nums[n - 1];
        int ans = 0;
        while (l <= r) {
            if (lmax <= rmax) {
                ans += max(0, lmax - nums[l]);
                lmax = max(lmax, nums[l++]);
            } else {
                ans += max(0, rmax - nums[r]);
                rmax = max(rmax, nums[r--]);
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << "trap1 = " << Code03_TrappingRainWater::trap1(nums) << '\n';
    cout << "trap2 = " << Code03_TrappingRainWater::trap2(nums) << '\n';
    return 0;
}
#endif