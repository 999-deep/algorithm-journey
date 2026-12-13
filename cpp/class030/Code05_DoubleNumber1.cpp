// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code05_DoubleNumber1
// 题目：只出现一次的数字 III
//   数组中有2种数出现了奇数次，其他的数都出现了偶数次，返回这2个数。
// 题目链接：https://leetcode.cn/problems/single-number-iii/
// 原文件  ：src/class030/Code05_DoubleNumber1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DoubleNumber1.cpp -o Code05_1
// 提交 LeetCode 时把结构体名 Code05_DoubleNumber1 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_DoubleNumber1 {

    static vector<int> singleNumber(vector<int>& nums) {
        int eor1 = 0;
        for (int num : nums) {
            // nums中有2种数a、b出现了奇数次，其他的数都出现了偶数次
            eor1 ^= num;
        }
        // eor1 : a ^ b
        // Brian Kernighan算法
        // 提取出二进制里最右侧的1
        // 原版有 INT_MIN 问题：Java 的 -eor1 在 eor1 == Integer.MIN_VALUE 时
        // 仍能得到 0x80000000，而 C++ 里 -INT_MIN 是有符号溢出（未定义行为），
        // 所以这里改成在无符号域内取负，再用无符号比较，语义与 Java 完全一致。
        unsigned int rightOne = (unsigned int) eor1 & (0u - (unsigned int) eor1);
        int eor2 = 0;
        for (int num : nums) {
            if (((unsigned int) num & rightOne) == 0) {
                eor2 ^= num;
            }
        }
        return { eor2, eor1 ^ eor2 };
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) cin >> nums[i];
        vector<int> ans = Code05_DoubleNumber1::singleNumber(nums);
        cout << ans[0] << " " << ans[1] << "\n";
    }
    return 0;
}
#endif