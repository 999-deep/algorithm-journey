// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  Code01_FillFunction
// 题目：子矩阵的最大累加和（填函数风格）
//   给定 n 行 m 列矩阵，求所有子矩阵中累加和的最大值。
// 题目链接：https://www.nowcoder.com/practice/840eee05dccd4ffd8f9433ce8085946b
// 原文件  ：src/class019/Code01_FillFunction.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_FillFunction.cpp -o Code01
//
// 说明：本题是「填函数风格」的示例，牛客上只需要提交 sumOfSubMatrix 这个
//       函数体，输入输出由裁判代码完成，所以本文件没有 main。
//       提交 LeetCode / 牛客时把类名改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_FillFunction {

    // 原方法：sumOfSubMatrix(int[][] mat, int n)，返回 n x n 矩阵的最大子矩阵和
    static int sumOfSubMatrix(const vector<vector<int>>& mat, int n) {
        return maxSumSubmatrix(mat, n, n);
    }

    // 求子矩阵的最大累加和，后面的课会讲
    static int maxSumSubmatrix(const vector<vector<int>>& mat, int n, int m) {
        int max = INT_MIN;
        for (int i = 0; i < n; i++) {
            // 需要的辅助数组，临时动态生成就可以
            vector<int> arr(m, 0);
            for (int j = i; j < n; j++) {
                for (int k = 0; k < m; k++) {
                    arr[k] += mat[j][k];
                }
                max = std::max(max, maxSumSubarray(arr, m));
            }
        }
        return max;
    }

    // 求子数组的最大累加和，后面的课会讲
    static int maxSumSubarray(const vector<int>& arr, int m) {
        int max = INT_MIN;
        int cur = 0;
        for (int i = 0; i < m; i++) {
            cur += arr[i];
            max = std::max(max, cur);
            cur = cur < 0 ? 0 : cur;
        }
        return max;
    }

};

// 本题是填函数模式，判题系统只调用 sumOfSubMatrix。
// 下面这个 main 只是本地自测用（读 n 和 n 行 n 列矩阵，输出答案），不参与提交。
#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (cin >> n) {
        vector<vector<int>> mat(n, vector<int>(n));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cin >> mat[i][j];
            }
        }
        cout << Code01_FillFunction::sumOfSubMatrix(mat, n) << '\n';
    }
    return 0;
}
#endif