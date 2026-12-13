// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code03_Arrangement2
// 题目：合法排列数对 · LeetCode 2097 Valid Arrangement of Pairs
//   本文件对应原 java 里「C++ 版」的那份代码，逻辑与 Code03_Arrangement1
//   完全一样，区别是数组按原 C++ 版做成 Solution 的普通成员，所以 main 里
//   必须 new 到堆上（9 个 20 万大小的数组，直接放栈会爆）。
// 题目链接：https://leetcode.cn/problems/valid-arrangement-of-pairs/
// 原文件  ：src/class188/Code03_Arrangement2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Arrangement2.cpp -o Code03_2
// 说明    ：方法题（LeetCode 的 Solution 类），main 跑题目样例。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    static constexpr int MAXN = 200001;

    int n, m;
    vector<vector<int>>* pair;
    int sortv[MAXN];

    int head[MAXN];
    int nxt[MAXN];
    int to[MAXN];
    int cntg;

    int cur[MAXN];
    int outDeg[MAXN];
    int inDeg[MAXN];

    int path[MAXN];
    int cntp;

    void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 离散化后找 num 的排名（1 基），区间非负，>> 1 与 java 的 >>> 1 等价
    int kth(int num) {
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

    void prepare() {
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

    void connect() {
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

    int directedStart() {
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

    void euler(int u) {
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
    // 对象里有 9 个 MAXN 大小的数组，放栈上约 7MB，必须 new 到堆
    Solution* sol = new Solution();
    vector<vector<int>> ans = sol->validArrangement(pairs);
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
    delete sol;
    return 0;
}
#endif