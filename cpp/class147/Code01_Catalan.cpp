// ============================================================
// 第 147 集【卡特兰数】  ·  Code01_Catalan
// 题目：卡特兰数模版（洛谷 P1044 栈）
//   进栈顺序规定为 1、2、3..n，返回有多少种不同的出栈顺序。
//   测试数据量很小，卡特兰数没有多大，不需要取模处理；
//   但请假设 n 比较大时答案很大，对 1000000007 取模。
// 题目链接：https://www.luogu.com.cn/problem/P1044
// 原文件  ：src/class147/Code01_Catalan.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Catalan.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Catalan {

    static const int MOD = 1000000007;

    static const int MAXN = 1000001;

    // 阶乘余数表
    inline static long long fac[MAXN];

    // 阶乘逆元表
    inline static long long inv1[MAXN];

    // 连续数逆元表
    inline static long long inv2[MAXN];

    // 来自讲解099，题目3，生成阶乘余数表、阶乘逆元表
    static void build1(int n) {
        fac[0] = inv1[0] = 1;
        fac[1] = 1;
        for (int i = 2; i <= n; i++) {
            fac[i] = ((long long) i * fac[i - 1]) % MOD;
        }
        inv1[n] = power(fac[n], MOD - 2);
        for (int i = n - 1; i >= 1; i--) {
            inv1[i] = ((long long) (i + 1) * inv1[i + 1]) % MOD;
        }
    }

    // 来自讲解099，题目2，生成连续数逆元表
    static void build2(int n) {
        inv2[1] = 1;
        for (int i = 2; i <= n + 1; i++) {
            inv2[i] = MOD - inv2[MOD % i] * (MOD / i) % MOD;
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
        return (((fac[n] * inv1[k]) % MOD) * inv1[n - k]) % MOD;
    }

    // 公式1：C(2n, n) - C(2n, n-1)
    static long long compute1(int n) {
        build1(2 * n);
        return (c(2 * n, n) - c(2 * n, n - 1) + MOD) % MOD;
    }

    // 公式2：C(2n, n) / (n+1)
    static long long compute2(int n) {
        build1(2 * n);
        return c(2 * n, n) * power(n + 1, MOD - 2) % MOD;
    }

    // 公式3：f[i] = f[i-1] * (4i-2) / (i+1)
    static long long compute3(int n) {
        build2(n);
        vector<long long> f(n + 1);
        f[0] = f[1] = 1;
        for (int i = 2; i <= n; i++) {
            f[i] = f[i - 1] * (4 * i - 2) % MOD * inv2[i + 1] % MOD;
        }
        return f[n];
    }

    // 公式4：卷积形式 f[i] = sum_{l+r=i-1} f[l]*f[r]
    static long long compute4(int n) {
        vector<long long> f(n + 1);
        f[0] = f[1] = 1;
        for (int i = 2; i <= n; i++) {
            for (int l = 0, r = i - 1; l < i; l++, r--) {
                f[i] = (f[i] + f[l] * f[r] % MOD) % MOD;
            }
        }
        return f[n];
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    printf("%lld\n", Code01_Catalan::compute1(n));
    // printf("%lld\n", Code01_Catalan::compute2(n));
    // printf("%lld\n", Code01_Catalan::compute3(n));
    // printf("%lld\n", Code01_Catalan::compute4(n));
    return 0;
}
#endif