// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code05_EDGame2
// 题目：E&D 游戏
//   桌子上有 2n 堆石子，编号 1..2n，1、2 为一组，3、4 为一组……
//   每组可以分割：任取一堆移走，把同组另一堆分割成两堆（都大于 0），
//   轮到某人时所有堆都是 1，判此人输。返回先手能不能获胜。
// 题目链接：https://www.luogu.com.cn/problem/P2148
// 原文件  ：src/class096/Code05_EDGame2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_EDGame2.cpp -o Code05b
// ============================================================
// 【提交格式】洛谷提交时把类名 Code05_EDGame2 改成 Main，可以直接通过。
// 【移植说明】原版把输入输出直接写在 main 里。为了让 tests.cpp 能测到
//   「读入 → 分组异或 → 输出 YES/NO」这条完整链路，这里把 IO 逻辑抽成
//   solve(istream&, ostream&)，main 只是把 cin/cout 传进去，行为完全一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_EDGame2 {

    static void solve(istream& in, ostream& out) {
        int t;
        in >> t;
        for (int i = 0; i < t; i++) {
            int n;
            in >> n;
            int sg = 0;
            for (int j = 1, a, b; j <= n; j += 2) {
                in >> a;
                in >> b;
                sg ^= lowZero((a - 1) | (b - 1));
            }
            if (sg != 0) {
                out << "YES" << "\n";
            } else {
                out << "NO" << "\n";
            }
        }
    }

    static int lowZero(int status) {
        int ans = 0;
        while (status > 0) {
            if ((status & 1) == 0) {
                break;
            }
            status >>= 1;
            ans++;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code05_EDGame2::solve(cin, cout);
    cout.flush();
    return 0;
}
#endif