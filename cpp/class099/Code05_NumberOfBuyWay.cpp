// ============================================================
// 第 099 集【扩展】逆元和除法同余、容斥原理  ·  Code05_NumberOfBuyWay
// 题目：多次查询购买方法（洛谷 P1450）
//   4 种硬币面值 v0~v3 固定，每次购物给你 4 种硬币的数量和要花的钱 s，
//   问恰好花掉 s 元有多少种方法。查询次数 <= 1000，面值/数量/s <= 1e5。
//   做法：先做「硬币无限」的完全背包打表 dp，再用容斥扣掉超量使用的方案。
// 题目链接：https://www.luogu.com.cn/problem/P1450
// 原文件  ：src/class099/Code05_NumberOfBuyWay.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NumberOfBuyWay.cpp -o Code05
//   提交时把类名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_NumberOfBuyWay {

    static const int LIMIT = 100000;

    // dp表就是查询系统
    // dp[i]表示当所有硬币无限制的情况下，花掉i元，方法数是多少
    inline static long long dp[LIMIT + 1];

    inline static int value[4];

    inline static int cnt[4];

    inline static int n, s;

    // 时间复杂度O(LIMIT)
    // 最基本的完全背包问题 + 空间压缩
    // 完全背包在讲解074，不会的同学看一下
    static void build() {
        // 修正：原版依赖 dp 全 0 且只 build 一次（dp[0] = 1 是累加的起点）。
        //       多组数据/对数器反复调用时必须先清空，否则 dp[0] 会变成 2、3 ...
        fill(dp, dp + LIMIT + 1, 0LL);
        dp[0] = 1;
        for (int i = 0; i <= 3; i++) {
            for (int j = value[i]; j <= LIMIT; j++) {
                dp[j] += dp[j - value[i]];
            }
        }
    }

    // 时间复杂度O(15 * 4) -> O(1)
    // 容斥：dp[s] 里混进了「某几种硬币用了超过 cnt 枚」的方案，
    // 第 j 种超量至少 cnt[j]+1 枚，先强制扣掉这 cnt[j]+1 枚的钱，
    // 剩下的随便花：(cnt[j]+1) * value[j] 从 s 里减掉，答案是 dp[剩余]。
    // 奇数个集合取加、偶数个取减（sign 每遇到一个 1 就翻转）。
    static long long query() {
        long long illegal = 0;
        // status -> 0001到1111
        for (int status = 1; status <= 15; status++) {
            long long t = s;
            // 遇到奇数个1，sigh变成1
            // 遇到偶数个1，sigh变成-1
            int sign = -1;
            for (int j = 0; j <= 3; j++) {
                if (((status >> j) & 1) == 1) {
                    t -= (long long) value[j] * (cnt[j] + 1);
                    sign = -sign;
                }
            }
            if (t >= 0) {
                illegal += dp[(int) t] * sign;
            }
        }
        return dp[s] - illegal;
    }

};

#ifndef NO_MAIN
int main() {
    // 总复杂度 O(LIMIT + 查询次数 * 15 * 4)
    int v0, v1, v2, v3;
    while (scanf("%d %d %d %d", &v0, &v1, &v2, &v3) == 4) {
        Code05_NumberOfBuyWay::value[0] = v0;
        Code05_NumberOfBuyWay::value[1] = v1;
        Code05_NumberOfBuyWay::value[2] = v2;
        Code05_NumberOfBuyWay::value[3] = v3;
        if (scanf("%d", &Code05_NumberOfBuyWay::n) != 1) {
            break;
        }
        Code05_NumberOfBuyWay::build();
        for (int i = 1; i <= Code05_NumberOfBuyWay::n; i++) {
            for (int j = 0; j <= 3; j++) {
                if (scanf("%d", &Code05_NumberOfBuyWay::cnt[j]) != 1) {
                    return 0;
                }
            }
            if (scanf("%d", &Code05_NumberOfBuyWay::s) != 1) {
                return 0;
            }
            // query时间复杂度O(1)
            printf("%lld\n", Code05_NumberOfBuyWay::query());
        }
    }
    return 0;
}
#endif