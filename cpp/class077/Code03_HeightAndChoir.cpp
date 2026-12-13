// ============================================================
// 第 077 集【必备】区间dp-下  ·  Code03_HeightAndChoir
// 题目：合唱队（洛谷 P3205）
//   n 个人按编号 1..n 依次进队，每个人只能站到队首或队尾，
//   且要满足最终身高序列的要求，求形成目标序列的方案数（模 19650827）。
// 题目链接：https://www.luogu.com.cn/problem/P3205
// 原文件  ：src/class077/Code03_HeightAndChoir.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_HeightAndChoir.cpp -o Code03
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 合唱队
// 具体描述情打开链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P3205
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的所有代码，并把主类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code03_HeightAndChoir {

    static const int MAXN = 1001;

    inline static int nums[MAXN];

    inline static int dp[MAXN][2];

    inline static int n;

    static const int MOD = 19650827;

    // 时间复杂度O(n^2)
    // 严格位置依赖的动态规划
    static int compute1() {
        // 人的编号范围 : 1...n
        // dp[l][r][0] : 形成l...r的状况的方法数，同时要求l位置的数字是最后出现的
        // dp[l][r][1] : 形成l...r的状况的方法数，同时要求r位置的数字是最后出现的
        vector<vector<array<int, 2>>> dp(n + 1, vector<array<int, 2>>(n + 1, array<int, 2>{0, 0}));
        for (int i = 1; i < n; i++) {
            if (nums[i] < nums[i + 1]) {
                dp[i][i + 1][0] = 1;
                dp[i][i + 1][1] = 1;
            }
        }
        for (int l = n - 2; l >= 1; l--) {
            for (int r = l + 2; r <= n; r++) {
                if (nums[l] < nums[l + 1]) {
                    dp[l][r][0] = (dp[l][r][0] + dp[l + 1][r][0]) % MOD;
                }
                if (nums[l] < nums[r]) {
                    dp[l][r][0] = (dp[l][r][0] + dp[l + 1][r][1]) % MOD;
                }
                if (nums[r] > nums[l]) {
                    dp[l][r][1] = (dp[l][r][1] + dp[l][r - 1][0]) % MOD;
                }
                if (nums[r] > nums[r - 1]) {
                    dp[l][r][1] = (dp[l][r][1] + dp[l][r - 1][1]) % MOD;
                }
            }
        }
        return (dp[1][n][0] + dp[1][n][1]) % MOD;
    }

    // 时间复杂度O(n^2)
    // 空间压缩
    static int compute2() {
        if (nums[n - 1] < nums[n]) {
            dp[n][0] = 1;
            dp[n][1] = 1;
        } else {
            // 原 Java 没有这个 else：dp 是 static 数组，多次调用（多组输入）时
            // dp[n] 会残留上一组的值。P3205 只有一组数据所以看不出来，
            // 但 tests.cpp 会反复调用，这里显式清零，行为与「单组数据」完全一致。
            dp[n][0] = 0;
            dp[n][1] = 0;
        }
        for (int l = n - 2; l >= 1; l--) {
            if (nums[l] < nums[l + 1]) {
                dp[l + 1][0] = 1;
                dp[l + 1][1] = 1;
            } else {
                dp[l + 1][0] = 0;
                dp[l + 1][1] = 0;
            }
            for (int r = l + 2; r <= n; r++) {
                int a = 0;
                int b = 0;
                if (nums[l] < nums[l + 1]) {
                    a = (a + dp[r][0]) % MOD;
                }
                if (nums[l] < nums[r]) {
                    a = (a + dp[r][1]) % MOD;
                }
                if (nums[r] > nums[l]) {
                    b = (b + dp[r - 1][0]) % MOD;
                }
                if (nums[r] > nums[r - 1]) {
                    b = (b + dp[r - 1][1]) % MOD;
                }
                dp[r][0] = a;
                dp[r][1] = b;
            }
        }
        return (dp[n][0] + dp[n][1]) % MOD;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 用 StreamTokenizer 循环读，直到 EOF
    while (cin >> Code03_HeightAndChoir::n) {
        int n = Code03_HeightAndChoir::n;
        for (int i = 1; i <= n; i++) {
            cin >> Code03_HeightAndChoir::nums[i];
        }
        if (n == 1) {
            cout << 1 << '\n';
        } else {
            cout << Code03_HeightAndChoir::compute2() << '\n';
        }
    }
    return 0;
}
#endif