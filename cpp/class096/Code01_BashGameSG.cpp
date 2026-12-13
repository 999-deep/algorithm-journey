// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code01_BashGameSG
// 题目：巴什博弈（SG 函数求解过程展示）
//   一共有 n 颗石子，两个人轮流拿，每次可以拿 1~m 颗石子，
//   拿到最后一颗石子的人获胜，根据 n、m 返回谁赢。
// 题目链接：无（原文件用对数器验证，没有在线测试）
// 原文件  ：src/class096/Code01_BashGameSG.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BashGameSG.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_BashGameSG {

    // 发现结论去求解，时间复杂度O(1)
    // 充分研究了性质
    static string bash1(int n, int m) {
        return n % (m + 1) != 0 ? "先手" : "后手";
    }

    // sg函数去求解，时间复杂度O(n*m)
    // 不用研究性质
    // 其实把sg表打印之后，也可以发现性质，也就是打表找规律
    static string bash2(int n, int m) {
        vector<int> sg(n + 1, 0);
        vector<char> appear(m + 1, 0);   // 原版 boolean[]，这里用 char 省内存
        for (int i = 1; i <= n; i++) {
            fill(appear.begin(), appear.end(), 0);
            for (int j = 1; j <= m && i - j >= 0; j++) {
                appear[sg[i - j]] = 1;
            }
            for (int s = 0; s <= m; s++) {
                if (!appear[s]) {
                    sg[i] = s;
                    break;
                }
            }
        }

        // cout << "打印 n = " << n << ", m = " << m << " 的sg表" << "\n";
        // for (int i = 0; i <= n; i++) {
        //     cout << "sg(" << i << ") : " << sg[i] << "\n";
        // }

        return sg[n] != 0 ? "先手" : "后手";
    }
};

#ifndef NO_MAIN
// 为了验证
int main() {
    int V = 1000;
    int testTimes = 10000;
    cout << "测试开始" << "\n";
    for (int i = 0; i < testTimes; i++) {
        int n = (int)(rand() % V);
        int m = (int)(rand() % V);
        string ans1 = Code01_BashGameSG::bash1(n, m);
        string ans2 = Code01_BashGameSG::bash2(n, m);
        if (ans1 != ans2) {
            cout << "出错了!" << "\n";
        }
    }
    cout << "测试结束" << "\n";

    int n = 100;
    int m = 6;
    Code01_BashGameSG::bash2(n, m);
    return 0;
}
#endif