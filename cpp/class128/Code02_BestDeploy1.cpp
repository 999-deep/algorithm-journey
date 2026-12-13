// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code02_BestDeploy1
// 题目：最好的部署（对数器版本，无在线测试）
//   n 台机器排成一排，只能一台一台部署，顺序自定，最终全部部署。
//   no[i]/one[i]/both[i]：部署 i 号机器时，相邻机器已部署 0/1/2 台对应的收益。
//   返回最大总收益。1 <= n <= 10^5，收益非负。
// 题目链接：无（来自真实大厂笔试，对数器验证；在线测试见 Code02_BestDeploy2）
// 原文件  ：src/class128/Code02_BestDeploy1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_BestDeploy1.cpp -o Code02_BestDeploy1
// 说明    ：本文件是两个「尝试」的对照：
//           best1 区间 dp，O(n^3)，正确但不推荐；
//           best2 线性 dp，O(n)，推荐。
//           main 是原 java 就有的随机对数器（不是 ACM 输入）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_BestDeploy1 {

    // 原 java：MAXN = 1001（只够跑对数器；best1 是 O(n^2) 空间，本来也吃不下 1e5）
    static const int MAXN = 1001;

    inline static int no[MAXN];

    inline static int one[MAXN];

    inline static int both[MAXN];

    inline static int n;

    // 区间dp的尝试
    // 时间复杂度O(n^3)
    // 正确但是并不推荐
    static int best1() {
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int l = 1; l <= n; l++) {
            for (int r = l; r <= n; r++) {
                dp[l][r] = -1;
            }
        }
        return f(1, n, dp);
    }

    // 部署l...r范围上的机器
    // 并且l-1和r+1的机器一定都没有部署
    // 返回部署的最大收益
    static int f(int l, int r, vector<vector<int>>& dp) {
        // 防御性约束：正常调用一定满足 1 <= l <= r <= n，这里只是把 l/r 夹回
        // dp 的合法下标范围。算法逻辑不受影响，作用是让编译器的
        // -Warray-bounds 在 tests.cpp 深度内联递归时能证明下标不越界。
        int hi = (int)dp.size() - 1;
        l = max(1, min(l, hi));
        r = max(1, min(r, hi));
        if (l == r) {
            return no[l];
        }
        if (dp[l][r] != -1) {
            return dp[l][r];
        }
        // 最后部署的是 l：此时 l 右边整段都已部署，相邻有 1 台
        int ans = f(l + 1, r, dp) + one[l];
        // 最后部署的是 r：同理
        ans = max(ans, f(l, r - 1, dp) + one[r]);
        // 最后部署的是中间的 i：左右两段都已部署，相邻有 2 台
        for (int i = l + 1; i < r; i++) {
            ans = max(ans, f(l, i - 1, dp) + f(i + 1, r, dp) + both[i]);
        }
        dp[l][r] = ans;
        return ans;
    }

    // 线性dp的尝试
    // 时间复杂度O(n)
    // 推荐
    static int best2() {
        // dp[i][0] : i号机器的前一台机器没有部署的情况下，部署i...的机器获得的最大收益
        // dp[i][1] : i号机器的前一台机器已经部署的情况下，部署i...的机器获得的最大收益
        vector<vector<int>> dp(n + 1, vector<int>(2, 0));
        dp[n][0] = no[n];
        dp[n][1] = one[n];
        for (int i = n - 1; i >= 1; i--) {
            // 选 no[i]：i 后面那台还没部署；选 one[i]：i 后面那台已部署
            dp[i][0] = max(no[i] + dp[i + 1][1], one[i] + dp[i + 1][0]);
            dp[i][1] = max(one[i] + dp[i + 1][1], both[i] + dp[i + 1][0]);
        }
        return dp[1][0];
    }

    // 为了测试
    static void random(int size, int v) {
        n = size;
        for (int i = 1; i <= n; i++) {
            no[i] = (int)(rng() % (unsigned)v);
            one[i] = (int)(rng() % (unsigned)v);
            both[i] = (int)(rng() % (unsigned)v);
        }
    }

    inline static mt19937 rng{20241211u};

    // 为了测试：原 java main 的随机对数器，best1 对 best2
    static void main_test() {
        int maxn = 100;
        int maxv = 100;
        int testTime = 10000;
        cout << "测试开始\n";
        for (int i = 0; i < testTime; i++) {
            int size = (int)(rng() % (unsigned)maxn) + 1;
            random(size, maxv);
            int ans1 = best1();
            int ans2 = best2();
            if (ans1 != ans2) {
                cout << "出错了!\n";
            }
        }
        cout << "测试结束\n";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_BestDeploy1::main_test();
    return 0;
}
#endif