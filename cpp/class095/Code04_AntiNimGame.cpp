// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  Code04_AntiNimGame
// 题目：反尼姆博弈(反常游戏)
//   一共有n堆石头，两人轮流进行游戏
//   在每个玩家的回合中，玩家需要选择任何一个非空的石头堆，
//   并从这堆石头中移除任意正数的石头数量
//   谁先拿走最后的石头就失败，返回最终谁会获胜
//   先手获胜，打印John；后手获胜，打印Brother
// 题目链接：https://www.luogu.com.cn/problem/P4279
// 原文件  ：src/class095/Code04_AntiNimGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_AntiNimGame.cpp -o Code04
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_AntiNimGame {

    static const int MAXN = 51;

    inline static int stones[MAXN];

    inline static int t, n;

    static string compute() {
        int eor = 0, sum = 0;
        for (int i = 0; i < n; i++) {
            eor ^= stones[i];
            sum += stones[i] == 1 ? 1 : 0;
        }
        if (sum == n) {
            // 全是 1：堆数是奇数则先手被迫拿最后一颗，先手输
            return (n & 1) == 1 ? "Brother" : "John";
        } else {
            return eor != 0 ? "John" : "Brother";
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> Code04_AntiNimGame::t;
    for (int i = 0; i < Code04_AntiNimGame::t; i++) {
        cin >> Code04_AntiNimGame::n;
        for (int j = 0; j < Code04_AntiNimGame::n; j++) {
            cin >> Code04_AntiNimGame::stones[j];
        }
        cout << Code04_AntiNimGame::compute() << '\n';
    }
    cout.flush();
    return 0;
}
#endif