// ============================================================
// 085【必备】数位dp-下  ·  FollowUpWindy
// 题目：windy 数，加强版（洛谷 P13085）
//   课上没有讲这个文件，这是 windy 数的加强版测试
//   需要改成 long 类型，除此之外和课上讲的完全一样
// 题目链接：https://www.luogu.com.cn/problem/P13085
// 原文件  ：src/class085/FollowUpWindy.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUpWindy.cpp -o FollowUp
// ============================================================
// 【数据范围】a, b <= 10^18，所以 num / offset / dp 全部用 long long。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct FollowUpWindy {

    static const int MAXLEN = 21;

    // dp[len][pre][free] 值为 -1 表示没算过
    inline static long long dp[MAXLEN][11][2];

    static void build(int len) {
        for (int i = 0; i <= len; i++) {
            for (int j = 0; j <= 10; j++) {
                dp[i][j][0] = -1;
                dp[i][j][1] = -1;
            }
        }
    }

    static long long cnt(long long num) {
        if (num == 0) {
            return 1;
        }
        int len = 1;
        long long offset = 1;
        long long tmp = num / 10;
        while (tmp > 0) {
            len++;
            offset *= 10;
            tmp /= 10;
        }
        build(len);
        return f(num, offset, len, 10, 0);
    }

    static long long compute(long long a, long long b) {
        return cnt(b) - cnt(a - 1);
    }

    static long long f(long long num, long long offset, int len, int pre, int free) {
        if (len == 0) {
            return 1;
        }
        if (dp[len][pre][free] != -1) {
            return dp[len][pre][free];
        }
        int cur = (int)(num / offset % 10);
        long long ans = 0;
        if (free == 0) {
            if (pre == 10) {
                ans += f(num, offset / 10, len - 1, 10, 1);
                for (int i = 1; i < cur; i++) {
                    ans += f(num, offset / 10, len - 1, i, 1);
                }
                ans += f(num, offset / 10, len - 1, cur, 0);
            } else {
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
                ans += f(num, offset / 10, len - 1, 10, 1);
                for (int i = 1; i <= 9; i++) {
                    ans += f(num, offset / 10, len - 1, i, 1);
                }
            } else {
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
    long long a, b;
    while (scanf("%lld %lld", &a, &b) == 2) {
        printf("%lld\n", FollowUpWindy::compute(a, b));
    }
    return 0;
}
#endif