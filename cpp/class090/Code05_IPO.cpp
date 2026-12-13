// ============================================================
// 第 090 集【必备】贪心经典题目专题2  ·  Code05_IPO
// 题目：IPO
//   每个项目 i 有纯利润 profits[i] 和启动所需最小资本 capital[i]；
//   初始资本 w，最多做 k 个不同项目，每次完成后利润计入资本，
//   求最终可获得的最大资本。
// 题目链接：https://leetcode.cn/problems/ipo/
// 原文件  ：src/class090/Code05_IPO.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_IPO.cpp -o Code05
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code05_IPO 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_IPO {

    struct Project {
        int p; // 纯利润
        int c; // 需要的启动金

        Project(int profit, int cost) {
            p = profit;
            c = cost;
        }
    };

    // 需要的启动金小根堆的“小”比较器
    struct CmpCost {
        bool operator()(const Project& a, const Project& b) const {
            return a.c > b.c;
        }
    };

    // 利润大根堆的“大”比较器
    struct CmpProfit {
        bool operator()(const Project& a, const Project& b) const {
            return a.p < b.p;
        }
    };

    static int findMaximizedCapital(int k, int w, vector<int>& profit, vector<int>& cost) {
        int n = (int)profit.size();
        // 需要的启动金小根堆
        // 代表被锁住的项目
        priority_queue<Project, vector<Project>, CmpCost> heap1;
        // 利润大根堆
        // 代表被解锁的项目
        priority_queue<Project, vector<Project>, CmpProfit> heap2;
        for (int i = 0; i < n; i++) {
            heap1.push(Project(profit[i], cost[i]));
        }
        while (k > 0) {
            while (!heap1.empty() && heap1.top().c <= w) {
                heap2.push(heap1.top());
                heap1.pop();
            }
            if (heap2.empty()) {
                break;
            }
            w += heap2.top().p;
            heap2.pop();
            k--;
        }
        return w;
    }
};

#ifndef NO_MAIN
int main() {
    int k, w, n;
    while (cin >> k >> w >> n) {
        vector<int> profit(n), cost(n);
        for (int i = 0; i < n; i++) cin >> profit[i];
        for (int i = 0; i < n; i++) cin >> cost[i];
        cout << Code05_IPO::findMaximizedCapital(k, w, profit, cost) << "\n";
    }
    return 0;
}
#endif