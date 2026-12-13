// ============================================================
// 第 095 集【必备】博弈类问题必备内容详解-上  ·  Code05_FibonacciGame
// 题目：斐波那契博弈(Fibonacci Game + Zeckendorf定理)
//   一共有n枚石子，先手第一轮可以取走任意数量
//   之后的每一轮，当前玩家最少取 1 颗，最多取上一次取走数量的 2 倍
//   取走的数量不能超过场上剩余石子数，双方都最优
//   先手想知道：第一轮至少取走几颗才能保证获胜
// 题目链接：https://www.luogu.com.cn/problem/P6487
// 原文件  ：src/class095/Code05_FibonacciGame.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_FibonacciGame.cpp -o Code05
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_FibonacciGame {

    // Java 的 long 是 64 位，C++ 里对应 long long
    inline static long long MAXN = 1000000000000000LL;

    static const int MAXM = 101;

    inline static long long f[MAXM];

    inline static int size;

    static void build() {
        f[0] = 1;
        f[1] = 2;
        size = 1;
        while (f[size] <= MAXN) {
            f[size + 1] = f[size] + f[size - 1];
            size++;
        }
    }

    static long long compute(long long n) {
        long long ans = -1, find;
        while (n != 1 && n != 2) {
            find = bs(n);
            if (n == find) {
                ans = find;
                break;
            } else {
                n -= find;
            }
        }
        if (ans != -1) {
            return ans;
        } else {
            return n;
        }
    }

    // 返回不超过 n 的最大斐波那契数（这里的数列是 1、2、3、5、8...）
    static long long bs(long long n) {
        int l = 0;
        int r = size;
        int m;
        long long ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (f[m] <= n) {
                ans = f[m];
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Code05_FibonacciGame::build();
    long long n;
    // 原 Java 是 while (in.nextToken() != TT_EOF)，多组数据读到文件尾
    while (cin >> n) {
        cout << Code05_FibonacciGame::compute(n) << '\n';
    }
    cout.flush();
    return 0;
}
#endif