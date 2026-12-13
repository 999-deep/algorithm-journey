// ============================================================
// 第 022 集【必备】归并分治  ·  Code02_ReversePairs
// 题目：翻转对（Reverse Pairs）
//   给定数组 nums，如果 i < j 且 nums[i] > 2 * nums[j]，就把 (i, j) 称作一个
//   翻转对，返回数组中翻转对的数量。
// 题目链接：https://leetcode.cn/problems/reverse-pairs/
// 原文件  ：src/class022/Code02_ReversePairs.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ReversePairs.cpp -o Code02_ReversePairs
// 说明    ：LeetCode 模式，原 java 没有 main。提交 LeetCode 时把类名
//           Code02_ReversePairs 改成 Solution（方法签名保持
//           int reversePairs(vector<int>& arr) 对应的 Java 版）。
//           这里的 main 只是编译/自测用的示例，被 #ifndef NO_MAIN 包住，
//           不影响提交（LeetCode 会忽略 main）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_ReversePairs {

    static const int MAXN = 50001;

    inline static int help[MAXN];

    static int reversePairs(vector<int>& arr) {
        return counts(arr, 0, (int)arr.size() - 1);
    }

    // 统计l...r范围上，翻转对的数量，同时l...r范围统计完后变有序
    // 时间复杂度O(n * logn)
    static int counts(vector<int>& arr, int l, int r) {
        if (l == r) {
            return 0;
        }
        int m = (l + r) / 2;
        return counts(arr, l, m) + counts(arr, m + 1, r) + merge(arr, l, m, r);
    }

    static int merge(vector<int>& arr, int l, int m, int r) {
        // 统计部分
        // 原 java 写的是 (long) arr[i] > (long) arr[j] * 2，
        // C++ 里必须显式升到 long long：2 * INT_MIN 会溢出 int。
        int ans = 0;
        for (int i = l, j = m + 1; i <= m; i++) {
            while (j <= r && (long long)arr[i] > (long long)arr[j] * 2) {
                j++;
            }
            ans += j - m - 1;
        }
        // 正常merge
        int i = l;
        int a = l;
        int b = m + 1;
        while (a <= m && b <= r) {
            help[i++] = arr[a] <= arr[b] ? arr[a++] : arr[b++];
        }
        while (a <= m) {
            help[i++] = arr[a++];
        }
        while (b <= r) {
            help[i++] = arr[b++];
        }
        for (i = l; i <= r; i++) {
            arr[i] = help[i];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 示例：nums = [1,3,2,3,1]，翻转对为 (1,4)、(3,4)，答案 2
    vector<int> nums = {1, 3, 2, 3, 1};
    cout << Code02_ReversePairs::reversePairs(nums) << '\n';
    return 0;
}
#endif