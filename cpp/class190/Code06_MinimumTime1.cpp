// ============================================================
// 第 190 集 缩点 + 动态规划  ·  Code06_MinimumTime1
// 题目：缩点最短路 · 洛谷 P2169 正则表达式
//   n 点 m 边有向图，边权非负；同一个强连通分量内互相到达的代价视为 0。
//   求 1 号点到 n 号点的最小边权和，不可达输出 -1。
// 题目链接：https://www.luogu.com.cn/problem/P2169
// 原文件  ：src/class190/Code06_MinimumTime1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MinimumTime1.cpp -o Code06
// 说明    ：缩点建 DAG 后跑堆优化 Dijkstra；SCC 内部代价 0 这个条件
//          在缩点这一步就自动消化掉了（内部边根本不进新图）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 小根堆的结点：按 cost 升序（priority_queue 默认大根堆，所以比较符反过来写）
struct Node {
    int x, cost;
    bool operator<(const Node &other) const {
        return cost > other.cost;
    }
};

struct Code06_MinimumTime1 {

    static const int MAXN = 200001;
    static const int MAXM = 1000001;
    static const int INF = 1000000001;
    inline static int n, m;

    inline static int a[MAXM];
    inline static int b[MAXM];
    inline static int val[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int weight[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccCnt;

    inline static int dist[MAXN];
    inline static bool vis[MAXN];
    inline static priority_queue<Node> heap;

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stackArr[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int uu, int st, int ee) {
        stackArr[stacksize][0] = uu;
        stackArr[stacksize][1] = st;
        stackArr[stacksize][2] = ee;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stackArr[stacksize][0];
        status = stackArr[stacksize][1];
        e = stackArr[stacksize][2];
    }

    static void addEdge(int uu, int v, int w) {
        nxt[++cntg] = head[uu];
        to[cntg] = v;
        weight[cntg] = w;
        head[uu] = cntg;
    }

    // 递归版，java 会爆栈，C++ 深链也要加大栈
    static void tarjan1(int uu) {
        dfn[uu] = low[uu] = ++cntd;
        sta[++top] = uu;
        for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
            int v = to[ee];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[uu] = min(low[uu], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[uu] = min(low[uu], dfn[v]);
                }
            }
        }
        if (dfn[uu] == low[uu]) {
            sccCnt++;
            int popv;
            do {
                popv = sta[top--];
                belong[popv] = sccCnt;
            } while (popv != uu);
        }
    }

    // 迭代版
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                }
                if (status == 1 && belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            } else {
                if (dfn[u] == low[u]) {
                    sccCnt++;
                    int popv;
                    do {
                        popv = sta[top--];
                        belong[popv] = sccCnt;
                    } while (popv != u);
                }
            }
        }
    }

    static void condense() {
        cntg = 0;
        for (int i = 1; i <= sccCnt; i++) {
            head[i] = 0;
        }
        for (int i = 1; i <= m; i++) {
            int scc1 = belong[a[i]];
            int scc2 = belong[b[i]];
            if (scc1 > 0 && scc2 > 0 && scc1 != scc2) {
                addEdge(scc1, scc2, val[i]);
            }
        }
    }

    static int dijkstra() {
        for (int i = 1; i <= sccCnt; i++) {
            dist[i] = INF;
            vis[i] = false;
        }
        dist[belong[1]] = 0;
        heap.push(Node{belong[1], 0});
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int uu = cur.x;
            int d = cur.cost;
            if (!vis[uu]) {
                vis[uu] = true;
                for (int ee = head[uu]; ee > 0; ee = nxt[ee]) {
                    int v = to[ee];
                    int w = weight[ee];
                    if (!vis[v] && dist[v] > d + w) {
                        dist[v] = d + w;
                        heap.push(Node{v, dist[v]});
                    }
                }
            }
        }
        return dist[belong[n]];
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_MinimumTime1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i] >> C::val[i];
        C::addEdge(C::a[i], C::b[i], C::val[i]);
    }
    // C::tarjan1(1);
    C::tarjan2(1);
    if (C::belong[C::n] == 0) {
        cout << -1 << '\n';
    } else {
        C::condense();
        int ans = C::dijkstra();
        cout << ans << '\n';
    }
    return 0;
}
#endif