// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code01_PrefixSumArray
// 题目：区域和检索 - 数组不可变（Range Sum Query - Immutable）
//   构造时给一个数组，之后反复查询闭区间 [left, right] 的元素累加和。
// 题目链接：https://leetcode.cn/problems/range-sum-query-immutable/
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PrefixSumArray.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把内层类名 NumArray 改成 Solution，
//           构造函数 + sumRange 就是 LeetCode 要求的两件套。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 利用前缀和快速得到区域累加和
struct Code01_PrefixSumArray {

    // 提交 LeetCode 时把下面的 class 名 NumArray 改成 Solution 即可
    class NumArray {
    public:
        // C++ 用 vector<int> 等价，长度是 nums.length + 1
        // sum[i] = nums[0] + ... + nums[i-1]，即前 i 个数的和
        vector<int> sum;

        NumArray(vector<int>& nums) {
            sum.assign(nums.size() + 1, 0);
            for (int i = 1; i <= (int)nums.size(); i++) {
                sum[i] = sum[i - 1] + nums[i - 1];
            }
        }

        int sumRange(int left, int right) {
            return sum[right + 1] - sum[left];
        }
    };
};

#ifndef NO_MAIN
int main() {
    vector<int> nums = {1, 2, 3, 4, 5};
    Code01_PrefixSumArray::NumArray obj(nums);
    cout << "sumRange(0,2) = " << obj.sumRange(0, 2) << " （期望 6）" << endl;
    cout << "sumRange(1,3) = " << obj.sumRange(1, 3) << " （期望 9）" << endl;
    cout << "sumRange(4,4) = " << obj.sumRange(4, 4) << " （期望 5）" << endl;
    return 0;
}
#endif