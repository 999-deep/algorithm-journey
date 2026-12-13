// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code05_EDGame1
// 题目：计算两堆石子的 SG 值（E&D 游戏的第一步：打表找规律）
//   桌上有两堆石子，数量分别为 a、b。任取一堆石子将其移走，然后分割同一组的
//   另一堆石子，从中取出若干个放在被移走的位置组成新的一堆，操作完成后组内
//   每堆石子数必须大于 0（显然被分割的一堆至少要为 2）。两人轮流分割，
//   轮到某人时两堆石子数均为 1，判此人输掉比赛。计算 sg[a][b] 并找到简洁规律。
// 题目链接：无（本文件仅为题目 5 打表找规律的代码）
// 原文件  ：src/class096/Code05_EDGame1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_EDGame1.cpp -o Code05
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_EDGame1 {

    static const int MAXN = 1001;

    inline static int dp[MAXN][MAXN];

    static void build() {
        for (int i = 0; i < MAXN; i++) {
            for (int j = 0; j < MAXN; j++) {
                dp[i][j] = -1;
            }
        }
    }

    static int sg(int a, int b) {
        if (a == 1 && b == 1) {
            return 0;
        }
        if (dp[a][b] != -1) {
            return dp[a][b];
        }
        // 原版 boolean[] appear = new boolean[max(a,b)+1]
        vector<char> appear(max(a, b) + 1, 0);
        if (a > 1) {
            for (int l = 1, r = a - 1; l < a; l++, r--) {
                appear[sg(l, r)] = 1;
            }
        }
        if (b > 1) {
            for (int l = 1, r = b - 1; l < b; l++, r--) {
                appear[sg(l, r)] = 1;
            }
        }
        int ans = 0;
        for (int s = 0; s <= max(a, b); s++) {
            if (!appear[s]) {
                ans = s;
                break;
            }
        }
        dp[a][b] = ans;
        return ans;
    }

    static void f1() {
        cout << "石子数9以内所有组合的sg值" << "\n";
        cout << "\n";
        cout << "    ";
        for (int i = 1; i <= 9; i++) {
            cout << i << " ";
        }
        cout << "\n";
        cout << "\n";
        for (int a = 1; a <= 9; a++) {
            cout << a << "   ";
            for (int b = 1; b < a; b++) {
                cout << "X ";
            }
            for (int b = a; b <= 9; b++) {
                int v = sg(a, b);
                cout << v << " ";
            }
            cout << "\n";
        }
    }

    static void f2() {
        cout << "石子数9以内所有组合的sg值，但是行列都-1" << "\n";
        cout << "\n";
        cout << "    ";
        for (int i = 0; i <= 8; i++) {
            cout << i << " ";
        }
        cout << "\n";
        cout << "\n";
        for (int a = 1; a <= 9; a++) {
            cout << (a - 1) << "   ";
            for (int b = 1; b < a; b++) {
                cout << "X ";
            }
            for (int b = a; b <= 9; b++) {
                int v = sg(a, b);
                cout << v << " ";
            }
            cout << "\n";
        }
    }

    static void f3() {
        cout << "测试开始" << "\n";
        for (int a = 1; a < MAXN; a++) {
            for (int b = 1; b < MAXN; b++) {
                int sg1 = sg(a, b);
                int sg2 = lowZero((a - 1) | (b - 1));
                if (sg1 != sg2) {
                    cout << "出错了!" << " a=" << a << " b=" << b << "\n";
                }
            }
        }
        cout << "测试结束" << "\n";
    }

    // 返回status最低位的0在第几位
    static int lowZero(int status) {
        int cnt = 0;
        while (status > 0) {
            if ((status & 1) == 0) {
                break;
            }
            status >>= 1;
            cnt++;
        }
        return cnt;
    }
};

#ifndef NO_MAIN
int main() {
    Code05_EDGame1::build();
    Code05_EDGame1::f1();
    cout << "\n";
    cout << "\n";
    Code05_EDGame1::f2();
    cout << "\n";
    cout << "\n";
    Code05_EDGame1::f3();
    return 0;
}
#endif