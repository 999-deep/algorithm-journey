// ============================================================
// 第 081 集【必备】状压dp-下  ·  Code02_OptimalAccountBalancing
// 题目：最优账单平衡
//   给出若干笔转账 [from, to, amount]，求还清所有债务所需的最小交易笔数。
// 题目链接：https://leetcode.cn/problems/optimal-account-balancing/
// 原文件  ：src/class081/Code02_OptimalAccountBalancing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_OptimalAccountBalancing.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最优账单平衡
// 给你一个表示交易的数组 transactions
// 其中 transactions[i] = [fromi, toi, amounti]
// 表示 ID = fromi 的人给 ID = toi 的人共计 amounti
// 请你计算并返回还清所有债务的最小交易笔数
// 测试链接 : https://leetcode.cn/problems/optimal-account-balancing/

// 保留原 Java 类名
struct Code02_OptimalAccountBalancing {

    // 题目说了人员编号的最大范围：0 ~ 12
    static const int MAXN = 13;

    static int minTransfers(vector<vector<int>>& transactions) {
        // 加工出来的debt数组中一定不含有0
        vector<int> debt = debts(transactions);
        int n = (int)debt.size();
        vector<int> dp(1 << n, -1);
        return n - f(debt, (1 << n) - 1, 0, n, dp);
    }

    static vector<int> debts(const vector<vector<int>>& transactions) {
        vector<int> help(MAXN, 0);
        for (const vector<int>& tran : transactions) {
            help[tran[0]] -= tran[2];
            help[tran[1]] += tran[2];
        }
        int n = 0;
        for (int num : help) {
            if (num != 0) {
                n++;
            }
        }
        vector<int> debt(n);
        int index = 0;
        for (int num : help) {
            if (num != 0) {
                debt[index++] = num;
            }
        }
        return debt;
    }

    // set : 还剩下的债务人的集合
    // sum : 这个集合里债务的累加和
    // 返回 : 这个集合最多能拆成多少个「内部自平衡」的小组
    static int f(const vector<int>& debt, int set, int sum, int n, vector<int>& dp) {
        if (dp[set] != -1) {
            return dp[set];
        }
        int ans = 0;
        if ((set & (set - 1)) != 0) { // 集合中不只一个元素
            if (sum == 0) {
                for (int i = 0; i < n; i++) {
                    if ((set & (1 << i)) != 0) {
                        // 找到任何一个元素，去除这个元素
                        // 剩下的集合进行尝试，返回值 + 1
                        ans = f(debt, set ^ (1 << i), sum - debt[i], n, dp) + 1;
                        // 然后不需要再尝试下一个元素了，因为答案一定是一样的
                        // 所以直接break
                        break;
                    }
                }
            } else {
                for (int i = 0; i < n; i++) {
                    if ((set & (1 << i)) != 0) {
                        ans = max(ans, f(debt, set ^ (1 << i), sum - debt[i], n, dp));
                    }
                }
            }
        }
        dp[set] = ans;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 输入笔数 t，然后 t 行「from to amount」，输出 minTransfers
    int t;
    if (scanf("%d", &t) == 1) {
        vector<vector<int>> transactions(t, vector<int>(3));
        for (int i = 0; i < t; i++) {
            scanf("%d %d %d", &transactions[i][0], &transactions[i][1], &transactions[i][2]);
        }
        printf("%d\n", Code02_OptimalAccountBalancing::minTransfers(transactions));
    }
    return 0;
}
#endif