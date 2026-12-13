// ============================================================
// 第 069 集【必备】从递归入手三维动态规划  ·  Code02_ProfitableSchemes
// 题目：盈利计划（多维费用背包）
//   集团里有 n 名员工，第 i 种工作产生 profit[i] 的利润、需要 group[i] 名成员
//   成员参与了一项工作就不能参与另一项，任何至少产生 minProfit 利润的子集称为盈利计划
//   工作的成员总数最多为 n，求计划数，对 1000000007 取模
// 题目链接：https://leetcode.cn/problems/profitable-schemes/
// 原文件  ：src/class069/Code02_ProfitableSchemes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ProfitableSchemes.cpp -o Code02
// 提交 LeetCode 时把结构体名 Code02_ProfitableSchemes 改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_ProfitableSchemes {

    // n : 员工的额度，不能超
    // p : 利润的额度，不能少
    // group[i] : i号项目需要几个人
    // profit[i] : i号项目产生的利润
    // 返回能做到员工不能超过n，利润不能少于p的计划有多少个
    static int profitableSchemes1(int n, int minProfit, vector<int>& group,
                                  vector<int>& profit) {
        return f1(group, profit, 0, n, minProfit);
    }

    // i : 来到i号工作
    // r : 员工额度还有r人，如果r<=0说明已经没法再选择工作了
    // s : 利润还有s才能达标，如果s<=0说明之前的选择已经让利润达标了
    // 返回 : i.... r、s，有多少种方案
    static int f1(vector<int>& g, vector<int>& p, int i, int r, int s) {
        if (r <= 0) {
            // 人已经耗尽了，之前可能选了一些工作
            return s <= 0 ? 1 : 0;
        }
        // r > 0
        if (i == (int)g.size()) {
            // 工作耗尽了，之前可能选了一些工作
            return s <= 0 ? 1 : 0;
        }
        // 不要当前工作
        int p1 = f1(g, p, i + 1, r, s);
        // 要做当前工作
        int p2 = 0;
        if (g[i] <= r) {
            p2 = f1(g, p, i + 1, r - g[i], s - p[i]);
        }
        return p1 + p2;
    }

    inline static int mod = 1000000007;

    static int profitableSchemes2(int n, int minProfit, vector<int>& group,
                                  vector<int>& profit) {
        int m = (int)group.size();
        if (m == 0) {
            // 原 java 在这里会开 int[0][n+1][minProfit+1] 并直接调 f2，等价于 1 个空计划
            return minProfit == 0 ? 1 : 0;
        }
        vector<vector<vector<int>>> dp(
            m, vector<vector<int>>(n + 1, vector<int>(minProfit + 1, 0)));
        for (int a = 0; a < m; a++) {
            for (int b = 0; b <= n; b++) {
                for (int c = 0; c <= minProfit; c++) {
                    dp[a][b][c] = -1;
                }
            }
        }
        return f2(group, profit, 0, n, minProfit, dp);
    }

    static int f2(vector<int>& g, vector<int>& p, int i, int r, int s,
                  vector<vector<vector<int>>>& dp) {
        if (r <= 0) {
            return s == 0 ? 1 : 0;
        }
        if (i == (int)g.size()) {
            return s == 0 ? 1 : 0;
        }
        if (dp[i][r][s] != -1) {
            return dp[i][r][s];
        }
        int p1 = f2(g, p, i + 1, r, s, dp);
        int p2 = 0;
        if (g[i] <= r) {
            p2 = f2(g, p, i + 1, r - g[i], max(0, s - p[i]), dp);
        }
        int ans = (p1 + p2) % mod;
        dp[i][r][s] = ans;
        return ans;
    }

    static int profitableSchemes3(int n, int minProfit, vector<int>& group,
                                  vector<int>& profit) {
        // i = 没有工作的时候，i == g.length
        vector<vector<int>> dp(n + 1, vector<int>(minProfit + 1, 0));
        for (int r = 0; r <= n; r++) {
            dp[r][0] = 1;
        }
        int m = (int)group.size();
        for (int i = m - 1; i >= 0; i--) {
            for (int r = n; r >= 0; r--) {
                for (int s = minProfit; s >= 0; s--) {
                    int p1 = dp[r][s];
                    int p2 = group[i] <= r ? dp[r - group[i]][max(0, s - profit[i])] : 0;
                    dp[r][s] = (p1 + p2) % mod;
                }
            }
        }
        return dp[n][minProfit];
    }
};

#ifndef NO_MAIN
int main() {
    // 本集 Code02 是 LeetCode 模式，没有原 main；
    // 本地手测输入格式：
    //   n minProfit m
    //   m 个 group[i]
    //   m 个 profit[i]
    // 输出计划数。
    int n, minProfit, m;
    if (!(cin >> n >> minProfit >> m)) {
        return 0;
    }
    vector<int> group(m), profit(m);
    for (int i = 0; i < m; i++) {
        cin >> group[i];
    }
    for (int i = 0; i < m; i++) {
        cin >> profit[i];
    }
    cout << Code02_ProfitableSchemes::profitableSchemes3(n, minProfit, group, profit) << "\n";
    return 0;
}
#endif