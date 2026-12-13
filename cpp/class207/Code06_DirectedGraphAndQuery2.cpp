// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code06_DirectedGraphAndQuery2
// 题目：有向图与查询 · 洛谷 AT_abc287_h / AtCoder ABC287 H
// 题目链接：https://www.luogu.com.cn/problem/AT_abc287_h
// 原文件  ：src/class207/Code06_DirectedGraphAndQuery2.java
//   原 java 文件里是整段注释掉的 C++ 代码，这里整理成合法、可编译的 cpp。
//   与 java 版逻辑完全一致：按 bridge 递增做闭包，边做边回答查询。
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_DirectedGraphAndQuery2.cpp -o Code06_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_DirectedGraphAndQuery2 {

    static const int MAXN = 2001;
    static const int MAXQ = 10001;

    inline static int n, m, q;

    inline static int s[MAXQ];
    inline static int t[MAXQ];

    inline static bitset<MAXN> dp[MAXN];
    inline static int ans[MAXQ];

    static void floyd() {
        for (int i = 1; i <= q; i++) {
            ans[i] = -1;
        }
        for (int bridge = 1; bridge <= n; bridge++) {
            for (int i = 1; i <= n; i++) {
                if (dp[i][bridge]) {
                    dp[i] |= dp[bridge];
                }
            }
            for (int i = 1; i <= q; i++) {
                if (ans[i] == -1 && dp[s[i]][t[i]]) {
                    ans[i] = max(bridge, max(s[i], t[i]));
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_DirectedGraphAndQuery2;
    cin >> C::n >> C::m;
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::dp[a][b] = true;
    }
    cin >> C::q;
    for (int i = 1; i <= C::q; i++) {
        cin >> C::s[i] >> C::t[i];
    }
    C::floyd();
    for (int i = 1; i <= C::q; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif