// ============================================================
// 第 211 集【挺难】网络流经典模型（Dinic 最大流） · Code02_QuestionBank1
// 题目：试题库 · 洛谷 P2763
//   k 种题型各需若干题，q 道题各属于若干题型；每题最多用一次且只能计入一种题型。
//   无解输出 No Solution!，有解按题型输出分到的题号。
// 题目链接：https://www.luogu.com.cn/problem/P2763
// 原文件  ：src/class211/Code02_QuestionBank1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_QuestionBank1.cpp -o Code02
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 试题库
// 2 <= k <= 20   k <= q <= 1000

struct Code02_QuestionBank1 {

    static const int MAXN = 2001;
    static const int MAXM = 30001;
    static const int INF = 1 << 30;
    inline static int n;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int limit[MAXM << 1];
    inline static int cntg;

    inline static int dis[MAXN];
    inline static int que[MAXN];
    inline static int cur[MAXN];

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        limit[cntg] = w;
        head[u] = cntg;
    }

    static void bfs(int s) {
        for (int i = 1; i <= n; i++) {
            dis[i] = n;
            cur[i] = head[i];
        }
        dis[s] = 0;
        int l = 1, r = 0;
        que[++r] = s;
        while (l <= r) {
            int u = que[l++];
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                int lim = limit[e];
                if (dis[v] == n && lim > 0) {
                    dis[v] = dis[u] + 1;
                    que[++r] = v;
                }
            }
        }
    }

    static int dfs(int u, int rest, int t) {
        if (u == t) {
            return rest;
        }
        int flow = 0;
        for (int e = cur[u]; e > 0 && rest > 0; e = nxt[e]) {
            cur[u] = e;
            int v = to[e];
            int lim = limit[e];
            if (dis[u] + 1 == dis[v] && lim > 0) {
                int k = dfs(v, min(rest, lim), t);
                flow += k;
                rest -= k;
                limit[e] -= k;
                limit[e ^ 1] += k;
            }
        }
        return flow;
    }

    static int maxflow(int s, int t) {
        int flow = 0;
        bfs(s);
        while (dis[t] != n) {
            flow += dfs(s, INF, t);
            bfs(s);
        }
        return flow;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_QuestionBank1;
    int k, q;
    if (!(cin >> k >> q)) {
        return 0;
    }
    // 题型 i 的节点编号为 i，题目 i 的节点编号为 i + k
    C::n = k + q;
    int s = ++C::n;
    int t = ++C::n;
    C::cntg = 1;
    int sum = 0;
    for (int i = 1, need; i <= k; i++) {
        cin >> need;
        sum += need;
        // 源点连向题型，容量 need，表示该题型的题目数量最大为 need
        C::addEdge(s, i, need);
        C::addEdge(i, s, 0);
    }
    for (int i = 1, p; i <= q; i++) {
        // 每道题目最多选用一次，所以题目节点到汇点的容量为 1
        C::addEdge(i + k, t, 1);
        C::addEdge(t, i + k, 0);
        // 第 i 道题目属于 p 种题型
        cin >> p;
        for (int j = 1, u; j <= p; j++) {
            cin >> u;
            // 题型 u 连向题目 i，表示题目 i 计入题型 u
            C::addEdge(u, i + k, 1);
            C::addEdge(i + k, u, 0);
        }
    }
    // 最大流达到总需求，说明每种题型都恰好选够
    if (C::maxflow(s, t) != sum) {
        cout << "No Solution!" << '\n';
    } else {
        for (int i = 1; i <= k; i++) {
            cout << i << ": ";
            for (int e = C::head[i]; e > 0; e = C::nxt[e]) {
                int v = C::to[e];
                int problem = v - k;
                // 题号范围合法，反向边剩余容量 > 0，说明这道题计入了题型 i
                if (problem >= 1 && problem <= q && C::limit[e ^ 1] > 0) {
                    cout << problem << ' ';
                }
            }
            cout << '\n';
        }
    }
    return 0;
}
#endif