// ============================================================
// 第 049 集【必备】滑动窗口技巧与相关题目  ·  Code06_SubarraysWithKDifferentIntegers
// 题目：K 个不同整数的子数组
//   统计 nums 中「不同整数个数恰好为 k」的连续子数组个数。
// 题目链接：https://leetcode.cn/problems/subarrays-with-k-different-integers/
// 原文件  ：src/class049/Code06_SubarraysWithKDifferentIntegers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_SubarraysWithKDifferentIntegers.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 Code06_SubarraysWithKDifferentIntegers 改成 Solution。
//           核心技巧：恰好 k 种 = 至多 k 种 - 至多 k-1 种（单调性让窗口可滑）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_SubarraysWithKDifferentIntegers {

    static int subarraysWithKDistinct(vector<int>& arr, int k) {
        return numsOfMostKinds(arr, k) - numsOfMostKinds(arr, k - 1);
    }

    static const int MAXN = 20001;

    inline static int cnts[MAXN];

    // arr中有多少子数组，数字种类不超过k
    // arr的长度是n，arr里的数值1~n之间
    static int numsOfMostKinds(vector<int>& arr, int k) {
        int n = (int)arr.size();
        // 原 java: Arrays.fill(cnts, 1, arr.length + 1, 0)，只清 1..n
        fill(cnts + 1, cnts + n + 1, 0);
        int ans = 0;
        for (int l = 0, r = 0, collect = 0; r < n; r++) {
            if (++cnts[arr[r]] == 1) {
                collect++;
            }
            while (collect > k) {
                if (--cnts[arr[l++]] == 0) {
                    collect--;
                }
            }
            ans += r - l + 1;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 n 和 k，再读 n 个数（1..n）
    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << Code06_SubarraysWithKDifferentIntegers::subarraysWithKDistinct(arr, k) << '\n';
    return 0;
}
#endif