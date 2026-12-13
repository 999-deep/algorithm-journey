// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  Code06_MaximumSubmatrix
// 题目：最大子矩阵（面试题 17.24）
//   给定二维数组 grid，找到子矩阵最大累加和，返回左上角与右下角坐标 [a,b,c,d]。
// 题目链接：https://leetcode.cn/problems/max-submatrix-lcci/
// 原文件  ：src/class070/Code06_MaximumSubmatrix.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MaximumSubmatrix.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 子矩阵最大累加和问题
// 给定一个二维数组grid，找到其中子矩阵的最大累加和
// 返回拥有最大累加和的子矩阵左上角和右下角坐标
// 如果有多个子矩阵都有最大累加和，返回哪一个都可以
// 测试链接 : https://leetcode.cn/problems/max-submatrix-lcci/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code06_MaximumSubmatrix {

    // 如果行和列的规模都是n，时间复杂度O(n^3)，最优解了
    static vector<int> getMaxMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        int maxv = INT_MIN;
        int a = 0, b = 0, c = 0, d = 0;
        vector<int> nums(m);
        for (int up = 0; up < n; up++) {
            // 原 Java 是 Arrays.fill(nums, 0)
            fill(nums.begin(), nums.end(), 0);
            for (int down = up; down < n; down++) {
                // 如下代码就是题目1的附加问题 :
                // 子数组中找到拥有最大累加和的子数组
                for (int l = 0, r = 0, pre = INT_MIN; r < m; r++) {
                    nums[r] += grid[down][r];
                    if (pre >= 0) {
                        pre += nums[r];
                    } else {
                        pre = nums[r];
                        l = r;
                    }
                    if (pre > maxv) {
                        maxv = pre;
                        a = up;
                        b = l;
                        c = down;
                        d = r;
                    }
                }
            }
        }
        return { a, b, c, d };
    }

};

#ifndef NO_MAIN
// 本地自测：n m，然后 n 行 m 列
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> grid[i][j];
        }
    }
    vector<int> ans = Code06_MaximumSubmatrix::getMaxMatrix(grid);
    cout << ans[0] << ' ' << ans[1] << ' ' << ans[2] << ' ' << ans[3] << '\n';
    return 0;
}
#endif