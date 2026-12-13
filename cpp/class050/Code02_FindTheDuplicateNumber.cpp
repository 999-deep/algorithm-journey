// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code02_FindTheDuplicateNumber
// 题目：寻找重复数（Find the Duplicate Number）
//   n + 1 个整数，取值都在 [1, n]，只有一个数重复
//   不修改数组、只用 O(1) 额外空间，返回重复的那个数
// 题目链接：https://leetcode.cn/problems/find-the-duplicate-number/
// 原文件  ：src/class050/Code02_FindTheDuplicateNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_FindTheDuplicateNumber.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_FindTheDuplicateNumber {

    // 时间复杂度O(n)，额外空间复杂度O(1)
    // 把 i -> nums[i] 看成一条边，数组等价于「每个点出度为1」的图，
    // 因为有重复值（两个点指向同一个点），图里必然有环，
    // 而 0 号点不在环上（值域是 1~n，没人指向 0），所以从 0 出发一定会走进环。
    // 于是问题变成「求有向图环的入口」，用快慢指针做。
    static int findDuplicate(vector<int>& nums) {
        // C++ 里没有 null 引用，只保留长度判断（原 Java 是 nums == null || nums.length < 2）
        if ((int)nums.size() < 2) {
            return -1;
        }
        int slow = nums[0];
        int fast = nums[nums[0]];
        while (slow != fast) {
            slow = nums[slow];
            fast = nums[nums[fast]];
        }
        // 相遇了，快指针回开头
        fast = 0;
        while (slow != fast) {
            fast = nums[fast];
            slow = nums[slow];
        }
        return slow;
    }

};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << Code02_FindTheDuplicateNumber::findDuplicate(nums) << '\n';
    return 0;
}
#endif