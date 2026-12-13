// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code02_LargeNumberIsPrime2
// 题目：判断较大的数字是否是质数（Miller-Rabin + 库函数版）
// 题目链接：https://www.luogu.com.cn/problem/U148828
// 原文件  ：src/class097/Code02_LargeNumberIsPrime2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LargeNumberIsPrime2.cpp -o Code02_2
// ============================================================
// 【C++ 移植说明（必读）】
// 原 java 直接调 BigInteger.isProbablePrime(s)：BigInteger 是任意精度整数，
// 所以它能搞定任意长度的数字，也不存在 long * long 溢出的问题。
// C++ 没有内置的大整数库，移植时只有两条路：
//   1) 数字在 64 位内：用 unsigned long long 存，乘法同余借 __int128 中转（本文件做法），
//      12 个质数底数对 2^64 以内是确定性的；
//   2) 真·任意精度：得自己写大整数（或换用 boost::multiprecision，但本机工具链没带）。
// 所以本文件对应的是「库函数这条路在 C++ 里的等价物」，功能覆盖到 64 位整数。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LargeNumberIsPrime2 {

    // 测试次数，次数越多失误率越低，但速度也越慢
    static const int s = 10;

    // 前 12 个质数当底数，对 2^64 以内的 n 是确定性测试
    inline static const unsigned long long base[12] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };

    // 乘法同余：a * b % mod，用 128 位中转，不会溢出
    static unsigned long long multiply(unsigned long long a, unsigned long long b, unsigned long long mod) {
        return (unsigned long long) ((unsigned __int128) a * b % mod);
    }

    // 快速幂：n 的 p 次方 % mod
    static unsigned long long power(unsigned long long n, unsigned long long p, unsigned long long mod) {
        unsigned long long ans = 1 % mod;
        n %= mod;
        while (p > 0) {
            if ((p & 1) == 1) {
                ans = multiply(ans, n, mod);
            }
            n = multiply(n, n, mod);
            p >>= 1;
        }
        return ans;
    }

    // 对应 BigInteger.isProbablePrime(rounds)：返回 n 大概率是质数
    // rounds 取 min(rounds, 12) 个底数；要 64 位确定性就传 12
    static bool isProbablePrime(unsigned long long n, int rounds) {
        if (n < 2) {
            return false;
        }
        if (n == 2 || n == 3) {
            return true;
        }
        if ((n & 1) == 0) {
            return false;
        }
        // n - 1 = u * 2^t
        unsigned long long u = n - 1;
        int t = 0;
        while ((u & 1) == 0) {
            t++;
            u >>= 1;
        }
        int cnt = rounds < 12 ? rounds : 12;
        for (int i = 0; i < cnt; i++) {
            unsigned long long a = base[i] % n;
            if (a == 0) {
                continue;
            }
            unsigned long long x = power(a, u, n);
            if (x == 1 || x == n - 1) {
                continue;
            }
            bool composite = true;
            for (int j = 1; j < t; j++) {
                x = multiply(x, x, n);
                if (x == n - 1) {
                    composite = false;
                    break;
                }
            }
            if (composite) {
                return false;
            }
        }
        return true;
    }

    static bool isProbablePrime(unsigned long long n) {
        return isProbablePrime(n, s);
    }

};

#ifndef NO_MAIN
int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        // 原 java 用 BigInteger(br.readLine()) 读任意长度数字；
        // 这里数字在 64 位内，读字符串再 stoull，同样不会有精度损耗
        string str;
        cin >> str;
        unsigned long long n = stoull(str);
        cout << (Code02_LargeNumberIsPrime2::isProbablePrime(n) ? "Yes" : "No") << "\n";
    }
    return 0;
}
#endif