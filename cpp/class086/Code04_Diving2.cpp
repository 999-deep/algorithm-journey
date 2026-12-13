// ============================================================
// 第 086 集【必备】动态规划中得到具体决策方案的技巧  ·  Code04_Diving2
// 题目：潜水的最大时间与方案（洛谷 P1759）
//   有 n 个工具，第 i 个有重量 a、阻力 b、能提升停留时间 c；
//   背包只能背总重量不超过 m、总阻力不超过 v 的工具，
//   求最久停留时间和下标字典序最小的方案（下标方案按 "1 120" < "1 2" 的字符串序比较）。
// 题目链接：https://www.luogu.com.cn/problem/P1759
// 原文件  ：src/class086/Code04_Diving2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Diving2.cpp -o Code04_2
// ============================================================
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
#include <bits/stdc++.h>
using namespace std;

// 本文件做了空间压缩优化
// 可以通过全部测试用例
struct Code04_Diving2 {

    static const int MAXN = 101;

    static const int MAXM = 201;

    inline static int a[MAXN];

    inline static int b[MAXN];

    inline static int c[MAXN];

    inline static int dp[MAXM][MAXM];

    inline static string path[MAXM][MAXM];

    inline static int m, v, n;

    static void build() {
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= v; j++) {
                dp[i][j] = 0;
                path[i][j].clear();
            }
        }
    }

    // 多维费用背包的空间压缩版本
    // 请务必掌握空间压缩技巧
    // 之前的课讲了很多遍了
    static void compute() {
        string p2;
        for (int i = 1; i <= n; i++) {
            for (int j = m; j >= a[i]; j--) {
                for (int k = v; k >= b[i]; k--) {
                    if (path[j - a[i]][k - b[i]].empty()) {
                        p2 = to_string(i);
                    } else {
                        p2 = path[j - a[i]][k - b[i]] + " " + to_string(i);
                    }
                    if (dp[j][k] < dp[j - a[i]][k - b[i]] + c[i]) {
                        dp[j][k] = dp[j - a[i]][k - b[i]] + c[i];
                        path[j][k] = p2;
                    } else if (dp[j][k] == dp[j - a[i]][k - b[i]] + c[i]) {
                        if (p2 < path[j][k]) {
                            path[j][k] = p2;
                        }
                    }
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java 用 StreamTokenizer + EOF 循环，可以连续处理多组
    while (cin >> Code04_Diving2::m) {
        cin >> Code04_Diving2::v >> Code04_Diving2::n;
        Code04_Diving2::build();
        for (int i = 1; i <= Code04_Diving2::n; i++) {
            cin >> Code04_Diving2::a[i] >> Code04_Diving2::b[i] >> Code04_Diving2::c[i];
        }
        Code04_Diving2::compute();
        cout << Code04_Diving2::dp[Code04_Diving2::m][Code04_Diving2::v] << '\n';
        // 原版 path 为 null 时 println 会输出 "null"，这里保持一致
        const string& p = Code04_Diving2::path[Code04_Diving2::m][Code04_Diving2::v];
        cout << (p.empty() ? string("null") : p) << '\n';
    }
    return 0;
}
#endif