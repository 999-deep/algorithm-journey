// ============================================================
// 第 125 集【扩展】轮廓线dp  ·  Code04_KingsFighting1
// 题目：摆放国王的方法数(轮廓线dp)
//   在 n*n 的区域内摆放 k 个国王，国王攻击临近 8 个方向，
//   任何两个国王都不能打架，返回摆放方法数。
//   1 <= n <= 9，1 <= k <= n*n
// 题目链接：https://www.luogu.com.cn/problem/P1896
// 原文件  ：src/class125/Code04_KingsFighting1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_KingsFighting1.cpp -o Code04_KingsFighting1
// 说明    ：原 java 注释——提交时请把类名改成 "Main"，有可能全部通过，
//           不过更推荐写出空间压缩的版本(见 Code04_KingsFighting2)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_KingsFighting1 {

    static const int MAXN = 9;

    static const int MAXK = 82;

    inline static long long dp[MAXN][MAXN][1 << MAXN][2][MAXK];

    inline static int n, kings, maxs;

    static long long compute() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                for (int s = 0; s < maxs; s++) {
                    for (int leftup = 0; leftup <= 1; leftup++) {
                        for (int k = 0; k <= kings; k++) {
                            dp[i][j][s][leftup][k] = -1;
                        }
                    }
                }
            }
        }
        return f(0, 0, 0, 0, kings);
    }

    // 当前来到i行j列
    // i-1行中，[j..m-1]列有没有摆放国王，用s[j..m-1]号格子表示
    // i行中，[0..j-1]列有没有摆放国王，用s[0..j-1]号格子表示
    // s表示轮廓线的状况
    // (i-1, j-1)位置，也就是左上角，有没有摆放国王，用leftup表示
    // 国王还剩下k个需要去摆放
    // 返回有多少种摆放方法
    static long long f(int i, int j, int s, int leftup, int k) {
        if (i == n) {
            return k == 0 ? 1 : 0;
        }
        if (j == n) {
            return f(i + 1, 0, s, 0, k);
        }
        if (dp[i][j][s][leftup][k] != -1) {
            return dp[i][j][s][leftup][k];
        }
        int left = j == 0 ? 0 : get(s, j - 1);
        int up = get(s, j);
        int rightup = get(s, j + 1);
        long long ans = f(i, j + 1, set(s, j, 0), up, k);
        if (k > 0 && left == 0 && leftup == 0 && up == 0 && rightup == 0) {
            ans += f(i, j + 1, set(s, j, 1), up, k - 1);
        }
        dp[i][j][s][leftup][k] = ans;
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
    using T = Code04_KingsFighting1;
    cin >> T::n >> T::kings;
    T::maxs = 1 << T::n;
    cout << T::compute() << "\n";
    return 0;
}
#endif