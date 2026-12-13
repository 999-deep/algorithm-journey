// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  Code03_MinimumObstacleRemovalToReachCorner
// 题目：到达角落需要移除障碍物的最小数目（LeetCode 2290）
//   m x n 的 grid，0 是空格子、1 是可移除障碍物，每次可移除一个障碍物，
//   求从 (0,0) 走到 (m-1,n-1) 最少移除几个障碍物。
// 题目链接：https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/
// 原文件  ：src/class062/Code03_MinimumObstacleRemovalToReachCorner.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumObstacleRemovalToReachCorner.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           0-1 BFS（双端队列），边权只有 0 和 1，不需要堆。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 到达角落需要移除障碍物的最小数目
// 给你一个下标从 0 开始的二维整数数组 grid ，数组大小为 m x n
// 每个单元格都是两个值之一：
// 0 表示一个 空 单元格，
// 1 表示一个可以移除的 障碍物
// 你可以向上、下、左、右移动，从一个空单元格移动到另一个空单元格。
// 现在你需要从左上角 (0, 0) 移动到右下角 (m - 1, n - 1)
// 返回需要移除的障碍物的最小数目
// 测试链接 : https://leetcode.cn/problems/minimum-obstacle-removal-to-reach-corner/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_MinimumObstacleRemovalToReachCorner {

    static int minimumObstacles(vector<vector<int>>& grid) {
        int move[5] = { -1, 0, 1, 0, -1 };
        int m = (int)grid.size();
        int n = (int)grid[0].size();
        vector<vector<int>> distance(m, vector<int>(n, INT_MAX));
        // Java 用 ArrayDeque<int[]>；这里用 deque<pair<int,int>>，队头队尾都能进出
        deque<pair<int, int>> dq;
        dq.push_front({ 0, 0 });
        distance[0][0] = 0;
        while (!dq.empty()) {
            pair<int, int> record = dq.front();
            dq.pop_front();
            int x = record.first;
            int y = record.second;
            if (x == m - 1 && y == n - 1) {
                return distance[x][y];
            }
            for (int i = 0; i < 4; i++) {
                int nx = x + move[i], ny = y + move[i + 1];
                if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                        distance[x][y] + grid[nx][ny] < distance[nx][ny]) {
                    distance[nx][ny] = distance[x][y] + grid[nx][ny];
                    // 0 代价压队头，1 代价压队尾 —— 队列里距离始终单调
                    if (grid[nx][ny] == 0) {
                        dq.push_front({ nx, ny });
                    } else {
                        dq.push_back({ nx, ny });
                    }
                }
            }
        }
        return -1;
    }

};

#ifndef NO_MAIN
int main() {
    int m, n;
    if (!(cin >> m >> n)) return 0;
    vector<vector<int>> grid(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }
    cout << Code03_MinimumObstacleRemovalToReachCorner::minimumObstacles(grid) << "\n";
    return 0;
}
#endif