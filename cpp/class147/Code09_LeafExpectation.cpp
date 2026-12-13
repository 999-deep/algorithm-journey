// ============================================================
// 第 147 集【卡特兰数】  ·  Code09_LeafExpectation
// 题目：叶子节点数的期望（洛谷 P3978）
//   一共有 n 个节点，认为节点之间无差别，能形成很多不同结构的二叉树，
//   假设所有不同结构的二叉树等概率出现一棵，返回叶子节点的期望。
//   1 <= n <= 10^9，答案误差小于 10^-9
// 题目链接：https://www.luogu.com.cn/problem/P3978
// 原文件  ：src/class147/Code09_LeafExpectation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_LeafExpectation.cpp -o Code09
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code09_LeafExpectation {

    // 原 java 把公式直接写在 main 里
    // 这里抽成 compute 便于 tests.cpp 对拍，main 的输入输出行为完全不变
    // 公式：n * (n + 1) / (2 * (2n - 1))
    static double compute(double n) {
        return n * (n + 1) / ((2 * n - 1) * 2);
    }
};

#ifndef NO_MAIN
int main() {
    double n;
    if (scanf("%lf", &n) != 1) {
        return 0;
    }
    printf("%.9f", Code09_LeafExpectation::compute(n));
    return 0;
}
#endif