// ============================================================
// 第 099 集【扩展】逆元和除法同余、容斥原理  ·  Code04_NumberOfSubsetGcdK
// 题目：最大公约数为 1 的子序列数量（CF 803F）
//   给一个长度 n 的正数数组，返回有多少个子序列的最大公约数恰好是 1，
//   答案对 1000000007 取模。扩展问题：最大公约数恰好为 k 的数量
//   （把整个数组里不能被 k 整除的数丢掉，再把剩下的数都除以 k，
//     就化归成 k = 1 的问题）。
// 题目链接：https://www.luogu.com.cn/problem/CF803F
//           https://codeforces.com/problemset/problem/803/F
// 原文件  ：src/class099/Code04_NumberOfSubsetGcdK.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_NumberOfSubsetGcdK.cpp -o Code04
//   提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_NumberOfSubsetGcdK {

    static const int MOD = 1000000007;

    static const int LIMIT = 100000;

    // dp[i]：最大公约数恰好为 i 的非空子序列数量
    inline static long long dp[LIMIT + 1];

    // cnt[v]：数值 v 在原数组里出现了几次
    inline static long long cnt[LIMIT + 1];

    inline static long long pow2[LIMIT + 1];

    static void build() {
        pow2[0] = 1;
        for (int i = 1; i <= LIMIT; i++) {
            pow2[i] = (pow2[i - 1] * 2) % MOD;
        }
    }

    // 时间复杂度O(v * log v)
    static long long compute() {
        // 从大到小枚举公约数 i：
        // 先把「所有元素都是 i 的倍数」的非空子序列全算上（2^cnt - 1），
        // 再减掉那些最大公约数是 2i、3i、4i ... 的（它们都已经算好了）。
        for (int i = LIMIT; i >= 1; i--) {
            long long counts = 0;
            for (int j = i; j <= LIMIT; j += i) {
                counts += cnt[j];
            }
            dp[i] = (pow2[(int) counts] - 1 + MOD) % MOD;
            for (int j = 2 * i; j <= LIMIT; j += i) {
                dp[i] = (dp[i] - dp[j] + MOD) % MOD;
            }
        }
        return dp[1];
    }

};

#ifndef NO_MAIN
int main() {
    Code04_NumberOfSubsetGcdK::build();
    // 原 java 是 while (in.nextToken() != TT_EOF) 的多组读法，
    // 本题官方只有一组数据，这里保持一致。
    // 修正：原版没有清空 cnt，多组数据会互相污染（本题一组，碰不到）；
    //       这里每组开始先清空，语义更干净，也方便对数器反复调用。
    int n;
    while (scanf("%d", &n) == 1) {
        fill(Code04_NumberOfSubsetGcdK::cnt, Code04_NumberOfSubsetGcdK::cnt + Code04_NumberOfSubsetGcdK::LIMIT + 1, 0LL);
        for (int i = 1; i <= n; i++) {
            int x;
            scanf("%d", &x);
            Code04_NumberOfSubsetGcdK::cnt[x]++;
        }
        printf("%lld\n", Code04_NumberOfSubsetGcdK::compute());
    }
    return 0;
}
#endif