// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code06_SumOfTotalStrength
// 题目：巫师力量和（LeetCode 2281）
//   给定长度为 n 的数组 arr，下标从 0 开始
//   任何一个子数组的指标为：子数组累加和 * 子数组中最小值
//   返回 arr 中所有子数组指标的累加和，答案对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/sum-of-total-strength-of-wizards/
// 原文件  ：src/class130/Code06_SumOfTotalStrength.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_SumOfTotalStrength.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把类名改成 Solution（函数名 totalStrength 不变）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_SumOfTotalStrength {

    static const int MOD = 1000000007;

    // 单调栈：为每个位置 m 找到「左边第一个更小的位置 l」和「右边第一个不大于它的位置 r」
    // 这样每个子数组的指标只会被它的最小值位置算一次
    static int totalStrength(vector<int>& arr) {
        int n = (int)arr.size();
        int pre = arr[0] % MOD;
        // sumsum 是「前缀和的再前缀和」
        vector<int> sumsum(n);
        sumsum[0] = pre;
        for (int i = 1; i < n; i++) {
            pre = (int)(((long long)pre + arr[i]) % MOD);
            sumsum[i] = (int)(((long long)sumsum[i - 1] + pre) % MOD);
        }
        vector<int> stack_(n);
        int size = 0;
        int ans = 0;
        for (int i = 0; i < n; i++) {
            while (size > 0 && arr[stack_[size - 1]] >= arr[i]) {
                int m = stack_[--size];
                int l = size > 0 ? stack_[size - 1] : -1;
                ans = (int)(((long long)ans + sum(arr, sumsum, l, m, i)) % MOD);
            }
            stack_[size++] = i;
        }
        while (size > 0) {
            int m = stack_[--size];
            int l = size > 0 ? stack_[size - 1] : -1;
            ans = (int)(((long long)ans + sum(arr, sumsum, l, m, n)) % MOD);
        }
        return ans;
    }

    // 以 m 为最小值位置时，左端点 a ∈ (l, m]，右端点 b ∈ [m, r)
    // 求所有这类子数组的 (子数组和) 之和，再乘 arr[m]
    static int sum(vector<int>& arr, vector<int>& sumsum, int l, int m, int r) {
        long long left = sumsum[r - 1];
        if (m - 1 >= 0) {
            left = (left - sumsum[m - 1] + MOD) % MOD;
        }
        left = (left * (m - l)) % MOD;
        long long right = 0;
        if (m - 1 >= 0) {
            right = (right + sumsum[m - 1]) % MOD;
        }
        if (l - 1 >= 0) {
            right = (right - sumsum[l - 1] + MOD) % MOD;
        }
        right = (right * (r - m)) % MOD;
        return (int)((((left - right + MOD) % MOD) * arr[m]) % MOD);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    cout << Code06_SumOfTotalStrength::totalStrength(arr) << "\n";
    return 0;
}
#endif