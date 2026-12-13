// ============================================================
// 第 072 集【必备】最长递增子序列问题与扩展  ·  Code01_LongestIncreasingSubsequence
// 题目：最长递增子序列 / 最长不下降子序列
//   给定整数数组 nums，求最长严格递增子序列长度、最长不下降子序列长度。
// 题目链接：https://leetcode.cn/problems/longest-increasing-subsequence/
// 原文件  ：src/class072/Code01_LongestIncreasingSubsequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LongestIncreasingSubsequence.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长递增子序列和最长不下降子序列
// 给定一个整数数组nums
// 找到其中最长严格递增子序列长度、最长不下降子序列长度
// 测试链接 : https://leetcode.cn/problems/longest-increasing-subsequence/

// 保留原 Java 类名
struct Code01_LongestIncreasingSubsequence {

    // 普通解法的动态规划
    // 时间复杂度O(n^2)，数组稍大就会超时
    static int lengthOfLIS1(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> dp(n);
        int ans = 0;
        for (int i = 0; i < n; i++) {
            dp[i] = 1;
            for (int j = 0; j < i; j++) {
                if (nums[j] < nums[i]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }

    // 最优解
    // 时间复杂度O(n * logn)
    static int lengthOfLIS2(vector<int>& nums) {
        int n = (int)nums.size();
        vector<int> ends(n);
        // len表示ends数组目前的有效区长度
        // ends[0...len-1]是有效区，有效区内的数字一定严格升序
        int len = 0;
        for (int i = 0, find; i < n; i++) {
            find = bs1(ends, len, nums[i]);
            if (find == -1) {
                ends[len++] = nums[i];
            } else {
                ends[find] = nums[i];
            }
        }
        return len;
    }

    // "最长递增子序列"使用如下二分搜索 :
    // ends[0...len-1]是严格升序的，找到>=num的最左位置
    // 如果不存在返回-1
    static int bs1(vector<int>& ends, int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] >= num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // 如果求最长不下降子序列，那么使用如下的二分搜索 :
    // ends[0...len-1]是不降序的
    // 在其中找到>num的最左位置，如果不存在返回-1
    // 如果求最长不下降子序列，就在lengthOfLIS中把bs1方法换成bs2方法
    // 已经用对数器验证了，是正确的
    static int bs2(vector<int>& ends, int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] > num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
// 本地自测：n，然后 n 个整数
// 输出：严格递增 LIS1、严格递增 LIS2、最长不下降子序列（bs2 版本）
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    using C = Code01_LongestIncreasingSubsequence;
    vector<int> a = nums, b = nums;
    int strict1 = C::lengthOfLIS1(a);
    int strict2 = C::lengthOfLIS2(b);
    // 最长不下降子序列：同一个流程，只把 bs1 换成 bs2
    vector<int> ends(n);
    int len = 0;
    for (int i = 0; i < n; i++) {
        int find = C::bs2(ends, len, nums[i]);
        if (find == -1) ends[len++] = nums[i];
        else ends[find] = nums[i];
    }
    cout << strict1 << ' ' << strict2 << ' ' << len << '\n';
    return 0;
}
#endif