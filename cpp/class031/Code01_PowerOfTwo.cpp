// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  Code01_PowerOfTwo
// 题目：2 的幂（Power of Two）
//   给定一个整数 n，判断它是不是 2 的某次幂。
// 题目链接：https://leetcode.cn/problems/power-of-two/
// 原文件  ：src/class031/Code01_PowerOfTwo.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PowerOfTwo.cpp -o Code01
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// Brian Kernighan算法
// 提取出二进制里最右侧的1
// 判断一个整数是不是2的幂
struct Code01_PowerOfTwo {

    static bool isPowerOfTwo(int n) {
        return n > 0 && n == (n & -n);
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    // 原 Java 是 LeetCode 纯方法，本地跑给一个最简输入：一个整数，输出 1/0
    while (cin >> n) {
        cout << (Code01_PowerOfTwo::isPowerOfTwo(n) ? 1 : 0) << '\n';
    }
    return 0;
}
#endif