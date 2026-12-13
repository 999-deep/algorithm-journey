// ============================================================
// 第 072 集【必备】最长递增子序列问题与扩展  ·  Code03_MinimumOperationsToMakeArraykIncreasing
// 题目：使数组 K 递增的最少操作次数（LeetCode 2111）
//   下标相差 k 的元素必须满足 arr[i-k] <= arr[i]；每次操作可把任意一个数
//   改成任意正整数，求最少操作次数。
// 题目链接：https://leetcode.cn/problems/minimum-operations-to-make-the-array-k-increasing/
// 原文件  ：src/class072/Code03_MinimumOperationsToMakeArraykIncreasing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumOperationsToMakeArraykIncreasing.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 使数组K递增的最少操作次数
// 给你一个下标从0开始包含n个正整数的数组arr，和一个正整数k
// 如果对于每个满足 k <= i <= n-1 的下标 i
// 都有 arr[i-k] <= arr[i] ，那么称 arr 是K递增的
// 每一次操作中，你可以选择一个下标i并将arr[i]改成任意正整数
// 请你返回对于给定的 k ，使数组变成K递增的最少操作次数
// 测试链接 : https://leetcode.cn/problems/minimum-operations-to-make-the-array-k-increasing/

// 保留原 Java 类名
struct Code03_MinimumOperationsToMakeArraykIncreasing {

    static const int MAXN = 100001;

    inline static int nums[MAXN];

    inline static int ends[MAXN];

    static int kIncreasing(vector<int>& arr, int k) {
        int n = (int)arr.size();
        int ans = 0;
        for (int i = 0, size; i < k; i++) {
            size = 0;
            // 把每一组的数字放入容器
            for (int j = i; j < n; j += k) {
                nums[size++] = arr[j];
            }
            // 当前组长度 - 当前组最长不下降子序列长度 = 当前组至少需要修改的数字个数
            ans += size - lengthOfNoDecreasing(size);
        }
        return ans;
    }

    // nums[0...size-1]中的最长不下降子序列长度
    static int lengthOfNoDecreasing(int size) {
        int len = 0;
        for (int i = 0, find; i < size; i++) {
            find = bs(len, nums[i]);
            if (find == -1) {
                ends[len++] = nums[i];
            } else {
                ends[find] = nums[i];
            }
        }
        return len;
    }

    static int bs(int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (num < ends[m]) {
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
// 本地自测：n k，然后 n 个整数
int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << Code03_MinimumOperationsToMakeArraykIncreasing::kIncreasing(arr, k) << '\n';
    return 0;
}
#endif