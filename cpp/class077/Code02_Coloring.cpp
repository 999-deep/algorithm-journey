// ============================================================
// 第 077 集【必备】区间dp-下  ·  Code02_Coloring
// 题目：涂色 & 奇怪打印机
//   长度为 n 的木板初始没颜色，每次可以把一段连续区间涂成一种颜色，
//   后涂的覆盖先涂的，求涂成目标串的最少次数。
// 题目链接：https://www.luogu.com.cn/problem/P4170
//           https://leetcode.cn/problems/strange-printer/
// 原文件  ：src/class077/Code02_Coloring.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Coloring.cpp -o Code02
// 说明    ：ACM 模式（洛谷 P4170），提交时把 struct 名改成 Main；
//            LeetCode 版只需把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 涂色 & 奇怪打印机
// 假设你有一条长度为5的木板，初始时没有涂过任何颜色
// 你希望把它的5个单位长度分别涂上红、绿、蓝、绿、红
// 用一个长度为5的字符串表示这个目标：RGBGR
// 每次你可以把一段连续的木板涂成一个给定的颜色，后涂的颜色覆盖先涂的颜色
// 例如第一次把木板涂成RRRRR
// 第二次涂成RGGGR
// 第三次涂成RGBGR，达到目标
// 返回尽量少的涂色次数
// 测试链接 : https://www.luogu.com.cn/problem/P4170
// 测试链接 : https://leetcode.cn/problems/strange-printer/
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code02_Coloring {

    // 时间复杂度O(n^3)
    // 测试链接 : https://leetcode.cn/problems/strange-printer/
    static int strangePrinter(const string& str) {
        int n = (int)str.size();
        if (n == 0) {
            // 原 Java 会在 n == 0 时写 dp[-1][-1] 越界；题目保证串非空，这里补一行保护
            return 0;
        }
        vector<vector<int>> dp(n, vector<int>(n, 0));
        dp[n - 1][n - 1] = 1;
        for (int i = 0; i < n - 1; i++) {
            dp[i][i] = 1;
            dp[i][i + 1] = str[i] == str[i + 1] ? 1 : 2;
        }
        for (int l = n - 3, ans; l >= 0; l--) {
            for (int r = l + 2; r < n; r++) {
                // dp[l][r]
                if (str[l] == str[r]) {
                    dp[l][r] = dp[l][r - 1];
                    // dp[l][r] = dp[l + 1][r];
                } else {
                    ans = INT_MAX;
                    for (int m = l; m < r; m++) {
                        ans = min(ans, dp[l][m] + dp[m + 1][r]);
                    }
                    dp[l][r] = ans;
                }
            }
        }
        return dp[0][n - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // 洛谷 P4170：一行一个字符串，输出最少涂色次数
    string str;
    if (!getline(cin, str)) {
        return 0;
    }
    while (!str.empty() && (str.back() == '\r' || str.back() == '\n')) {
        str.pop_back();
    }
    cout << Code02_Coloring::strangePrinter(str) << '\n';
    return 0;
}
#endif