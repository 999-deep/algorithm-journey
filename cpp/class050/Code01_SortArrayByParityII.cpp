// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code01_SortArrayByParityII
// 题目：按奇偶排序数组II（Sort Array By Parity II）
//   给定一个非负整数数组 nums，一半是奇数一半是偶数
//   要求 nums[i] 为奇数时 i 也是奇数，nums[i] 为偶数时 i 也是偶数
//   可以返回任何满足条件的数组
// 题目链接：https://leetcode.cn/problems/sort-array-by-parity-ii/
// 原文件  ：src/class050/Code01_SortArrayByParityII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SortArrayByParityII.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SortArrayByParityII {

    // 时间复杂度O(n)，额外空间复杂度O(1)
    // 思路：odd 指针指下一个待填的奇数位置，even 指针指下一个待填的偶数位置；
    //       每次都从数组最右端 n-1 位置"取货"，是奇数就放到 odd 格里，是偶数就放到 even 格里。
    static vector<int>& sortArrayByParityII(vector<int>& nums) {
        int n = (int)nums.size();
        for (int odd = 1, even = 0; odd < n && even < n;) {
            if ((nums[n - 1] & 1) == 1) {
                swap(nums, odd, n - 1);
                odd += 2;
            } else {
                swap(nums, even, n - 1);
                even += 2;
            }
        }
        return nums;
    }

    static void swap(vector<int>& nums, int i, int j) {
        int tmp = nums[i];
        nums[i] = nums[j];
        nums[j] = tmp;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    Code01_SortArrayByParityII::sortArrayByParityII(nums);
    for (int i = 0; i < n; i++) cout << nums[i] << " \n"[i == n - 1];
    return 0;
}
#endif