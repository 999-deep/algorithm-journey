// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  Code01_AsFarFromLandAsPossible
// 题目：地图分析（LeetCode 1162）
//   给你一个 n x n 的 grid，0 代表海洋、1 代表陆地，找出一个海洋格子，
//   使得到离它最近的陆地格子的曼哈顿距离最大，返回该距离；
//   只有陆地或只有海洋则返回 -1。
// 题目链接：https://leetcode.cn/problems/as-far-from-land-as-possible/
// 原文件  ：src/class062/Code01_AsFarFromLandAsPossible.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_AsFarFromLandAsPossible.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 地图分析
// 你现在手里有一份大小为 n x n 的 网格 grid
// 上面的每个 单元格 都用 0 和 1 标记好了其中 0 代表海洋，1 代表陆地。
// 请你找出一个海洋单元格，这个海洋单元格到离它最近的陆地单元格的距离是最大的
// 并返回该距离。如果网格上只有陆地或者海洋，请返回 -1。
// 我们这里说的距离是「曼哈顿距离」（ Manhattan Distance）：
// (x0, y0) 和 (x1, y1) 这两个单元格之间的距离是 |x0 - x1| + |y0 - y1| 。
// 测试链接 : https://leetcode.cn/problems/as-far-from-land-as-possible/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_AsFarFromLandAsPossible {

    static const int MAXN = 101;

    static const int MAXM = 101;

    inline static int queue[MAXN * MAXM][2];

    inline static int l, r;

    inline static bool visited[MAXN][MAXM];

    // 0:上，1:右，2:下，3:左
    inline static int move[5] = { -1, 0, 1, 0, -1 };
    //                                      0  1  2  3   4
    //                                               i
    // (x,y)  i来到0位置 : x + move[i], y + move[i+1] -> x - 1, y
    // (x,y)  i来到1位置 : x + move[i], y + move[i+1] -> x, y + 1
    // (x,y)  i来到2位置 : x + move[i], y + move[i+1] -> x + 1, y
    // (x,y)  i来到3位置 : x + move[i], y + move[i+1] -> x, y - 1

    // 多源 BFS：所有陆地同时入队，第 level 层扩到哪，答案就是 level - 1
    static int maxDistance(vector<vector<int>>& grid) {
        l = r = 0;
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        int seas = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == 1) {
                    visited[i][j] = true;
                    queue[r][0] = i;
                    queue[r++][1] = j;
                } else {
                    visited[i][j] = false;
                    seas++;
                }
            }
        }
        if (seas == 0 || seas == n * m) {
            return -1;
        }
        int level = 0;
        while (l < r) {
            level++;
            int size = r - l;
            for (int k = 0, x, y, nx, ny; k < size; k++) {
                x = queue[l][0];
                y = queue[l++][1];
                for (int i = 0; i < 4; i++) {
                    // 上、右、下、左
                    nx = x + move[i];
                    ny = y + move[i + 1];
                    if (nx >= 0 && nx < n && ny >= 0 && ny < m && !visited[nx][ny]) {
                        visited[nx][ny] = true;
                        queue[r][0] = nx;
                        queue[r++][1] = ny;
                    }
                }
            }
        }
        return level - 1;
    }

};

#ifndef NO_MAIN
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }
    cout << Code01_AsFarFromLandAsPossible::maxDistance(grid) << "\n";
    return 0;
}
#endif