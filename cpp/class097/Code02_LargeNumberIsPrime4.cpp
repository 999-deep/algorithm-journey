// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code02_LargeNumberIsPrime4
// 题目：判断较大的数字是否是质数（Miller-Rabin，龟速乘版）
// 题目链接：https://www.luogu.com.cn/problem/U148828
// 原文件  ：src/class097/Code02_LargeNumberIsPrime4.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LargeNumberIsPrime4.cpp -o Code02_4
// ============================================================
// Miller-Rabin测试，java版，不用BigInteger也能通过的实现
// 这个文件课上没有讲，课上讲的是，java中的long是64位
// 所以 long * long 需要128位才能不溢出，于是直接用BigInteger中自带的方法了
// 但是
// 如果a和b都是long类型，其实 a * b 的过程，用位运算去实现，中间结果都 % mod 即可
// 这样就不需要使用BigInteger
// 讲解033，位运算实现乘法，增加 每一步 % mod 的逻辑即可
// 重点看一下本文件中的 multiply 方法，就是位运算实现乘法的改写
// C++的同学也可以用这种方式来实现，也不需要定义128位的long类型
// 测试链接 : https://www.luogu.com.cn/problem/U148828
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LargeNumberIsPrime4 {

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

    // 返回，n的p次方 % mod
    // 乘的每一步都用multiply方法，不用语言自带的乘法
    static long long power(long long n, long long p, long long mod) {
        long long ans = 1 % mod;
        while (p > 0) {
            if ((p & 1) == 1) {
                ans = multiply(ans, n, mod);
            }
            n = multiply(n, n, mod);
            p >>= 1;
        }
        return ans;
    }

    // a * b的过程，用位运算实现，让每一个中间结果都 % mod
    // 这个原理来自，讲解033，位运算实现乘法
    // 这么写可以防止溢出，这也叫龟速乘
    //
    // 【移植修正，必看】原写法的两个隐患（原 java 同样存在）：
    //   1) `(a % mod + mod) % mod`：mod > 2^62 时 a + mod 会溢出成负数，
    //      补正后仍是负数，b 变成负的，`b >>= 1` 会一直停在 -1 —— 死循环。
    //   2) `ans + a`、`a + a` 都可能超过 long long 上限（两者都 < mod ≤ 2^63-1）。
    // 这里改成：先取模再补正（a ≥ 0 时就是 a % mod），加法用 unsigned long long 承接
    // ——两个 < mod 的数的和 < 2^64，无符号加法不会回绕，再取模结果精确。
    // 数学结果和原意完全一致，只是把 UB / 死循环堵掉了。
    static long long multiply(long long a, long long b, long long mod) {
        a %= mod;
        if (a < 0) a += mod;
        b %= mod;
        if (b < 0) b += mod;
        long long ans = 0;
        unsigned long long ua = (unsigned long long) a;
        unsigned long long umod = (unsigned long long) mod;
        while (b != 0) {
            if ((b & 1) != 0) {
                ans = (long long) (((unsigned long long) ans + ua) % umod);
            }
            ua = (ua + ua) % umod;
            b >>= 1;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        string str;
        cin >> str;
        long long n = stoll(str);
        cout << (Code02_LargeNumberIsPrime4::millerRabin(n) ? "Yes" : "No") << "\n";
    }
    return 0;
}
#endif