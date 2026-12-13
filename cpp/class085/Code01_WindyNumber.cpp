// ============================================================
// 085【必备】数位dp-下  ·  Code01_WindyNumber
// 题目：windy数
//   不含前导零且相邻两个数字之差至少为 2 的正整数被称为 windy 数
//   求 [a,b] 范围上 windy 数的个数
// 题目链接：https://www.luogu.com.cn/problem/P2657
// 原文件  ：src/class085/Code01_WindyNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_WindyNumber.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code01_WindyNumber {

    static const int MAXLEN = 11;

    // dp[len][pre][free]
    //   len  : 还剩下几位没有决定
    //   pre  : 前一位数字（10 表示「从来没有选择过数字」）
    //   free : 0 = 之前的位和 num 完全一样（贴着上界）；1 = 已经比 num 小（自由）
    inline static int dp[MAXLEN][11][2];

    static void build(int len) {
        for (int i = 0; i <= len; i++) {
            for (int j = 0; j <= 10; j++) {
                dp[i][j][0] = -1;
                dp[i][j][1] = -1;
            }
        }
    }

    // 求 0~num 范围上 windy 数的个数
    static int cnt(int num) {
        if (num == 0) {
            return 1;
        }
        int len = 1;
        int offset = 1;
        int tmp = num / 10;
        while (tmp > 0) {
            len++;
            offset *= 10;
            tmp /= 10;
        }
        build(len);
        return f(num, offset, len, 10, 0);
    }

    static int compute(int a, int b) {
        return cnt(b) - cnt(a - 1);
    }

    // offset 完全由 len 决定，为了方便提取 num 中某一位数字
    // 从 num 的高位开始，还剩下 len 位没有决定
    // 前一位的数字是 pre，如果 pre == 10，表示从来没有选择过数字
    // 如果之前的位已经确定比 num 小，那么 free == 1，表示接下的数字可以自由选择
    // 如果之前的位和 num 一样，那么 free == 0，表示接下的数字不能大于 num 当前位的数字
    // 返回 <=num 的 windy 数有多少个
    static int f(int num, int offset, int len, int pre, int free) {
        if (len == 0) {
            return 1;
        }
        if (dp[len][pre][free] != -1) {
            return dp[len][pre][free];
        }
        int cur = num / offset % 10;
        int ans = 0;
        if (free == 0) {
            if (pre == 10) {
                // 之前的位和 num 一样，此时不能随意选择数字
                // 也从来没有选择过数字
                // 就表示：来到的是 num 的最高位
                ans += f(num, offset / 10, len - 1, 10, 1);       // 一个数字也不要
                for (int i = 1; i < cur; i++) {
                    ans += f(num, offset / 10, len - 1, i, 1);
                }
                ans += f(num, offset / 10, len - 1, cur, 0);
            } else {
                // 之前的位和 num 一样，此时不能随意选择数字，
                // 之前选择过数字 pre
                for (int i = 0; i <= 9; i++) {
                    if (i <= pre - 2 || i >= pre + 2) {
                        if (i < cur) {
                            ans += f(num, offset / 10, len - 1, i, 1);
                        } else if (i == cur) {
                            ans += f(num, offset / 10, len - 1, cur, 0);
                        }
                    }
                }
            }
        } else {
            if (pre == 10) {
                // free == 1，可以自由选择数字，前面的状况 < num
                // 从来没有选择过数字
                ans += f(num, offset / 10, len - 1, 10, 1);       // 还是可以不选择数字
                for (int i = 1; i <= 9; i++) {
                    ans += f(num, offset / 10, len - 1, i, 1);
                }
            } else {
                // free == 1，可以自由选择数字，前面的状况 < num
                // 选择过数字 pre
                for (int i = 0; i <= 9; i++) {
                    if (i <= pre - 2 || i >= pre + 2) {
                        ans += f(num, offset / 10, len - 1, i, 1);
                    }
                }
            }
        }
        dp[len][pre][free] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int a, b;
    while (scanf("%d %d", &a, &b) == 2) {
        printf("%d\n", Code01_WindyNumber::compute(a, b));
    }
    return 0;
}
#endif