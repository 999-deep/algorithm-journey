// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code03_TwoStonesBashGame
// 题目：两堆石头的巴什博弈
//   有两堆石头，数量分别为 a、b，两人轮流拿，每次选择其中一堆拿 1~m 颗，
//   拿到最后一颗石子的人获胜，根据 a、b、m 返回谁赢。
// 题目链接：无（来自真实大厂笔试，没有在线测试，对数器验证）
// 原文件  ：src/class096/Code03_TwoStonesBashGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TwoStonesBashGame.cpp -o Code03
// ============================================================
// 【移植说明】原版 dp 是 String[][][]，null 表示没算过。
//   C++ 里改成 signed char：0 = 没算过，1 = "后手"，2 = "先手"，语义完全一致。
//   原版 main 的三层循环是 101×101×100 次调用，而 win2 每次都要重建 sg 表，
//   真正跑起来是 1e10 量级、跑不完。这里给 win2 的 sg 表按 m 做缓存
//   （同一个 m 的 sg 表只建一次，结果不变），属于纯加速，逻辑没有改动。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_TwoStonesBashGame {

    static const int MAXN = 101;

    // 0 = 没算过，1 = 后手，2 = 先手
    inline static signed char dp[MAXN][MAXN][MAXN];

    static string name(int v) {
        return v == 2 ? "先手" : "后手";
    }

    // 动态规划方法彻底尝试
    // 为了验证
    static string win1(int a, int b, int m) {
        if (m >= max(a, b)) {
            return a != b ? "先手" : "后手";
        }
        if (a == b) {
            return "后手";
        }
        if (dp[a][b][m] != 0) {
            return name(dp[a][b][m]);
        }
        string ans = "后手";
        for (int pick = 1; pick <= min(a, m); pick++) {
            if (win1(a - pick, b, m) == "后手") {
                // 后续过程的赢家是后续过程的后手
                // 那就表示此时的先手，通过这个后续过程，能赢
                ans = "先手";
            }
            if (ans == "先手") {
                // 后续过程的赢家是后续过程的后手
                // 那就表示此时的先手，通过这个后续过程，能赢
                break;
            }
        }
        for (int pick = 1; pick <= min(b, m); pick++) {
            if (win1(a, b - pick, m) == "后手") {
                // 后续过程的赢家是后续过程的后手
                // 那就表示此时的先手，通过这个后续过程，能赢
                ans = "先手";
            }
            if (ans == "先手") {
                break;
            }
        }
        dp[a][b][m] = (ans == "先手" ? 2 : 1);
        return ans;
    }

    // sg定理
    // 原版每次调用都重建 sg 表：这里按 m 缓存，只建一次
    inline static bool sgReady[MAXN];
    inline static int sgTable[MAXN][MAXN];

    static string win2(int a, int b, int m) {
        if (!sgReady[m]) {
            int* sg = sgTable[m];
            // 原版只算到 max(a,b)，这里一次算满 MAXN，前缀结果完全一样
            for (int i = 1; i < MAXN; i++) {
                bool appear[MAXN];
                fill(appear, appear + MAXN, false);
                for (int j = 1; j <= m && i - j >= 0; j++) {
                    appear[sg[i - j]] = true;
                }
                for (int s = 0; s <= m; s++) {
                    if (!appear[s]) {
                        sg[i] = s;
                        break;
                    }
                }
            }
            sgReady[m] = true;
        }
        return (sgTable[m][a] ^ sgTable[m][b]) != 0 ? "先手" : "后手";
    }

    // 时间复杂度O(1)的最优解
    // 其实是根据方法2中的sg表观察出来的
    static string win3(int a, int b, int m) {
        return a % (m + 1) != b % (m + 1) ? "先手" : "后手";
    }
};

#ifndef NO_MAIN
int main() {
    cout << "测试开始" << "\n";
    for (int a = 0; a < Code03_TwoStonesBashGame::MAXN; a++) {
        for (int b = 0; b < Code03_TwoStonesBashGame::MAXN; b++) {
            for (int m = 1; m < Code03_TwoStonesBashGame::MAXN; m++) {
                string ans1 = Code03_TwoStonesBashGame::win1(a, b, m);
                string ans2 = Code03_TwoStonesBashGame::win2(a, b, m);
                string ans3 = Code03_TwoStonesBashGame::win3(a, b, m);
                if (ans1 != ans2 || ans1 != ans3) {
                    cout << "出错了！" << " a=" << a << " b=" << b << " m=" << m << "\n";
                }
            }
        }
    }
    cout << "测试结束" << "\n";
    return 0;
}
#endif