// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code03_NumberOfSubarraySumEqualsAim
// 题目：和为 K 的子数组（Subarray Sum Equals K）
//   返回无序数组中累加和为给定值的子数组个数。
// 题目链接：https://leetcode.cn/problems/subarray-sum-equals-k/
// 原文件  ：src/class046/Code03_NumberOfSubarraySumEqualsAim.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_NumberOfSubarraySumEqualsAim.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 返回无序数组中累加和为给定值的子数组个数
struct Code03_NumberOfSubarraySumEqualsAim {

    static int subarraySum(vector<int>& nums, int aim) {
        // 原 java 是 HashMap<Integer, Integer>，C++ 用 unordered_map 等价
        unordered_map<int, int> map;
        // 0这个前缀和，在没有任何数字的时候，已经有1次了
        map[0] = 1;
        int ans = 0;
        for (int i = 0, sum = 0; i < (int)nums.size(); i++) {
            // sum : 0...i前缀和
            sum += nums[i];
            auto it = map.find(sum - aim);
            ans += it != map.end() ? it->second : 0;
            map[sum] = (map.count(sum) ? map[sum] : 0) + 1;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 没有 main（LeetCode 接口题），这里补一个最小演示
    vector<int> nums = {1, 1, 1};
    cout << "subarraySum({1,1,1}, 2) = "
         << Code03_NumberOfSubarraySumEqualsAim::subarraySum(nums, 2)
         << " （期望 2）" << endl;
    vector<int> nums2 = {1, 2, 3};
    cout << "subarraySum({1,2,3}, 3) = "
         << Code03_NumberOfSubarraySumEqualsAim::subarraySum(nums2, 3)
         << " （期望 2）" << endl;
    return 0;
}
#endif