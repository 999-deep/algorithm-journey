// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code06_Recapture1
// 题目：夺回据点 · LeetCode 神秘题 s5kipK（2024 春赛）
//   n 个据点、m 条双向道路，图连通；cost[i] 是夺取据点 i 的花费。
//   夺取一个据点后，再夺取与它相邻的据点不花钱。
//   任何时刻，尚未夺取的据点必须仍在同一个连通块里。
//   求夺取全部据点的最小总花费。
// 题目链接：https://leetcode.cn/problems/s5kipK/
// 原文件  ：src/class193/Code06_Recapture1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Recapture1.cpp -o Code06_1
// 说明    ：LeetCode 模式，提交时只提交 Solution 结构体（及其静态成员）。
//           本地 main 读入：n m / n 个点权 / m 行 0 基边，输出答案。
//           本文件对应原 java 版，Tarjan 用递归写法（n <= 10^5，
//           递归深度最多 10^5 层，本地测试没问题；真交题时注意栈）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_Recapture1 {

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

        // Tarjan 求割点 + 点双，一遍出结果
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
            for (int i = 0, u, v; i < m; i++) {
                u = roads[i][0] + 1;
                v = roads[i][1] + 1;
                addEdge(u, v);
                addEdge(v, u);
            }
            tarjan(1, true);
            long long ans = 0;
            if (vbccArr.size() == 1) {
                // 整张图一个点双：随便挑最便宜的一个点先手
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
                    // 只含一个割点的点双是"叶子块"，必须先手拿一个非割点
                    if (cut == 1) {
                        ans += val;
                        maxVal = max(maxVal, val);
                    }
                }
                // 最后拿的那个叶子块可以借前面已夺取的点白嫖，省掉最贵的一个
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
    using S = Code06_Recapture1::Solution;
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