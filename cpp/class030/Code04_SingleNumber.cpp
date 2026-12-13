// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code04_SingleNumber
// 题目：只出现一次的数字
//   数组中1种数出现了奇数次，其他的数都出现了偶数次，返回那个数。
// 题目链接：https://leetcode.cn/problems/single-number/
// 原文件  ：src/class030/Code04_SingleNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SingleNumber.cpp -o Code04
// 提交 LeetCode 时把结构体名 Code04_SingleNumber 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_SingleNumber {

    static int singleNumber(vector<int>& nums) {
        int eor = 0;
        for (int num : nums) {
            eor ^= num;
        }
        return eor;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) cin >> nums[i];
        cout << Code04_SingleNumber::singleNumber(nums) << "\n";
    }
    return 0;
}
#endif