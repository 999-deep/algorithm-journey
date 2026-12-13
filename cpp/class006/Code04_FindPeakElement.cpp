// ============================================================
// 第 006 集【入门】二分搜索  ·  Code04_FindPeakElement
// 题目：寻找峰值（LeetCode 162）
//   峰值元素是指其值严格大于左右相邻值的元素。给你一个整数数组 nums，
//   已知任何两个相邻的值都不相等，返回 任何一个峰值 所在位置即可。
//   你可以假设 nums[-1] = nums[n] = 无穷小。要求 O(log n)。
// 题目链接：https://leetcode.cn/problems/find-peak-element/
// 原文件  ：src/class006/Code04_FindPeakElement.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FindPeakElement.cpp -o Code04
//
// 提交 LeetCode 时把 struct Code04_FindPeakElement 改名为 Solution。
// 原 java 里 Solution 是 Code04_FindPeakElement 的内部类，这里把它的
// 静态方法提升到外层 struct 上，类名依旧保留 Code04_FindPeakElement，
// 避免和 tests.cpp 里其它题的同名类冲突。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 峰值元素是指其值严格大于左右相邻值的元素
// 给你一个整数数组 nums，已知任何两个相邻的值都不相等
// 找到峰值元素并返回其索引
// 数组可能包含多个峰值，在这种情况下，返回 任何一个峰值 所在位置即可。
// 你可以假设 nums[-1] = nums[n] = 无穷小
// 你必须实现时间复杂度为 O(log n) 的算法来解决此问题。
struct Code04_FindPeakElement {

    // 测试链接 : https://leetcode.cn/problems/find-peak-element/
    static int findPeakElement(const vector<int>& arr) {
        int n = (int)arr.size();
        if (n == 1) {
            return 0;
        }
        if (arr[0] > arr[1]) {
            return 0;
        }
        if (arr[n - 1] > arr[n - 2]) {
            return n - 1;
        }
        int l = 1, r = n - 2, m = 0, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (arr[m - 1] > arr[m]) {
                r = m - 1;
            } else if (arr[m] < arr[m + 1]) {
                l = m + 1;
            } else {
                ans = m;
                break;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
// LeetCode 提交时不需要 main，这里给出本地跑样例的入口：
// 输入 n 和 n 个整数（保证相邻不相等），输出任意一个峰值的下标
int main() {
    int n;
    while (cin >> n) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << Code04_FindPeakElement::findPeakElement(arr) << "\n";
    }
    return 0;
}
#endif