// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code06_OneKindNumberLessMtimes
// 题目：只出现一次的数字 II（更通用版本：出现次数少于 m 次的那种数）
//   数组中只有1种数出现次数少于m次，其他数都出现了m次，返回那种数。
// 题目链接：https://leetcode.cn/problems/single-number-ii/
// 原文件  ：src/class030/Code06_OneKindNumberLessMtimes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_OneKindNumberLessMtimes.cpp -o Code06
// 提交 LeetCode 时把结构体名 Code06_OneKindNumberLessMtimes 改成 Solution
// 注意 : 测试题目只是通用方法的一个特例，课上讲了更通用的情况
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_OneKindNumberLessMtimes {

    static int singleNumber(vector<int>& nums) {
        return find(nums, 3);
    }

    // 更通用的方法
    // 已知数组中只有1种数出现次数少于m次，其他数都出现了m次
    // 返回出现次数小于m次的那种数
    static int find(vector<int>& arr, int m) {
        // cnts[0] : 0位上有多少个1
        // cnts[i] : i位上有多少个1
        // cnts[31] : 31位上有多少个1
        int cnts[32] = { 0 };
        for (int num : arr) {
            for (int i = 0; i < 32; i++) {
                // Java 的 >> 是算术右移，C++ 对负数右移是实现定义行为；
                // 这里统一转成无符号再右移，取到的位与 Java 完全相同（同为补码位）。
                cnts[i] += ((unsigned int) num >> i) & 1;
            }
        }
        int ans = 0;
        for (int i = 0; i < 32; i++) {
            if (cnts[i] % m != 0) {
                // 1 << 31 对 int 是未定义行为（符号位溢出），先按无符号构造再转回来
                ans |= (int) (1u << i);
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n, m;
    while (cin >> n >> m) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) cin >> nums[i];
        cout << Code06_OneKindNumberLessMtimes::find(nums, m) << "\n";
    }
    return 0;
}
#endif