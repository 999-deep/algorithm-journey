// ============================================================
// 第 108 集【扩展】树状数组原理、扩展、代码详解  ·  Code04_TwoDimensionSingleAddIntervalQuery
// 题目：二维区域和检索 - 可变（LeetCode 308，付费题）
//   二维矩阵支持「单点改成 v」和「查询子矩阵和」。
// 题目链接：https://leetcode.cn/problems/range-sum-query-2d-mutable/
// 原文件  ：src/class108/Code04_TwoDimensionSingleAddIntervalQuery.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TwoDimensionSingleAddIntervalQuery.cpp -o Code04
// 提交 LeetCode 时把 NumMatrix 这个类名改成 Solution（只留 NumMatrix 一个类）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_TwoDimensionSingleAddIntervalQuery {

    // 原 Java 是内部类，能直接读外部类的 n、m；
    // C++ 的嵌套类没有外部实例，所以把 n、m、tree、nums 都放进 NumMatrix 自己持有
    struct NumMatrix {

        vector<vector<int>> tree;

        vector<vector<int>> nums;

        int n;

        int m;

        // 入参二维数组下标从0开始
        // 树状数组一定下标从1开始
        explicit NumMatrix(const vector<vector<int>>& matrix) {
            n = (int)matrix.size();
            m = (int)matrix[0].size();
            tree.assign(n + 1, vector<int>(m + 1, 0));
            nums.assign(n + 1, vector<int>(m + 1, 0));
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    update(i, j, matrix[i][j]);
                }
            }
        }

        int lowbit(int i) {
            return i & -i;
        }

        void add(int x, int y, int v) {
            for (int i = x; i <= n; i += lowbit(i)) {
                for (int j = y; j <= m; j += lowbit(j)) {
                    tree[i][j] += v;
                }
            }
        }

        // 从(1,1)到(x,y)这个部分的累加和
        int sum(int x, int y) {
            int ans = 0;
            for (int i = x; i > 0; i -= lowbit(i)) {
                for (int j = y; j > 0; j -= lowbit(j)) {
                    ans += tree[i][j];
                }
            }
            return ans;
        }

        // 实际二维数组的位置是(x,y)
        // 树状数组上的位置是(x+1, y+1)
        // 题目说的是单点更新，转化成单点增加(老值-新值)即可
        // 不要忘了在nums中把老值改成新值
        void update(int x, int y, int v) {
            add(x + 1, y + 1, v - nums[x + 1][y + 1]);
            nums[x + 1][y + 1] = v;
        }

        // 实际二维数组的位置是(x,y)
        // 树状数组上的位置是(x+1, y+1)
        int sumRegion(int a, int b, int c, int d) {
            return sum(c + 1, d + 1) - sum(a, d + 1) - sum(c + 1, b) + sum(a, b);
        }

    };
};

#ifndef NO_MAIN
// 自测用的简单驱动：先读 n m，再读矩阵，再读 q 次操作
// 1 x y v  -> update   2 a b c d -> sumRegion
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> matrix(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
        }
    }
    Code04_TwoDimensionSingleAddIntervalQuery::NumMatrix nm(matrix);
    int q;
    cin >> q;
    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            int x, y, v;
            cin >> x >> y >> v;
            nm.update(x, y, v);
        } else {
            int a, b, c, d;
            cin >> a >> b >> c >> d;
            cout << nm.sumRegion(a, b, c, d) << '\n';
        }
    }
    return 0;
}
#endif