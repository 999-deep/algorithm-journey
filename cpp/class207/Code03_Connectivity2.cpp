// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code03_Connectivity2
// 题目：连通数 · 洛谷 P4306 [JSOI2010]
// 题目链接：https://www.luogu.com.cn/problem/P4306
// 原文件  ：src/class207/Code03_Connectivity2.java
//   原 java 文件里是整段注释掉的 C++ 代码，这里整理成合法、可编译的 cpp。
//   与 java 版逻辑完全一致：bitset 传递闭包 + 每行 count() 累加。
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Connectivity2.cpp -o Code03_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Connectivity2 {

    static const int MAXN = 2001;

    inline static int n;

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
    using C = Code03_Connectivity2;
    cin >> C::n;
    char s;
    for (int i = 1; i <= C::n; i++) {
        for (int j = 1; j <= C::n; j++) {
            cin >> s;
            C::dp[i][j] = s == '1';
        }
    }
    for (int i = 1; i <= C::n; i++) {
        C::dp[i][i] = true;
    }
    C::floyd();
    int ans = 0;
    for (int i = 1; i <= C::n; i++) {
        ans += (int)C::dp[i].count();
    }
    cout << ans << '\n';
    return 0;
}
#endif
