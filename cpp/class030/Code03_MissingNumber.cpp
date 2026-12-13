// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code03_MissingNumber
// 题目：找到缺失的数字
//   nums 是 0..n 里去掉一个数的排列，返回缺的那个数。
// 题目链接：https://leetcode.cn/problems/missing-number/
// 原文件  ：src/class030/Code03_MissingNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MissingNumber.cpp -o Code03
// 提交 LeetCode 时把结构体名 Code03_MissingNumber 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MissingNumber {

    static int missingNumber(vector<int>& nums) {
        int eorAll = 0, eorHas = 0;
        for (int i = 0; i < (int) nums.size(); i++) {
            eorAll ^= i;
            eorHas ^= nums[i];
        }
        eorAll ^= (int) nums.size();
        return eorAll ^ eorHas;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) cin >> nums[i];
        cout << Code03_MissingNumber::missingNumber(nums) << "\n";
    }
    return 0;
}
#endif