// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code03_AdjacentDifferent1
// 题目：相邻不同色的染色方法数(轮廓线dp)
//   n 行 m 列，k 种颜色(0~k-1)，相邻(上下左右)格子颜色不能相同；
//   第 0 行与第 n-1 行颜色已给定且保证有效，只能给 1~n-2 行染色，
//   返回染色方法数，对 376544743 取模。
//   2 <= k <= 4；k = 2 时 1 <= n <= 1e7，1 <= m <= 1e5；
//   3 <= k <= 4 时 1 <= n <= 100，1 <= m <= 8
// 题目链接：https://www.luogu.com.cn/problem/P2435
// 原文件  ：src/class125/Code03_AdjacentDifferent1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AdjacentDifferent1.cpp -o Code03_AdjacentDifferent1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"。
//           空间会不达标，在线测试无法全部通过，但逻辑正确；
//           原作者运行了所有可能的情况，结果是正确的。
//           这里 4 个 bit 装两个格子的颜色(每格 2 bit)，
//           所以 maxs = 1 << (m << 1)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_AdjacentDifferent1 {

    static const int LIMIT1 = 100001;

    static const int LIMIT2 = 101;

    static const int LIMIT3 = 8;

    static const int MOD = 376544743;

    inline static int start[LIMIT1];

    inline static int end[LIMIT1];

    // 原 java 是 int[101][8][1 << 16]，约 211MB；
    // 这里用 new 在堆上申请同样的规模，避免 211MB 静态段拖慢链接。
    inline static int*** dp;

    inline static int startStatus, endStatus;

    inline static int n, m, k, maxs;

    static void initDp() {
        if (dp != nullptr) {
            return;
        }
        dp = new int**[LIMIT2];
        for (int i = 0; i < LIMIT2; i++) {
            dp[i] = new int*[LIMIT3];
            for (int j = 0; j < LIMIT3; j++) {
                dp[i][j] = new int[1 << (LIMIT3 << 1)]();
            }
        }
    }

    static void releaseDp() {
        if (dp == nullptr) {
            return;
        }
        for (int i = 0; i < LIMIT2; i++) {
            for (int j = 0; j < LIMIT3; j++) {
                delete[] dp[i][j];
            }
            delete[] dp[i];
        }
        delete[] dp;
        dp = nullptr;
    }

    // k == 2 时的结论：两色交替，每行完全由上一条行决定，
    // 所以只看首末行：n 偶数必须每列都不同，n 奇数必须每列都相同。
    static int special() {
        if ((n & 1) == 0) {
            for (int i = 0; i < m; i++) {
                if (start[i] == end[i]) {
                    return 0;
                }
            }
        } else {
            for (int i = 0; i < m; i++) {
                if (start[i] != end[i]) {
                    return 0;
                }
            }
        }
        return 1;
    }

    static int compute() {
        initDp();
        startStatus = endStatus = 0;
        for (int j = 0; j < m; j++) {
            startStatus = set(startStatus, j, start[j]);
            endStatus = set(endStatus, j, end[j]);
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int s = 0; s < maxs; s++) {
                    dp[i][j][s] = -1;
                }
            }
        }
        return f(1, 0, startStatus);
    }

    // 当前来到i行j列
    // i-1行中，[j..m-1]列的颜色状况，用s[j..m-1]号格子表示
    // i行中，[0..j-1]列的颜色状况，用s[0..j-1]号格子表示
    // s表示轮廓线的状况
    // 返回有几种染色方法
    static int f(int i, int j, int s) {
        if (i == n - 1) {
            return different(s, endStatus) ? 1 : 0;
        }
        if (j == m) {
            return f(i + 1, 0, s);
        }
        if (dp[i][j][s] != -1) {
            return dp[i][j][s];
        }
        int ans = 0;
        for (int color = 0; color < k; color++) {
            if ((j == 0 || get(s, j - 1) != color) && get(s, j) != color) {
                ans = (ans + f(i, j + 1, set(s, j, color))) % MOD;
            }
        }
        dp[i][j][s] = ans;
        return ans;
    }

    // 颜色状况a和颜色状况b，是否每一格都不同
    static bool different(int a, int b) {
        for (int j = 0; j < m; j++) {
            if (get(a, j) == get(b, j)) {
                return false;
            }
        }
        return true;
    }

    // 在颜色状况s里，取出j号格的颜色
    static int get(int s, int j) {
        return (s >> (j << 1)) & 3;
    }

    // 颜色状况s中，把j号格的颜色设置成v，然后把新的s返回
    static int set(int s, int j, int v) {
        return (s & (~(3 << (j << 1)))) | (v << (j << 1));
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code03_AdjacentDifferent1;
    cin >> T::n >> T::m >> T::k;
    for (int i = 0; i < T::m; i++) {
        cin >> T::start[i];
    }
    for (int i = 0; i < T::m; i++) {
        cin >> T::end[i];
    }
    if (T::k == 2) {
        cout << T::special() << "\n";
    } else {
        // maxs 只在 k >= 3 时有用；k = 2 时 m 可以到 1e5，
        // 原 java 的 1 << (m << 1) 在 C++ 里是移位溢出(未定义行为)，这里挪进分支里。
        T::maxs = 1 << (T::m << 1);
        cout << T::compute() << "\n";
    }
    T::releaseDp();
    return 0;
}
#endif