// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  Code04_HouseRobberII
// 题目：打家劫舍 II（LeetCode 213）
//   环形数组（下标 0 与 n-1 相连），随意选数字但不能选相邻数字，返回最大累加和。
// 题目链接：https://leetcode.cn/problems/house-robber-ii/
// 原文件  ：src/class070/Code04_HouseRobberII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_HouseRobberII.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 环形数组中不能选相邻元素的最大累加和
// 给定一个数组nums，长度为n
// nums是一个环形数组，下标0和下标n-1是连在一起的
// 可以随意选择数字，但是不能选择相邻的数字
// 返回能得到的最大累加和
// 测试链接 : https://leetcode.cn/problems/house-robber-ii/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_HouseRobberII {

    static int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums[0];
        }
        return max(best(nums, 1, n - 1), nums[0] + best(nums, 2, n - 2));
    }

    // nums[l....r]范围上，没有环形的概念
    // 返回 : 可以随意选择数字，但不能选择相邻数字的情况下，最大累加和
    static int best(vector<int>& nums, int l, int r) {
        if (l > r) {
            return 0;
        }
        if (l == r) {
            return nums[l];
        }
        if (l + 1 == r) {
            return max(nums[l], nums[r]);
        }
        int prepre = nums[l];
        int pre = max(nums[l], nums[l + 1]);
        for (int i = l + 2, cur; i <= r; i++) {
            cur = max(pre, nums[i] + max(0, prepre));
            prepre = pre;
            pre = cur;
        }
        return pre;
    }

};

#ifndef NO_MAIN
// 本地自测：n，然后 n 个数
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << Code04_HouseRobberII::rob(nums) << '\n';
    return 0;
}
#endif