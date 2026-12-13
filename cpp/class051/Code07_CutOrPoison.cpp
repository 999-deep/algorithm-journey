// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code07_CutOrPoison
// 题目：刀砍毒杀怪兽问题
//   怪兽血量 hp，n 个回合；第 i 回合选刀砍（立刻损失 cuts[i]）
//   或毒杀（本回合不掉血，之后每回合掉 poisons[i]，效果叠加）。
//   求怪兽死掉的最少回合数。
// 题目链接：（真实大厂笔试题，无公开链接，用对数器验证）
// 原文件  ：src/class051/Code07_CutOrPoison.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_CutOrPoison.cpp -o Code07
// 数据范围：1 <= n <= 10^5，1 <= hp <= 10^9，1 <= cuts[i]、poisons[i] <= 10^9
// 说明    ：fast1 是动态规划（只作对数器，血量大会超时），fast2 是二分答案最优解。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_CutOrPoison {

    // 动态规划方法(只是为了验证)
    // 目前没有讲动态规划，所以不需要理解这个函数
    // 这个函数只是为了验证二分答案的方法是否正确的
    // 纯粹为了写对数器验证才设计的方法，血量比较大的时候会超时
    // 这个方法不做要求，此时并不需要理解，可以在学习完动态规划章节之后来看看这个函数
    static int fast1(const vector<int>& cuts, const vector<int>& poisons, int hp) {
        int sum = 0;
        for (int num : poisons) {
            sum += num;
        }
        // 原 java 是 int[cuts.length][hp + 1][sum + 1]
        // 移植时用 vector 三维数组，下标含义完全一致
        vector<vector<vector<int>>> dp(
            cuts.size(),
            vector<vector<int>>(hp + 1, vector<int>(sum + 1, 0)));
        return f1(cuts, poisons, 0, hp, 0, dp);
    }

    // 不做要求
    static int f1(const vector<int>& cuts, const vector<int>& poisons, int i, int r, int p,
                  vector<vector<vector<int>>>& dp) {
        r -= p;
        if (r <= 0) {
            return i + 1;
        }
        if (i == (int) cuts.size()) {
            if (p == 0) {
                return INT_MAX;
            } else {
                return (int) cuts.size() + 1 + (r + p - 1) / p;
            }
        }
        if (dp[i][r][p] != 0) {
            return dp[i][r][p];
        }
        int p1 = r <= cuts[i] ? (i + 1) : f1(cuts, poisons, i + 1, r - cuts[i], p, dp);
        int p2 = f1(cuts, poisons, i + 1, r, p + poisons[i], dp);
        int ans = std::min(p1, p2);
        dp[i][r][p] = ans;
        return ans;
    }

    // 二分答案法
    // 最优解
    // 时间复杂度O(n * log(hp))，额外空间复杂度O(1)
    static int fast2(const vector<int>& cuts, const vector<int>& poisons, int hp) {
        int ans = INT_MAX;
        for (int l = 1, r = hp + 1, m; l <= r;) {
            // m中点，一定要让怪兽在m回合内死掉，更多回合无意义
            m = l + ((r - l) >> 1);
            if (f(cuts, poisons, hp, m)) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // cuts、posions，每一回合刀砍、毒杀的效果
    // hp：怪兽血量
    // limit：回合的限制
    static bool f(const vector<int>& cuts, const vector<int>& posions, long long hp, int limit) {
        int n = (int) std::min((int) cuts.size(), limit);
        for (int i = 0, j = 1; i < n; i++, j++) {
            hp -= std::max((long long) cuts[i], (long long) (limit - j) * (long long) posions[i]);
            if (hp <= 0) {
                return true;
            }
        }
        return false;
    }

    // 对数器测试
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (int) (rand() / (RAND_MAX + 1.0) * v) + 1;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 随机测试的数据量不大
    // 因为数据量大了，fast1方法会超时
    // 所以在数据量不大的情况下，验证fast2方法功能正确即可
    // fast2方法在大数据量的情况下一定也能通过
    // 因为时间复杂度就是最优的
    cout << "测试开始" << '\n';
    srand(12345);
    int N = 30;
    int V = 20;
    int H = 300;
    int testTimes = 10000;
    for (int i = 0; i < testTimes; i++) {
        int n = (int) (rand() / (RAND_MAX + 1.0) * N) + 1;
        vector<int> cuts = Code07_CutOrPoison::randomArray(n, V);
        vector<int> posions = Code07_CutOrPoison::randomArray(n, V);
        int hp = (int) (rand() / (RAND_MAX + 1.0) * H) + 1;
        int ans1 = Code07_CutOrPoison::fast1(cuts, posions, hp);
        int ans2 = Code07_CutOrPoison::fast2(cuts, posions, hp);
        if (ans1 != ans2) {
            cout << "出错了!" << '\n';
        }
    }
    cout << "测试结束" << '\n';
    return 0;
}
#endif