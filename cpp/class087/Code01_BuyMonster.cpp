// ============================================================
// 第 087 集【必备】动态规划中根据数据量猜解法的技巧  ·  Code01_BuyMonster
// 题目：贿赂怪兽
//   开始时你的能力是 0，你的目标是从 0 号怪兽开始通过所有的 n 只怪兽
//   当前能力 < i 号怪兽的能力，则必须付出 b[i] 的钱贿赂它，a[i] 直接累加到能力上
//   当前能力 >= i 号怪兽的能力，可以直接通过，也可以依然选择贿赂它
//   返回通过所有怪兽，需要花的最小钱数
// 题目链接：https://www.nowcoder.com/practice/736e12861f9746ab8ae064d4aae2d5a9
// 原文件  ：src/class087/Code01_BuyMonster.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BuyMonster.cpp -o Code01
// ============================================================
// 【提交格式】牛客 ACM 模式，提交时把类名 Code01_BuyMonster 改成 Main 即可。
// 【C++ 移植要点】
//   Java 里 dp 表第二维大小是 b 的累加和（或 a 的累加和），直接 new int[n+1][m+1]；
//   C++ 用 vector 动态开，避免大数组爆栈。哨兵值沿用 Integer.MIN_VALUE / MAX_VALUE。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 讲解本题的目的不仅仅是为了通过这个题，而是进行如下的思考:
// 假设 a[i] 数值的范围很大，但是 b[i] 数值的范围不大，该怎么做？
// 假设 a[i] 数值的范围不大，但是 b[i] 数值的范围很大，又该怎么做？
struct Code01_BuyMonster {

    static constexpr int NEG = INT_MIN;   // 对应 Integer.MIN_VALUE
    static constexpr int POS = INT_MAX;   // 对应 Integer.MAX_VALUE

    // 假设 a[i] 数值的范围很大，但是 b[i] 数值的范围不大
    // 时间复杂度 O(n * 所有怪兽的钱数累加和)
    static int compute1(int n, const vector<int>& a, const vector<int>& b) {
        int m = 0;
        for (int money : b) {
            m += money;
        }
        // dp[i][j] : 花的钱不能超过 j，通过前 i 个怪兽，最大能力是多少
        // 如果 dp[i][j] == INT_MIN
        // 表示花的钱不能超过 j，无论如何都无法通过前 i 个怪兽
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                dp[i][j] = NEG;
                if (dp[i - 1][j] >= a[i]) {
                    dp[i][j] = dp[i - 1][j];
                }
                if (j - b[i] >= 0 && dp[i - 1][j - b[i]] != NEG) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j - b[i]] + a[i]);
                }
            }
        }
        int ans = -1;
        for (int j = 0; j <= m; j++) {
            if (dp[n][j] != NEG) {
                ans = j;
                break;
            }
        }
        return ans;
    }

    // 就是方法 1 的空间压缩版本
    static int compute2(int n, const vector<int>& a, const vector<int>& b) {
        int m = 0;
        for (int money : b) {
            m += money;
        }
        vector<int> dp(m + 1, 0);
        for (int i = 1, cur; i <= n; i++) {
            for (int j = m; j >= 0; j--) {
                cur = NEG;
                if (dp[j] >= a[i]) {
                    cur = dp[j];
                }
                if (j - b[i] >= 0 && dp[j - b[i]] != NEG) {
                    cur = max(cur, dp[j - b[i]] + a[i]);
                }
                dp[j] = cur;
            }
        }
        int ans = -1;
        for (int j = 0; j <= m; j++) {
            if (dp[j] != NEG) {
                ans = j;
                break;
            }
        }
        return ans;
    }

    // 假设 a[i] 数值的范围不大，但是 b[i] 数值的范围很大
    // 时间复杂度 O(n * 所有怪兽的能力累加和)
    static int compute3(int n, const vector<int>& a, const vector<int>& b) {
        int m = 0;
        for (int ability : a) {
            m += ability;
        }
        // dp[i][j] : 能力正好是 j，并且确保能通过前 i 个怪兽，需要至少花多少钱
        // 如果 dp[i][j] == INT_MAX
        // 表示能力正好是 j，无论如何都无法通过前 i 个怪兽
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int j = 1; j <= m; j++) {
            dp[0][j] = POS;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                dp[i][j] = POS;
                if (j >= a[i] && dp[i - 1][j] != POS) {
                    dp[i][j] = dp[i - 1][j];
                }
                if (j - a[i] >= 0 && dp[i - 1][j - a[i]] != POS) {
                    dp[i][j] = min(dp[i][j], dp[i - 1][j - a[i]] + b[i]);
                }
            }
        }
        int ans = POS;
        for (int j = 0; j <= m; j++) {
            ans = min(ans, dp[n][j]);
        }
        return ans == POS ? -1 : ans;
    }

    // 就是方法 3 的空间压缩版本
    static int compute4(int n, const vector<int>& a, const vector<int>& b) {
        int m = 0;
        for (int ability : a) {
            m += ability;
        }
        vector<int> dp(m + 1, 0);
        for (int j = 1; j <= m; j++) {
            dp[j] = POS;
        }
        for (int i = 1, cur; i <= n; i++) {
            for (int j = m; j >= 0; j--) {
                cur = POS;
                if (j >= a[i] && dp[j] != POS) {
                    cur = dp[j];
                }
                if (j - a[i] >= 0 && dp[j - a[i]] != POS) {
                    cur = min(cur, dp[j - a[i]] + b[i]);
                }
                dp[j] = cur;
            }
        }
        int ans = POS;
        for (int j = 0; j <= m; j++) {
            ans = min(ans, dp[j]);
        }
        return ans == POS ? -1 : ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的输入输出处理：一直读到 EOF，多组数据
    // 这是输入输出处理效率很高的写法
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    while (cin >> n) {
        vector<int> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; i++) {
            cin >> a[i] >> b[i];
        }
        cout << Code01_BuyMonster::compute1(n, a, b) << "\n";
    }
    return 0;
}
#endif