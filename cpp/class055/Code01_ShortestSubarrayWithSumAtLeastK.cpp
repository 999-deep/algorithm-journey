// ============================================================
// 第 055 集【必备】单调队列-下  ·  Code01_ShortestSubarrayWithSumAtLeastK
// 题目：和至少为 K 的最短子数组
//   给定数组 arr（元素可正、可负、可为 0）和正数 k，
//   返回累加和 >= k 的所有子数组中最短的那个长度，没有则返回 -1。
// 题目链接：https://leetcode.cn/problems/shortest-subarray-with-sum-at-least-k/
// 原文件  ：src/class055/Code01_ShortestSubarrayWithSumAtLeastK.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ShortestSubarrayWithSumAtLeastK.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 Code01_ShortestSubarrayWithSumAtLeastK 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_ShortestSubarrayWithSumAtLeastK {

    static const int MAXN = 100001;

    // sum[0] : 前0个数的前缀和
    // sum[i] : 前i个数的前缀和
    inline static long long sum[MAXN];

    inline static int deque[MAXN];

    inline static int h, t;

    static int shortestSubarray(vector<int>& arr, int K) {
        int n = (int)arr.size();
        for (int i = 0; i < n; i++) {
            // [3,4,5]
            //  0 1 2
            // sum[0] = 0
            // sum[1] = 3
            // sum[2] = 7
            // sum[3] = 12
            sum[i + 1] = sum[i] + arr[i];
        }
        h = t = 0;
        int ans = INT_MAX;
        for (int i = 0; i <= n; i++) {
            // 前0个数前缀和
            // 前1个数前缀和
            // 前2个数前缀和
            // ...
            // 前n个数前缀和
            while (h != t && sum[i] - sum[deque[h]] >= K) {
                // 如果当前的前缀和 - 头前缀和，达标！
                ans = min(ans, i - deque[h++]);
            }
            // 前i个数前缀和，从尾部加入
            // 小 大
            while (h != t && sum[deque[t - 1]] >= sum[i]) {
                t--;
            }
            deque[t++] = i;
        }
        return ans != INT_MAX ? ans : -1;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 n k，再读 n 个元素，输出最短长度
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(arr, k) << '\n';
    return 0;
}
#endif