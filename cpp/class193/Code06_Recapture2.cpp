// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code06_Recapture2
// 题目：夺回据点 · LeetCode 神秘题 s5kipK
//   与 Code06_Recapture1 同一题，这里是原作者给的 C++ 版。
// 题目链接：https://leetcode.cn/problems/s5kipK/
// 原文件  ：src/class193/Code06_Recapture2.java
//           （原文件是注释掉的 C++ 版，这里还原并补上 main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Recapture2.cpp -o Code06_2
// 说明    ：LeetCode 模式，提交时只提交 Solution 类。
//           原版成员是普通成员（对象很大），这里改成 static，
//           否则在 main 里栈上建 Solution 会直接爆栈。
//           本地 main 读入：n m / n 个点权 / m 行 0 基边，输出答案。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_Recapture2 {

    struct Solution {

        static const int MAXN = 100001;

        static const int MAXM = 100001;

        inline static int n, m;

        inline static int head[MAXN];
        inline static int nxt[MAXM << 1];
        inline static int to[MAXM << 1];
        inline static int cntg;

        inline static int dfn[MAXN];
        inline static int low[MAXN];
        inline static int cntd;

        inline static int sta[MAXN];
        inline static int top;

        inline static bool cutVertex[MAXN];
        inline static vector<vector<int>> vbccArr;

        static void prepare() {
            cntg = cntd = top = 0;
            for (int i = 1; i <= n; i++) {
                head[i] = dfn[i] = low[i] = 0;
                cutVertex[i] = false;
            }
            vbccArr.clear();
        }

        static void addEdge(int u, int v) {
            nxt[++cntg] = head[u];
            to[cntg] = v;
            head[u] = cntg;
        }

        static void tarjan(int u, bool root) {
            dfn[u] = low[u] = ++cntd;
            sta[++top] = u;
            int son = 0;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (dfn[v] == 0) {
                    son++;
                    tarjan(v, false);
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u]) {
                        if (!root || son >= 2) {
                            cutVertex[u] = true;
                        }
                        vector<int> list;
                        list.push_back(u);
                        int pv;
                        do {
                            pv = sta[top--];
                            list.push_back(pv);
                        } while (pv != v);
                        vbccArr.push_back(list);
                    }
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }

        static long long minimumCost(vector<int>& cost, vector<vector<int>>& roads) {
            n = (int) cost.size();
            m = (int) roads.size();
            prepare();
            for (int i = 0; i < m; i++) {
                int u = roads[i][0] + 1;
                int v = roads[i][1] + 1;
                addEdge(u, v);
                addEdge(v, u);
            }
            tarjan(1, true);
            long long ans = 0;
            if (vbccArr.size() == 1) {
                ans = LLONG_MAX;
                for (int i = 0; i < n; i++) {
                    ans = min(ans, (long long) cost[i]);
                }
            } else {
                int maxVal = INT_MIN;
                for (vector<int>& vbcc : vbccArr) {
                    int cut = 0;
                    int val = INT_MAX;
                    for (int cur : vbcc) {
                        if (cutVertex[cur]) {
                            cut++;
                        } else {
                            val = min(val, cost[cur - 1]);
                        }
                    }
                    if (cut == 1) {
                        ans += val;
                        maxVal = max(maxVal, val);
                    }
                }
                ans -= maxVal;
            }
            return ans;
        }

    };

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using S = Code06_Recapture2::Solution;
    while (cin >> S::n) {
        cin >> S::m;
        vector<int> cost(S::n);
        for (int i = 0; i < S::n; i++) {
            cin >> cost[i];
        }
        vector<vector<int>> roads(S::m, vector<int>(2));
        for (int i = 0; i < S::m; i++) {
            cin >> roads[i][0] >> roads[i][1];
        }
        if (S::n == 1) {
            // 退化情形（题目一般保证 n >= 2）：作者的 Solution 不处理孤立点，本地 main 兜一下
            cout << cost[0] << "\n";
            continue;
        }
        cout << S::minimumCost(cost, roads) << "\n";
    }
    return 0;
}
#endif