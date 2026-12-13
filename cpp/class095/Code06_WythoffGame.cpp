// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  Code06_WythoffGame
// 题目：威佐夫博弈(Wythoff Game)
//   两堆石子，两人轮流取，每次可以
//   1) 在任意一堆中取走任意多颗
//   2) 在两堆中同时取走相同数量的石子
//   取完最后一颗者获胜，问先手能否获胜
// 题目链接：https://www.luogu.com.cn/problem/P2252
// 原文件  ：src/class095/Code06_WythoffGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_WythoffGame.cpp -o Code06
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_WythoffGame {

    // 黄金分割比例
    // 洛谷在2024年5月增加了测试数据
    // 需要更高精度的黄金比例 + 更高精度的乘法，才能全部通过
    // 增加的测试用例有刻意为难的嫌疑，其实没啥意思
    // Java就用BigDecimal类型支持高精度，C++同学可以用long double类型
    //
    // 移植说明：原版用 BigDecimal("1.61803398874989484")，只截断到 18 位，
    // long double 也有舍入误差。k 很大时 (大-小)*φ 可能刚好落在整数附近，
    // 浮点会算出 floor 差 1，从而判错。所以这里额外提供 computeExact()：
    // floor(k*φ) = floor((k + √(5k²)) / 2) = (k + ⌊√(5k²)⌋) / 2，
    // 因为 √5 是无理数，5k² 永远不是完全平方数，上式取整是精确的。
    // main 用 computeExact 提交；compute 保留为原版浮点实现，用于对照。
    inline static long double split = 1.61803398874989484820458683436563811L;

    inline static int a, b;

    // 原版浮点实现（对应 Java 的 BigDecimal.multiply(...).intValue()）
    static int compute() {
        int mn = min(a, b);
        int mx = max(a, b);
        // 威佐夫博弈
        // 小 != (大 - 小) * 黄金分割比例，先手赢
        // 小 == (大 - 小) * 黄金分割比例，后手赢
        // 要向下取整
        if (mn != (int)(split * (long double)(mx - mn))) {
            return 1;
        } else {
            return 0;
        }
    }

    // 精确整数版：不用浮点，不怕 1e18 量级的乘法
    static unsigned long long isqrt(unsigned __int128 x) {
        if (x == 0) {
            return 0;
        }
        unsigned long long r = (unsigned long long)sqrtl((long double)x);
        while ((unsigned __int128)r * r > x) {
            r--;
        }
        while ((unsigned __int128)(r + 1) * (r + 1) <= x) {
            r++;
        }
        return r;
    }

    // floor(k * 黄金分割比例)
    static long long floorMulPhi(long long k) {
        unsigned __int128 five = (unsigned __int128)5 * (unsigned __int128)k * (unsigned __int128)k;
        unsigned long long s = isqrt(five);
        return (long long)(((unsigned __int128)k + s) >> 1);
    }

    static int computeExact() {
        long long mn = min(a, b);
        long long mx = max(a, b);
        return mn != floorMulPhi(mx - mn) ? 1 : 0;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // 原 Java 是 while (in.nextToken() != TT_EOF)，多组数据读到文件尾
    while (cin >> Code06_WythoffGame::a) {
        cin >> Code06_WythoffGame::b;
        cout << Code06_WythoffGame::computeExact() << '\n';
    }
    cout.flush();
    return 0;
}
#endif