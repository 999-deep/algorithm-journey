// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code06_DirectedGraphAndQuery1
// 题目：有向图与查询 · 洛谷 AT_abc287_h / AtCoder ABC287 H
//   路径代价 = 路径上所有点编号的最大值（含起点终点）。
//   每条查询 s t 求最小代价，不可达输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/AT_abc287_h
// 原文件  ：src/class207/Code06_DirectedGraphAndQuery1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_DirectedGraphAndQuery1.cpp -o Code06_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_DirectedGraphAndQuery1 {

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
        // bridge 从小到大，第一次连通的时刻，最大编号就是答案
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
    using C = Code06_DirectedGraphAndQuery1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        C::dp[i].reset();
    }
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