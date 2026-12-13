// ============================================================
// 085【必备】数位dp-下  ·  Code03_IntegersWithoutConsecutiveOnes
// 题目：不含连续 1 的非负整数
//   给定一个正整数 n，请你统计在 [0, n] 范围的非负整数中
//   有多少个整数的二进制表示中不存在连续的 1
// 题目链接：https://leetcode.cn/problems/non-negative-integers-without-consecutive-ones/
// 原文件  ：src/class085/Code03_IntegersWithoutConsecutiveOnes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_IntegersWithoutConsecutiveOnes.cpp
// ============================================================
// 【C++ 移植要点】
// 原 Java 里写的是 (num & (1 << i)) 和 (num & (1 << (i + 1)))。
//   i 最大到 30，所以 i + 1 = 31，1 << 31 在 C++17 里是未定义行为
//   （有符号左移，结果无法用 int 表示；C++20 才把这种行为定义为回绕成 INT_MIN）。
//   这里统一改成「右移取第 i 位」：(num >> i) & 1，(unsigned)num >> (i + 1) & 1，
//   两者语义等价且没有未定义行为。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 【提交格式】LeetCode 的 C++ 提交要求类名必须是 Solution。
// 本文件为了能被 tests.cpp 和其它题一起 include，主类保留原名；
// 提交 LeetCode 时只要把下面的类名 Code03_IntegersWithoutConsecutiveOnes 改成 Solution 即可。
struct Code03_IntegersWithoutConsecutiveOnes {

    // 方法 1：数位 dp（递归）
    int findIntegers1(int n) {
        int cnt[31];
        // cnt[len] : 二进制如果有 len 位，所有二进制状态中不存在连续的 1 的状态有多少个，辅助数组
        cnt[0] = 1;
        cnt[1] = 2;
        for (int len = 2; len <= 30; len++) {
            cnt[len] = cnt[len - 1] + cnt[len - 2];
        }
        return f(cnt, n, 30);
    }

    // 从 num 二进制形式的高位开始，当前来到第 i 位，之前的位完全和 num 一样
    // 返回 <=num 且不存在连续的 1 的状态有多少个
    int f(int cnt[], int num, int i) {
        if (i == -1) {
            return 1;                       // num 自身合法
        }
        int ans = 0;
        if ((num >> i) & 1) {
            ans += cnt[i];
            if (((unsigned)num >> (i + 1)) & 1) {
                // 如果 num 二进制状态，前一位是 1，当前位也是 1
                // 如果前缀保持和 num 一样，后续一定不合法了
                // 所以提前返回
                return ans;
            }
        }
        // 之前的高位和 num 一样，且合法，继续去 i-1 位递归
        ans += f(cnt, num, i - 1);
        return ans;
    }

    // 只是把方法 1 从递归改成迭代而已
    // 完全是等义改写，没有新东西
    int findIntegers2(int n) {
        int cnt[31];
        cnt[0] = 1;
        cnt[1] = 2;
        for (int len = 2; len <= 30; len++) {
            cnt[len] = cnt[len - 1] + cnt[len - 2];
        }
        int ans = 0;
        for (int i = 30; i >= -1; i--) {
            if (i == -1) {
                ans++;
                break;
            }
            if ((n >> i) & 1) {
                ans += cnt[i];
                if (((unsigned)n >> (i + 1)) & 1) {
                    break;
                }
            }
        }
        return ans;
    }

    // LeetCode 600 官方方法名
    int findIntegers(int n) {
        return findIntegers1(n);
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        cout << Code03_IntegersWithoutConsecutiveOnes().findIntegers(n) << "\n";
    }
    return 0;
}
#endif