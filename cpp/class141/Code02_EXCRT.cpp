// ============================================================
// 第 141 集【【扩展】中国剩余定理及其扩展】  ·  Code02_EXCRT
// 题目：扩展中国剩余定理（洛谷 P4777【模板】扩展中国剩余定理 / P1495）
//   给出 n 个同余方程 x ≡ r[i] (mod m[i])，m[i] 不一定两两互质，
//   求最小非负解 x（无解返回 -1）。n <= 10^5，r[i]、m[i] <= 10^12，
//   所有 m[i] 的最小公倍数 <= 10^18。
// 题目链接：https://www.luogu.com.cn/problem/P4777
// 题目链接：https://www.luogu.com.cn/problem/P1495
// 原文件  ：src/class141/Code02_EXCRT.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_EXCRT.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_EXCRT {

    static const int MAXN = 100001;

    inline static long long m[MAXN];

    inline static long long r[MAXN];

    // 扩展中国剩余定理模版
    static long long excrt(int n) {
        long long tail = 0, lcm = 1, tmp, b, c, x0;
        // ans = lcm * x + tail
        for (int i = 1; i <= n; i++) {
            // ans = m[i] * y + ri
            // lcm * x + m[i] * y = ri - tail
            // a = lcm
            // b = m[i]
            // c = ri - tail
            b = m[i];
            c = ((r[i] - tail) % b + b) % b;
            exgcd(lcm, b);
            if (c % d != 0) {
                return -1;
            }
            // ax + by = gcd(a,b)，特解是，x变量
            // ax + by = c，特解是，x变量 * (c/d)
            // ax + by = c，最小非负特解x0 = (x * (c/d)) % (b/d) 取非负余数
            // 通解 = x0 + (b/d) * n
            x0 = multiply(x, c / d, b / d);
            // ans = lcm * x + tail，带入通解
            // ans = lcm * (x0 + (b/d) * n) + tail
            // ans = lcm * (b/d) * n + lcm * x0 + tail
            // tail' = tail' % lcm'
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
        if (scanf("%lld %lld", &Code02_EXCRT::m[i], &Code02_EXCRT::r[i]) != 2) {
            return 0;
        }
    }
    printf("%lld\n", Code02_EXCRT::excrt(n));
    return 0;
}
#endif