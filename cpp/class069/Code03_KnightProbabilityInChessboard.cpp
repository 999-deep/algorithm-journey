// ============================================================
// 第 069 集【必备】从递归入手三维动态规划  ·  Code03_KnightProbabilityInChessboard
// 题目：骑士在棋盘上的概率
//   n * n 棋盘，骑士从 (row, col) 出发随机走 k 步（8 种走法等概率），走出棋盘即停
//   返回停在棋盘上的概率
// 题目链接：https://leetcode.cn/problems/knight-probability-in-chessboard/
// 原文件  ：src/class069/Code03_KnightProbabilityInChessboard.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_KnightProbabilityInChessboard.cpp -o Code03
// 提交 LeetCode 时把结构体名 Code03_KnightProbabilityInChessboard 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_KnightProbabilityInChessboard {

    static double knightProbability(int n, int k, int row, int col) {
        vector<vector<vector<double>>> dp(
            n, vector<vector<double>>(n, vector<double>(k + 1, -1.0)));
        return f(n, row, col, k, dp);
    }

    // 从(i,j)出发还有k步要走，返回最后在棋盘上的概率
    static double f(int n, int i, int j, int k, vector<vector<vector<double>>>& dp) {
        if (i < 0 || i >= n || j < 0 || j >= n) {
            return 0;
        }
        if (dp[i][j][k] != -1) {
            return dp[i][j][k];
        }
        double ans = 0;
        if (k == 0) {
            ans = 1;
        } else {
            ans += (f(n, i - 2, j + 1, k - 1, dp) / 8);
            ans += (f(n, i - 1, j + 2, k - 1, dp) / 8);
            ans += (f(n, i + 1, j + 2, k - 1, dp) / 8);
            ans += (f(n, i + 2, j + 1, k - 1, dp) / 8);
            ans += (f(n, i + 2, j - 1, k - 1, dp) / 8);
            ans += (f(n, i + 1, j - 2, k - 1, dp) / 8);
            ans += (f(n, i - 1, j - 2, k - 1, dp) / 8);
            ans += (f(n, i - 2, j - 1, k - 1, dp) / 8);
        }
        dp[i][j][k] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code03 是 LeetCode 模式，没有原 main；
    // 本地手测输入：n k row col，输出概率。
    int n, k, row, col;
    if (!(cin >> n >> k >> row >> col)) {
        return 0;
    }
    cout << fixed << setprecision(10)
         << Code03_KnightProbabilityInChessboard::knightProbability(n, k, row, col) << "\n";
    return 0;
}
#endif