// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code02_BestDeploy2
// 题目：最好的部署（Codeforces 358D）
//   n 台机器按 1~n 从左到右排成一排，每次部署一台，顺序自定，每台恰好一次。
//   a[i]/b[i]/c[i]：部署 i 号机器时，相邻机器已部署 0/1/2 台对应的收益。
//   1 号和 n 号机器最多只有 1 台相邻机器。求最大总收益。
// 题目链接：https://codeforces.com/problemset/problem/358/D
// 原文件  ：src/class128/Code02_BestDeploy2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_BestDeploy2.cpp -o Code02_BestDeploy2
// 说明    ：ACM 模式；原 java 注释——提交时请把类名改成 "Main"
//           原 java 自带 FastReader，这里保留同名结构，用 fread 实现。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_BestDeploy2 {

    static const int MAXN = 3001;
    inline static int n;

    inline static int a[MAXN];
    inline static int b[MAXN];
    inline static int c[MAXN];

    // 课上讲的时间复杂度O(n)的方法，逻辑没有任何修改
    static int compute() {
        // dp[i][0] : i 的前一台没部署时，部署 i...n 的最大收益
        // dp[i][1] : i 的前一台已部署时，部署 i...n 的最大收益
        vector<vector<int>> dp(n + 1, vector<int>(2, 0));
        dp[n][0] = a[n];
        dp[n][1] = b[n];
        for (int i = n - 1; i >= 1; i--) {
            dp[i][0] = max(a[i] + dp[i + 1][1], b[i] + dp[i + 1][0]);
            dp[i][1] = max(b[i] + dp[i + 1][1], c[i] + dp[i + 1][0]);
        }
        return dp[1][0];
    }

    // 读写工具类（对应原 java 的 FastReader，接口一致）
    struct FastReader {

        static const int BUFSZ = 1 << 16;
        unsigned char buffer[BUFSZ];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int)fread(buffer, 1, BUFSZ, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return buffer[ptr++];
        }

        int nextInt() {
            int ch;
            do {
                ch = readByte();
            } while (ch <= ' ' && ch != -1);
            bool neg = false;
            if (ch == '-') {
                neg = true;
                ch = readByte();
            }
            int val = 0;
            while (ch > ' ' && ch != -1) {
                val = val * 10 + (ch - '0');
                ch = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    Code02_BestDeploy2::FastReader in;
    Code02_BestDeploy2::n = in.nextInt();
    for (int i = 1; i <= Code02_BestDeploy2::n; i++) {
        Code02_BestDeploy2::a[i] = in.nextInt();
    }
    for (int i = 1; i <= Code02_BestDeploy2::n; i++) {
        Code02_BestDeploy2::b[i] = in.nextInt();
    }
    for (int i = 1; i <= Code02_BestDeploy2::n; i++) {
        Code02_BestDeploy2::c[i] = in.nextInt();
    }
    printf("%d\n", Code02_BestDeploy2::compute());
    return 0;
}
#endif