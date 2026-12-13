// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code02_TransitiveClosure2
// 题目：传递闭包 · 洛谷 B3611
// 题目链接：https://www.luogu.com.cn/problem/B3611
// 原文件  ：src/class207/Code02_TransitiveClosure2.java
//   原 java 文件里是整段注释掉的 C++ 代码，这里整理成合法、可编译的 cpp。
//   与 java 版逻辑完全一致，用 std::bitset 完成「行或」的传递闭包。
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TransitiveClosure2.cpp -o Code02_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TransitiveClosure2 {

    static const int MAXN = 101;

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
    using C = Code02_TransitiveClosure2;
    cin >> C::n;
    int s;
    for (int i = 1; i <= C::n; i++) {
        for (int j = 1; j <= C::n; j++) {
            cin >> s;
            C::dp[i][j] = s;
        }
    }
    C::floyd();
    for (int i = 1; i <= C::n; i++) {
        for (int j = 1; j <= C::n; j++) {
            if (C::dp[i][j]) {
                cout << "1 ";
            } else {
                cout << "0 ";
            }
        }
        cout << '\n';
    }
    return 0;
}
#endif
