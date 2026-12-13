// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code06_CrackingTheSafe1
// 题目：破解保险箱 · LeetCode 753 Cracking the Safe
//   n 位密码，每位取值 [0, k-1]，共 k^n 种。构造最短字符串，使它的连续子串
//   包含所有密码；在最短的前提下字典序最小。
//   1 <= n <= 4，1 <= k <= 10
// 题目链接：https://leetcode.cn/problems/cracking-the-safe/
// 原文件  ：src/class188/Code06_CrackingTheSafe1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_CrackingTheSafe1.cpp -o Code06_1
// 说明    ：方法题（LeetCode 的 Solution 类），main 跑题目样例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    static constexpr int MAXN = 5001;

    // 原 java 里这些是普通成员，但数组很大，C++ 放静态区避免上栈
    inline static int n, k, m;
    inline static int cur[MAXN];
    inline static int path[MAXN];
    inline static int cntp;

    inline static int sta[MAXN][2];
    inline static int u, e;
    inline static int stacksize;

    static void push(int u, int e) {
        sta[stacksize][0] = u;
        sta[stacksize][1] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = sta[stacksize][0];
        e = sta[stacksize][1];
    }

    static void prepare(int len, int num) {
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

    // 递归版：点数最多 k^(n-1) = 1000，深度安全
    static void euler1(int u, int e) {
        while (cur[u] < k) {
            int ne = cur[u]++;
            euler1((u * k + ne) % m, ne);
        }
        path[++cntp] = e;
    }

    // 迭代版
    static void euler2(int node, int edge) {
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
        string str;
        for (int i = 1; i <= n - 1; i++) {
            str.append("0");
        }
        for (int i = cntp - 1; i >= 1; i--) {
            str.push_back((char)('0' + path[i]));
        }
        return str;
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