// ============================================================
// 085【必备】数位dp-下  ·  Code02_MengNumber
// 题目：萌数
//   如果一个数字，存在长度至少为 2 的回文子串，那么这种数字被称为萌数
//   比如 101、110、111、1234321、45568
//   求 [l,r] 范围上，有多少个萌数，答案对 1000000007 取模
// 题目链接：https://www.luogu.com.cn/problem/P3413
// 原文件  ：src/class085/Code02_MengNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_MengNumber.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_MengNumber {

    static const int MOD = 1000000007;
    static const int MAXN = 1001;

    // dp[i][pp][p][free]
    //   i  : 当前来到第 i 位
    //   pp : 前前一位数字（10 表示那一位没有选择过数字）
    //   p  : 前一位数字（10 表示那一位没有选择过数字）
    inline static int dp[MAXN][11][11][2];

    static void build(int n) {
        for (int a = 0; a < n; a++) {
            for (int b = 0; b <= 10; b++) {
                for (int c = 0; c <= 10; c++) {
                    for (int d = 0; d <= 1; d++) {
                        dp[a][b][c][d] = -1;
                    }
                }
            }
        }
    }

    // 返回 0~num 范围上萌数有多少个
    static int cnt(const string& num) {
        if (num[0] == '0') {
            return 0;
        }
        int n = (int)num.size();
        long long all = 0;
        long long base = 1;
        for (int i = n - 1; i >= 0; i--) {
            // 不理解的话看一下，讲解 041-同余原理
            all = (all + base * (num[i] - '0')) % MOD;
            base = (base * 10) % MOD;
        }
        build(n);
        return (int)((all - f(num, 0, 10, 10, 0) + MOD) % MOD);
    }

    static int compute(const string& l, const string& r) {
        int ans = (cnt(r) - cnt(l) + MOD) % MOD;
        if (check(l)) {
            ans = (ans + 1) % MOD;
        }
        return ans;
    }

    // 【修正版】原版 cnt 比「[0,num] 中萌数的真实个数」少 1，
    // 因为 all 用的是 num，而 f 把数字 0 也数进去了。
    // 区间答案靠 cnt(r)-cnt(l) 把这个 1 抵消掉，所以原写法能用；单看 cnt 是错的。
    // 把 all 初始化为 1（0~num 一共 num+1 个数）之后，cnt 单独就能算对。
    static int cntFixed(const string& num) {
        if (num[0] == '0') {
            return 0;
        }
        int n = (int)num.size();
        long long all = 1;
        long long base = 1;
        for (int i = n - 1; i >= 0; i--) {
            all = (all + base * (num[i] - '0')) % MOD;
            base = (base * 10) % MOD;
        }
        build(n);
        return (int)((all - f(num, 0, 10, 10, 0) + MOD) % MOD);
    }

    // 从 num 的高位开始，当前来到第 i 位
    // 前一位数字是 p、前前一位数字是 pp，如果值是 10，则表示那一位没有选择过数字
    // 如果之前的位已经确定比 num 小，那么 free == 1，表示接下的数字可以自由选择
    // 如果之前的位和 num 一样，那么 free == 0，表示接下的数字不能大于 num 当前位的数字
    // 返回 <=num 且不是萌数的数字有多少个
    static int f(const string& num, int i, int pp, int p, int free) {
        if (i == (int)num.size()) {
            return 1;
        }
        if (dp[i][pp][p][free] != -1) {
            return dp[i][pp][p][free];
        }
        int ans = 0;
        if (free == 0) {
            if (p == 10) {
                // 当前来到的就是 num 的最高位
                ans = (ans + f(num, i + 1, 10, 10, 1)) % MOD;          // 当前位不选数字
                for (int cur = 1; cur < num[i] - '0'; cur++) {
                    ans = (ans + f(num, i + 1, p, cur, 1)) % MOD;
                }
                ans = (ans + f(num, i + 1, p, num[i] - '0', 0)) % MOD;
            } else {
                // free == 0，之前和 num 一样，此时不能自由选择数字
                // 前一位 p，选择过数字，p -> 0 ~ 9
                for (int cur = 0; cur < num[i] - '0'; cur++) {
                    if (pp != cur && p != cur) {
                        ans = (ans + f(num, i + 1, p, cur, 1)) % MOD;
                    }
                }
                if (pp != num[i] - '0' && p != num[i] - '0') {
                    ans = (ans + f(num, i + 1, p, num[i] - '0', 0)) % MOD;
                }
            }
        } else {
            if (p == 10) {
                // free == 1，能自由选择数字
                // 从来没选过数字
                ans = (ans + f(num, i + 1, 10, 10, 1)) % MOD;          // 依然不选数字
                for (int cur = 1; cur <= 9; cur++) {
                    ans = (ans + f(num, i + 1, p, cur, 1)) % MOD;
                }
            } else {
                // free == 1，能自由选择数字
                // 之前选择过数字
                for (int cur = 0; cur <= 9; cur++) {
                    if (pp != cur && p != cur) {
                        ans = (ans + f(num, i + 1, p, cur, 1)) % MOD;
                    }
                }
            }
        }
        dp[i][pp][p][free] = ans;
        return ans;
    }

    // l 自己是不是萌数
    // 因为 compute 里 cnt(l) 只算到「不包括 l 的萌数」，要补回来
    static bool check(const string& num) {
        for (int pp = -2, p = -1, i = 0; i < (int)num.size(); pp++, p++, i++) {
            if (pp >= 0 && num[pp] == num[i]) {
                return true;
            }
            if (p >= 0 && num[p] == num[i]) {
                return true;
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    string l, r;
    cin >> l >> r;
    cout << Code02_MengNumber::compute(l, r) << "\n";
    return 0;
}
#endif