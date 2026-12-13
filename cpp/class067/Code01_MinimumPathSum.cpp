// ============================================================
// 第 067 集【必备】从递归入手二维动态规划  ·  Code01_MinimumPathSum
// 题目：最小路径和（LeetCode 64）
//   给定一个包含非负整数的 m x n 网格 grid，找出一条从左上角到右下角的路径，
//   使得路径上的数字总和为最小。每次只能向下或者向右移动一步。
// 题目链接：https://leetcode.cn/problems/minimum-path-sum/
// 原文件  ：src/class067/Code01_MinimumPathSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumPathSum.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           四版：暴力递归 -> 记忆化搜索 -> 严格位置依赖 dp -> 空间压缩
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最小路径和
// 给定一个包含非负整数的 m x n 网格 grid
// 请找出一条从左上角到右下角的路径，使得路径上的数字总和为最小。
// 说明：每次只能向下或者向右移动一步。
// 测试链接 : https://leetcode.cn/problems/minimum-path-sum/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_MinimumPathSum {

    // 暴力递归
    static int minPathSum1(vector<vector<int>>& grid) {
        return f1(grid, (int)grid.size() - 1, (int)grid[0].size() - 1);
    }

    // 从(0,0)到(i,j)最小路径和
    // 一定每次只能向右或者向下
    static int f1(vector<vector<int>>& grid, int i, int j) {
        if (i == 0 && j == 0) {
            return grid[0][0];
        }
        int up = INT_MAX;
        int left = INT_MAX;
        if (i - 1 >= 0) {
            up = f1(grid, i - 1, j);
        }
        if (j - 1 >= 0) {
            left = f1(grid, i, j - 1);
        }
        return grid[i][j] + min(up, left);
    }

    // 记忆化搜索
    static int minPathSum2(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m, -1));
        return f2(grid, n - 1, m - 1, dp);
    }

    static int f2(vector<vector<int>>& grid, int i, int j, vector<vector<int>>& dp) {
        if (dp[i][j] != -1) {
            return dp[i][j];
        }
        int ans;
        if (i == 0 && j == 0) {
            ans = grid[0][0];
        } else {
            int up = INT_MAX;
            int left = INT_MAX;
            if (i - 1 >= 0) {
                up = f2(grid, i - 1, j, dp);
            }
            if (j - 1 >= 0) {
                left = f2(grid, i, j - 1, dp);
            }
            ans = grid[i][j] + min(up, left);
        }
        dp[i][j] = ans;
        return ans;
    }

    // 严格位置依赖的动态规划
    static int minPathSum3(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m));
        dp[0][0] = grid[0][0];
        for (int i = 1; i < n; i++) {
            dp[i][0] = dp[i - 1][0] + grid[i][0];
        }
        for (int j = 1; j < m; j++) {
            dp[0][j] = dp[0][j - 1] + grid[0][j];
        }
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m; j++) {
                dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
            }
        }
        return dp[n - 1][m - 1];
    }

    // 严格位置依赖的动态规划 + 空间压缩技巧
    static int minPathSum4(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        // 先让dp表，变成想象中的表的第0行的数据
        vector<int> dp(m);
        dp[0] = grid[0][0];
        for (int j = 1; j < m; j++) {
            dp[j] = dp[j - 1] + grid[0][j];
        }
        for (int i = 1; i < n; i++) {
            // i = 1，dp表变成想象中二维表的第1行的数据
            // i = 2，dp表变成想象中二维表的第2行的数据
            // i = 3，dp表变成想象中二维表的第3行的数据
            // ...
            // i = n-1，dp表变成想象中二维表的第n-1行的数据
            dp[0] += grid[i][0];
            for (int j = 1; j < m; j++) {
                dp[j] = min(dp[j - 1], dp[j]) + grid[i][j];
            }
        }
        return dp[m - 1];
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：n m，然后 n 行每行 m 个数
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }
    cout << Code01_MinimumPathSum::minPathSum4(grid) << "\n";
    return 0;
}
#endif