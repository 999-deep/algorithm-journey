// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code02_PavingTile2
// 题目：贴瓷砖的方法数(轮廓线dp+空间压缩)
//   给定 n 行 m 列的空白区域，用无限多的 1*2 瓷砖严丝合缝铺满，
//   返回铺满的方法数；多组输入，以 "0 0" 结束。1 <= n, m <= 11
// 题目链接：http://poj.org/problem?id=2411
// 原文件  ：src/class125/Code02_PavingTile2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PavingTile2.cpp -o Code02_PavingTile2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例。
//           空间压缩版本：dp[j][s] 只保留当前行，prepare[s] 是下一行的入口。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_PavingTile2 {

    static const int MAXN = 11;

    inline static long long dp[MAXN + 1][1 << MAXN];

    inline static long long prepare[1 << MAXN];

    inline static int n, m, maxs;

    static long long compute() {
        for (int s = 0; s < maxs; s++) {
            prepare[s] = 1;
        }
        for (int i = n - 1; i >= 0; i--) {
            // j == m
            for (int s = 0; s < maxs; s++) {
                dp[m][s] = prepare[s];
            }
            // 普通位置
            for (int j = m - 1; j >= 0; j--) {
                for (int s = 0; s < maxs; s++) {
                    long long ans = 0;
                    if (get(s, j) == 1) {
                        ans = dp[j + 1][set(s, j, 0)];
                    } else {
                        if (i + 1 < n) {
                            ans = dp[j + 1][set(s, j, 1)];
                        }
                        if (j + 1 < m && get(s, j + 1) == 0) {
                            ans += dp[j + 2][s];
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
        return dp[0][0];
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
    using T = Code02_PavingTile2;
    while (cin >> T::n >> T::m) {
        T::maxs = 1 << T::m;
        if (T::n != 0 || T::m != 0) {
            cout << T::compute() << "\n";
        }
    }
    return 0;
}
#endif