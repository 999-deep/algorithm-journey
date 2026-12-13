// ============================================================
// 第 127 集【扩展】动态规划优化专题1-优化尝试和状态设计-上  ·  Code01_CherryPickup
// 题目：摘樱桃（Cherry Pickup）
//   给定 n*n 矩阵，-1 表示不能走、0 表示能走没樱桃、1 表示能走且有一颗樱桃。
//   先从左上角走到右下角（只能向右/向下），再从右下角走回左上角（只能向左/向上），
//   同一个格子的樱桃只能捡一次，求最多能捡多少颗；没有通路返回 0。
// 题目链接：https://leetcode.cn/problems/cherry-pickup/
// 原文件  ：src/class127/Code01_CherryPickup.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CherryPickup.cpp -o Code01
// 提交 LeetCode 时把类名 Code01_CherryPickup 改成 Solution（本题是 LeetCode 模式，没有 main）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 摘樱桃
// 给定一个n*n的正方形矩阵grid，每个格子值只有三种-1、0、1
// -1表示格子不能走、0表示格子可以走但是没有樱桃、1表示格子可以走且有一颗樱桃
// 你的目标是从左上角走到右下角，每一步只能 向下 或者 向右
// 然后从右下角走回左上角，每一步只能 向上 或者 向左
// 这个过程中，想尽量多的获得樱桃，但是有樱桃的格子，只能捡一次
// 返回最多能获得多少樱桃，如果不存在通路返回0
// 测试链接 : https://leetcode.cn/problems/cherry-pickup/
// 这里只讲述核心思路
// 有兴趣同学自己改出严格位置依赖的动态规划
// 有兴趣同学自己改出空间压缩版本的动态规划
// 之前的课大量涉及，这里不再赘述

// 保留原 Java 类名
struct Code01_CherryPickup {

    static int cherryPickup(vector<vector<int>>& grid) {
        int n = grid.size();
        // 原版 int[][][] dp = new int[n][n][n]，全部初始化成 -2（-2 表示"没算过"）
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(n, -2)));
        int ans = f(grid, n, 0, 0, 0, dp);
        return ans == -1 ? 0 : ans;
    }

    // 一条路从左上往右下走，状态 (a,b)；另一条"反向走"的路等价于
    // 从左上往右下走的状态 (c,d)，其中 d = a + b - c（两条路同时走、总步数相同）
    static int f(vector<vector<int>>& grid, int n, int a, int b, int c,
                 vector<vector<vector<int>>>& dp) {
        int d = a + b - c;
        if (a == n || b == n || c == n || d == n || grid[a][b] == -1 || grid[c][d] == -1) {
            return -1;
        }
        if (a == n - 1 && b == n - 1) {
            return grid[a][b];
        }
        if (dp[a][b][c] != -2) {
            return dp[a][b][c];
        }
        int get = a == c && b == d ? grid[a][b] : (grid[a][b] + grid[c][d]);
        int next = f(grid, n, a + 1, b, c + 1, dp);
        next = max(next, f(grid, n, a + 1, b, c, dp));
        next = max(next, f(grid, n, a, b + 1, c + 1, dp));
        next = max(next, f(grid, n, a, b + 1, c, dp));
        int ans = -1;
        if (next != -1) {
            ans = get + next;
        }
        dp[a][b][c] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
// 本题是 LeetCode 模式（提交时把类名改成 Solution）。这里给一个读输入的 main，
// 只为让本文件能单独编译运行：先读 n，再读 n*n 个格子值，输出答案。
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<vector<int>> grid(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &grid[i][j]);
        }
    }
    printf("%d\n", Code01_CherryPickup::cherryPickup(grid));
    return 0;
}
#endif