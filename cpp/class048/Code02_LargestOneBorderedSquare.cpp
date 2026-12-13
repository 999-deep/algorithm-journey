// ============================================================
// 第 048 集【必备】二维前缀和、二维差分、离散化技巧  ·  Code02_LargestOneBorderedSquare
// 题目：边框为 1 的最大正方形（Largest 1-Bordered Square）
//   给你一个由若干 0 和 1 组成的二维网格 grid
//   请你找出边界全部由 1 组成的最大 正方形 子网格
//   并返回该子网格中的元素数量。如果不存在，则返回 0。
// 题目链接：https://leetcode.cn/problems/largest-1-bordered-square/
// 原文件  ：src/class048/Code02_LargestOneBorderedSquare.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LargestOneBorderedSquare.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把类名 Code02_LargestOneBorderedSquare 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LargestOneBorderedSquare {

    // 打败比例不高，但完全是常数时间的问题
    // 时间复杂度O(n * m * min(n,m))，额外空间复杂度O(1)
    // 复杂度指标上绝对是最优解
    static int largest1BorderedSquare(vector<vector<int>>& g) {
        int n = (int)g.size();
        int m = (int)g[0].size();
        build(n, m, g);
        if (sum(g, 0, 0, n - 1, m - 1) == 0) {
            return 0;
        }
        // 找到的最大合法正方形的边长
        int ans = 1;
        for (int a = 0; a < n; a++) {
            for (int b = 0; b < m; b++) {
                // (a,b)所有左上角点
                //     (c,d)更大边长的右下角点，k是当前尝试的边长
                for (int c = a + ans, d = b + ans, k = ans + 1; c < n && d < m; c++, d++, k++) {
                    // 边框一圈的 1 的个数 = 4 * (k - 1)，加减之后恰好等于它说明边框全 1
                    if (sum(g, a, b, c, d) - sum(g, a + 1, b + 1, c - 1, d - 1) == ((k - 1) << 2)) {
                        ans = k;
                    }
                }
            }
        }
        return ans * ans;
    }

    // g : 原始二维数组
    // 把g变成原始二维数组的前缀和数组sum，复用自己
    // 不能补0行，0列，都是0
    static void build(int n, int m, vector<vector<int>>& g) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                g[i][j] += get(g, i, j - 1) + get(g, i - 1, j) - get(g, i - 1, j - 1);
            }
        }
    }

    static int sum(vector<vector<int>>& g, int a, int b, int c, int d) {
        return a > c ? 0 : (g[c][d] - get(g, c, b - 1) - get(g, a - 1, d) + get(g, a - 1, b - 1));
    }

    static int get(vector<vector<int>>& g, int i, int j) {
        return (i < 0 || j < 0) ? 0 : g[i][j];
    }

};

#ifndef NO_MAIN
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> g(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> g[i][j];
        }
    }
    cout << Code02_LargestOneBorderedSquare::largest1BorderedSquare(g) << '\n';
    return 0;
}
#endif