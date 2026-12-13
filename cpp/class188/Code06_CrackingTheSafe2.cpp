// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code06_CrackingTheSafe2
// 题目：破解保险箱 · LeetCode 753 Cracking the Safe
//   本文件对应原 java 里「C++ 版」的那份代码，逻辑与 Code06_CrackingTheSafe1
//   完全一样，区别是按原 C++ 版用 Solution 的普通成员数组写。
//   （这些数组共约 60KB，放栈上也还能接受，但 LeetCode 上建议改 static）
// 题目链接：https://leetcode.cn/problems/cracking-the-safe/
// 原文件  ：src/class188/Code06_CrackingTheSafe2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CrackingTheSafe2.cpp -o Code06_2
// 说明    ：方法题（LeetCode 的 Solution 类），main 跑题目样例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    static constexpr int MAXN = 5001;

    int n, k, m;
    int cur[MAXN];
    int path[MAXN];
    int cntp;

    int sta[MAXN][2];
    int u, e;
    int stacksize;

    void push(int u, int e) {
        sta[stacksize][0] = u;
        sta[stacksize][1] = e;
        stacksize++;
    }

    void pop() {
        stacksize--;
        u = sta[stacksize][0];
        e = sta[stacksize][1];
    }

    void prepare(int len, int num) {
        n = len;
        k = num;
        m = 1;
        for (int i = 1; i <= n - 1; i++) {
            m *= k;
        }
        for (int i = 0; i < m; i++) {
            cur[i] = 0;
        }
        cntp = 0;
    }

    void euler1(int u, int e) {
        while (cur[u] < k) {
            int ne = cur[u]++;
            euler1((u * k + ne) % m, ne);
        }
        path[++cntp] = e;
    }

    void euler2(int node, int edge) {
        stacksize = 0;
        push(node, edge);
        while (stacksize > 0) {
            pop();
            if (cur[u] < k) {
                int ne = cur[u]++;
                push(u, e);
                push((u * k + ne) % m, ne);
            } else {
                path[++cntp] = e;
            }
        }
    }

    string crackSafe(int len, int num) {
        prepare(len, num);
        euler1(0, -1);
        // euler2(0, -1);
        string ans;
        ans.reserve((len - 1) + (cntp - 1));
        for (int i = 1; i <= len - 1; i++) {
            ans.push_back('0');
        }
        for (int i = cntp - 1; i >= 1; i--) {
            ans.push_back(char('0' + path[i]));
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    Solution sol;
    // 样例 1：n = 1, k = 2，期望 "01"
    cout << "n=1 k=2 -> " << sol.crackSafe(1, 2) << "\n";
    // 样例 2：n = 2, k = 2，期望 "00110"
    cout << "n=2 k=2 -> " << sol.crackSafe(2, 2) << "\n";
    // 边界：k = 1 时只有全 0 一种密码
    cout << "n=2 k=1 -> " << sol.crackSafe(2, 1) << "\n";
    return 0;
}
#endif