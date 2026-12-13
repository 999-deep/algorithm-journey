// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  Code03_StaticSpace
// 题目：子矩阵的最大累加和（ACM 模式，全部使用静态空间并复用）
//   输入多组：每组先给 n m，再给 n 行 m 列矩阵，输出该矩阵的最大子矩阵和。
// 题目链接：https://www.nowcoder.com/practice/cb82a97dcd0d48a7b1f4ee917e2c0409?
// 原文件  ：src/class019/Code03_StaticSpace.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_StaticSpace.cpp -o Code03
//
// 说明：任何空间都提前生成好，一律都是静态空间，然后自己去复用，推荐这种方式。
//       提交时把类名改成 Main 即可（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_StaticSpace {

    // 题目给定的行的最大数据量
    static const int MAXN = 201;

    // 题目给定的列的最大数据量
    static const int MAXM = 201;

    // 申请这么大的矩阵空间，一定够用了
    // 静态的空间，不停复用
    // 类内静态数组用 inline static（C++17），不需要类外再定义
    inline static int mat[MAXN][MAXM];

    // 需要的所有辅助空间也提前生成
    // 静态的空间，不停复用
    inline static int arr[MAXM];

    // 当前测试数据行的数量是n
    // 当前测试数据列的数量是m
    // 这两个变量可以把代码运行的边界规定下来
    inline static int n, m;

    // 原 Java main 的输入输出逻辑
    static void solve() {
        // 文件没有结束就继续
        while (cin >> n >> m) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    cin >> mat[i][j];
                }
            }
            cout << maxSumSubmatrix() << '\n';
        }
    }

    // 求子矩阵的最大累加和，后面的课会讲
    static int maxSumSubmatrix() {
        int max = INT_MIN;
        for (int i = 0; i < n; i++) {
            // 因为之前的过程可能用过辅助数组
            // 为了让之前结果不干扰到这次运行，需要自己清空辅助数组需要用到的部分
            // Arrays.fill(arr, 0, m, 0) 的 C++ 等价写法
            fill(arr, arr + m, 0);
            for (int j = i; j < n; j++) {
                for (int k = 0; k < m; k++) {
                    arr[k] += mat[j][k];
                }
                max = std::max(max, maxSumSubarray());
            }
        }
        return max;
    }

    // 求子数组的最大累加和，后面的课会讲
    static int maxSumSubarray() {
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
    Code03_StaticSpace::solve();
    return 0;
}
#endif