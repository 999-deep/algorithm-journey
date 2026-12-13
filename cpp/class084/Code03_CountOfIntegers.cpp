// ============================================================
// 第 084 集【必备】数位 dp - 上  ·  Code03_CountOfIntegers
// 题目：统计整数数目（LeetCode 2719）
//   给你两个数字字符串 num1 和 num2，以及两个整数 max_sum 和 min_sum；
//   若 num1 <= x <= num2 且 min_sum <= digit_sum(x) <= max_sum，则 x 是「好整数」；
//   返回好整数的数目，答案对 1000000007 取模。
// 题目链接：https://leetcode.cn/problems/count-of-integers/
// 原文件  ：src/class084/Code03_CountOfIntegers.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_CountOfIntegers.cpp -o Code03
// 提交 LeetCode 时把结构体名 Code03_CountOfIntegers 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_CountOfIntegers {

    static const int MOD = 1000000007;

    static const int MAXN = 23;

    static const int MAXM = 401;

    inline static int dp[MAXN][MAXM][2];

    static void build() {
        for (int i = 0; i < len; i++) {
            for (int j = 0; j <= max; j++) {
                dp[i][j][0] = -1;
                dp[i][j][1] = -1;
            }
        }
    }

    inline static string num;

    // 原 Java 的全局静态变量，C++ 里必须写成 inline static（C++17）才有定义
    inline static int min, max, len;

    static int count(string num1, string num2, int min_sum, int max_sum) {
        min = min_sum;
        max = max_sum;
        num = num2;
        len = (int)num2.size();
        build();
        int ans = f(0, 0, 0);
        num = num1;
        len = (int)num1.size();
        build();
        ans = (ans - f(0, 0, 0) + MOD) % MOD;
        if (check()) {
            ans = (ans + 1) % MOD;
        }
        return ans;
    }

    // 注意：
    // 数字，string num
    // 数字长度，int len
    // 累加和最小要求，int min
    // 累加和最大要求，int max
    // 这四个变量都是全局静态变量，所以不用带参数，直接访问即可
    // 递归含义：
    // 从num的高位出发，当前来到i位上
    // 之前决定的数字累加和是sum
    // 之前的决定已经比num小，后续可以自由选择数字，那么free == 1
    // 之前的决定和num一样，后续不可以自由选择数字，那么free == 0
    // 返回有多少种可能性
    static int f(int i, int sum, int free) {
        if (sum > max) {
            return 0;
        }
        if (sum + (len - i) * 9 < min) {
            return 0;
        }
        if (i == len) {
            return 1;
        }
        if (dp[i][sum][free] != -1) {
            return dp[i][sum][free];
        }
        // cur : num当前位的数字
        int cur = num[i] - '0';
        int ans = 0;
        if (free == 0) {
            // 还不能自由选择
            for (int pick = 0; pick < cur; pick++) {
                ans = (ans + f(i + 1, sum + pick, 1)) % MOD;
            }
            ans = (ans + f(i + 1, sum + cur, 0)) % MOD;
        } else {
            // 可以自由选择
            for (int pick = 0; pick <= 9; pick++) {
                ans = (ans + f(i + 1, sum + pick, 1)) % MOD;
            }
        }
        dp[i][sum][free] = ans;
        return ans;
    }

    static bool check() {
        int sum = 0;
        for (char cha : num) {
            sum += cha - '0';
        }
        return sum >= min && sum <= max;
    }

};

#ifndef NO_MAIN
int main() {
    string num1, num2;
    int min_sum, max_sum;
    while (cin >> num1 >> num2 >> min_sum >> max_sum) {
        cout << Code03_CountOfIntegers::count(num1, num2, min_sum, max_sum) << "\n";
    }
    return 0;
}
#endif