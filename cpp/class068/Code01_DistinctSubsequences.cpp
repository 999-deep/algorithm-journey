// ============================================================
// 第 068 集【必备】见识更多二维动态规划题目  ·  Code01_DistinctSubsequences
// 题目：不同的子序列（LeetCode 115）
//   给你两个字符串 s 和 t ，统计并返回在 s 的子序列中 t 出现的个数，
//   答案对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/distinct-subsequences/
// 原文件  ：src/class068/Code01_DistinctSubsequences.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DistinctSubsequences.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 不同的子序列
// 给你两个字符串s和t ，统计并返回在s的子序列中t出现的个数
// 答案对 1000000007 取模
// 测试链接 : https://leetcode.cn/problems/distinct-subsequences/
struct Code01_DistinctSubsequences {

    // 已经展示太多次从递归到动态规划了
    // 直接写动态规划吧
    //
    // 注意：原 java 的 1、2 两版没有取模（是讲解"先写对 DP 再加取模"的中间产物），
    // 保留原样。java 的 int 溢出是环回，C++ 有符号溢出是 UB，
    // 所以这里用 long long 累加再截断成 int，行为与 java 的环回一致，且不触发 UB。
    static int numDistinct1(const string& str, const string& target) {
        // char[] s = str.toCharArray();  C++ 的 string 可以直接下标
        const string& s = str;
        const string& t = target;
        int n = (int)s.size();
        int m = (int)t.size();
        // dp[i][j] :
        // s[前缀长度为i]的所有子序列中，有多少个子序列等于t[前缀长度为j]
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                dp[i][j] = dp[i - 1][j];
                if (s[i - 1] == t[j - 1]) {
                    dp[i][j] = (int)((long long)dp[i][j] + dp[i - 1][j - 1]);
                }
            }
        }
        return dp[n][m];
    }

    // 空间压缩
    static int numDistinct2(const string& str, const string& target) {
        const string& s = str;
        const string& t = target;
        int n = (int)s.size();
        int m = (int)t.size();
        vector<int> dp(m + 1, 0);
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            // 必须从后往前滚：dp[j] 依赖的是上一行的 dp[j-1]
            for (int j = m; j >= 1; j--) {
                if (s[i - 1] == t[j - 1]) {
                    dp[j] = (int)((long long)dp[j] + dp[j - 1]);
                }
            }
        }
        return dp[m];
    }

    // 本题说了要取模，所以增加取模的逻辑
    static int numDistinct3(const string& str, const string& target) {
        int mod = 1000000007;
        const string& s = str;
        const string& t = target;
        int n = (int)s.size();
        int m = (int)t.size();
        vector<int> dp(m + 1, 0);
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            for (int j = m; j >= 1; j--) {
                if (s[i - 1] == t[j - 1]) {
                    dp[j] = (int)(((long long)dp[j] + dp[j - 1]) % mod);
                }
            }
        }
        return dp[m];
    }

};

#ifndef NO_MAIN
// 本地自测：读 s t，输出 numDistinct3（取模版）
int main() {
    string s, t;
    if (!(cin >> s >> t)) return 0;
    cout << Code01_DistinctSubsequences::numDistinct3(s, t) << '\n';
    return 0;
}
#endif