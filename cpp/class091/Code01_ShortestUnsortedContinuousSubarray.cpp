// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code01_ShortestUnsortedContinuousSubarray
// 题目：最短无序连续子数组
//   给你一个整数数组 nums，你需要找出一个连续子数组，
//   如果对这个子数组进行升序排序，那么整个数组都会变为升序排序。
//   请你找出符合题意的最短子数组，并输出它的长度。
// 题目链接：https://leetcode.cn/problems/shortest-unsorted-continuous-subarray/
// 原文件  ：src/class091/Code01_ShortestUnsortedContinuousSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ShortestUnsortedContinuousSubarray.cpp -o Code01
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code01_ShortestUnsortedContinuousSubarray 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_ShortestUnsortedContinuousSubarray {

    // 核心结论：真正要排序的那段 [left, right] 有两个判据
    //   1) 从左往右扫，只要出现过「左边的最大值 > 当前数」，当前数就是乱的，
    //      最后一个「乱」的位置就是右边界 right；
    //   2) 从右往左扫，只要出现过「右边的最小值 < 当前数」，当前数也是乱的，
    //      最后一个（最左的）「乱」的位置就是左边界 left。
    // 两趟扫描都是 O(n)，不用真排序。
    static int findUnsortedSubarray(vector<int>& nums) {
        int n = (int)nums.size();
        // max > 当前数，认为不达标
        // 从左往右遍历，记录最右不达标的位置
        int right = -1;
        int max = INT_MIN;
        for (int i = 0; i < n; i++) {
            if (max > nums[i]) {
                right = i;
            }
            max = std::max(max, nums[i]);
        }
        int min = INT_MAX;
        // min < 当前数，认为不达标
        // 从右往左遍历，记录最左不达标的位置
        int left = n;
        for (int i = n - 1; i >= 0; i--) {
            if (min < nums[i]) {
                left = i;
            }
            min = std::min(min, nums[i]);
        }
        // 数组本来就有序时 right=-1、left=n，right-left+1 是负数，用 0 兜底
        return std::max(0, right - left + 1);
    }
};

#ifndef NO_MAIN
int main() {
    // 输入：n，然后 n 个整数
    // 输出：最短无序连续子数组的长度
    int n;
    while (cin >> n) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            cin >> nums[i];
        }
        cout << Code01_ShortestUnsortedContinuousSubarray::findUnsortedSubarray(nums) << "\n";
    }
    return 0;
}
#endif