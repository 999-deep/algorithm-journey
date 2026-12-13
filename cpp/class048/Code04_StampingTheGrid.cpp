// ============================================================
// 第 048 集【必备】二维前缀和、二维差分、离散化技巧  ·  Code04_StampingTheGrid
// 题目：用邮票贴满网格图（Stamping the Grid）
//   给你一个 m * n 的二进制矩阵 grid
//   每个格子要么为 0 （空）要么为 1 （被占据）
//   给你邮票的尺寸为 stampHeight * stampWidth
//   我们想将邮票贴进二进制矩阵中，且满足以下 限制 和 要求 ：
//   覆盖所有空格子，不覆盖任何被占据的格子
//   可以放入任意数目的邮票，邮票可以相互有重叠部分
//   邮票不允许旋转，邮票必须完全在矩阵内
//   如果在满足上述要求的前提下，可以放入邮票，请返回 true ，否则返回 false
// 题目链接：https://leetcode.cn/problems/stamping-the-grid/
// 原文件  ：src/class048/Code04_StampingTheGrid.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_StampingTheGrid.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_StampingTheGrid {

    // 时间复杂度O(n*m)，额外空间复杂度O(n*m)
    static bool possibleToStamp(vector<vector<int>>& grid, int h, int w) {
        int n = (int)grid.size();
        int m = (int)grid[0].size();
        // sum是前缀和数组
        // 查询原始矩阵中的某个范围的累加和很快速
        vector<vector<int>> sum(n + 1, vector<int>(m + 1, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                sum[i + 1][j + 1] = grid[i][j];
            }
        }
        build(sum);
        // 差分矩阵
        // 当贴邮票的时候，不再原始矩阵里贴，在差分矩阵里贴
        // 原始矩阵就用来判断能不能贴邮票，不进行修改
        // 每贴一张邮票都在差分矩阵里修改
        vector<vector<int>> diff(n + 2, vector<int>(m + 2, 0));
        for (int a = 1, c = a + h - 1; c <= n; a++, c++) {
            for (int b = 1, d = b + w - 1; d <= m; b++, d++) {
                // 原始矩阵中 (a,b)左上角点
                // 根据邮票规格，h、w，算出右下角点(c,d)
                // 这个区域彻底都是0，那么:
                // sumRegion(sum, a, b, c, d) == 0
                // 那么此时这个区域可以贴邮票
                if (sumRegion(sum, a, b, c, d) == 0) {
                    add(diff, a, b, c, d);
                }
            }
        }
        build(diff);
        // 检查所有的格子！
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                // 原始矩阵里：grid[i][j] == 0，说明是个洞
                // 差分矩阵里：diff[i + 1][j + 1] == 0，说明洞上并没有邮票
                // 此时返回false
                if (grid[i][j] == 0 && diff[i + 1][j + 1] == 0) {
                    return false;
                }
            }
        }
        return true;
    }

    static void build(vector<vector<int>>& m) {
        for (int i = 1; i < (int)m.size(); i++) {
            for (int j = 1; j < (int)m[0].size(); j++) {
                m[i][j] += m[i - 1][j] + m[i][j - 1] - m[i - 1][j - 1];
            }
        }
    }

    static int sumRegion(vector<vector<int>>& sum, int a, int b, int c, int d) {
        return sum[c][d] - sum[c][b - 1] - sum[a - 1][d] + sum[a - 1][b - 1];
    }

    static void add(vector<vector<int>>& diff, int a, int b, int c, int d) {
        diff[a][b] += 1;
        diff[c + 1][d + 1] += 1;
        diff[c + 1][b] -= 1;
        diff[a][d + 1] -= 1;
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
    int h, w;
    cin >> h >> w;
    cout << (Code04_StampingTheGrid::possibleToStamp(grid, h, w) ? "true" : "false") << '\n';
    return 0;
}
#endif