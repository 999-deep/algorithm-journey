// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code05_Ranking2
// 题目：需要关系（Ranking the Cows）· 洛谷 P2881 [USACO07MAR]
// 题目链接：https://www.luogu.com.cn/problem/P2881
// 原文件  ：src/class207/Code05_Ranking2.java
//   原 java 文件里是整段注释掉的 C++ 代码，这里整理成合法、可编译的 cpp。
//   与 java 版逻辑完全一致：闭包后统计不可比点对。
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Ranking2.cpp -o Code05_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Ranking2 {

    static const int MAXN = 1001;

    inline static int n, m;
    inline static bitset<MAXN> dp[MAXN];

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
    using C = Code05_Ranking2;
    cin >> C::n >> C::m;
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::dp[a][b] = true;
    }
    C::floyd();
    int need = 0;
    for (int i = 1; i <= C::n; i++) {
        for (int j = i + 1; j <= C::n; j++) {
            if (!C::dp[i][j] && !C::dp[j][i]) {
                need++;
            }
        }
    }
    cout << need << '\n';
    return 0;
}
#endif