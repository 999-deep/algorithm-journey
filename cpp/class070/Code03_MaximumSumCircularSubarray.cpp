// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  Code03_MaximumSumCircularSubarray
// 题目：环形子数组的最大和（LeetCode 918）
//   给定长度为 n 的环形数组（下标 0 与 n-1 相连），返回环形数组中子数组最大累加和。
// 题目链接：https://leetcode.cn/problems/maximum-sum-circular-subarray/
// 原文件  ：src/class070/Code03_MaximumSumCircularSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MaximumSumCircularSubarray.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 环形数组的子数组最大累加和
// 给定一个数组nums，长度为n
// nums是一个环形数组，下标0和下标n-1是连在一起的
// 返回环形数组中，子数组最大累加和
// 测试链接 : https://leetcode.cn/problems/maximum-sum-circular-subarray/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_MaximumSumCircularSubarray {

    static int maxSubarraySumCircular(vector<int>& nums) {
        int n = nums.size(), all = nums[0], maxsum = nums[0], minsum = nums[0];
        for (int i = 1, maxpre = nums[0], minpre = nums[0]; i < n; i++) {
            all += nums[i];
            maxpre = max(nums[i], nums[i] + maxpre);
            maxsum = max(maxsum, maxpre);
            minpre = min(nums[i], nums[i] + minpre);
            minsum = min(minsum, minpre);
        }
        // 1) maxsum
        // 2) all - minsum
        return all == minsum ? maxsum : max(maxsum, all - minsum);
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
    cout << Code03_MaximumSumCircularSubarray::maxSubarraySumCircular(nums) << '\n';
    return 0;
}
#endif