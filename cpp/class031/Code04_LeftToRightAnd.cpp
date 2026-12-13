// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  Code04_LeftToRightAnd
// 题目：数字范围按位与（Bitwise AND of Numbers Range）
//   给定区间 [left, right]，返回区间内所有整数按位与的结果。
// 题目链接：https://leetcode.cn/problems/bitwise-and-of-numbers-range/
// 原文件  ：src/class031/Code04_LeftToRightAnd.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LeftToRightAnd.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 给你两个整数 left 和 right ，表示区间 [left, right]
// 返回此区间内所有数字 & 的结果
// 包含 left 、right 端点
struct Code04_LeftToRightAnd {

    static int rangeBitwiseAnd(int left, int right) {
        while (left < right) {
            right -= right & -right;
        }
        return right;
    }
};

#ifndef NO_MAIN
int main() {
    int left, right;
    while (cin >> left >> right) {
        cout << Code04_LeftToRightAnd::rangeBitwiseAnd(left, right) << '\n';
    }
    return 0;
}
#endif