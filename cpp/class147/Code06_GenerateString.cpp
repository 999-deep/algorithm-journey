// ============================================================
// 第 147 集【卡特兰数】  ·  Code06_GenerateString
// 题目：生成字符串（洛谷 P1641）
//   有 n 个 1 和 m 个 0，组成 n+m 长度的数列，保证任意前缀上
//   1 的数量 >= 0 的数量，返回排列方法数，对 20100403 取模。
//   1 <= m <= n <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P1641
// 原文件  ：src/class147/Code06_GenerateString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_GenerateString.cpp -o Code06
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_GenerateString {

    static const int MOD = 20100403;

    static const int MAXN = 2000001;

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

    // 公式：C(n+m, m) - C(n+m, m-1)
    static long long compute(int n, int m) {
        build(n + m);
        return (c(n + m, m) - c(n + m, m - 1) + MOD) % MOD;
    }
};

#ifndef NO_MAIN
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) {
        return 0;
    }
    printf("%lld\n", Code06_GenerateString::compute(n, m));
    return 0;
}
#endif