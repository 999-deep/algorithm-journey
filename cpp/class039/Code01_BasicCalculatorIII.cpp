// ============================================================
// 第 039 集【必备】嵌套类问题的递归解题套路  ·  Code01_BasicCalculatorIII
// 题目：含有嵌套的表达式求值（Basic Calculator III）
//   给定只含非负整数、+ - * / 和括号的合法表达式，求值；
//   除法向零截断，括号可以任意嵌套。
// 题目链接：https://leetcode.cn/problems/basic-calculator-iii/
//          https://www.nowcoder.com/practice/c215ba61c8b1443b996351df929dc4d4
// 原文件  ：src/class039/Code01_BasicCalculatorIII.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BasicCalculatorIII.cpp -o Code01
// 说明    ：本题在力扣是会员题，牛客上有免费测试。
//          牛客提交时把函数名 calculate 改成 solve；
//          力扣提交时把类名改成 Solution（保留静态方法即可）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_BasicCalculatorIII {

    // 原 java：public static int where
    // 全局变量：上游函数靠它知道子过程算到哪了
    inline static int where = 0;

    static int calculate(const string& str) {
        where = 0;
        return f(str, 0);
    }

    // s[i....]开始计算，遇到字符串终止 或者 遇到)停止
    // 返回 : 自己负责的这一段，计算的结果
    // 返回之间，更新全局变量where，为了上游函数知道从哪继续！
    // 原 java 传的是 char[]，C++ 这里传 const string&，下标语义完全一样
    static int f(const string& s, int i) {
        int cur = 0;
        vector<int> numbers;
        vector<char> ops;
        while (i < (int)s.size() && s[i] != ')') {
            if (s[i] >= '0' && s[i] <= '9') {
                cur = cur * 10 + s[i++] - '0';
            } else if (s[i] != '(') {
                // 遇到了运算符 + - * /
                push(numbers, ops, cur, s[i++]);
                cur = 0;
            } else {
                // i (.....)
                // 遇到了左括号！
                cur = f(s, i + 1);
                i = where + 1;
            }
        }
        push(numbers, ops, cur, '+');
        where = i;
        return compute(numbers, ops);
    }

    // 把「上一个数 + 当前运算符」压进栈：
    // 乘除立刻和栈顶结算，加减只入栈，最后统一做一遍加减
    static void push(vector<int>& numbers, vector<char>& ops, int cur, char op) {
        int n = (int)numbers.size();
        if (n == 0 || ops[n - 1] == '+' || ops[n - 1] == '-') {
            numbers.push_back(cur);
            ops.push_back(op);
        } else {
            int topNumber = numbers[n - 1];
            char topOp = ops[n - 1];
            if (topOp == '*') {
                numbers[n - 1] = topNumber * cur;
            } else {
                // 原 java 是 int 除法，向零截断；C++ 的 int 除法规则一致
                numbers[n - 1] = topNumber / cur;
            }
            ops[n - 1] = op;
        }
    }

    static int compute(vector<int>& numbers, vector<char>& ops) {
        int n = (int)numbers.size();
        int ans = numbers[0];
        for (int i = 1; i < n; i++) {
            ans += ops[i - 1] == '+' ? numbers[i] : -numbers[i];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 本地自测：读一行表达式，输出结果
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        cout << Code01_BasicCalculatorIII::calculate(line) << '\n';
    }
    return 0;
}
#endif