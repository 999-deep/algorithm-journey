// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  Code06_CountOnesBinarySystem
// 题目：汉明距离（Hamming Distance）
//   两个整数对应二进制位不同的位置数目，即 cntOnes(x ^ y)。
// 题目链接：https://leetcode.cn/problems/hamming-distance/
// 原文件  ：src/class031/Code06_CountOnesBinarySystem.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CountOnesBinarySystem.cpp -o Code06
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 返回n的二进制中有几个1
// 两个整数之间的 汉明距离 指的是这两个数字对应二进制位不同的位置的数目。
// 给你两个整数 x 和 y，计算并返回它们之间的汉明距离
struct Code06_CountOnesBinarySystem {

    static int hammingDistance(int x, int y) {
        return cntOnes(x ^ y);
    }

    // 返回n的二进制中有几个1
    // 这个实现脑洞太大了
    // Java 的 >>> 是无符号右移；C++ 用 uint32_t 承接，>> 即等价。
    static int cntOnes(int n) {
        uint32_t x = static_cast<uint32_t>(n);
        x = (x & 0x55555555u) + ((x >> 1) & 0x55555555u);
        x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
        x = (x & 0x0f0f0f0fu) + ((x >> 4) & 0x0f0f0f0fu);
        x = (x & 0x00ff00ffu) + ((x >> 8) & 0x00ff00ffu);
        x = (x & 0x0000ffffu) + ((x >> 16) & 0x0000ffffu);
        return static_cast<int>(x);
    }
};

#ifndef NO_MAIN
int main() {
    int x, y;
    while (cin >> x >> y) {
        cout << Code06_CountOnesBinarySystem::hammingDistance(x, y) << '\n';
    }
    return 0;
}
#endif