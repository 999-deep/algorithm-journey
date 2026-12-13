// ============================================================
// 第 067 集【必备】从递归入手二维动态规划  ·  Code06_LongestIncreasingPath
// 题目：矩阵中的最长递增路径（LeetCode 329）
//   给定 m x n 整数矩阵 matrix，找出最长递增路径的长度；
//   每个单元格可以往上下左右四个方向移动，不能斜着走、不能出界。
// 题目链接：https://leetcode.cn/problems/longest-increasing-path-in-a-matrix/
// 原文件  ：src/class067/Code06_LongestIncreasingPath.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_LongestIncreasingPath.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           两版：暴力递归 -> 记忆化搜索（严格位置依赖的填表顺序不好找，靠缓存）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 矩阵中的最长递增路径
// 给定一个 m x n 整数矩阵 matrix ，找出其中 最长递增路径 的长度
// 对于每个单元格，你可以往上，下，左，右四个方向移动
// 你 不能 在 对角线 方向上移动或移动到 边界外（即不允许环绕）
// 测试链接 : https://leetcode.cn/problems/longest-increasing-path-in-a-matrix/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code06_LongestIncreasingPath {

    static int longestIncreasingPath1(vector<vector<int>>& grid) {
        int ans = 0;
        for (int i = 0; i < (int)grid.size(); i++) {
            for (int j = 0; j < (int)grid[0].size(); j++) {
                ans = max(ans, f1(grid, i, j));
            }
        }
        return ans;
    }

    // 从(i,j)出发，能走出来多长的递增路径，返回最长长度
    static int f1(vector<vector<int>>& grid, int i, int j) {
        int next = 0;
        if (i > 0 && grid[i][j] < grid[i - 1][j]) {
            next = max(next, f1(grid, i - 1, j));
        }
        if (i + 1 < (int)grid.size() && grid[i][j] < grid[i + 1][j]) {
            next = max(next, f1(grid, i + 1, j));
        }
        if (j > 0 && grid[i][j] < grid[i][j - 1]) {
            next = max(next, f1(grid, i, j - 1));
        }
        if (j + 1 < (int)grid[0].size() && grid[i][j] < grid[i][j + 1]) {
            next = max(next, f1(grid, i, j + 1));
        }
        return next + 1;
    }

    static int longestIncreasingPath2(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        vector<vector<int>> dp(n, vector<int>(m));
        int ans = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                ans = max(ans, f2(grid, i, j, dp));
            }
        }
        return ans;
    }

    static int f2(vector<vector<int>>& grid, int i, int j, vector<vector<int>>& dp) {
        if (dp[i][j] != 0) {
            return dp[i][j];
        }
        int next = 0;
        if (i > 0 && grid[i][j] < grid[i - 1][j]) {
            next = max(next, f2(grid, i - 1, j, dp));
        }
        if (i + 1 < (int)grid.size() && grid[i][j] < grid[i + 1][j]) {
            next = max(next, f2(grid, i + 1, j, dp));
        }
        if (j > 0 && grid[i][j] < grid[i][j - 1]) {
            next = max(next, f2(grid, i, j - 1, dp));
        }
        if (j + 1 < (int)grid[0].size() && grid[i][j] < grid[i][j + 1]) {
            next = max(next, f2(grid, i, j + 1, dp));
        }
        dp[i][j] = next + 1;
        return next + 1;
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
    cout << Code06_LongestIncreasingPath::longestIncreasingPath2(grid) << "\n";
    return 0;
}
#endif