// ============================================================
// 第 147 集【卡特兰数】  ·  Code05_FunnySequence
// 题目：有趣的数列（洛谷 P3200，重要! 因子计数法）
//   求第 n 项卡特兰数，要求答案对 p 取模。
//   1 <= n <= 10^6，1 <= p <= 10^9，p 可能不为质数。
// 题目链接：https://www.luogu.com.cn/problem/P3200
// 原文件  ：src/class147/Code05_FunnySequence.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_FunnySequence.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_FunnySequence {

    static const int MAXN = 2000001;

    // 如果minpf[i] == 0，代表i是质数
    // 如果minpf[i] != 0，代表i是合数，并且最小质因子是minpf[i]
    inline static int minpf[MAXN];

    // 质数表
    inline static int prime[MAXN];

    // 质数表大小
    inline static int cnt;

    // 因子计数
    inline static int counts[MAXN];

    // 来自讲解097，欧拉筛，时间复杂度O(n)
    static void euler(int n) {
        fill(minpf + 2, minpf + n, 0);
        cnt = 0;
        for (int i = 2; i <= n; i++) {
            // minpf[i] == 0代表i为质数，收集进质数表
            // minpf数组替代了讲解097中visit数组的作用
            if (minpf[i] == 0) {
                prime[cnt++] = i;
            }
            for (int j = 0; j < cnt; j++) {
                // java 这里 i * prime[j] 是 int，可能溢出；换成 long long 更稳
                if ((long long) i * prime[j] > n) {
                    break;
                }
                // 此时收集(i * prime[j])这个数的最小质因子为prime[j]
                // minpf[i * prime[j]] != 0，也标记了(i * prime[j])是合数
                // 讲解097欧拉筛的部分，重点解释了这个过程，看完必懂
                minpf[i * prime[j]] = prime[j];
                if (i % prime[j] == 0) {
                    break;
                }
            }
        }
    }

    static long long power(long long x, long long p, int mod) {
        long long ans = 1;
        while (p > 0) {
            if ((p & 1) == 1) {
                ans = (ans * x) % mod;
            }
            x = (x * x) % mod;
            p >>= 1;
        }
        return ans;
    }

    // 使用的是公式2 + 质因子计数法
    static int compute(int n, int mod) {
        // 利用欧拉筛生成[2 ~ 2*n]范围上所有数的最小质因子
        // 如果x为质数，minpf[x] == 0
        // 如果x为合数，x的最小质因子为minpf[x]
        euler(2 * n);
        // 分母每个因子设置计数
        fill(counts + 2, counts + n + 1, -1);
        // 分子每个因子设置计数
        fill(counts + n + 2, counts + 2 * n + 1, 1);
        // n+1 既不在分母也不在分子的显式区间里（公式2 把它约掉了），
        // 但多次调用 compute 时 counts[n+1] 可能残留上一次分解出的计数，
        // 这里显式清零；只调用一次时它本来就是 0，行为不变
        counts[n + 1] = 0;
        // 从大到小的每个数统计计数
        // 合数根据最小质因子来分解，变成更小数字的计数
        // 质数无法分解，计数确定，最后快速幂计算乘积
        for (int i = 2 * n; i >= 2; i--) {
            if (minpf[i] != 0) {
                counts[minpf[i]] += counts[i];
                counts[i / minpf[i]] += counts[i];
                counts[i] = 0;
            }
        }
        // 每个质数的幂，都乘起来，就是最后答案
        long long ans = 1;
        for (int i = 2; i <= 2 * n; i++) {
            if (counts[i] != 0) {
                ans = ans * power(i, counts[i], mod) % mod;
            }
        }
        // 原版直接 ans，当 p == 1（或所有质因子计数都为 0）时会返回 1 而不是 1 % p = 0
        // 这里补一次取模，保证 p == 1 也输出 0
        return (int) (ans % mod);
    }
};

#ifndef NO_MAIN
int main() {
    int n, mod;
    if (scanf("%d %d", &n, &mod) != 2) {
        return 0;
    }
    printf("%d\n", Code05_FunnySequence::compute(n, mod));
    return 0;
}
#endif