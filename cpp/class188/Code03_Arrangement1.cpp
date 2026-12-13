// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code03_Arrangement1
// 题目：合法排列数对 · LeetCode 2097 Valid Arrangement of Pairs
//   给定 n 个数对 (a, b)，a != b，数对互不相同。把所有数对首尾相接排成一列，
//   每个数对恰好用一次，返回任意一个合法排列。
//   1 <= n <= 10^5，0 <= 数字 <= 10^9
// 题目链接：https://leetcode.cn/problems/valid-arrangement-of-pairs/
// 原文件  ：src/class188/Code03_Arrangement1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Arrangement1.cpp -o Code03_1
// 说明    ：方法题（LeetCode 的 Solution 类），main 跑题目样例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 的 Solution 是 Code03_Arrangement1 的内部类，C++ 直接放在文件作用域
class Solution {
public:

    static constexpr int MAXN = 200001;

    // 原 java 里这些数组是 static，C++ 也放静态区，避免大数组上栈
    inline static int n, m;
    inline static const vector<vector<int>>* pair;
    inline static int sortv[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    inline static int cur[MAXN];
    inline static int outDeg[MAXN];
    inline static int inDeg[MAXN];

    inline static int path[MAXN];
    inline static int cntp;

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 离散化后找 num 的排名（1 基），java 的 >>> 1 在非负区间等价于 >> 1
    static int kth(int num) {
        int l = 1, r = n, ans = 0;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (sortv[mid] >= num) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    static void prepare() {
        int len = 0;
        for (int i = 0; i < m; i++) {
            sortv[++len] = (*pair)[i][0];
            sortv[++len] = (*pair)[i][1];
        }
        sort(sortv + 1, sortv + len + 1);
        n = 1;
        for (int i = 2; i <= len; i++) {
            if (sortv[n] != sortv[i]) {
                sortv[++n] = sortv[i];
            }
        }
        cntg = cntp = 0;
        for (int i = 1; i <= n; i++) {
            head[i] = outDeg[i] = inDeg[i] = 0;
        }
    }

    static void connect() {
        for (int i = 0, u, v; i < m; i++) {
            u = kth((*pair)[i][0]);
            v = kth((*pair)[i][1]);
            outDeg[u]++;
            inDeg[v]++;
            addEdge(u, v);
        }
        for (int i = 1; i <= n; i++) {
            cur[i] = head[i];
        }
    }

    static int directedStart() {
        int start = -1, end = -1;
        for (int i = 1; i <= n; i++) {
            int v = outDeg[i] - inDeg[i];
            if (v < -1 || v > 1 || (v == 1 && start != -1) || (v == -1 && end != -1)) {
                return -1;
            }
            if (v == 1) {
                start = i;
            }
            if (v == -1) {
                end = i;
            }
        }
        if ((start == -1) ^ (end == -1)) {
            return -1;
        }
        if (start != -1) {
            return start;
        }
        for (int i = 1; i <= n; i++) {
            if (outDeg[i] > 0) {
                return i;
            }
        }
        return -1;
    }

    static void euler(int u) {
        for (int e = cur[u]; e > 0; e = cur[u]) {
            cur[u] = nxt[e];
            euler(to[e]);
        }
        path[++cntp] = u;
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        m = (int)pairs.size();
        pair = &pairs;
        prepare();
        connect();
        int start = directedStart();
        if (start == -1) {
            return {};
        }
        euler(start);
        if (cntp != m + 1) {
            return {};
        }
        vector<vector<int>> ans(m, vector<int>(2));
        for (int i = 0, j = cntp; i < m; i++, j--) {
            ans[i][0] = sortv[path[j]];
            ans[i][1] = sortv[path[j - 1]];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 题目样例：[[5,1],[4,5],[11,9],[9,4]]
    // 期望输出：[[11,9],[9,4],[4,5],[5,1]]
    vector<vector<int>> pairs = { {5, 1}, {4, 5}, {11, 9}, {9, 4} };
    Solution sol;
    vector<vector<int>> ans = sol.validArrangement(pairs);
    if (ans.empty()) {
        cout << "空（无解）\n";
    } else {
        for (size_t i = 0; i < ans.size(); i++) {
            cout << "[" << ans[i][0] << "," << ans[i][1] << "]";
            if (i + 1 < ans.size()) {
                cout << " ";
            }
        }
        cout << "\n";
    }
    return 0;
}
#endif