// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code06_MakeSumDivisibleByP
// 题目：使数组和能被 P 整除（Make Sum Divisible by P）
//   移除最短的一段子数组（可以为空，但不能移除整个数组），使剩余元素和能被 p 整除。
// 题目链接：https://leetcode.cn/problems/make-sum-divisible-by-p/
// 原文件  ：src/class046/Code06_MakeSumDivisibleByP.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MakeSumDivisibleByP.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 使数组和能被P整除
// 给你一个正整数数组 nums，请你移除 最短 子数组（可以为 空）
// 使得剩余元素的 和 能被 p 整除。 不允许 将整个数组都移除。
// 请你返回你需要移除的最短子数组的长度，如果无法满足题目要求，返回 -1 。
// 子数组 定义为原数组中连续的一组元素。
struct Code06_MakeSumDivisibleByP {

    static int minSubarray(vector<int>& nums, int p) {
        // 整体余数
        int mod = 0;
        for (int num : nums) {
            mod = (mod + num) % p;
        }
        if (mod == 0) {
            return 0;
        }
        // key : 前缀和%p的余数
        // value : 最晚出现的位置
        unordered_map<int, int> map;
        map[0] = -1;
        int ans = INT_MAX;
        for (int i = 0, cur = 0, find; i < (int)nums.size(); i++) {
            // 0...i这部分的余数
            // 注意：cur < p <= 1e9、nums[i] <= 1e9，所以 cur + nums[i] < 2e9，
            //      int 放得下（Java 这一行也是 int 运算）；C++ 这一点和 Java 一致
            cur = (cur + nums[i]) % p;
            find = cur >= mod ? (cur - mod) : (cur + p - mod);
            // find = (cur + p - mod) % p;
            auto it = map.find(find);
            if (it != map.end()) {
                ans = min(ans, i - it->second);
            }
            map[cur] = i;
        }
        return ans == (int)nums.size() ? -1 : ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 没有 main（LeetCode 接口题），这里补一个最小演示
    vector<int> nums = {3, 1, 4, 2};
    cout << "minSubarray({3,1,4,2}, 6) = "
         << Code06_MakeSumDivisibleByP::minSubarray(nums, 6)
         << " （期望 1）" << endl;
    vector<int> nums2 = {6, 3, 5, 2};
    cout << "minSubarray({6,3,5,2}, 9) = "
         << Code06_MakeSumDivisibleByP::minSubarray(nums2, 9)
         << " （期望 2）" << endl;
    vector<int> nums3 = {1, 2, 3};
    cout << "minSubarray({1,2,3}, 3) = "
         << Code06_MakeSumDivisibleByP::minSubarray(nums3, 3)
         << " （期望 0）" << endl;
    return 0;
}
#endif