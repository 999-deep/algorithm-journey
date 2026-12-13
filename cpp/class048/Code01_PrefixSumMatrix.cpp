// ============================================================
// 第 048 集【必备】二维前缀和、二维差分、离散化技巧  ·  Code01_PrefixSumMatrix
// 题目：二维区域和检索 - 矩阵不可变（Range Sum Query 2D - Immutable）
//   给定矩阵，多次查询某个子矩形的元素和。
// 题目链接：https://leetcode.cn/problems/range-sum-query-2d-immutable/
// 原文件  ：src/class048/Code01_PrefixSumMatrix.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PrefixSumMatrix.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 Code01_PrefixSumMatrix 改成 Solution，
//           并把内部的 NumMatrix 提到外面（LeetCode 判题只认 Solution 这个类名）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_PrefixSumMatrix {

    // 利用二维前缀和信息迅速得到二维区域和
    struct NumMatrix {

        vector<vector<int>> sum;

        NumMatrix(vector<vector<int>>& matrix) {
            int n = (int)matrix.size();
            int m = (int)matrix[0].size();
            sum.assign(n + 1, vector<int>(m + 1, 0));
            for (int a = 1, c = 0; c < n; a++, c++) {
                for (int b = 1, d = 0; d < m; b++, d++) {
                    sum[a][b] = matrix[c][d];
                }
            }
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= m; j++) {
                    sum[i][j] += sum[i][j - 1] + sum[i - 1][j] - sum[i - 1][j - 1];
                }
            }
        }

        // 原 java 参数名 a b c d，其中 a、b 是左上角（0 基），c、d 是右下角（0 基）
        int sumRegion(int a, int b, int c, int d) {
            c++;
            d++;
            return sum[c][d] - sum[c][b] - sum[a][d] + sum[a][b];
        }

    };

};

#ifndef NO_MAIN
int main() {
    // 本地自测：读 n m，再读 n*m 矩阵，再读查询次数 q，每次读 4 个下标（0 基）
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> matrix(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
        }
    }
    Code01_PrefixSumMatrix::NumMatrix nm(matrix);
    int q;
    cin >> q;
    while (q--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        cout << nm.sumRegion(a, b, c, d) << '\n';
    }
    return 0;
}
#endif