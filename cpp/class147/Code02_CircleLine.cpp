// ============================================================
// 第 147 集【卡特兰数】  ·  Code02_CircleLine
// 题目：圆上连线（洛谷 P1976）
//   圆上有 2n 个点，这些点成对连接起来，形成 n 条线段，
//   任意两条线段不能相交，返回连接的方法数。
//   注意！答案不是对 10^9 + 7 取模，而是对 10^8 + 7 取模！
// 题目链接：https://www.luogu.com.cn/problem/P1976
// 原文件  ：src/class147/Code02_CircleLine.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CircleLine.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_CircleLine {

    static const int MOD = 100000007;

    static const int MAXN = 1000001;

    inline static long long fac[MAXN];

    inline static long long inv[MAXN];

    static void build(int n) {
        fac[0] = inv[0] = 1;
        fac[1] = 1;
        for (int i = 2; i <= n; i++) {
            fac[i] = ((long long) i * fac[i - 1]) % MOD;
        }
        inv[n] = power(fac[n], MOD - 2);
        for (int i = n - 1; i >= 1; i--) {
            inv[i] = ((long long) (i + 1) * inv[i + 1]) % MOD;
        }
    }

    static long long power(long long x, long long p) {
        long long ans = 1;
        while (p > 0) {
            if ((p & 1) == 1) {
                ans = (ans * x) % MOD;
            }
            x = (x * x) % MOD;
            p >>= 1;
        }
        return ans;
    }

    static long long c(int n, int k) {
        return (((fac[n] * inv[k]) % MOD) * inv[n - k]) % MOD;
    }

    // 这里用公式1：C(2n, n) - C(2n, n-1)
    static long long compute(int n) {
        build(2 * n);
        return (c(2 * n, n) - c(2 * n, n - 1) + MOD) % MOD;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    printf("%lld\n", Code02_CircleLine::compute(n));
    return 0;
}
#endif