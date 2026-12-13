// ============================================================
// 第 207 集【挺难】Johnson全源最短路、传递闭包与图上应用  ·  Code07_Sorting2
// 题目：排序（Sorting It All Out）· 洛谷 P1347 [USACO07DEC]
// 题目链接：https://www.luogu.com.cn/problem/P1347
// 原文件  ：src/class207/Code07_Sorting2.java
//   原 java 文件里是整段注释掉的 C++ 代码，这里整理成合法、可编译的 cpp。
//   与 java 版逻辑完全一致：每加一条边重跑位运算闭包 + check()。
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Sorting2.cpp -o Code07_2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_Sorting2 {

    static const int MAXN = 27;
    static const int MAXM = 601;

    inline static int n, m;

    inline static int a[MAXM];
    inline static int b[MAXM];

    inline static bitset<MAXN> dp[MAXN];

    inline static int ans;
    inline static int kth;
    inline static char order[MAXN];

    static void floyd() {
        for (int bridge = 1; bridge <= n; bridge++) {
            for (int i = 1; i <= n; i++) {
                if (dp[i][bridge]) {
                    dp[i] |= dp[bridge];
                }
            }
        }
    }

    static int check() {
        for (int i = 1; i <= n; i++) {
            if (dp[i][i]) {
                return 2;
            }
        }
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (!dp[i][j] && !dp[j][i]) {
                    return 0;
                }
            }
        }
        return 1;
    }

    static void compute() {
        ans = 0;
        for (int i = 1; i <= m; i++) {
            dp[a[i]][b[i]] = true;
            floyd();
            ans = check();
            if (ans == 1 || ans == 2) {
                kth = i;
                break;
            }
        }
        if (ans == 1) {
            for (int i = 1; i <= n; i++) {
                order[n - (int)dp[i].count()] = (char)('A' + i - 1);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code07_Sorting2;
    cin >> C::n >> C::m;
    char s1, s2, tmp;
    for (int i = 1; i <= C::m; i++) {
        cin >> s1 >> tmp >> s2;
        C::a[i] = s1 - 'A' + 1;
        C::b[i] = s2 - 'A' + 1;
    }
    C::compute();
    if (C::ans == 0) {
        cout << "Sorted sequence cannot be determined." << '\n';
    } else if (C::ans == 1) {
        cout << "Sorted sequence determined after " << C::kth << " relations: ";
        for (int i = 1; i <= C::n; i++) {
            cout << C::order[i];
        }
        cout << "." << '\n';
    } else {
        cout << "Inconsistency found after " << C::kth << " relations." << '\n';
    }
    return 0;
}
#endif