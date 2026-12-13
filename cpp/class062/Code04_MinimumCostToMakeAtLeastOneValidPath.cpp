// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  Code04_MinimumCostToMakeAtLeastOneValidPath
// 题目：使网格图至少有一条有效路径的最小代价（LeetCode 1368）
//   grid[i][j] ∈ {1,2,3,4} 表示从该格出发的方向（右/左/下/上），
//   花 1 的代价可改一个格子的方向（每格只能改一次），
//   求让 (0,0) 到 (m-1,n-1) 存在一条有效路径的最小代价。
// 题目链接：https://leetcode.cn/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/
// 原文件  ：src/class062/Code04_MinimumCostToMakeAtLeastOneValidPath.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MinimumCostToMakeAtLeastOneValidPath.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           同样 0-1 BFS：顺着箭头走代价 0（压队头），改箭头代价 1（压队尾）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 使网格图至少有一条有效路径的最小代价
// 给你一个 m * n 的网格图 grid 。 grid 中每个格子都有一个数字
// 对应着从该格子出发下一步走的方向。 grid[i][j] 中的数字可能为以下几种情况：
// 1 ，下一步往右走，也就是你会从 grid[i][j] 走到 grid[i][j + 1]
// 2 ，下一步往左走，也就是你会从 grid[i][j] 走到 grid[i][j - 1]
// 3 ，下一步往下走，也就是你会从 grid[i][j] 走到 grid[i + 1][j]
// 4 ，下一步往上走，也就是你会从 grid[i][j] 走到 grid[i - 1][j]
// 注意网格图中可能会有 无效数字 ，因为它们可能指向 grid 以外的区域
// 一开始，你会从最左上角的格子 (0,0) 出发
// 我们定义一条 有效路径 为从格子 (0,0) 出发，每一步都顺着数字对应方向走
// 最终在最右下角的格子 (m - 1, n - 1) 结束的路径
// 有效路径 不需要是最短路径
// 你可以花费1的代价修改一个格子中的数字，但每个格子中的数字 只能修改一次
// 请你返回让网格图至少有一条有效路径的最小代价
// 测试链接 : https://leetcode.cn/problems/minimum-cost-to-make-at-least-one-valid-path-in-a-grid/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_MinimumCostToMakeAtLeastOneValidPath {

    static int minCost(vector<vector<int>>& grid) {
        // 格子的数值 :
        // 1 右
        // 2 左
        // 3 下
        // 4 上
        //                0      1         2          3         4
        int move[5][2] = { { 0, 0 }, { 0, 1 }, { 0, -1 }, { 1, 0 }, { -1, 0 } };
        int m = (int)grid.size();
        int n = (int)grid[0].size();
        vector<vector<int>> distance(m, vector<int>(n, INT_MAX));
        deque<pair<int, int>> q;
        q.push_front({ 0, 0 });
        distance[0][0] = 0;
        while (!q.empty()) {
            pair<int, int> record = q.front();
            q.pop_front();
            int x = record.first;
            int y = record.second;
            if (x == m - 1 && y == n - 1) {
                return distance[x][y];
            }
            for (int i = 1; i <= 4; i++) {
                int nx = x + move[i][0];
                int ny = y + move[i][1];
                // 方向和格子里写的方向一致，代价 0；否则要花 1 改它
                int weight = grid[x][y] != i ? 1 : 0;
                if (nx >= 0 && nx < m && ny >= 0 && ny < n
                        && distance[x][y] + weight < distance[nx][ny]) {
                    distance[nx][ny] = distance[x][y] + weight;
                    if (weight == 0) {
                        q.push_front({ nx, ny });
                    } else {
                        q.push_back({ nx, ny });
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
    cout << Code04_MinimumCostToMakeAtLeastOneValidPath::minCost(grid) << "\n";
    return 0;
}
#endif