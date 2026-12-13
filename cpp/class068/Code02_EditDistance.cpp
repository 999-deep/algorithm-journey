// ============================================================
// 第 068 集【必备】见识更多二维动态规划题目  ·  Code02_EditDistance
// 题目：编辑距离（LeetCode 72）
//   把 word1 变成 word2，插入 / 删除 / 替换一个字符的代价分别是 a / b / c，
//   求最小总代价。LeetCode 原题里 a = b = c = 1。
// 题目链接：https://leetcode.cn/problems/edit-distance/
// 原文件  ：src/class068/Code02_EditDistance.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_EditDistance.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           原 java 的 minDistance 是实例方法，这里写成 static，语义不变。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 编辑距离
// 给你两个单词 word1 和 word2
// 请返回将 word1 转换成 word2 所使用的最少代价
// 你可以对一个单词进行如下三种操作：
// 插入一个字符，代价a
// 删除一个字符，代价b
// 替换一个字符，代价c
// 测试链接 : https://leetcode.cn/problems/edit-distance/
struct Code02_EditDistance {

    // 已经展示太多次从递归到动态规划了
    // 直接写动态规划吧
    static int minDistance(const string& word1, const string& word2) {
        return editDistance2(word1, word2, 1, 1, 1);
    }

    // 原初尝试版
    // a : str1中插入1个字符的代价
    // b : str1中删除1个字符的代价
    // c : str1中改变1个字符的代价
    // 返回从str1转化成str2的最低代价
    static int editDistance1(const string& str1, const string& str2, int a, int b, int c) {
        const string& s1 = str1;
        const string& s2 = str2;
        int n = (int)s1.size();
        int m = (int)s2.size();
        // dp[i][j] :
        // s1[前缀长度为i]想变成s2[前缀长度为j]，至少付出多少代价
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) {
            dp[i][0] = i * b;
        }
        for (int j = 1; j <= m; j++) {
            dp[0][j] = j * a;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                int p1 = INT_MAX;
                if (s1[i - 1] == s2[j - 1]) {
                    p1 = dp[i - 1][j - 1];
                }
                int p2 = INT_MAX;
                if (s1[i - 1] != s2[j - 1]) {
                    p2 = dp[i - 1][j - 1] + c;
                }
                int p3 = dp[i][j - 1] + a;
                int p4 = dp[i - 1][j] + b;
                dp[i][j] = min(min(p1, p2), min(p3, p4));
            }
        }
        return dp[n][m];
    }

    // 枚举小优化版
    // a : str1中插入1个字符的代价
    // b : str1中删除1个字符的代价
    // c : str1中改变1个字符的代价
    // 返回从str1转化成str2的最低代价
    static int editDistance2(const string& str1, const string& str2, int a, int b, int c) {
        const string& s1 = str1;
        const string& s2 = str2;
        int n = (int)s1.size();
        int m = (int)s2.size();
        // dp[i][j] :
        // s1[前缀长度为i]想变成s2[前缀长度为j]，至少付出多少代价
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++) {
            dp[i][0] = i * b;
        }
        for (int j = 1; j <= m; j++) {
            dp[0][j] = j * a;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    // 字符相同，这一对不产生任何代价，只可能是"都保留"
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = min(min(dp[i - 1][j] + b, dp[i][j - 1] + a), dp[i - 1][j - 1] + c);
                }
            }
        }
        return dp[n][m];
    }

    // 空间压缩
    static int editDistance3(const string& str1, const string& str2, int a, int b, int c) {
        const string& s1 = str1;
        const string& s2 = str2;
        int n = (int)s1.size();
        int m = (int)s2.size();
        vector<int> dp(m + 1, 0);
        for (int j = 1; j <= m; j++) {
            dp[j] = j * a;
        }
        for (int i = 1, leftUp, backUp; i <= n; i++) {
            leftUp = (i - 1) * b;
            dp[0] = i * b;
            for (int j = 1; j <= m; j++) {
                backUp = dp[j];
                if (s1[i - 1] == s2[j - 1]) {
                    dp[j] = leftUp;
                } else {
                    dp[j] = min(min(dp[j] + b, dp[j - 1] + a), leftUp + c);
                }
                leftUp = backUp;
            }
        }
        return dp[m];
    }

};

#ifndef NO_MAIN
// 本地自测：读两个单词，输出 a=b=c=1 时的编辑距离
int main() {
    string w1, w2;
    if (!(cin >> w1 >> w2)) return 0;
    cout << Code02_EditDistance::minDistance(w1, w2) << '\n';
    return 0;
}
#endif