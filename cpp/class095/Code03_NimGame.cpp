// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  Code03_NimGame
// 题目：尼姆博弈(Nim Game)
//   一共有n堆石头，两人轮流进行游戏
//   在每个玩家的回合中，玩家需要选择任何一个非空的石头堆，
//   并从这堆石头中移除任意正数的石头数量
//   谁先拿走最后的石头就获胜，返回最终谁会获胜
// 题目链接：https://www.luogu.com.cn/problem/P2197
// 原文件  ：src/class095/Code03_NimGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_NimGame.cpp -o Code03
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_NimGame {

    // 原 Java 把异或逻辑直接写在 main 里；这里抽成 compute 便于对拍，
    // 逻辑与原版逐行一致：eor != 0 -> "Yes"，否则 "No"
    static string compute(const vector<int>& piles) {
        int eor = 0;
        for (int x : piles) {
            eor ^= x;
        }
        return eor != 0 ? "Yes" : "No";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    for (int i = 0; i < t; i++) {
        int n;
        cin >> n;
        vector<int> piles(n);
        for (int j = 0; j < n; j++) {
            cin >> piles[j];
        }
        cout << Code03_NimGame::compute(piles) << '\n';
    }
    cout.flush();
    return 0;
}
#endif