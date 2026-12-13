// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code02_SplitArrayLargestSum
// 题目：分割数组的最大值（画匠问题）
//   把非负整数数组切成 m 个非空连续子数组，使各自和的最大值最小。
// 题目链接：https://leetcode.cn/problems/split-array-largest-sum/
// 原文件  ：src/class051/Code02_SplitArrayLargestSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SplitArrayLargestSum.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SplitArrayLargestSum {

    // 时间复杂度O(n * log(sum))，额外空间复杂度O(1)
    static int splitArray(const vector<int>& nums, int k) {
        long long sum = 0;
        for (int num : nums) {
            sum += num;
        }
        long long ans = 0;
        // [0,sum]二分
        for (long long l = 0, r = sum, m, need; l <= r;) {
            // 中点m
            m = l + ((r - l) >> 1);
            // 必须让数组每一部分的累加和 <= m，请问划分成几个部分才够!
            need = f(nums, m);
            if (need <= k) {
                // 达标
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return (int) ans;
    }

    // 必须让数组arr每一部分的累加和 <= limit，请问划分成几个部分才够!
    // 返回需要的部分数量
    static int f(const vector<int>& arr, long long limit) {
        int parts = 1;
        long long sum = 0;
        for (int num : arr) {
            if (num > limit) {
                return INT_MAX;
            }
            if (sum + num > limit) {
                parts++;
                sum = num;
            } else {
                sum += num;
            }
        }
        return parts;
    }
};

#ifndef NO_MAIN
int main() {
    int n, k;
    while (cin >> n >> k) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            cin >> nums[i];
        }
        cout << Code02_SplitArrayLargestSum::splitArray(nums, k) << '\n';
    }
    return 0;
}
#endif