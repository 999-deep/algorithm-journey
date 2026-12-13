// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  Code02_SpecifyAmount
// 题目：子矩阵的最大累加和（ACM 模式，每组数据给定规模、空间动态申请）
//   输入多组：每组先给 n m，再给 n 行 m 列矩阵，输出该矩阵的最大子矩阵和。
// 题目链接：https://www.nowcoder.com/practice/cb82a97dcd0d48a7b1f4ee917e2c0409?
// 原文件  ：src/class019/Code02_SpecifyAmount.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SpecifyAmount.cpp -o Code02
//
// 说明：原 Java 用 BufferedReader + StreamTokenizer 读、PrintWriter 写。
//       C++ 里对应的最快写法是关闭同步的 cin / cout，见 main。
//       提交时把类名改成 Main 即可（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SpecifyAmount {

    // 原 Java main 的输入输出逻辑
    // 把文件里的内容，load进来，保存在内存里，很高效，很经济，托管的很好
    // -> C++ 用关闭同步的 iostream 达到同样的效果
    static void solve() {
        int n, m;
        // 文件没有结束就继续
        while (cin >> n >> m) {
            // 装数字的矩阵，临时动态生成
            vector<vector<int>> mat(n, vector<int>(m));
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    cin >> mat[i][j];
                }
            }
            cout << maxSumSubmatrix(mat, n, m) << '\n';
        }
    }

    // 求子矩阵的最大累加和，后面的课会讲
    static int maxSumSubmatrix(const vector<vector<int>>& mat, int n, int m) {
        int max = INT_MIN;
        for (int i = 0; i < n; i++) {
            // 需要的辅助数组，临时动态生成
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

#ifndef NO_MAIN
int main() {
    // 输入输出处理效率很高的写法
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_SpecifyAmount::solve();
    return 0;
}
#endif