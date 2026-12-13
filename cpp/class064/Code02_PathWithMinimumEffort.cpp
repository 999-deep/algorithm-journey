// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code02_PathWithMinimumEffort
// 题目：最小体力消耗路径（LeetCode 1631）
//   给你一个 rows x columns 的地图 heights，从 (0,0) 走到 (rows-1,columns-1)，
//   每次上下左右移动；路径的体力消耗是路径上相邻格子高度差绝对值的最大值。
//   求最小体力消耗值。
// 题目链接：https://leetcode.cn/problems/path-with-minimum-effort/
// 原文件  ：src/class064/Code02_PathWithMinimumEffort.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PathWithMinimumEffort.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           原 java 是实例方法，这里写成 static，LeetCode 上同样可以直接提交。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最小体力消耗路径
// 你准备参加一场远足活动。给你一个二维 rows x columns 的地图 heights
// 其中 heights[row][col] 表示格子 (row, col) 的高度
// 一开始你在最左上角的格子 (0, 0) ，且你希望去最右下角的格子 (rows-1, columns-1) 
// （注意下标从 0 开始编号）。你每次可以往 上，下，左，右 四个方向之一移动
// 你想要找到耗费 体力 最小的一条路径
// 一条路径耗费的体力值是路径上，相邻格子之间高度差绝对值的最大值
// 请你返回从左上角走到右下角的最小 体力消耗值
// 测试链接 ：https://leetcode.cn/problems/path-with-minimum-effort/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_PathWithMinimumEffort {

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

    static int minimumEffortPath(vector<vector<int>>& heights) {
        // (0,0)源点
        // -> (x,y)
        int n = (int)heights.size();
        int m = (int)heights[0].size();
        vector<vector<int>> distance(n, vector<int>(m, INT_MAX));
        distance[0][0] = 0;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        // 0 : 格子的行
        // 1 : 格子的列
        // 2 : 源点到当前格子的代价
        priority_queue<array<int, 3>, vector<array<int, 3>>, Cmp> heap;
        heap.push({ 0, 0, 0 });
        while (!heap.empty()) {
            array<int, 3> record = heap.top();
            heap.pop();
            int x = record[0];
            int y = record[1];
            int c = record[2];
            if (visited[x][y]) {
                continue;
            }
            if (x == n - 1 && y == m - 1) {
                // 常见剪枝
                // 发现终点直接返回
                // 不用等都结束
                return c;
            }
            visited[x][y] = true;
            for (int i = 0; i < 4; i++) {
                int nx = x + move[i];
                int ny = y + move[i + 1];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && !visited[nx][ny]) {
                    int nc = max(c, abs(heights[x][y] - heights[nx][ny]));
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
// 本地自测：n m，然后 n 行 m 列高度
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> heights(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> heights[i][j];
        }
    }
    cout << Code02_PathWithMinimumEffort::minimumEffortPath(heights) << '\n';
    return 0;
}
#endif