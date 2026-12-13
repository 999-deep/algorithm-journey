// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code01_MinimumSizeSubarraySum
// 题目：长度最小的子数组（Minimum Size Subarray Sum）
//   给定正整数数组和目标 target，求和 >= target 的最短子数组长度，不存在返回 0。
// 题目链接：https://leetcode.cn/problems/minimum-size-subarray-sum/
// 原文件  ：src/class049/Code01_MinimumSizeSubarraySum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumSizeSubarraySum.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 Code01_MinimumSizeSubarraySum 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MinimumSizeSubarraySum {

    // 原方法，保留方法名和变量名
    static int minSubArrayLen(int target, vector<int>& nums) {
        int ans = INT_MAX;
        // nums.size() 是 size_t，先转 int（原 java 的 nums.length 就是 int）
        int n = (int)nums.size();
        for (int l = 0, r = 0, sum = 0; r < n; r++) {
            sum += nums[r];
            while (sum - nums[l] >= target) {
                // sum : nums[l....r]
                // 如果l位置的数从窗口出去，还能继续达标，那就出去
                sum -= nums[l++];
            }
            if (sum >= target) {
                ans = min(ans, r - l + 1);
            }
        }
        return ans == INT_MAX ? 0 : ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 target 和 n，再读 n 个数
    int target, n;
    if (!(cin >> target >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << Code01_MinimumSizeSubarraySum::minSubArrayLen(target, nums) << '\n';
    return 0;
}
#endif