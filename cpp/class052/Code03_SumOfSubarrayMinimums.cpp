// ============================================================
// 第 052 集【必备】单调栈-上  ·  Code03_SumOfSubarrayMinimums
// 题目：子数组的最小值之和
//   求所有连续子数组最小值之和，答案对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/sum-of-subarray-minimums/
// 原文件  ：src/class052/Code03_SumOfSubarrayMinimums.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SumOfSubarrayMinimums.cpp -o Code03
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_SumOfSubarrayMinimums {

    static const int MOD = 1000000007;
    static const int MAXN = 30001;

    inline static int stack[MAXN];
    inline static int r;

    static int sumSubarrayMins(vector<int> &arr) {
        long long ans = 0;
        r = 0;
        // 注意课上讲的相等情况的修正
        for (int i = 0; i < (int)arr.size(); i++) {
            while (r > 0 && arr[stack[r - 1]] >= arr[i]) {
                int cur = stack[--r];
                int left = r == 0 ? -1 : stack[r - 1];
                ans = (ans + (long long)(cur - left) * (i - cur) * arr[cur]) % MOD;
            }
            stack[r++] = i;
        }
        while (r > 0) {
            int cur = stack[--r];
            int left = r == 0 ? -1 : stack[r - 1];
            ans = (ans + (long long)(cur - left) * ((int)arr.size() - cur) * arr[cur]) % MOD;
        }
        return (int)ans;
    }
};

#ifndef NO_MAIN
// 本地自测：n、n 个数字 -> 子数组最小值之和（对 1e9+7 取模）
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);
    printf("%d\n", Code03_SumOfSubarrayMinimums::sumSubarrayMins(arr));
    return 0;
}
#endif