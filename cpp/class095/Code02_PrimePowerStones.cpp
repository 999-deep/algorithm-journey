// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  Code02_PrimePowerStones
// 题目：质数次方版取石子(巴什博弈扩展)
//   一共有n颗石子，两个人轮流拿
//   每一轮当前选手可以拿 p的k次方 颗石子
//   当前选手可以随意决定p和k，但要保证p是质数、k是自然数
//   拿到最后一颗石子的人获胜，根据石子数返回谁赢
//   如果先手赢，返回"October wins!"；如果后手赢，输出"Roy wins!"
// 题目链接：https://www.luogu.com.cn/problem/P4018
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PrimePowerStones.cpp -o Code02
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_PrimePowerStones {

    inline static int t, n;

    static string compute(int n) {
        return n % 6 != 0 ? "October wins!" : "Roy wins!";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> Code02_PrimePowerStones::t;
    for (int i = 0; i < Code02_PrimePowerStones::t; i++) {
        cin >> Code02_PrimePowerStones::n;
        cout << Code02_PrimePowerStones::compute(Code02_PrimePowerStones::n) << '\n';
    }
    cout.flush();
    return 0;
}
#endif