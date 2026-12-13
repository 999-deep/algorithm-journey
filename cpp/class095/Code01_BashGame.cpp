// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  Code01_BashGame
// 题目：巴什博弈(Bash Game)
//   一共有n颗石子，两个人轮流拿，每次可以拿1~m颗石子
//   拿到最后一颗石子的人获胜，根据n、m返回谁赢
// 题目链接：（PPT 无外链，本题是理论讲解 + 对数器验证）
// 原文件  ：src/class095/Code01_BashGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BashGame.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_BashGame {

    // 动态规划进行所有尝试
    // 为了验证
    static const int MAXN = 1001;

    // 原 Java 是 String[][]，null 表示没算过；这里用空串当 null
    inline static string dp[MAXN][MAXN];

    static string bashGame1(int n, int m) {
        if (n == 0) {
            return "后手";
        }
        if (!dp[n][m].empty()) {
            return dp[n][m];
        }
        string ans = "后手";
        for (int pick = 1; pick <= m; pick++) {
            if (bashGame1(n - pick, m) == "后手") {
                // 后续过程的赢家是后续过程的后手
                // 那就表示此时的先手，通过这个后续过程，能赢
                ans = "先手";
                break;
            }
        }
        dp[n][m] = ans;
        return ans;
    }

    // 正式方法
    static string bashGame2(int n, int m) {
        return n % (m + 1) != 0 ? "先手" : "后手";
    }
};

#ifndef NO_MAIN
// 为了验证
int main() {
    srand((unsigned)time(nullptr));
    int V = 500; // 需要比MAXN小
    int testTimes = 5000;
    cout << "测试开始" << '\n';
    int err = 0;
    for (int i = 0; i < testTimes; i++) {
        int n = (int)(rand() % V);
        int m = (int)(rand() % V) + 1;
        string ans1 = Code01_BashGame::bashGame1(n, m);
        string ans2 = Code01_BashGame::bashGame2(n, m);
        if (ans1 != ans2) {
            cout << "出错了!" << '\n';
            err++;
        }
    }
    cout << (err == 0 ? "测试结束" : "测试结束，有错") << '\n';
    return 0;
}
#endif