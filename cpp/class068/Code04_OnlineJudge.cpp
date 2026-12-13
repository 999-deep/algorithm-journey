// ============================================================
// 第 068 集【必备】见识更多二维动态规划题目  ·  Code04_OnlineJudge
// 题目：有效涂色问题（ACM 提交用版本）
//   多组 n m，输出"n 个格子、m 种颜色全用上"的涂色方法数 % 1000000007。
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=7808
//           https://onlinejudge.u-aizu.ac.jp/problems/DPL_5_C
// 原文件  ：src/class068/Code04_OnlineJudge.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_OnlineJudge.cpp -o Code04OJ
// 说明    ：ACM 模式，原 java 注释说"提交时请把类名改成 Main"。
//           输入有多组，读到 EOF 为止，每组两个整数 n m。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 有效涂色问题
// 题目4的题意，找到了两个在线测试链接
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=7808
// 测试链接 : https://onlinejudge.u-aizu.ac.jp/problems/DPL_5_C
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
struct Code04_OnlineJudge {

    static const int MAXN = 1001;

    // 1001 x 1001 个 int ≈ 4MB
    inline static int dp[MAXN][MAXN];

    inline static int mod = 1000000007;

    static int compute(int n, int m) {
        for (int i = 1; i <= n; i++) {
            dp[i][1] = m;
        }
        for (int i = 2; i <= n; i++) {
            for (int j = 2; j <= m; j++) {
                dp[i][j] = (int)(((long long)dp[i - 1][j] * j) % mod);
                dp[i][j] = (int)((((long long)dp[i - 1][j - 1] * (m - j + 1)) + dp[i][j]) % mod);
            }
        }
        return dp[n][m];
    }

};

#ifndef NO_MAIN
// 提交时把 Code04_OnlineJudge 改成 Main
int main() {
    int n, m;
    // 对应原 java 的 while (in.nextToken() != EOF) { n; m; out.println(compute(n, m)); }
    while (scanf("%d %d", &n, &m) == 2) {
        printf("%d\n", Code04_OnlineJudge::compute(n, m));
    }
    return 0;
}
#endif