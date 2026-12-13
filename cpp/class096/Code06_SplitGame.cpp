// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code06_SplitGame
// 题目：分裂游戏
//   n 个瓶子编号 0..n-1，第 i 瓶有 nums[i] 个糖豆。每轮选 i<j<=k，
//   从 i 号瓶拿一颗糖豆分裂成两颗，往 j、k 各放一颗；轮到某人时
//   所有糖豆都在 n-1 号瓶（无法行动），判此人输。
//   求第一步字典序最小的必胜行动、以及必胜第一步的方案数。
// 题目链接：https://www.luogu.com.cn/problem/P3185
// 原文件  ：src/class096/Code06_SplitGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_SplitGame.cpp -o Code06
// ============================================================
// 【提交格式】洛谷提交时把类名 Code06_SplitGame 改成 Main，可以直接通过。
// 【移植说明】同 Code05_EDGame2，把 IO 抽成 solve(istream&, ostream&)，
//   main 传 cin/cout；原版 out.println(compute()) 对应 out << compute() << "\n"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_SplitGame {

    // 20 -> 0
    // 左    右
    static const int MAXN = 21;

    inline static int nums[MAXN];

    inline static int sg[MAXN];

    static const int MAXV = 101;

    inline static bool appear[MAXV];

    inline static int t, n;

    static void build() {
        for (int i = 1; i < MAXN; i++) {
            fill(appear, appear + MAXV, false);
            for (int j = i - 1; j >= 0; j--) {
                for (int k = j; k >= 0; k--) {
                    appear[sg[j] ^ sg[k]] = true;
                }
            }
            for (int s = 0; s < MAXV; s++) {
                if (!appear[s]) {
                    sg[i] = s;
                    break;
                }
            }
        }
    }

    static void solve(istream& in, ostream& out) {
        build();
        in >> t;
        for (int i = 0; i < t; i++) {
            in >> n;
            for (int j = n - 1; j >= 0; j--) {
                in >> nums[j];
            }
            out << compute() << "\n";
        }
    }

    static string compute() {
        int eor = 0; // 每个糖果都是独立游戏，所以把所有糖果的sg值异或
        for (int i = n - 1; i >= 0; i--) {
            if (nums[i] % 2 == 1) {
                eor ^= sg[i];
            }
        }
        if (eor == 0) {
            return "-1 -1 -1\n" + string("0");
        }
        int cnt = 0, a = -1, b = -1, c = -1, pos;
        for (int i = n - 1; i >= 1; i--) {
            if (nums[i] > 0) {
                for (int j = i - 1; j >= 0; j--) {
                    for (int k = j; k >= 0; k--) {
                        // i j k
                        pos = eor ^ sg[i] ^ sg[j] ^ sg[k];
                        if (pos == 0) {
                            cnt++;
                            if (a == -1) {
                                a = i;
                                b = j;
                                c = k;
                            }
                        }
                    }
                }
            }
        }
        return to_string((n - 1 - a)) + " " + to_string((n - 1 - b)) + " " + to_string((n - 1 - c)) + "\n" + to_string(cnt);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code06_SplitGame::solve(cin, cout);
    cout.flush();
    return 0;
}
#endif