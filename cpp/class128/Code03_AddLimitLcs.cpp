// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code03_AddLimitLcs
// 题目：增加限制的最长公共子序列问题
//   给定两个只含小写字母的字符串 s1(n) 和 s2(m)，返回 LCS 长度。
//   限制：1 <= n <= 10^6，1 <= m <= 10^3——n 很大、m 很小，
//   经典的 O(n*m) 表存不下，必须换状态设计。
// 题目链接：无（状态设计优化的经典题，对数器验证）
// 原文件  ：src/class128/Code03_AddLimitLcs.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AddLimitLcs.cpp -o Code03_AddLimitLcs
// 说明    ：两个版本：lcs1 经典 O(n*m)（讲解 067 题 3 方法 4）；
//           lcs2 利用「s1 很长、s2 很短」做状态设计，O(26*n + m^2)。
//           main 是原 java 自带的对数器 + 性能测试。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_AddLimitLcs {

    // 为了测试：原 java 的随机对数器
    static string randomString(int n) {
        string ans(n, 'a');
        for (int i = 0; i < n; i++) {
            ans[i] = (char)((int)(rng() % 26) + 'a');
        }
        return ans;
    }

    inline static mt19937 rng{20241211u};

    // 经典动态规划的版本
    // 来自讲解067，题目3，最经典的方法4
    // 不利用任何限制，时间复杂度O(n*m)
    static int lcs1(const string& str1, const string& str2) {
        int n1 = (int)str1.size();
        int m1 = (int)str2.size();
        vector<vector<int>> dp(n1 + 1, vector<int>(m1 + 1, 0));
        for (int i = 1; i <= n1; i++) {
            for (int j = 1; j <= m1; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        return dp[n1][m1];
    }

    // 利用限制条件做优化的版本
    // 时间复杂度O(26*n + m^2)

    static const int MAXN = 1000005;

    static const int MAXM = 1005;

    inline static vector<char> s1;

    inline static vector<char> s2;

    inline static int n, m;

    // right[c] : 从当前扫到的位置往左，字符 c 最近一次出现的位置（1-based）
    inline static int right[26];

    // next[i][c] : s1 中位置 > i 的第一个字符 c 的位置，没有就是 NA
    inline static int next[MAXN][26];

    inline static int dp[MAXM][MAXM];

    static const int NA = INT_MAX;

    static int lcs2(const string& str1, const string& str2) {
        s1.assign(str1.begin(), str1.end());
        s2.assign(str2.begin(), str2.end());
        n = (int)s1.size();
        m = (int)s2.size();
        build();
        int ans = 0;
        // 从大到小试：s2 的整个前缀串能否凑出长度 j 的公共子序列
        for (int j = m; j >= 1; j--) {
            if (f(m, j) != NA) {
                ans = j;
                break;
            }
        }
        return ans;
    }

    static void build() {
        for (int j = 0; j < 26; j++) {
            right[j] = NA;
        }
        // 从右往左扫，next[i][*] 记录的是「i 之后」的第一个出现位置
        for (int i = n; i >= 0; i--) {
            for (int j = 0; j < 26; j++) {
                next[i][j] = right[j];
            }
            if (i > 0) {
                // s1的i长度，对应的字符是s1[i-1]
                right[s1[i - 1] - 'a'] = i;
            }
        }
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= m; j++) {
                dp[i][j] = -1;
            }
        }
    }

    // 长度为i的s2前缀串，想和s1字符串形成长度为j的公共子序列
    // 返回至少需要多长的s1前缀串才能做到
    // 如果怎么都做不到，返回NA
    static int f(int i, int j) {
        if (i < j) {
            return NA;
        }
        if (j == 0) {
            return 0;
        }
        if (dp[i][j] != -1) {
            return dp[i][j];
        }
        // s2前缀串长度为i，最后字符s2[i-1]
        int cha = s2[i - 1] - 'a';
        // 不用 s2[i-1]
        int ans = f(i - 1, j);
        // 用 s2[i-1]：先凑出长度 j-1，再在 s1 里找它后面第一个 cha
        int pre = f(i - 1, j - 1);
        if (pre != NA) {
            ans = min(ans, next[pre][cha]);
        }
        dp[i][j] = ans;
        return ans;
    }

    // 为了测试：原 java main 的功能测试 + 性能测试
    static void main_test() {
        int nn = 100;
        int mm = 100;
        int testTime = 10000;
        cout << "功能测试开始\n";
        for (int i = 0; i < testTime; i++) {
            int size1 = (int)(rng() % (unsigned)nn) + 1;
            int size2 = (int)(rng() % (unsigned)mm) + 1;
            string str1 = randomString(size1);
            string str2 = randomString(size2);
            int ans1 = lcs1(str1, str2);
            int ans2 = lcs2(str1, str2);
            if (ans1 != ans2) {
                cout << "出错了!\n";
            }
        }
        cout << "功能测试结束\n";
        cout << "\n";

        cout << "性能测试开始\n";
        nn = 1000000;
        mm = 1000;
        cout << "n = " << nn << "\n";
        cout << "m = " << mm << "\n";
        string str1 = randomString(nn);
        string str2 = randomString(mm);
        // 原 java 这里也调用了 lcs1，但 n*m 的 int 表要 4GB，机器上根本分配不出来；
        // 所以 C++ 版只对 lcs2 计时（lcs1 的复杂度在 md 里说明）。
        auto start = chrono::steady_clock::now();
        lcs2(str1, str2);
        auto end = chrono::steady_clock::now();
        cout << "lcs2方法运行时间 : "
             << chrono::duration_cast<chrono::milliseconds>(end - start).count()
             << " 毫秒\n";
        cout << "性能测试结束\n";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code03_AddLimitLcs::main_test();
    return 0;
}
#endif