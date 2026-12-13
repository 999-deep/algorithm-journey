// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code01_CuttingBamboo
// 题目：砍竹子II（剪绳子 II）
//   把长为 n 的竹子砍成若干正整数段，求各段长度乘积的最大值，
//   答案对 1000000007 取模；n 最大到 1000，结果远大于 64 位整数。
// 题目链接：https://leetcode.cn/problems/jian-sheng-zi-ii-lcof/
// 原文件  ：src/class090/Code01_CuttingBamboo.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CuttingBamboo.cpp -o Code01
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code01_CuttingBamboo 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CuttingBamboo {

    // 快速幂，求余数
    // 求x的n次方，最终得到的结果 % mod
    static long long power(long long x, int n, int mod) {
        long long ans = 1;
        while (n > 0) {
            if ((n & 1) == 1) {
                ans = (ans * x) % mod;
            }
            x = (x * x) % mod;
            n >>= 1;
        }
        return ans;
    }

    static int cuttingBamboo(int n) {
        if (n == 2) {
            return 1;
        }
        if (n == 3) {
            return 2;
        }
        int mod = 1000000007;
        // n = 4  -> 2 * 2
        // n = 5  -> 3 * 2
        // n = 6  -> 3 * 3
        // n = 7  -> 3 * 2 * 2
        // n = 8  -> 3 * 3 * 2
        // n = 9  -> 3 * 3 * 3
        // n = 10 -> 3 * 3 * 2 * 2
        // n = 11 -> 3 * 3 * 3 * 2
        // n = 12 -> 3 * 3 * 3 * 3
        // 原版这里局部变量叫 power，和函数 power 重名；
        // C++ 里局部变量会遮蔽函数名导致 power(...) 无法调用，故改名为 cnt。
        int tail = n % 3 == 0 ? 1 : (n % 3 == 1 ? 4 : 2);
        int cnt = (tail == 1 ? n : (n - tail)) / 3;
        return (int)(power(3, cnt, mod) * tail % mod);
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        cout << Code01_CuttingBamboo::cuttingBamboo(n) << "\n";
    }
    return 0;
}
#endif