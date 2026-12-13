// ============================================================
// 第 052 集【必备】单调栈-上  ·  Code05_MaximalRectangle
// 题目：最大矩形
//   给定只含 0 和 1 的 rows*cols 矩阵，求只包含 1 的最大矩形面积。
// 题目链接：https://leetcode.cn/problems/maximal-rectangle/
// 原文件  ：src/class052/Code05_MaximalRectangle.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximalRectangle.cpp -o Code05
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MaximalRectangle {

    static const int MAXN = 201;

    inline static int height[MAXN];
    inline static int stack[MAXN];
    inline static int r;

    static int maximalRectangle(vector<vector<char>> &grid) {
        int n = (int)grid.size();
        if (n == 0) return 0;
        int m = (int)grid[0].size();
        // 对应原 java 的 Arrays.fill(height, 0, m, 0)
        fill(height, height + m, 0);
        int ans = 0;
        for (int i = 0; i < n; i++) {
            // 来到i行，长方形一定要以i行做底！
            // 加工高度数组(压缩数组)
            for (int j = 0; j < m; j++) {
                height[j] = grid[i][j] == '0' ? 0 : height[j] + 1;
            }
            ans = max(largestRectangleArea(m), ans);
        }
        return ans;
    }

    static int largestRectangleArea(int m) {
        r = 0;
        long long ans = 0;
        int cur, left;
        for (int i = 0; i < m; i++) {
            // i -> arr[i]
            while (r > 0 && height[stack[r - 1]] >= height[i]) {
                cur = stack[--r];
                left = r == 0 ? -1 : stack[r - 1];
                ans = max(ans, (long long)height[cur] * (i - left - 1));
            }
            stack[r++] = i;
        }
        while (r > 0) {
            cur = stack[--r];
            left = r == 0 ? -1 : stack[r - 1];
            ans = max(ans, (long long)height[cur] * (m - left - 1));
        }
        return (int)ans;
    }
};

#ifndef NO_MAIN
// 本地自测：rows cols、rows 行 0/1 串 -> 最大全 1 矩形面积
int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<vector<char>> grid(n, vector<char>(m));
    char buf[1005];
    for (int i = 0; i < n; i++) {
        scanf("%s", buf);
        for (int j = 0; j < m; j++) grid[i][j] = buf[j];
    }
    printf("%d\n", Code05_MaximalRectangle::maximalRectangle(grid));
    return 0;
}
#endif