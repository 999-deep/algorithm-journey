// ============================================================
// 第 086 集【必备】动态规划中得到具体决策方案的技巧  ·  Code01_LCS
// 题目：最长公共子序列其中一个结果
//   给定两个字符串 str1 和 str2，输出两个字符串的最长公共子序列；
//   如果最长公共子序列为空，则输出 -1。
// 题目链接：https://www.nowcoder.com/practice/4727c06b9ee9446cab2e859b4bb86bb8
// 原文件  ：src/class086/Code01_LCS.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LCS.cpp -o Code01
// ============================================================
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
#include <bits/stdc++.h>
using namespace std;

// 讲解067 - 题目3，最长公共子序列长度
struct Code01_LCS {

    static const int MAXN = 5001;

    inline static int dp[MAXN][MAXN];

    inline static char ans[MAXN];

    inline static string s1;

    inline static string s2;

    inline static int n, m, k;

    // 填好dp表
    // 注意：原 Java 里 dp 既是二维数组又是方法名，C++ 不允许数据成员和成员函数同名，
    // 所以这里的填表方法改名为 dpTable()，数组 dp 保持原名。
    static void dpTable() {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
    }

    // 顺着 dp 表往回决策，把答案填进 ans[0..k-1]
    static void lcs() {
        dpTable();
        k = dp[n][m];
        if (k > 0) {
            for (int len = k, i = n, j = m; len > 0;) {
                if (s1[i - 1] == s2[j - 1]) {
                    ans[--len] = s1[i - 1];
                    i--;
                    j--;
                } else {
                    if (dp[i - 1][j] >= dp[i][j - 1]) {
                        i--;
                    } else {
                        j--;
                    }
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 Java 用 BufferedReader.readLine()，两行各一个串（串内不含空白）
    if (!getline(cin, Code01_LCS::s1)) {
        return 0;
    }
    getline(cin, Code01_LCS::s2);
    // Java 的 readLine 会吃掉 "\r\n" 里的 '\r'，这里补上同样的处理
    while (!Code01_LCS::s1.empty() && Code01_LCS::s1.back() == '\r') {
        Code01_LCS::s1.pop_back();
    }
    while (!Code01_LCS::s2.empty() && Code01_LCS::s2.back() == '\r') {
        Code01_LCS::s2.pop_back();
    }
    Code01_LCS::n = (int) Code01_LCS::s1.size();
    Code01_LCS::m = (int) Code01_LCS::s2.size();
    Code01_LCS::lcs();
    if (Code01_LCS::k == 0) {
        cout << -1 << '\n';
    } else {
        cout.write(Code01_LCS::ans, Code01_LCS::k);
        cout << '\n';
    }
    return 0;
}
#endif