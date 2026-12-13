// ============================================================
// 第 062 集【必备】宽度优先遍历及其扩展  ·  Code05_TrappingRainWaterII
// 题目：接雨水 II（LeetCode 407）
//   给你 m x n 的非负整数高度矩阵，求这个二维地形最多能接多少体积的雨水。
// 题目链接：https://leetcode.cn/problems/trapping-rain-water-ii/
// 原文件  ：src/class062/Code05_TrappingRainWaterII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TrappingRainWaterII.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           小根堆 + 「从边界往内剥」：每次取当前水线最低的格子往外扩。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 二维接雨水
// 给你一个 m * n 的矩阵，其中的值均为非负整数，代表二维高度图每个单元的高度
// 请计算图中形状最多能接多少体积的雨水。
// 测试链接 : https://leetcode.cn/problems/trapping-rain-water-ii/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code05_TrappingRainWaterII {

    static int trapRainWater(vector<vector<int>>& height) {
        int move[5] = { -1, 0, 1, 0, -1 };
        int n = (int)height.size();
        int m = (int)height[0].size();
        // 0 : 行
        // 1 : 列
        // 2 : 水线
        // Java 是 PriorityQueue<int[]> 按 a[2] - b[2] 排序；
        // 这里把水线放在 tuple 第 0 位，greater 就是按水线的小根堆
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                greater<tuple<int, int, int>>> heap;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (i == 0 || i == n - 1 || j == 0 || j == m - 1) {
                    // 边界
                    heap.push({ height[i][j], i, j });
                    visited[i][j] = true;
                } else {
                    visited[i][j] = false;
                }
            }
        }
        int ans = 0;
        while (!heap.empty()) {
            tuple<int, int, int> record = heap.top();
            heap.pop();
            int w = get<0>(record);
            int r = get<1>(record);
            int c = get<2>(record);
            ans += w - height[r][c];
            for (int i = 0, nr, nc; i < 4; i++) {
                nr = r + move[i];
                nc = c + move[i + 1];
                if (nr >= 0 && nr < n && nc >= 0 && nc < m && !visited[nr][nc]) {
                    // 水线只能被抬高的地形顶上去，不能被拉低
                    heap.push({ max(height[nr][nc], w), nr, nc });
                    visited[nr][nc] = true;
                }
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> height(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> height[i][j];
        }
    }
    cout << Code05_TrappingRainWaterII::trapRainWater(height) << "\n";
    return 0;
}
#endif