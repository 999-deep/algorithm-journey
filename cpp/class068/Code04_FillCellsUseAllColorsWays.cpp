// ============================================================
// 第 068 集【必备】见识更多二维动态规划题目  ·  Code04_FillCellsUseAllColorsWays
// 题目：有效涂色问题
//   n 个格子，每个格子涂 m 种颜色之一；涂满且 m 种颜色都用到算一种有效方法，
//   求有效方法数，对 1000000007 取模。1 <= n, m <= 5000。
// 题目链接：本题原 java 无外链（对数器验证），在线测试见 Code04_OnlineJudge.cpp
// 原文件  ：src/class068/Code04_FillCellsUseAllColorsWays.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FillCellsUseAllColorsWays.cpp -o Code04
// 说明    ：原 java 的 main 就是对数器（暴力 vs DP + 5000 规模性能测试），保留。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 有效涂色问题
// 给定n、m两个参数
// 一共有n个格子，每个格子可以涂上一种颜色，颜色在m种里选
// 当涂满n个格子，并且m种颜色都使用了，叫一种有效方法
// 求一共有多少种有效的涂色方法
// 1 <= n, m <= 5000
// 结果比较大请 % 1000000007 之后返回
// 对数器验证
struct Code04_FillCellsUseAllColorsWays {

    // 暴力方法
    // 为了验证
    static int ways1(int n, int m) {
        vector<int> path(n, 0);
        vector<bool> set(m + 1, false);
        return f(path, set, 0, n, m);
    }

    // 把所有填色的方法暴力枚举
    // 然后一个一个验证是否有效
    // 这是一个带路径的递归
    // 无法改成动态规划
    static int f(vector<int>& path, vector<bool>& set, int i, int n, int m) {
        if (i == n) {
            fill(set.begin(), set.end(), false);
            int colors = 0;
            for (int c : path) {
                if (!set[c]) {
                    set[c] = true;
                    colors++;
                }
            }
            return colors == m ? 1 : 0;
        } else {
            int ans = 0;
            for (int j = 1; j <= m; j++) {
                path[i] = j;
                ans += f(path, set, i + 1, n, m);
            }
            return ans;
        }
    }

    // 正式方法
    // 时间复杂度O(n * m)
    // 已经展示太多次从递归到动态规划了
    // 直接写动态规划吧
    // 也不做空间压缩了，因为千篇一律
    // 有兴趣的同学自己试试
    static const int MAXN = 5001;

    // 5001 x 5001 个 int ≈ 100MB，放静态区（BSS），不能放栈上
    inline static int dp[MAXN][MAXN];

    inline static int mod = 1000000007;

    static int ways2(int n, int m) {
        // dp[i][j]:
        // 一共有m种颜色
        // 前i个格子涂满j种颜色的方法数
        for (int i = 1; i <= n; i++) {
            dp[i][1] = m;
        }
        for (int i = 2; i <= n; i++) {
            for (int j = 2; j <= m; j++) {
                // 第 i 格用已经出现过的 j 种颜色之一：dp[i-1][j] * j
                dp[i][j] = (int)(((long long)dp[i - 1][j] * j) % mod);
                // 第 i 格用新颜色（剩下 m-j+1 种里选）：dp[i-1][j-1] * (m-j+1)
                dp[i][j] = (int)((((long long)dp[i - 1][j - 1] * (m - j + 1)) + dp[i][j]) % mod);
            }
        }
        return dp[n][m];
    }

};

#ifndef NO_MAIN
int main() {
    // 测试的数据量比较小
    // 那是因为数据量大了，暴力方法过不了
    // 但是这个数据量足够说明正式方法是正确的
    int N = 9;
    int M = 9;
    cout << "功能测试开始" << '\n';
    for (int n = 1; n <= N; n++) {
        for (int m = 1; m <= M; m++) {
            int ans1 = Code04_FillCellsUseAllColorsWays::ways1(n, m);
            int ans2 = Code04_FillCellsUseAllColorsWays::ways2(n, m);
            if (ans1 != ans2) {
                cout << "出错了!" << '\n';
            }
        }
    }
    cout << "功能测试结束" << '\n';

    cout << "性能测试开始" << '\n';
    int n = 5000;
    int m = 4877;
    cout << "n : " << n << '\n';
    cout << "m : " << m << '\n';
    auto start = chrono::steady_clock::now();
    int ans = Code04_FillCellsUseAllColorsWays::ways2(n, m);
    auto end = chrono::steady_clock::now();
    cout << "取模之后的结果 : " << ans << '\n';
    cout << "运行时间 : " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << " 毫秒" << '\n';
    cout << "性能测试结束" << '\n';
    return 0;
}
#endif