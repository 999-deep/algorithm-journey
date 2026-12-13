// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code04_KingsFighting2
// 题目：摆放国王的方法数(轮廓线dp+空间压缩)
//   在 n*n 的区域内摆放 k 个国王，国王攻击临近 8 个方向，
//   任何两个国王都不能打架，返回摆放方法数。
//   1 <= n <= 9，1 <= k <= n*n
// 题目链接：https://www.luogu.com.cn/problem/P1896
// 原文件  ：src/class125/Code04_KingsFighting2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_KingsFighting2.cpp -o Code04_KingsFighting2
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，可以通过所有用例；
//           空间压缩的版本一定稳定通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_KingsFighting2 {

    static const int MAXN = 9;

    static const int MAXK = 82;

    inline static long long dp[MAXN + 1][1 << MAXN][2][MAXK];

    inline static long long prepare[1 << MAXN][MAXK];

    inline static int n, kings, maxs;

    static long long compute() {
        for (int s = 0; s < maxs; s++) {
            for (int k = 0; k <= kings; k++) {
                prepare[s][k] = k == 0 ? 1 : 0;
            }
        }
        for (int i = n - 1; i >= 0; i--) {
            // j == n
            for (int s = 0; s < maxs; s++) {
                for (int k = 0; k <= kings; k++) {
                    dp[n][s][0][k] = prepare[s][k];
                    dp[n][s][1][k] = prepare[s][k];
                }
            }
            // 普通位置
            for (int j = n - 1; j >= 0; j--) {
                for (int s = 0; s < maxs; s++) {
                    for (int leftup = 0; leftup <= 1; leftup++) {
                        for (int k = 0; k <= kings; k++) {
                            int left = j == 0 ? 0 : get(s, j - 1);
                            int up = get(s, j);
                            int rightup = get(s, j + 1);
                            long long ans = dp[j + 1][set(s, j, 0)][up][k];
                            if (k > 0 && left == 0 && leftup == 0 && up == 0 && rightup == 0) {
                                ans += dp[j + 1][set(s, j, 1)][up][k - 1];
                            }
                            dp[j][s][leftup][k] = ans;
                        }
                    }
                }
            }
            // 设置prepare
            for (int s = 0; s < maxs; s++) {
                for (int k = 0; k <= kings; k++) {
                    prepare[s][k] = dp[0][s][0][k];
                }
            }
        }
        return dp[0][0][0][kings];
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
    using T = Code04_KingsFighting2;
    cin >> T::n >> T::kings;
    T::maxs = 1 << T::n;
    cout << T::compute() << "\n";
    return 0;
}
#endif