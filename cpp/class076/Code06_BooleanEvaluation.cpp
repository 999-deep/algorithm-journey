// ============================================================
// 第 076 集【必备】区间dp-上  ·  Code06_BooleanEvaluation
// 题目：布尔运算（程序员面试金典 08.14）
//   给一个只有 0/1/&/|/^ 的表达式，任意加括号，求最后得到 result 的不同计算顺序数。
// 题目链接：https://leetcode.cn/problems/boolean-evaluation-lcci/
// 原文件  ：src/class076/Code06_BooleanEvaluation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_BooleanEvaluation.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           本集唯一只做记忆化、不再摊「严格位置依赖」的题：
//           返回的是 int[2]（false 方案数 / true 方案数），依赖关系仍是区间包含。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 布尔运算
// 给定一个布尔表达式和一个期望的布尔结果 result
// 布尔表达式由 0 (false)、1 (true)、& (AND)、 | (OR) 和 ^ (XOR) 符号组成
// 布尔表达式一定是正确的，不需要检查有效性
// 但是其中没有任何括号来表示优先级
// 你可以随意添加括号来改变逻辑优先级
// 目的是让表达式能够最终得出result的结果
// 返回最终得出result有多少种不同的逻辑计算顺序
// 测试链接 : https://leetcode.cn/problems/boolean-evaluation-lcci/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code06_BooleanEvaluation {

    // 记忆化搜索
    static int countEval(string str, int result) {
        vector<char> s(str.begin(), str.end());
        int n = (int)s.size();
        // 原 Java 用 int[][][] dp，null 表示没算过；
        // C++ 这里用同形状的结果表 + seen 表代替 null 判断（array<int,2> 无法表示「空」）
        vector<vector<array<int, 2>>> dp(n, vector<array<int, 2>>(n, array<int, 2>{0, 0}));
        vector<vector<bool>> seen(n, vector<bool>(n, false));
        array<int, 2> ft = f(s, 0, n - 1, dp, seen);
        return ft[result];
    }

    // s[l...r]是表达式的一部分，且一定符合范式
    // 0/1  逻  0/1   逻       0/1
    //  l  l+1  l+2  l+3........r
    // s[l...r]  0 : ?
    //           1 : ?
    // ans : int[2] ans[0] = false方法数 ans[0] = true方法数
    static array<int, 2> f(vector<char>& s, int l, int r,
                           vector<vector<array<int, 2>>>& dp, vector<vector<bool>>& seen) {
        if (seen[l][r]) {
            return dp[l][r];
        }
        // 注意：原 Java 里局部变量叫 f / t。C++ 中局部的 f 会遮蔽函数名 f，
        // 所以下面的递归调用一律写成 Code06_BooleanEvaluation::f(...)（Java 方法名与变量名在不同命名空间，没这问题）
        int f = 0;
        int t = 0;
        if (l == r) {
            // 只剩一个字符，0/1
            f = s[l] == '0' ? 1 : 0;
            t = s[l] == '1' ? 1 : 0;
        } else {
            array<int, 2> tmp;
            int a, b, c, d;
            for (int k = l + 1; k < r; k += 2) {
                // l ... r
                // 枚举每一个逻辑符号最后执行 k = l+1 ... r-1  k+=2
                tmp = Code06_BooleanEvaluation::f(s, l, k - 1, dp, seen);
                a = tmp[0];
                b = tmp[1];
                tmp = Code06_BooleanEvaluation::f(s, k + 1, r, dp, seen);
                c = tmp[0];
                d = tmp[1];
                if (s[k] == '&') {
                    f += a * c + a * d + b * c;
                    t += b * d;
                } else if (s[k] == '|') {
                    f += a * c;
                    t += a * d + b * c + b * d;
                } else {
                    f += a * c + b * d;
                    t += a * d + b * c;
                }
            }
        }
        array<int, 2> ft{f, t};
        dp[l][r] = ft;
        seen[l][r] = true;
        return ft;
    }
};

#ifndef NO_MAIN
// 原 java 是 LeetCode 接口，没有 main；这里给一个本地自测用的读入
// 输入：一行表达式（不含空格）+ 期望结果 0/1
int main() {
    string s;
    int result;
    if (!(cin >> s >> result)) return 0;
    cout << Code06_BooleanEvaluation::countEval(s, result) << "\n";
    return 0;
}
#endif