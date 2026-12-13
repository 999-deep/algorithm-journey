// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code02_LargeNumberIsPrime1
// 题目：判断较大的数字是否是质数（Miller-Rabin 测试，long long 版）
// 题目链接：https://www.luogu.com.cn/problem/U148828
// 原文件  ：src/class097/Code02_LargeNumberIsPrime1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LargeNumberIsPrime1.cpp -o Code02_1
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
//
// 判断较大的数字是否是质数(Miller-Rabin测试)
// 测试链接 : https://www.luogu.com.cn/problem/U148828
// 如下代码无法通过所有测试用例
// 本文件可以解决10^9范围内数字的质数检查
// 时间复杂度O(s * (logn)的三次方)，很快
// 为什么不能搞定所有long类型的数字检查
// 原因在于long类型位数不够，乘法同余的时候会溢出，课上已经做了说明
struct Code02_LargeNumberIsPrime1 {

    // 质数的个数代表测试次数
    // 如果想增加测试次数就继续增加更大的质数
    inline static const long long p[12] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };

    static bool millerRabin(long long n) {
        if (n <= 2) {
            return n == 2;
        }
        if ((n & 1) == 0) {
            return false;
        }
        for (int i = 0; i < 12 && p[i] < n; i++) {
            if (witness(p[i], n)) {
                return false;
            }
        }
        return true;
    }

    // 单次测试的函数，不用纠结原理
    // 返回n是不是合数
    static bool witness(long long a, long long n) {
        long long u = n - 1;
        int t = 0;
        while ((u & 1) == 0) {
            t++;
            u >>= 1;
        }
        long long x1 = power(a, u, n), x2;
        for (int i = 1; i <= t; i++) {
            x2 = power(x1, 2, n);
            if (x2 == 1 && x1 != 1 && x1 != n - 1) {
                return true;
            }
            x1 = x2;
        }
        if (x1 != 1) {
            return true;
        }
        return false;
    }

    // 返回 : n的p次方 % mod
    // 快速幂，讲解098会重点讲述，此时直接用即可
    // 注意：这里 n * n 最多到 (10^9)^2 = 10^18，long long 装得下；
    // 换成 10^18 量级的数，n * n 会溢出，就是原注释说的「位数不够」。
    static long long power(long long n, long long p, long long mod) {
        long long ans = 1;
        while (p > 0) {
            if ((p & 1) == 1) {
                ans = (ans * n) % mod;
            }
            n = (n * n) % mod;
            p >>= 1;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        // 这里要注意
        // 如果读入long类型的数字，数字本身很大的话
        // 先读出字符串str，然后用Long.valueOf(str)
        string str;
        cin >> str;
        long long n = stoll(str);
        cout << (Code02_LargeNumberIsPrime1::millerRabin(n) ? "Yes" : "No") << "\n";
    }
    return 0;
}
#endif