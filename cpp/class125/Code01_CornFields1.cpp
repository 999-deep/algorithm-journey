// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code01_CornFields1
// 题目：种草的方法数(普通状压dp)
//   给定 n*m 的 0/1 网格，0 表示不能种草，1 表示可以种草；
//   任意两棵草不能上下左右相邻，求种草方案数，对 100000000 取模。
//   1 <= n, m <= 12
// 题目链接：https://www.luogu.com.cn/problem/P1879
// 原文件  ：src/class125/Code01_CornFields1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CornFields1.cpp -o Code01_CornFields1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"。
//           普通状压 dp 的版本无法通过所有测试用例，
//           有些测试样本会超时，这是 dfs 过程很费时导致的。
//           时间 O(n * 2的m次方 * 2的m次方)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CornFields1 {

    static const int MAXN = 12;

    static const int MAXM = 12;

    static const int MOD = 100000000;

    // 多留一行：dfs 里可能出现 i == n 的调用路径（f 会先 return 1，不会真的读到
    // 第 n 行），把行数写成 MAXN + 1 只是让 -Warray-bounds 闭嘴，语义不变。
    inline static int grid[MAXN + 1][MAXM];

    inline static int dp[MAXN][1 << MAXM];

    inline static int n, m, maxs;

    // 时间复杂度O(n * 2的m次方 * 2的m次方)
    static int compute() {
        for (int i = 0; i < n; i++) {
            for (int s = 0; s < maxs; s++) {
                dp[i][s] = -1;
            }
        }
        return f(0, 0);
    }

    // f(i, s) : 第 i 行开始种，上一行(i-1行)的种草状况是 s，返回后续方案数
    static int f(int i, int s) {
        if (i == n) {
            return 1;
        }
        if (dp[i][s] != -1) {
            return dp[i][s];
        }
        int ans = dfs(i, 0, s, 0);
        dp[i][s] = ans;
        return ans;
    }

    // 当前来到i行j列
    // i-1行每列种草的状况s
    // i行每列种草的状况ss
    // 返回后续有几种方法
    static int dfs(int i, int j, int s, int ss) {
        if (j == m) {
            return f(i + 1, ss);
        }
        int ans = dfs(i, j + 1, s, ss);
        // (unsigned) j < (unsigned) m 是上面 j == m 提前返回的显式写法，
        // 不加的话 GCC 12 的 -Warray-bounds 会误报 grid 下标 -1，语义完全等价。
        if ((unsigned)j < (unsigned)m && grid[i][j] == 1 && (j == 0 || get(ss, j - 1) == 0) && get(s, j) == 0) {
            ans = (ans + dfs(i, j + 1, s, set(ss, j, 1))) % MOD;
        }
        return ans;
    }

    // 得到状态s中j位的状态
    static int get(int s, int j) {
        return (s >> j) & 1;
    }

    // 状态s中j位的状态设置成v，然后把新的值返回
    static int set(int s, int j, int v) {
        return v == 0 ? (s & (~(1 << j))) : (s | (1 << j));
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code01_CornFields1;
    cin >> T::n >> T::m;
    T::maxs = 1 << T::m;
    for (int i = 0; i < T::n; i++) {
        for (int j = 0; j < T::m; j++) {
            cin >> T::grid[i][j];
        }
    }
    cout << T::compute() << "\n";
    return 0;
}
#endif