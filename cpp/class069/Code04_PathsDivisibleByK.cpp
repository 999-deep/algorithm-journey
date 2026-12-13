// ============================================================
// 第 069 集【必备】从递归入手三维动态规划  ·  Code04_PathsDivisibleByK
// 题目：矩阵中和能被 K 整除的路径
//   给一个下标从 0 开始的 n * m 整数矩阵 grid 和一个整数 k
//   从起点 (0,0) 出发，每步只能往下或者往右，想要到达终点 (m-1, n-1)
//   返回路径和能被 k 整除的路径数目，答案对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/paths-in-matrix-whose-sum-is-divisible-by-k/
// 原文件  ：src/class069/Code04_PathsDivisibleByK.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PathsDivisibleByK.cpp -o Code04
// 提交 LeetCode 时把结构体名 Code04_PathsDivisibleByK 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_PathsDivisibleByK {

    inline static int mod = 1000000007;

    static int numberOfPaths1(vector<vector<int>>& grid, int k) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        return f1(grid, n, m, k, 0, 0, 0);
    }

    // 当前来到(i,j)位置，最终一定要走到右下角(n-1,m-1)
    // 从(i,j)出发，最终一定要走到右下角(n-1,m-1)，有多少条路径，累加和%k的余数是r
    static int f1(vector<vector<int>>& grid, int n, int m, int k, int i, int j, int r) {
        if (i == n - 1 && j == m - 1) {
            return grid[i][j] % k == r ? 1 : 0;
        }
        // 后续需要凑出来的余数need
        int need = (k + r - (grid[i][j] % k)) % k;
        int ans = 0;
        if (i + 1 < n) {
            ans = f1(grid, n, m, k, i + 1, j, need);
        }
        if (j + 1 < m) {
            ans = (ans + f1(grid, n, m, k, i, j + 1, need)) % mod;
        }
        return ans;
    }

    static int numberOfPaths2(vector<vector<int>>& grid, int k) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(m, vector<int>(k, -1)));
        return f2(grid, n, m, k, 0, 0, 0, dp);
    }

    static int f2(vector<vector<int>>& grid, int n, int m, int k, int i, int j, int r,
                  vector<vector<vector<int>>>& dp) {
        if (i == n - 1 && j == m - 1) {
            return grid[i][j] % k == r ? 1 : 0;
        }
        if (dp[i][j][r] != -1) {
            return dp[i][j][r];
        }
        int need = (k + r - grid[i][j] % k) % k;
        int ans = 0;
        if (i + 1 < n) {
            ans = f2(grid, n, m, k, i + 1, j, need, dp);
        }
        if (j + 1 < m) {
            ans = (ans + f2(grid, n, m, k, i, j + 1, need, dp)) % mod;
        }
        dp[i][j][r] = ans;
        return ans;
    }

    static int numberOfPaths3(vector<vector<int>>& grid, int k) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(m, vector<int>(k, 0)));
        dp[n - 1][m - 1][grid[n - 1][m - 1] % k] = 1;
        for (int i = n - 2; i >= 0; i--) {
            for (int r = 0; r < k; r++) {
                dp[i][m - 1][r] = dp[i + 1][m - 1][(k + r - grid[i][m - 1] % k) % k];
            }
        }
        for (int j = m - 2; j >= 0; j--) {
            for (int r = 0; r < k; r++) {
                dp[n - 1][j][r] = dp[n - 1][j + 1][(k + r - grid[n - 1][j] % k) % k];
            }
        }
        for (int i = n - 2, need; i >= 0; i--) {
            for (int j = m - 2; j >= 0; j--) {
                for (int r = 0; r < k; r++) {
                    need = (k + r - grid[i][j] % k) % k;
                    dp[i][j][r] = dp[i + 1][j][need];
                    dp[i][j][r] = (dp[i][j][r] + dp[i][j + 1][need]) % mod;
                }
            }
        }
        return dp[0][0][0];
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code04 是 LeetCode 模式，没有原 main；
    // 本地手测输入：n m k，然后 n 行每行 m 个整数，输出路径数。
    int n, m, k;
    if (!(cin >> n >> m >> k)) {
        return 0;
    }
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }
    cout << Code04_PathsDivisibleByK::numberOfPaths3(grid, k) << "\n";
    return 0;
}
#endif