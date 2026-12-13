// ============================================================
// 第 147 集【卡特兰数】  ·  Code07_Skyline
// 题目：不含递增三元组的排列方法数（SPOJ SKYLINE / 洛谷 SP7897）
//   数字从 1 到 n，可以形成很多排列，要求任意从左往右的三个位置，
//   不能出现依次递增的样子，返回排列的方法数，对 1000000 取模。
//   多组输入，n == 0 结束。
// 题目链接：https://www.luogu.com.cn/problem/SP7897
// 题目链接：https://www.spoj.com/problems/SKYLINE
// 原文件  ：src/class147/Code07_Skyline.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Skyline.cpp -o Code07
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_Skyline {

    static const int MOD = 1000000;

    static const int MAXN = 1001;

    inline static long long f[MAXN];

    // 因为取模的数字含有很多因子
    // 无法用费马小定理或者扩展欧几里得求逆元
    // 同时注意到n的范围并不大，直接使用公式4
    static void build() {
        f[0] = f[1] = 1;
        for (int i = 2; i < MAXN; i++) {
            for (int l = 0, r = i - 1; l < i; l++, r--) {
                f[i] = (f[i] + f[l] * f[r] % MOD) % MOD;
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    Code07_Skyline::build();
    int n;
    while (scanf("%d", &n) == 1) {
        if (n == 0) {
            break;
        }
        printf("%lld\n", Code07_Skyline::f[n]);
    }
    return 0;
}
#endif