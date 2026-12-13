// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  Code02_PowerOfThree
// 题目：3 的幂（Power of Three）
//   给定一个整数 n，判断它是不是 3 的某次幂。
// 题目链接：https://leetcode.cn/problems/power-of-three/
// 原文件  ：src/class031/Code02_PowerOfThree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PowerOfThree.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 判断一个整数是不是3的幂
struct Code02_PowerOfThree {

    // 如果一个数字是3的某次幂，那么这个数一定只含有3这个质数因子
    // 1162261467是int型范围内，最大的3的幂，它是3的19次方
    // 这个1162261467只含有3这个质数因子，如果n也是只含有3这个质数因子，那么
    // 1162261467 % n == 0
    // 反之如果1162261467 % n != 0 说明n一定含有其他因子
    static bool isPowerOfThree(int n) {
        return n > 0 && 1162261467 % n == 0;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        cout << (Code02_PowerOfThree::isPowerOfThree(n) ? 1 : 0) << '\n';
    }
    return 0;
}
#endif