// ============================================================
// 033【必备】位运算实现加减乘除  ·  BitOperationAddMinusMultiplyDivide
// 题目：两数相除（LeetCode 29）
//   不用任何算术运算，只用位运算实现加减乘除；
//   代码实现中你找不到任何一个算术运算符。
// 题目链接：https://leetcode.cn/problems/divide-two-integers/
// 原文件  ：src/class033/BitOperationAddMinusMultiplyDivide.java
// 编译    ：g++ -std=c++17 -O2 -Wall BitOperationAddMinusMultiplyDivide.cpp
// ============================================================
// 【提交格式】原 Java 里 Solution 是外层类 BitOperationAddMinusMultiplyDivide 的
// 内部类（只有 Solution 会被提交）。C++ 这里把方法拍平进外层同名 struct，
// 原因见 _SPEC：同一个文件里不允许再定义 class Solution（会和 tests.cpp 冲突）。
// 提交 LeetCode 时，把下面的类名 BitOperationAddMinusMultiplyDivide 改成 Solution 即可，
// 方法名一个都不用动。multiply 方法不要提交（原注释也这么说）。
// ------------------------------------------------------------
// 【C++ 移植要点】
// 1) Java 的 int 是 32 位补码，溢出静默回绕；C++ 有符号溢出是未定义行为。
//    所以这里统一用 int32_t，add / neg 里的回绕位运算显式转成 uint32_t 再做，
//    结果再转回 int32_t，保证行为与 Java 完全一致。
// 2) Java 的 >> 是算术右移；C++ 对负数的 >> 是 implementation-defined，
//    但 div() 里参与右移的 x 一定非负（abs 之后），所以不影响正确性。
// 3) Java 的 long 是 64 位，对应 C++ 的 int64_t / long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct BitOperationAddMinusMultiplyDivide {

    // public static int MIN = Integer.MIN_VALUE;
    inline static const int32_t MIN = INT32_MIN;

    static int32_t divide(int32_t a, int32_t b) {
        if (a == MIN && b == MIN) {
            // a和b都是整数最小
            return 1;
        }
        if (a != MIN && b != MIN) {
            // a和b都不是整数最小，那么正常去除
            return div(a, b);
        }
        if (b == MIN) {
            // a不是整数最小，b是整数最小
            return 0;
        }
        // a是整数最小，b是-1，返回整数最大，因为题目里明确这么说了
        if (b == neg(1)) {
            return INT32_MAX;
        }
        // a是整数最小，b不是整数最小，b也不是-1
        a = add(a, b > 0 ? b : neg(b));
        int32_t ans = div(a, b);
        int32_t offset = b > 0 ? neg(1) : 1;
        return add(ans, offset);
    }

    // 必须保证a和b都不是整数最小值，返回a除以b的结果
    static int32_t div(int32_t a, int32_t b) {
        int32_t x = a < 0 ? neg(a) : a;
        int32_t y = b < 0 ? neg(b) : b;
        int32_t ans = 0;
        for (int32_t i = 30; i >= 0; i = minus(i, 1)) {
            if ((x >> i) >= y) {
                ans |= int32_t(uint32_t(1) << i);
                x = minus(x, int32_t(uint32_t(y) << i));
            }
        }
        return ((a < 0) != (b < 0)) ? neg(ans) : ans;
    }

    static int32_t add(int32_t a, int32_t b) {
        int32_t ans = a;
        while (b != 0) {
            // ans : a和b无进位相加的结果
            ans = int32_t(uint32_t(a) ^ uint32_t(b));
            // b : a和b相加时的进位信息
            b = int32_t((uint32_t(a) & uint32_t(b)) << 1);
            a = ans;
        }
        return ans;
    }

    static int32_t minus(int32_t a, int32_t b) {
        return add(a, neg(b));
    }

    static int32_t neg(int32_t n) {
        // ~n 对 int32_t 是良定义的按位取反，add 里已处理回绕
        return add(~n, 1);
    }

    // 如下的multiply方法，也叫龟速乘，后面的课程有大用处
    // 很多时候，题目要求计算a * b，然后 % mod的结果
    // 过程就是课上讲的，每一步取模即可，后续的课程还会见到
    static int64_t multiply(int64_t a, int64_t b, int64_t mod) {
        a = (a % mod + mod) % mod;
        b = (b % mod + mod) % mod;
        int64_t ans = 0;
        while (b != 0) {
            if ((b & 1) != 0) {
                ans = (ans + a) % mod;
            }
            a = (a + a) % mod;
            b >>= 1;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 是 LeetCode 题，没有 main。这里补一个最小驱动，
    // 方便单文件编译验证：读入 a b，输出 a / b（向零取整，溢出时取 INT_MAX）。
    int a, b;
    while (cin >> a >> b) {
        cout << BitOperationAddMinusMultiplyDivide::divide(a, b) << "\n";
    }
    return 0;
}
#endif