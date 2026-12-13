// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code07_TowerOfHanoi
// 题目：打印 n 层汉诺塔的最优移动轨迹
//   三根柱子记作 左 / 中 / 右，圆盘 1 最小、n 最大；
//   按最优策略（2^n - 1 步）依次打印每一步「移动圆盘 i 从 X 到 Y」。
// 题目链接：（课上例题，无外链）
// 原文件  ：src/class038/Code07_TowerOfHanoi.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_TowerOfHanoi.cpp -o Code07
// ============================================================
// 打印n层汉诺塔问题的最优移动轨迹
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_TowerOfHanoi {

    static void hanoi(int n) {
        if (n > 0) {
            f(n, "左", "右", "中");
        }
    }

    // 把 i 个圆盘从 from 移到 to，other 是中转柱
    static void f(int i, const string& from, const string& to, const string& other) {
        if (i == 1) {
            cout << "移动圆盘 1 从 " << from << " 到 " << to << '\n';
        } else {
            f(i - 1, from, other, to);
            cout << "移动圆盘 " << i << " 从 " << from << " 到 " << to << '\n';
            f(i - 1, other, to, from);
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 main：n = 3，打印 7 步
    int n = 3;
    Code07_TowerOfHanoi::hanoi(n);
    return 0;
}
#endif