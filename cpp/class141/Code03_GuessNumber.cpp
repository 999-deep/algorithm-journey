// ============================================================
// 第 141 集【【扩展】中国剩余定理及其扩展】  ·  Code03_GuessNumber
// 题目：猜数字（洛谷 P3868 [TJOI2009] 猜数字）
//   给定长度 n 的两组数 r[] 和 m[]，m[] 两两互质，
//   求最小的正数解 x，满足 m[i] | (x - r[i])，即 x ≡ r[i] (mod m[i])。
//   n <= 10，-10^9 <= r[i] <= 10^9，1 <= m[i] <= 6*10^3，
//   所有 m[i] 的乘积 <= 10^18。本文件同时保留 crt 和 excrt 两个版本。
// 题目链接：https://www.luogu.com.cn/problem/P3868
// 原文件  ：src/class141/Code03_GuessNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_GuessNumber.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_GuessNumber {

    static const int MAXN = 11;

    inline static long long m[MAXN];

    inline static long long r[MAXN];

    // 中国剩余定理模版
    static long long crt(int n) {
        long long lcm = 1;
        for (int i = 1; i <= n; i++) {
            lcm = lcm * m[i];
        }
        long long ai, ci, ans = 0;
        for (int i = 1; i <= n; i++) {
            ai = lcm / m[i];
            exgcd(ai, m[i]);
            ci = multiply(r[i], multiply(ai, x, lcm), lcm);
            ans = (ans + ci) % lcm;
        }
        return ans;
    }

    // 扩展中国剩余定理模版
    static long long excrt(int n) {
        long long tail = 0, lcm = 1, tmp, b, c, x0;
        for (int i = 1; i <= n; i++) {
            b = m[i];
            c = ((r[i] - tail) % b + b) % b;
            exgcd(lcm, b);
            if (c % d != 0) {
                return -1;
            }
            x0 = multiply(x, c / d, b / d);
            tmp = lcm * (b / d);
            tail = (tail + multiply(x0, lcm, tmp)) % tmp;
            lcm = tmp;
        }
        return tail;
    }

    // 讲解139 - 扩展欧几里得算法
    inline static long long d, x, y, px, py;

    static void exgcd(long long a, long long b) {
        if (b == 0) {
            d = a;
            x = 1;
            y = 0;
        } else {
            exgcd(b, a % b);
            px = x;
            py = y;
            x = py;
            y = px - py * (a / b);
        }
    }

    // 讲解033 - 位运算实现乘法
    // a*b过程每一步都%mod，这么写是防止溢出，也叫龟速乘
    static long long multiply(long long a, long long b, long long mod) {
        a = (a % mod + mod) % mod;
        b = (b % mod + mod) % mod;
        long long ans = 0;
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
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld", &Code03_GuessNumber::r[i]) != 1) {
            return 0;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld", &Code03_GuessNumber::m[i]) != 1) {
            return 0;
        }
    }
    // 题目输入的余数可能为负所以转化成非负数
    for (int i = 1; i <= n; i++) {
        Code03_GuessNumber::r[i] = (Code03_GuessNumber::r[i] % Code03_GuessNumber::m[i] + Code03_GuessNumber::m[i]) % Code03_GuessNumber::m[i];
    }
    // printf("%lld\n", Code03_GuessNumber::crt(n)); // 中国剩余定理解决
    printf("%lld\n", Code03_GuessNumber::excrt(n)); // 扩展中国剩余定理解决
    return 0;
}
#endif