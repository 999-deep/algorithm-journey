// ============================================================
// 085【必备】数位dp-下  ·  Code04_DigitCount3
// 题目：数字 1 的个数（LeetCode 233）
//   给定一个整数 n，计算所有小于等于 n 的非负整数中数字 1 出现的个数
// 题目链接：https://leetcode.cn/problems/number-of-digit-one/
// 原文件  ：src/class085/Code04_DigitCount3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DigitCount3.cpp
// ============================================================
// 【C++ 移植要点 —— 原 Java 版本在这里有溢出问题】
// 原写法：for (int right = 1, tmp = num, left, cur; tmp != 0; right *= 10, tmp /= 10)
//   num = 1e9 时最高位那一轮的 right = 1e9，
//   循环最后一步 right *= 10 得到 1e10，超出 int 的可表示范围。
//   Java 的 int 乘法是定义好的回绕（1e10 mod 2^32），所以原版碰巧还能跑；
//   C++ 的有符号溢出是未定义行为，必须改成 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 【提交格式】LeetCode 的 C++ 提交要求类名必须是 Solution。
// 本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名；
// 提交 LeetCode 时只要把下面的类名 Code04_DigitCount3 改成 Solution 即可。
struct Code04_DigitCount3 {

    int countDigitOne(int n) {
        return count(n, 1);
    }

    // 统计 1~num 范围上所有的数中，数码 d 出现了多少次
    int count(int num, int d) {
        long long ans = 0;
        for (long long right = 1, tmp = num, left, cur; tmp != 0; right *= 10, tmp /= 10) {
            left = tmp / 10;
            cur = tmp % 10;
            if (d == 0) {
                left--;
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
    int n;
    while (cin >> n) {
        cout << Code04_DigitCount3().countDigitOne(n) << "\n";
    }
    return 0;
}
#endif