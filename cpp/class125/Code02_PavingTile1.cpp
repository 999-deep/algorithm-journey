// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code02_PavingTile1
// 题目：贴瓷砖的方法数(轮廓线dp)
//   给定 n 行 m 列的空白区域，用无限多的 1*2 瓷砖严丝合缝铺满，
//   返回铺满的方法数；多组输入，以 "0 0" 结束。1 <= n, m <= 11
// 题目链接：http://poj.org/problem?id=2411
// 原文件  ：src/class125/Code02_PavingTile1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PavingTile1.cpp -o Code02_PavingTile1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_PavingTile1 {

    static const int MAXN = 11;

    inline static long long dp[MAXN][MAXN][1 << MAXN];

    inline static int n, m, maxs;

    static long long compute() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int s = 0; s < maxs; s++) {
                    dp[i][j][s] = -1;
                }
            }
        }
        return f(0, 0, 0);
    }

    // 当前来到i行j列
    // i-1行中，[j..m-1]列有没有作为竖砖的上点，状况用s[j..m-1]表示
    // i行中，[0..j-1]列有没有作为竖砖的上点，状况用s[0..j-1]表示
    // s表示轮廓线的状况
    // 返回后续有几种摆放的方法
    static long long f(int i, int j, int s) {
        if (i == n) {
            return 1;
        }
        if (j == m) {
            return f(i + 1, 0, s);
        }
        if (dp[i][j][s] != -1) {
            return dp[i][j][s];
        }
        long long ans = 0;
        if (get(s, j) == 1) {
            ans = f(i, j + 1, set(s, j, 0));
        } else { // 上方没有竖着摆砖
            if (i + 1 < n) { // 当前竖着摆砖
                ans = f(i, j + 1, set(s, j, 1));
            }
            if (j + 1 < m && get(s, j + 1) == 0) { // 当前横着摆砖
                ans += f(i, j + 2, s);
            }
        }
        dp[i][j][s] = ans;
        return ans;
    }

    static int get(int s, int j) {
        return (s >> j) & 1;
    }

    static int set(int s, int j, int v) {
        return v == 0 ? (s & (~(1 << j))) : (s | (1 << j));
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code02_PavingTile1;
    while (cin >> T::n >> T::m) {
        T::maxs = 1 << T::m;
        if (T::n != 0 || T::m != 0) {
            cout << T::compute() << "\n";
        }
    }
    return 0;
}
#endif