// ============================================================
// 085【必备】数位dp-下  ·  Code04_DigitCount2
// 题目：每个数码各出现了多少次（洛谷 P2602 [ZJOI2010] 数字计数）
//   给定两个正整数 a 和 b，求在 [a,b] 的所有整数中，
//   每个数码（0~9）各出现了多少次
// 题目链接：https://www.luogu.com.cn/problem/P2602
// 原文件  ：src/class085/Code04_DigitCount2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DigitCount2.cpp -o Code04_2
// ============================================================
// 【数据范围】1 <= a <= b <= 10^12，所以参数用 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_DigitCount2 {

    // 1~num 范围上，数码 d 出现了多少次
    static long long count(long long num, int d) {
        long long ans = 0;
        for (long long right = 1, tmp = num, left, cur; tmp != 0; right *= 10, tmp /= 10) {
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
        return ans;
    }

    static long long digitsCount(int d, long long a, long long b) {
        return count(b, d) - count(a - 1, d);
    }
};

#ifndef NO_MAIN
int main() {
    long long a, b;
    cin >> a >> b;
    for (int d = 0; d <= 9; d++) {
        cout << Code04_DigitCount2::digitsCount(d, a, b) << (d == 9 ? '\n' : ' ');
    }
    return 0;
}
#endif