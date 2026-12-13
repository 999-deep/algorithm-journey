// ============================================================
// 第 141 集【【扩展】中国剩余定理及其扩展】  ·  Code01_CRT
// 题目：中国剩余定理（洛谷 P1495「曹冲养猪」）
//   给出 n 个同余方程 x ≡ r[i] (mod m[i])，所有 m[i] 两两互质，
//   求满足所有方程的最小正数解 x。n <= 10，m[i]、r[i] <= 10^5，
//   所有 m[i] 的乘积 <= 10^18。
// 题目链接：https://www.luogu.com.cn/problem/P1495
// 原文件  ：src/class141/Code01_CRT.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CRT.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CRT {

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
            // ai = lcm / m[i]
            ai = lcm / m[i];
            // ai逆元，在%m[i]意义下的逆元
            exgcd(ai, m[i]);
            // ci = (ri * ai * ai逆元) % lcm
            ci = multiply(r[i], multiply(ai, x, lcm), lcm);
            ans = (ans + ci) % lcm;
        }
        return ans;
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
    // 原 Java 用 StreamTokenizer 读入，这里用 scanf 等价实现
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    for (int i = 1; i <= n; i++) {
        if (scanf("%lld %lld", &Code01_CRT::m[i], &Code01_CRT::r[i]) != 2) {
            return 0;
        }
    }
    printf("%lld\n", Code01_CRT::crt(n));
    return 0;
}
#endif