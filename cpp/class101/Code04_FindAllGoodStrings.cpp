// ============================================================
// 第 101 集【扩展】KMP算法相关题目  ·  Code04_FindAllGoodStrings
// 题目：找到所有好字符串（LeetCode 1392. Find All Good Strings）
//   给你两个长度为n的字符串s1和s2，以及一个字符串evil
//   好字符串的定义为 : 长度为n，字典序大于等于s1，字典序小于等于s2，且不包含evil字符串
//   返回好字符串的数量，答案对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/find-all-good-strings/
// 原文件  ：src/class101/Code04_FindAllGoodStrings.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FindAllGoodStrings.cpp -o Code04
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_FindAllGoodStrings {

    static const int MOD = 1000000007;

    static const int MAXN = 501;

    static const int MAXM = 51;

    inline static int dp[MAXN][MAXM][2];

    inline static int next[MAXM];

    static void clear(int n, int m) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                dp[i][j][0] = -1;
                dp[i][j][1] = -1;
            }
        }
    }

    static int findGoodStrings(int n, const string &str1, const string &str2, const string &evil) {
        const char *s1 = str1.c_str();
        const char *s2 = str2.c_str();
        const char *e = evil.c_str();
        int m = (int) evil.size();
        nextArray(e, m);
        clear(n, m);
        // <=s2的好字符串数量
        int ans = f(s2, e, n, m, 0, 0, 0);
        clear(n, m);
        // 减去<=s1的好字符串数量
        ans = (ans - f(s1, e, n, m, 0, 0, 0) + MOD) % MOD;
        if (kmp(s1, e, n, m) == -1) {
            ans = (ans + 1) % MOD;
        }
        return ans;
    }

    static int kmp(const char *s, const char *e, int n, int m) {
        int x = 0, y = 0;
        while (x < n && y < m) {
            if (s[x] == e[y]) {
                x++;
                y++;
            } else if (y == 0) {
                x++;
            } else {
                y = next[y];
            }
        }
        return y == m ? x - y : -1;
    }

    static void nextArray(const char *e, int m) {
        next[0] = -1;
        next[1] = 0;
        int i = 2, cn = 0;
        while (i < m) {
            if (e[i - 1] == e[cn]) {
                next[i++] = ++cn;
            } else if (cn > 0) {
                cn = next[cn];
            } else {
                next[i++] = 0;
            }
        }
    }

    // 时间复杂度O(n * m * 2 * 26)
    // s、e、n、m都是固定参数
    // 0...i-1已经做了决策，已经匹配了e[0...j-1]这个部分
    // 当前来到s[i]时，最先该考察的匹配位置是e[j]
    // 之前的决策如果已经比s小了，free == 1
    // 之前的决策如果和s[0..i-1]一样，free == 0
    // 返回后续的所有决策中，不含有e字符串且<=s的决策有多少个，同时长度需要为n
    // 核心 : 利用e字符串的next数组加速匹配
    static int f(const char *s, const char *e, int n, int m, int i, int j, int free) {
        if (j == m) {
            // 一旦配出了e的整体
            // 说明之前的决策已经违规
            // 后续有效决策数量0
            return 0;
        }
        // 能跑如下代码
        // 之前的决策不含有整个e字符串
        if (i == n) {
            // 说明所有决策已经做完了
            // 并且不含有e字符串
            // 同时决策的每一步都保证了不会比s大
            // 返回1种有效决策(之前做的所有决定)
            return 1;
        }
        if (dp[i][j][free] != -1) {
            return dp[i][j][free];
        }
        char cur = s[i];
        int ans = 0;
        if (free == 0) {
            // 之前的决策和s的状况一样
            // 当前尝试比cur小的字符
            for (char pick = 'a'; pick < cur; pick++) {
                ans = (ans + f(s, e, n, m, i + 1, jump(pick, e, j) + 1, 1)) % MOD;
            }
            // 当前尝试等于cur的字符
            ans = (ans + f(s, e, n, m, i + 1, jump(cur, e, j) + 1, 0)) % MOD;
        } else {
            // 之前的决策已经确定小于s了
            // 当前a~z随便尝试
            for (char pick = 'a'; pick <= 'z'; pick++) {
                ans = (ans + f(s, e, n, m, i + 1, jump(pick, e, j) + 1, 1)) % MOD;
            }
        }
        dp[i][j][free] = ans;
        return ans;
    }

    // 当前字符是pick，一开始匹配e[j]
    // 根据next数组加速匹配，返回匹配出来的位置
    // 如果匹配不出来返回-1
    // 单次调用的时间复杂度O(1)
    static int jump(char pick, const char *e, int j) {
        while (j >= 0 && pick != e[j]) {
            j = next[j];
        }
        return j;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Code04_FindAllGoodStrings;
    // LeetCode 示例 1：n=2, s1="aa", s2="da", evil="b" -> 51
    cout << S::findGoodStrings(2, "aa", "da", "b") << "\n";
    // LeetCode 示例 2：n=8, s1="leetcode", s2="leetgoes", evil="leet" -> 0
    cout << S::findGoodStrings(8, "leetcode", "leetgoes", "leet") << "\n";
    return 0;
}
#endif