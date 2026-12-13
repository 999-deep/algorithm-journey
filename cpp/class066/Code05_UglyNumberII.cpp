// ============================================================
// 第 066 集【必备】从递归入手一维动态规划  ·  Code05_UglyNumberII
// 题目：丑数 II（LeetCode 264）
//   丑数是只含质因数 2、3、5 的正整数，求第 n 个丑数。
// 题目链接：https://leetcode.cn/problems/ugly-number-ii/
// 原文件  ：src/class066/Code05_UglyNumberII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_UglyNumberII.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           三指针 dp，不是从递归改出来的，而是直接按生成顺序推。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 丑数 II
// 给你一个整数 n ，请你找出并返回第 n 个 丑数
// 丑数 就是只包含质因数 2、3 或 5 的正整数
// 测试链接 : https://leetcode.cn/problems/ugly-number-ii/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code05_UglyNumberII {

    // 时间复杂度O(n)，n代表第n个丑数
    static int nthUglyNumber(int n) {
        // dp 0 1 2 ...  n
        //      1 2 ...  ?
        vector<int> dp(n + 1, 0);
        dp[1] = 1;
        for (int i = 2, i2 = 1, i3 = 1, i5 = 1, a, b, c, cur; i <= n; i++) {
            a = dp[i2] * 2;
            b = dp[i3] * 3;
            c = dp[i5] * 5;
            cur = min(min(a, b), c);
            if (cur == a) {
                i2++;
            }
            if (cur == b) {
                i3++;
            }
            if (cur == c) {
                i5++;
            }
            dp[i] = cur;
        }
        return dp[n];
    }

};

#ifndef NO_MAIN
// 本地自测：输入 n，输出第 n 个丑数
int main() {
    int n;
    if (!(cin >> n)) return 0;
    cout << Code05_UglyNumberII::nthUglyNumber(n) << '\n';
    return 0;
}
#endif