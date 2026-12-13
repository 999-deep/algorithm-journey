// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code07_FirstMissingPositive
// 题目：缺失的第一个正数（First Missing Positive）
//   未排序整数数组，找出没有出现的最小正整数
//   要求 O(n) 时间、O(1) 额外空间
// 题目链接：https://leetcode.cn/problems/first-missing-positive/
// 原文件  ：src/class050/Code07_FirstMissingPositive.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_FirstMissingPositive.cpp -o Code07
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_FirstMissingPositive {

    // 时间复杂度O(n)，额外空间复杂度O(1)
    // 核心是「让每个数回到自己的位置」：数值 v 应该待在 v-1 下标上。
    // l 是左侧已经归位的边界，r 是右侧垃圾区的边界（r 及右边是垃圾）。
    // 每个数最多被 swap 一次就归位或进垃圾区，所以整体 O(n)。
    static int firstMissingPositive(vector<int>& arr) {
        // l的左边，都是做到i位置上放着i+1的区域
        // 永远盯着l位置的数字看，看能不能扩充(l++)
        int l = 0;
        // [r....]垃圾区
        // 最好的状况下，认为1~r是可以收集全的，每个数字收集1个，不能有垃圾
        // 有垃圾呢？预期就会变差(r--)
        int r = (int)arr.size();
        while (l < r) {
            if (arr[l] == l + 1) {
                l++;
            } else if (arr[l] <= l || arr[l] > r || arr[arr[l] - 1] == arr[l]) {
                swap(arr, l, --r);
            } else {
                swap(arr, l, arr[l] - 1);
            }
        }
        return l + 1;
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    cout << Code07_FirstMissingPositive::firstMissingPositive(arr) << '\n';
    return 0;
}
#endif