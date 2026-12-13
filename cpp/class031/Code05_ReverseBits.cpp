// ============================================================
// 第 031 集【必备】位运算的骚操作  ·  Code05_ReverseBits
// 题目：颠倒二进制位（Reverse Bits）
//   把 32 位无符号整数的二进制位左右翻转后返回。
// 题目链接：https://leetcode.cn/problems/reverse-bits/
// 原文件  ：src/class031/Code05_ReverseBits.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ReverseBits.cpp -o Code05
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 逆序二进制的状态
struct Code05_ReverseBits {

    // 逆序二进制的状态
    // 是不是看着头皮发麻啊？代码看着很魔幻吧？别慌
    // Java 的 >>> 是无符号右移，负数也必须高位补 0；
    // C++ 的 >> 对负数是有符号右移（实现定义，gcc 上是算术右移），
    // 所以统一用 uint32_t 承接，>> 就等价于 Java 的 >>>。
    static int reverseBits(int n) {
        uint32_t x = static_cast<uint32_t>(n);
        x = ((x & 0xaaaaaaaau) >> 1) | ((x & 0x55555555u) << 1);
        x = ((x & 0xccccccccu) >> 2) | ((x & 0x33333333u) << 2);
        x = ((x & 0xf0f0f0f0u) >> 4) | ((x & 0x0f0f0f0fu) << 4);
        x = ((x & 0xff00ff00u) >> 8) | ((x & 0x00ff00ffu) << 8);
        x = (x >> 16) | (x << 16);
        // 结果按 32 位位模式解释成 int（LeetCode 的 int 返回签名）
        return static_cast<int>(x);
    }
};

#ifndef NO_MAIN
int main() {
    // 本地跑：输入若干 int，按 32 位位模式翻转后输出对应 int
    int n;
    while (cin >> n) {
        cout << Code05_ReverseBits::reverseBits(n) << '\n';
    }
    return 0;
}
#endif