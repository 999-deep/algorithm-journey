// ============================================================
// 第 130 集【扩展】动态规划优化专题4-单调队列和单调栈优化 · Code02_CollectDown
// 题目：向下收集获得最大能量（洛谷 P3800 Power 收集）
//   有一个 n * m 的区域，行和列编号从 1 开始
//   每个能量点用 (i, j, v) 表示，i 行 j 列上有价值为 v 的能量点，共 k 个且位置互不相同
//   一开始可以在第 1 行的任意位置，然后每一步必须向下移动
//   当前在 (i, j)，下一步只能去 (i+1, j-t) ... (i+1, j+t) 中的某个格子
//   到达最后一行时收集停止，返回能收集到的最大能量价值
// 题目链接：https://www.luogu.com.cn/problem/P3800
// 原文件  ：src/class130/Code02_CollectDown.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CollectDown.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_CollectDown {

    static const int MAXN = 4001;
    static const int MAXM = 4001;

    // dp[i][j] : 走到 (i, j) 时能收集到的最大能量（含 (i, j) 自身的能量点）
    inline static int dp[MAXN][MAXM];
    inline static int queue[MAXM];
    inline static int l, r;

    inline static int n, m, k, t;

    static void build() {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                dp[i][j] = 0;
            }
        }
    }

    static int compute() {
        // 第 1 行的答案就是自身的能量点，不用转移；从第 2 行开始
        for (int i = 2; i <= n; i++) {
            l = r = 0;
            // 先把上一层 j = 1 ... t 放进窗口
            for (int j = 1; j <= t; j++) {
                add(i - 1, j);
            }
            for (int j = 1; j <= m; j++) {
                // 窗口右端跟着 j 走，最多到 j + t
                add(i - 1, j + t);
                // 窗口左端滑出 j - t - 1
                overdue(j - t - 1);
                dp[i][j] += dp[i - 1][queue[l]];
            }
        }
        int ans = INT_MIN;
        for (int j = 1; j <= m; j++) {
            ans = max(ans, dp[n][j]);
        }
        return ans;
    }

    // 把上一层的 j 列加入单调队列，队列里 dp 值从队头到队尾递减
    static void add(int i, int j) {
        if (j <= m) {
            while (l < r && dp[i][queue[r - 1]] <= dp[i][j]) {
                r--;
            }
            queue[r++] = j;
        }
    }

    static void overdue(int t) {
        if (l < r && queue[l] == t) {
            l++;
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 静态成员都在 struct 里，main 中要用限定名访问
    using T = Code02_CollectDown;
    cin >> T::n >> T::m >> T::k >> T::t;
    T::build();
    for (int i = 1, rr, c, v; i <= T::k; i++) {
        cin >> rr >> c >> v;
        // 同一个位置上只会有一个能量点（题目保证位置互不相同）
        T::dp[rr][c] = v;
    }
    cout << T::compute() << "\n";
    return 0;
}
#endif