// ============================================================
// 第 042 集【必备】对数器打表找规律的技巧  ·  Code02_EatGrass
// 题目：吃草游戏（谁把草吃完谁赢）
//   n 份草，A 先吃、B 后吃，每回合只能吃 4 的幂（1、4、16、64…），
//   必须在自己回合内把草吃完才算赢，返回赢家 "A" 或 "B"。
// 题目链接：课上例题，无在线测试
// 原文件  ：src/class042/Code02_EatGrass.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_EatGrass.cpp -o Code02
// ============================================================
// 草一共有n的重量，两只牛轮流吃草，A牛先吃，B牛后吃
// 每只牛在自己的回合，吃草的重量必须是4的幂，1、4、16、64....
// 谁在自己的回合正好把草吃完谁赢，根据输入的n，返回谁赢
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_EatGrass {

    // "A"  "B"
    static string win1(int n) {
        return f(n, "A");
    }

    // rest : 还剩多少草
    // cur  : 当前选手的名字
    // 返回  : 还剩rest份草，当前选手是cur，按照题目说的，返回最终谁赢
    static string f(int rest, const string& cur) {
        string enemy = (cur == "A") ? "B" : "A";
        if (rest < 5) {
            // 0 和 2 是必败局面：轮到我时草只剩 0 或 2，我吃不动 4，
            // 只能给对手留 1 份让他吃完
            return (rest == 0 || rest == 2) ? enemy : cur;
        }
        // rest >= 5
        // rest == 100
        // cur :
        // 1) 1 ->99,enemy ....
        // 2) 4 ->96,enemy ....
        // 3) 16 -> 84,enemy ....
        // 4) 64 -> 36,enemy ...
        // 没有cur赢的分支，enemy赢
        int pick = 1;
        while (pick <= rest) {
            if (f(rest - pick, enemy) == cur) {
                return cur;
            }
            pick *= 4;
        }
        return enemy;
    }

    // 打表看出来的规律：n % 5 == 0 或 2 时后手 B 赢，否则先手 A 赢
    static string win2(int n) {
        if (n % 5 == 0 || n % 5 == 2) {
            return "B";
        } else {
            return "A";
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java main：把 0..50 的表打出来看规律
    for (int i = 0; i <= 50; i++) {
        cout << i << " : " << Code02_EatGrass::win1(i) << '\n';
    }
    return 0;
}
#endif