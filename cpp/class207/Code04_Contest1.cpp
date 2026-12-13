// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code04_Contest1
// 题目：确定能力（Cow Contest）· 洛谷 P2419 [USACO08JAN]
//   给 m 条 a 强于 b 的关系，问有多少头奶牛的名次已经完全确定。
// 题目链接：https://www.luogu.com.cn/problem/P2419
// 原文件  ：src/class207/Code04_Contest1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Contest1.cpp -o Code04_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_Contest1 {

    static const int MAXN = 101;

    inline static int n, m;

    inline static bitset<MAXN> dp[MAXN];
    inline static int cnt[MAXN];

    static void floyd() {
        for (int bridge = 1; bridge <= n; bridge++) {
            for (int i = 1; i <= n; i++) {
                if (dp[i][bridge]) {
                    dp[i] |= dp[bridge];
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Contest1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        C::dp[i].reset();
    }
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::dp[a][b] = true;
    }
    C::floyd();
    // 每对 (i, j) 只要能分出强弱，两边各记一次
    for (int i = 1; i <= C::n; i++) {
        for (int j = i + 1; j <= C::n; j++) {
            if (C::dp[i][j] || C::dp[j][i]) {
                C::cnt[i]++;
                C::cnt[j]++;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::cnt[i] == C::n - 1) {
            ans++;
        }
    }
    cout << ans << '\n';
    return 0;
}
#endif