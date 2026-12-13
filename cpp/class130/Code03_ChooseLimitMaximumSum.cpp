// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code03_ChooseLimitMaximumSum
// 题目：不超过连续 k 个元素的最大累加和（洛谷 P2627 Mowing the Lawn G）
//   给定长度为 n 的数组 arr，你可以随意选择数字
//   要求选择的方案中，连续选择的个数不能超过 k 个
//   返回能得到的最大累加和
// 题目链接：https://www.luogu.com.cn/problem/P2627
// 原文件  ：src/class130/Code03_ChooseLimitMaximumSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ChooseLimitMaximumSum.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_ChooseLimitMaximumSum {

    static const int MAXN = 100001;

    inline static int arr[MAXN];
    inline static long long sum[MAXN];
    inline static long long dp[MAXN];
    inline static int queue[MAXN];
    inline static int l, r;

    inline static int n, k;

    static long long compute() {
        for (int i = 1; i <= n; i++) {
            sum[i] = sum[i - 1] + arr[i];
        }
        l = r = 0;
        // 队列里放的是「断点」下标 j，价值是 value(j) = dp[j-1] - sum[j]
        queue[r++] = 0;
        for (int i = 1; i <= n; i++) {
            // 维护 value 的单调递减
            while (l < r && value(queue[r - 1]) <= value(i)) {
                r--;
            }
            queue[r++] = i;
            // 窗口是 [i-k, i]，i-k-1 过期
            if (l < r && queue[l] == i - k - 1) {
                l++;
            }
            dp[i] = value(queue[l]) + sum[i];
        }
        return dp[n];
    }

    // 不要 i 位置的数字产生的指标：到 i-1 为止的最优值，再减掉 sum[i]
    static long long value(int i) {
        return i == 0 ? 0 : (dp[i - 1] - sum[i]);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 静态成员都在 struct 里，main 中要用限定名访问
    using T = Code03_ChooseLimitMaximumSum;
    cin >> T::n >> T::k;
    for (int i = 1; i <= T::n; i++) {
        cin >> T::arr[i];
    }
    cout << T::compute() << "\n";
    return 0;
}
#endif