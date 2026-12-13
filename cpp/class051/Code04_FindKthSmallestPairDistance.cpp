// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code04_FindKthSmallestPairDistance
// 题目：找出第 K 小的数对距离
//   数对距离 = |a-b|，求所有数对距离中第 k 小的那个。
// 题目链接：https://leetcode.cn/problems/find-k-th-smallest-pair-distance/
// 原文件  ：src/class051/Code04_FindKthSmallestPairDistance.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FindKthSmallestPairDistance.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_FindKthSmallestPairDistance {

    // 时间复杂度O(n * log(n) + log(max-min) * n)，额外空间复杂度O(1)
    static int smallestDistancePair(vector<int>& nums, int k) {
        int n = (int) nums.size();
        sort(nums.begin(), nums.end());
        int ans = 0;
        // [0, 最大-最小]，不停二分
        for (int l = 0, r = nums[n - 1] - nums[0], m, cnt; l <= r;) {
            // m中点，arr中任意两数的差值 <= m
            m = l + ((r - l) >> 1);
            // 返回数字对的数量
            cnt = f(nums, m);
            if (cnt >= k) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // arr中任意两数的差值 <= limit
    // 这样的数字配对，有几对？
    static int f(const vector<int>& arr, int limit) {
        int ans = 0;
        int n = (int) arr.size();
        // O(n)
        for (int l = 0, r = 0; l < n; l++) {
            // l......r r+1
            while (r + 1 < n && arr[r + 1] - arr[l] <= limit) {
                r++;
            }
            // arr[l...r]范围上的数差值的绝对值都不超过limit
            // arr[0...3]
            // 0,1
            // 0,2
            // 0,3
            // 二分的 limit 始终 >= 0，所以 while 结束后必有 r >= l
            ans += r - l;
        }
        return ans;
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
        cout << Code04_FindKthSmallestPairDistance::smallestDistancePair(nums, k) << '\n';
    }
    return 0;
}
#endif