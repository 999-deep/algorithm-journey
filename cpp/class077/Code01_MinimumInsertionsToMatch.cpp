// ============================================================
// 第 077 集【必备】区间dp-下  ·  Code01_MinimumInsertionsToMatch
// 题目：完成配对需要的最少字符数量
//   给定一个由 '[' ']' '(' ')' 组成的字符串，问最少插入多少个括号
//   就能使这个字符串的所有括号正确配对（例如 "([[])" 插入一个 ']' 即可）。
// 题目链接：https://www.nowcoder.com/practice/e391767d80d942d29e6095a935a5b96b
// 原文件  ：src/class077/Code01_MinimumInsertionsToMatch.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimumInsertionsToMatch.cpp -o Code01
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 完成配对需要的最少字符数量
// 给定一个由'['、']'、'('，')'组成的字符串
// 请问最少插入多少个括号就能使这个字符串的所有括号正确配对
// 例如当前串是 "([[])"，那么插入一个']'即可满足
// 输出最少需要插入多少个字符
// 测试链接 : https://www.nowcoder.com/practice/e391767d80d942d29e6095a935a5b96b
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code01_MinimumInsertionsToMatch {

    // 时间复杂度O(n^3)
    static int compute(const string& str) {
        int n = (int)str.size();
        if (n == 0) {
            // 原 Java 在空串时 f(0, -1) 会越界；题目保证串非空，这里补一行保护
            return 0;
        }
        // 原 Java 用 int[][] dp 且全部填 -1，表示没算过
        vector<vector<int>> dp(n, vector<int>(n, -1));
        return f(str, 0, n - 1, dp);
    }

    // 让s[l...r]配对至少需要几个字符
    static int f(const string& s, int l, int r, vector<vector<int>>& dp) {
        if (l == r) {
            return 1;
        }
        if (l == r - 1) {
            if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')) {
                return 0;
            }
            return 2;
        }
        // l...r字符数量 >= 3
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        // 可能性1 : [l]、[r]本来就是配对的
        int p1 = INT_MAX;
        if ((s[l] == '(' && s[r] == ')') || (s[l] == '[' && s[r] == ']')) {
            p1 = f(s, l + 1, r - 1, dp);
        }
        // 可能性2 : 基于每个可能的划分点，做左右划分
        int p2 = INT_MAX;
        for (int m = l; m < r; m++) {
            p2 = min(p2, f(s, l, m, dp) + f(s, m + 1, r, dp));
        }
        int ans = min(p1, p2);
        dp[l][r] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 用 BufferedReader 读一行字符串
    string str;
    if (!getline(cin, str)) {
        return 0;
    }
    // Windows 下 getline 可能带回车，去掉尾部 '\r'
    while (!str.empty() && (str.back() == '\r' || str.back() == '\n')) {
        str.pop_back();
    }
    cout << Code01_MinimumInsertionsToMatch::compute(str) << '\n';
    return 0;
}
#endif