// ============================================================
// 第 147 集【卡特兰数】  ·  Code03_RedMore
// 题目：任意前缀上红多于黑（洛谷 P1722）
//   有 n 个红和 n 个黑，组成 2n 长度的数列，保证任意前缀上
//   红的数量 >= 黑的数量，返回排列方法数，答案对 100 取模。
// 题目链接：https://www.luogu.com.cn/problem/P1722
// 原文件  ：src/class147/Code03_RedMore.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_RedMore.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_RedMore {

    static const int MOD = 100;

    // 因为取模的数字含有很多因子
    // 无法用费马小定理或者扩展欧几里得求逆元
    // 同时注意到n的范围并不大，直接使用公式4
    static long long compute(int n) {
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
    printf("%lld\n", Code03_RedMore::compute(n));
    return 0;
}
#endif