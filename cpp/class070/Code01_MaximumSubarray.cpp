// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  Code01_MaximumSubarray
// 题目：子数组最大累加和（LeetCode 53）
//   给你一个整数数组 nums，返回非空子数组的最大累加和。
// 题目链接：https://leetcode.cn/problems/maximum-subarray/
// 原文件  ：src/class070/Code01_MaximumSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MaximumSubarray.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 子数组最大累加和
// 给你一个整数数组 nums
// 返回非空子数组的最大累加和
// 测试链接 : https://leetcode.cn/problems/maximum-subarray/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_MaximumSubarray {

    // 动态规划
    static int maxSubArray1(vector<int>& nums) {
        int n = nums.size();
        // dp[i] : 子数组必须以i位置的数做结尾，往左能延伸出来的最大累加和
        vector<int> dp(n);
        dp[0] = nums[0];
        int ans = nums[0];
        for (int i = 1; i < n; i++) {
            dp[i] = max(nums[i], dp[i - 1] + nums[i]);
            ans = max(ans, dp[i]);
        }
        return ans;
    }

    // 空间压缩
    static int maxSubArray2(vector<int>& nums) {
        int n = nums.size();
        int ans = nums[0];
        for (int i = 1, pre = nums[0]; i < n; i++) {
            pre = max(nums[i], pre + nums[i]);
            ans = max(ans, pre);
        }
        return ans;
    }

    // 如下代码为附加问题的实现
    // 子数组中找到拥有最大累加和的子数组
    // 并返回如下三个信息:
    // 1) 最大累加和子数组的开头left
    // 2) 最大累加和子数组的结尾right
    // 3) 最大累加和子数组的累加和sum
    // 如果不止一个子数组拥有最大累加和，那么找到哪一个都可以
    // Java 版是 public static int 三个字段，C++ 用 inline static 直接定义
    inline static int left = 0;

    inline static int right = 0;

    inline static int sum = 0;

    // 找到拥有最大累加和的子数组
    // 更新好全局变量left、right、sum
    // 上游调用函数可以直接使用这三个变量
    // 相当于返回了三个值
    static void extra(vector<int>& nums) {
        sum = INT_MIN;
        for (int l = 0, r = 0, pre = INT_MIN; r < (int) nums.size(); r++) {
            if (pre >= 0) {
                // 吸收前面的累加和有利可图
                // 那就不换开头
                pre += nums[r];
            } else {
                // 吸收前面的累加和已经无利可图
                // 那就换开头
                pre = nums[r];
                l = r;
            }
            if (pre > sum) {
                sum = pre;
                left = l;
                right = r;
            }
        }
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
    cout << Code01_MaximumSubarray::maxSubArray1(nums) << '\n';
    Code01_MaximumSubarray::extra(nums);
    cout << Code01_MaximumSubarray::left << ' ' << Code01_MaximumSubarray::right
         << ' ' << Code01_MaximumSubarray::sum << '\n';
    return 0;
}
#endif