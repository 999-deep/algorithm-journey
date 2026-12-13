// ============================================================
// 085【必备】数位dp-下  ·  Code04_DigitCount1
// 题目：范围内的数字计数（LeetCode 1067）
//   给定两个正整数 a 和 b，求在 [a,b] 范围上的所有整数中
//   某个数码 d 出现了多少次
// 题目链接：https://leetcode.cn/problems/digit-count-in-range/
// 原文件  ：src/class085/Code04_DigitCount1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DigitCount1.cpp
// ============================================================
// 【C++ 移植要点】
// 左边界的 num 可以到 1e9，Java 的 int 会静默回绕，C++ 的有符号溢出是未定义行为。
// 所以 right / tmp / ans 都用 long long，最后再收窄回 int。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 【提交格式】LeetCode 的 C++ 提交要求类名必须是 Solution。
// 本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名；
// 提交 LeetCode 时只要把下面的类名 Code04_DigitCount1 改成 Solution 即可。
struct Code04_DigitCount1 {

    int digitsCount(int d, int a, int b) {
        return count(b, d) - count(a - 1, d);
    }

    // 统计 1~num 范围上所有的数中，数码 d 出现了多少次
    // 注意是 1~num 范围，不是 0~num 范围
    int count(int num, int d) {
        long long ans = 0;
        // left : 当前位左边的情况数
        // right : 当前位右边的情况数
        // 当前位的数字是 cur
        for (long long right = 1, tmp = num, left, cur; tmp != 0; right *= 10, tmp /= 10) {
            // 情况 1：d != 0
            //   1 ~ 30583, d = 5
            //   cur < d 的情况
            //   个位 cur=3 : 0000~3057 5   (个位上没有额外加)
            //   cur > d 的情况
            //   十位 cur=8 : 000~304 5 0~9
            //   十位上额外加 : 305 5 0~9
            //   cur == d 的情况
            //   百位 cur=5 : 00~29 5 00~99
            //   百位上额外加 : 30 5 00~83
            // 情况 2：d == 0
            //   1 ~ 30583, d = 0
            //   cur > d 的情况
            //   个位 cur=3 : 0001~3057 0
            //   个位上额外加 : 3058 0
            //   十位 cur=8 : 001~304 0 0~9
            //   十位上额外加 : 305 0 0~9
            //   百位 cur=5 : 01~29 0 00~99
            //   百位上额外加 : 30 0 00~99
            //   cur == d 的情况
            //   千位 cur=0 : 1~2 0 000~099
            //   千位上额外加 : 3 0 000~583
            left = tmp / 10;
            cur = tmp % 10;
            if (d == 0) {
                left--;                     // d == 0 时要扣掉前导零
            }
            ans += left * right;
            if (cur > d) {
                ans += right;
            } else if (cur == d) {
                ans += num % right + 1;
            }
        }
        return (int)ans;
    }
};

#ifndef NO_MAIN
int main() {
    int d, a, b;
    while (cin >> d >> a >> b) {
        cout << Code04_DigitCount1().digitsCount(d, a, b) << "\n";
    }
    return 0;
}
#endif