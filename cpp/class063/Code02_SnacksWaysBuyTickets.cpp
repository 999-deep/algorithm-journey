// ============================================================
// 第 063 集【必备】双向广搜  ·  Code02_SnacksWaysBuyTickets
// 题目：牛牛的背包问题 & 世界冰球锦标赛
//   牛牛准备参加学校组织的春游, 出发前牛牛准备往背包里装入一些零食, 牛牛的背包容量为w。
//   牛牛家里一共有n袋零食, 第i袋零食体积为v[i]。
//   牛牛想知道在总体积不超过背包容量的情况下,他一共有多少种零食放法(总体积为0也算一种放法)。
//   输入描述：
//   输入包括两行
//   第一行为两个正整数n和w(1 <= n <= 30, 1 <= w <= 2 * 10^9),表示零食的数量和背包的容量
//   第二行n个正整数v[i](0 <= v[i] <= 10^9),表示每袋零食的体积
//   输出描述：
//   输出一个正整数, 表示牛牛一共有多少种零食放法。
// 题目链接：https://www.luogu.com.cn/problem/P4799
//           https://www.nowcoder.com/practice/d94bb2fa461d42bcb4c0f2b94f5d4281
// 原文件  ：src/class063/Code02_SnacksWaysBuyTickets.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SnacksWaysBuyTickets.cpp -o Code02
// 提交洛谷/牛客时把结构体名去掉、main 直接留下（或把结构体名改成 Main）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 折半枚举（meet in the middle）：
// 全量 2^n 展开不了，但半量 2^(n/2) 可以，于是左右各展开一份，
// 再设计两边结果的整合逻辑。这就是 PPT 里说的双向广搜「用途 2」。
//
// 保留原 Java 类名
struct Code02_SnacksWaysBuyTickets {

    static const int MAXN = 40;

    static const int MAXM = 1 << 20;

    inline static long long arr[MAXN];

    inline static long long lsum[MAXM];

    inline static long long rsum[MAXM];

    inline static int n;

    inline static long long w;

    static long long compute() {
        int lsize = f(0, n >> 1, 0, w, lsum, 0);
        int rsize = f(n >> 1, n, 0, w, rsum, 0);
        sort(lsum, lsum + lsize);
        sort(rsum, rsum + rsize);
        long long ans = 0;
        for (int i = lsize - 1, j = 0; i >= 0; i--) {
            while (j < rsize && lsum[i] + rsum[j] <= w) {
                j++;
            }
            ans += j;
        }
        return ans;
    }

    // arr[i..e-1]范围上展开，到达e就停止
    // 返回值 : ans数组填到了什么位置！
    static int f(int i, int e, long long s, long long w, long long* ans, int j) {
        if (s > w) {
            return j;
        }
        // s <= w
        if (i == e) {
            ans[j++] = s;
        } else {
            // 不要arr[i]位置的数
            j = f(i + 1, e, s, w, ans, j);
            // 要arr[i]位置的数
            j = f(i + 1, e, s + arr[i], w, ans, j);
        }
        return j;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 java 用 StreamTokenizer 跑到文件尾，这里用关同步的 cin 等价实现（多组数据）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code02_SnacksWaysBuyTickets::n) {
        cin >> Code02_SnacksWaysBuyTickets::w;
        for (int i = 0; i < Code02_SnacksWaysBuyTickets::n; i++) {
            cin >> Code02_SnacksWaysBuyTickets::arr[i];
        }
        cout << Code02_SnacksWaysBuyTickets::compute() << "\n";
    }
    return 0;
}
#endif