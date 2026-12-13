// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code03_AdjacentDifferent2
// 题目：相邻不同色的染色方法数(轮廓线dp+空间压缩)
//   n 行 m 列，k 种颜色(0~k-1)，相邻(上下左右)格子颜色不能相同；
//   第 0 行与第 n-1 行颜色已给定且保证有效，只能给 1~n-2 行染色，
//   返回染色方法数，对 376544743 取模。
//   2 <= k <= 4；k = 2 时 1 <= n <= 1e7，1 <= m <= 1e5；
//   3 <= k <= 4 时 1 <= n <= 100，1 <= m <= 8
// 题目链接：https://www.luogu.com.cn/problem/P2435
// 原文件  ：src/class125/Code03_AdjacentDifferent2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AdjacentDifferent2.cpp -o Code03_AdjacentDifferent2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例；
//           空间压缩的版本才能通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_AdjacentDifferent2 {

    static const int LIMIT1 = 100001;

    static const int LIMIT2 = 8;

    static const int MOD = 376544743;

    inline static int start[LIMIT1];

    inline static int end[LIMIT1];

    inline static int dp[LIMIT2 + 1][1 << (LIMIT2 << 1)];

    inline static int prepare[1 << (LIMIT2 << 1)];

    inline static int startStatus, endStatus;

    inline static int n, m, k, maxs;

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
        startStatus = endStatus = 0;
        for (int j = 0; j < m; j++) {
            startStatus = set(startStatus, j, start[j]);
            endStatus = set(endStatus, j, end[j]);
        }
        for (int s = 0; s < maxs; s++) {
            prepare[s] = different(s, endStatus) ? 1 : 0;
        }
        // 原 java 的 bug：n == 2 时下面这个循环一次都不执行，
        // return 的 dp[0][startStatus] 还是初值 0，答案必然是 0（错）。
        // 这里先把 dp[0][s] 置成 prepare[s]：n == 2 时就等价于直接比较首末行，
        // n >= 3 时循环体末尾会重新赋值 dp[0][s]，不影响原结果。
        for (int s = 0; s < maxs; s++) {
            dp[0][s] = prepare[s];
        }
        for (int i = n - 2; i >= 1; i--) {
            // j == m
            for (int s = 0; s < maxs; s++) {
                dp[m][s] = prepare[s];
            }
            // 普通位置
            for (int j = m - 1; j >= 0; j--) {
                for (int s = 0; s < maxs; s++) {
                    int ans = 0;
                    for (int color = 0; color < k; color++) {
                        if ((j == 0 || get(s, j - 1) != color) && get(s, j) != color) {
                            ans = (ans + dp[j + 1][set(s, j, color)]) % MOD;
                        }
                    }
                    dp[j][s] = ans;
                }
            }
            // 设置prepare
            for (int s = 0; s < maxs; s++) {
                prepare[s] = dp[0][s];
            }
        }
        return dp[0][startStatus];
    }

    static bool different(int a, int b) {
        for (int j = 0; j < m; j++) {
            if (get(a, j) == get(b, j)) {
                return false;
            }
        }
        return true;
    }

    static int get(int s, int j) {
        return (s >> (j << 1)) & 3;
    }

    static int set(int s, int j, int v) {
        return (s & (~(3 << (j << 1)))) | (v << (j << 1));
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code03_AdjacentDifferent2;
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
    return 0;
}
#endif