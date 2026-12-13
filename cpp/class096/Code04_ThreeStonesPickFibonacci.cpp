// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code04_ThreeStonesPickFibonacci
// 题目：三堆石头拿取斐波那契数博弈
//   有三堆石头，数量分别为 a、b、c，两人轮流拿，每次选择其中一堆、
//   拿取斐波那契数的石头，拿到最后一颗石子的人获胜，根据 a、b、c 返回谁赢。
// 题目链接：无（来自真实大厂笔试，每堆石子数量在 10^5 以内）
// 原文件  ：src/class096/Code04_ThreeStonesPickFibonacci.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_ThreeStonesPickFibonacci.cpp -o Code04
// ============================================================
// 【移植说明】原版 dp 是 String[][][]（null 表示没算过）。
//   C++ 里改成 signed char：0 = 没算过，1 = "后手"，2 = "先手"。
//   201^3 的 char 数组约 8MB，放静态区没问题；用 string 会到 200MB 以上。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_ThreeStonesPickFibonacci {

    // 如果MAXN变大
    // 相应的要修改f数组
    static const int MAXN = 201;

    // MAXN以内的斐波那契数
    inline static const int f[11] = { 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144 };

    // 0 = 没算过，1 = 后手，2 = 先手
    inline static signed char dp[MAXN][MAXN][MAXN];

    static string name(int v) {
        return v == 2 ? "先手" : "后手";
    }

    // 动态规划方法彻底尝试
    // 为了验证
    static string win1(int a, int b, int c) {
        // 假设当前的先手来行动
        // 注意不是全局的先手，是当前的先手来行动！
        // 当前！当前！当前！
        if (a + b + c == 0) {
            // 当前的先手，面对这个局面
            // 返回当前的后手赢
            return "后手";
        }
        if (dp[a][b][c] != 0) {
            return name(dp[a][b][c]);
        }
        string ans = "后手"; // ans : 赢的是当前的先手，还是当前的后手
        for (int i = 0; i < 11; i++) {
            if (f[i] <= a) {
                if (win1(a - f[i], b, c) == "后手") {
                    // 后续过程的赢家是后续过程的后手
                    // 那就表示当前的先手，通过这个后续过程，能赢
                    ans = "先手";
                    break;
                }
            }
            if (f[i] <= b) {
                if (win1(a, b - f[i], c) == "后手") {
                    // 后续过程的赢家是后续过程的后手
                    // 那就表示当前的先手，通过这个后续过程，能赢
                    ans = "先手";
                    break;
                }
            }
            if (f[i] <= c) {
                if (win1(a, b, c - f[i]) == "后手") {
                    // 后续过程的赢家是后续过程的后手
                    // 那就表示当前的先手，通过这个后续过程，能赢
                    ans = "先手";
                    break;
                }
            }
        }
        dp[a][b][c] = (ans == "先手" ? 2 : 1);
        return ans;
    }

    // sg定理
    inline static int sg[MAXN];

    inline static bool appear[MAXN];

    // O(10^5 * 24 * 2)
    static void build() {
        for (int i = 1; i < MAXN; i++) {
            fill(appear, appear + MAXN, false);
            for (int j = 0; j < 11 && i - f[j] >= 0; j++) {
                appear[sg[i - f[j]]] = true;
            }
            for (int s = 0; s < MAXN; s++) {
                if (!appear[s]) {
                    sg[i] = s;
                    break;
                }
            }
        }
    }

    static string win2(int a, int b, int c) {
        return (sg[a] ^ sg[b] ^ sg[c]) != 0 ? "先手" : "后手";
    }
};

#ifndef NO_MAIN
int main() {
    Code04_ThreeStonesPickFibonacci::build();
    cout << "测试开始" << "\n";
    for (int a = 0; a < Code04_ThreeStonesPickFibonacci::MAXN; a++) {
        for (int b = 0; b < Code04_ThreeStonesPickFibonacci::MAXN; b++) {
            for (int c = 0; c < Code04_ThreeStonesPickFibonacci::MAXN; c++) {
                string ans1 = Code04_ThreeStonesPickFibonacci::win1(a, b, c);
                string ans2 = Code04_ThreeStonesPickFibonacci::win2(a, b, c);
                if (ans1 != ans2) {
                    cout << "出错了！" << " a=" << a << " b=" << b << " c=" << c << "\n";
                }
            }
        }
    }
    cout << "测试结束" << "\n";

    // 试图找到简洁规律，想通过O(1)的过程就得到sg(x)
    // 于是打印200以内的sg值，开始观察
    // 刚开始有规律，但是在sg(138)之后开始发生异常波动
    // 这道题在考的时候，数据量并没有大到需要O(1)的过程才能通过
    // 那就用build方法计算sg值，不再找寻简洁规律
    // 考试时一切根据题目数据量来决定是否继续优化
    for (int i = 0; i < Code04_ThreeStonesPickFibonacci::MAXN; i++) {
        cout << "sg(" << i << ") : " << Code04_ThreeStonesPickFibonacci::sg[i] << "\n";
    }
    return 0;
}
#endif