// ============================================================
// 第 099 集【扩展】逆元和除法同余、容斥原理  ·  Code01_InverseSingle
// 题目：单个除数求逆元
//   求 (a / b) % mod。三个前提：a / b 能整除、mod 是质数、b 与 mod 互质。
//   做法：b 的逆元 = b^(mod-2) % mod，然后 ((a % mod) * 逆元) % mod。
// 题目链接：原 java 无测试链接（讲解 099 题目 1，对数器验证）
// 原文件  ：src/class099/Code01_InverseSingle.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_InverseSingle.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_InverseSingle {

    // 直接整除再取余：只作为对照答案，不能推广到「中间结果随时取余」的场景
    static int compute1(long long a, long long b, int mod) {
        return (int) ((a / b) % mod);
    }

    // 除法同余：除以 b 变成乘以 b 的逆元
    static int compute2(long long a, long long b, int mod) {
        long long inv = power(b, mod - 2, mod);
        return (int) (((a % mod) * inv) % mod);
    }

    // 乘法快速幂
    // 计算b的n次方的结果%mod
    static long long power(long long b, int n, int mod) {
        long long ans = 1;
        while (n > 0) {
            if ((n & 1) == 1) {
                ans = (ans * b) % mod;
            }
            b = (b * b) % mod;
            n >>= 1;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    // 1) 必须保证a/b可以整除
    // 2) 必须保证mod是质数
    // 3) 必须保证b和mod的最大公约数为1
    int mod = 41;
    long long b = 3671613LL;
    long long a = 67312LL * b;
    cout << Code01_InverseSingle::compute1(a, b, mod) << "\n";
    cout << Code01_InverseSingle::compute2(a, b, mod) << "\n";
    return 0;
}
#endif