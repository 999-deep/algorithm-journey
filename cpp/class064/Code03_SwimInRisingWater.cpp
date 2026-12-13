// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code03_SwimInRisingWater
// 题目：水位上升的泳池中游泳（LeetCode 778）
//   n x n 矩阵 grid 中每个格子是平台高度，t 时刻水位为 t；
//   只有水位同时淹没两个平台才能从一格游到相邻格，从 (0,0) 出发，
//   求到达 (n-1,n-1) 所需的最少时间。
// 题目链接：https://leetcode.cn/problems/swim-in-rising-water/
// 原文件  ：src/class064/Code03_SwimInRisingWater.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SwimInRisingWater.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 水位上升的泳池中游泳
// 在一个 n x n 的整数矩阵 grid 中
// 每一个方格的值 grid[i][j] 表示位置 (i, j) 的平台高度
// 当开始下雨时，在时间为 t 时，水池中的水位为 t
// 你可以从一个平台游向四周相邻的任意一个平台，但是前提是此时水位必须同时淹没这两个平台
// 假定你可以瞬间移动无限距离，也就是默认在方格内部游动是不耗时的
// 当然，在你游泳的时候你必须待在坐标方格里面。
// 你从坐标方格的左上平台 (0，0) 出发
// 返回 你到达坐标方格的右下平台 (n-1, n-1) 所需的最少时间
// 测试链接 : https://leetcode.cn/problems/swim-in-rising-water/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_SwimInRisingWater {

    // 0:上，1:右，2:下，3:左
    inline static int move[5] = { -1, 0, 1, 0, -1 };

    // 小根堆比较器：原 Java 是 (a, b) -> a[2] - b[2]
    // 0 : 格子的行
    // 1 : 格子的列
    // 2 : 源点到当前格子的代价
    struct Cmp {
        bool operator()(const array<int, 3>& a, const array<int, 3>& b) const {
            return a[2] > b[2];
        }
    };

    static int swimInWater(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        vector<vector<int>> distance(n, vector<int>(m, INT_MAX));
        distance[0][0] = grid[0][0];
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        // 0 : 格子的行
        // 1 : 格子的列
        // 2 : 源点到当前格子的代价
        priority_queue<array<int, 3>, vector<array<int, 3>>, Cmp> heap;
        heap.push({ 0, 0, grid[0][0] });
        while (!heap.empty()) {
            int x = heap.top()[0];
            int y = heap.top()[1];
            int c = heap.top()[2];
            heap.pop();
            if (visited[x][y]) {
                continue;
            }
            visited[x][y] = true;
            if (x == n - 1 && y == m - 1) {
                // 常见剪枝
                // 发现终点直接返回
                // 不用等都结束
                return c;
            }
            for (int i = 0, nx, ny, nc; i < 4; i++) {
                nx = x + move[i];
                ny = y + move[i + 1];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && !visited[nx][ny]) {
                    nc = max(c, grid[nx][ny]);
                    if (nc < distance[nx][ny]) {
                        distance[nx][ny] = nc;
                        heap.push({ nx, ny, nc });
                    }
                }
            }
        }
        return -1;
    }

};

#ifndef NO_MAIN
// 本地自测：n n，然后 n 行 n 列平台高度
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> grid(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> grid[i][j];
        }
    }
    cout << Code03_SwimInRisingWater::swimInWater(grid) << '\n';
    return 0;
}
#endif