// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code05_TransportPlan1
// 题目：运输计划（java递归版）  P2680 [NOIP2015 提高组] 运输计划
//   有n个节点，给定n-1条边使其连接成一棵树，每条边有正数边权
//   给定很多运输计划，每个运输计划(a,b)表示从a去往b
//   每个运输计划的代价就是沿途边权和，运输计划之间完全互不干扰
//   你只能选择一条边，将其边权变成0
//   你的目的是让所有运输计划代价的最大值尽量小
//   返回所有运输计划代价的最大值最小能是多少
// 题目链接：https://www.luogu.com.cn/problem/P2680
// 原文件  ：src/class122/Code05_TransportPlan1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TransportPlan1.cpp -o Code05_TransportPlan1
// 说明    ：提交洛谷时请把类名改成 "Main"
//           C++这么写能通过，java会因为递归层数太多而爆栈
//           本节课Code05_TransportPlan3文件就是C++的实现
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_TransportPlan1 {

    inline static int MAXN = 300001;

    inline static int MAXM = 300001;

    inline static int n;

    inline static int m;

    // num[i] : i节点和其父节点的边，有多少代价>=limit的运输计划用到
    inline static int num[300001];

    // 链式前向星建图需要
    inline static int headEdge[300001];

    inline static int edgeNext[300001 << 1];

    inline static int edgeTo[300001 << 1];

    inline static int edgeWeight[300001 << 1];

    inline static int tcnt;

    // tarjan算法需要
    inline static int headQuery[300001];

    inline static int queryNext[300001 << 1];

    inline static int queryTo[300001 << 1];

    inline static int queryIndex[300001 << 1];

    inline static int qcnt;

    inline static bool visited[300001];

    inline static int unionfind[300001];

    inline static int quesu[300001];

    inline static int quesv[300001];

    // distance[i] : 头节点到i号点的距离，tarjan算法过程中更新
    inline static int distance[300001];

    // lca[i] : 第i号运输计划的两端点lca，tarjan算法过程中更新
    inline static int lca[300001];

    // cost[i] : 第i号运输计划代价是多少，tarjan算法过程中更新
    inline static int cost[300001];

    // 所有运输计划的最大代价，tarjan算法过程中更新
    inline static int maxCost;

    static void build() {
        tcnt = qcnt = 1;
        fill(headEdge + 1, headEdge + n + 1, 0);
        fill(headQuery + 1, headQuery + n + 1, 0);
        fill(visited + 1, visited + n + 1, false);
        for (int i = 1; i <= n; i++) {
            unionfind[i] = i;
        }
        maxCost = 0;
    }

    static void addEdge(int u, int v, int w) {
        edgeNext[tcnt] = headEdge[u];
        edgeTo[tcnt] = v;
        edgeWeight[tcnt] = w;
        headEdge[u] = tcnt++;
    }

    static void addQuery(int u, int v, int i) {
        queryNext[qcnt] = headQuery[u];
        queryTo[qcnt] = v;
        queryIndex[qcnt] = i;
        headQuery[u] = qcnt++;
    }

    static int find(int i) {
        if (i != unionfind[i]) {
            unionfind[i] = find(unionfind[i]);
        }
        return unionfind[i];
    }

    static void tarjan(int u, int f, int w) {
        visited[u] = true;
        distance[u] = distance[f] + w;
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                tarjan(v, u, edgeWeight[e]);
            }
        }
        for (int e = headQuery[u], v, i; e != 0; e = queryNext[e]) {
            v = queryTo[e];
            if (visited[v]) {
                i = queryIndex[e];
                lca[i] = find(v);
                cost[i] = distance[u] + distance[v] - 2 * distance[lca[i]];
                maxCost = max(maxCost, cost[i]);
            }
        }
        unionfind[u] = f;
    }

    // 只能把一条边的权值变成0
    // 还要求每个运输计划的代价都要<=limit
    // 返回能不能做到
    static bool f(int limit) {
        atLeast = maxCost - limit;
        fill(num + 1, num + n + 1, 0);
        beyond = 0;
        for (int i = 1; i <= m; i++) {
            if (cost[i] > limit) {
                num[quesu[i]]++;
                num[quesv[i]]++;
                num[lca[i]] -= 2;
                beyond++;
            }
        }
        return beyond == 0 || dfs(1, 0, 0);
    }

    // 至少要减少多少边权
    inline static int atLeast;

    // 超过要求的运输计划有几个
    inline static int beyond;

    static bool dfs(int u, int f, int w) {
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                if (dfs(v, u, edgeWeight[e])) {
                    return true;
                }
            }
        }
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                num[u] += num[v];
            }
        }
        return num[u] == beyond && w >= atLeast;
    }

    static int compute() {
        tarjan(1, 0, 0);
        int l = 0, r = maxCost, mid;
        int ans = 0;
        while (l <= r) {
            mid = (l + r) / 2;
            if (f(mid)) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code05_TransportPlan1::n;
    Code05_TransportPlan1::build();
    cin >> Code05_TransportPlan1::m;
    for (int i = 1, u, v, w; i < Code05_TransportPlan1::n; i++) {
        cin >> u >> v >> w;
        Code05_TransportPlan1::addEdge(u, v, w);
        Code05_TransportPlan1::addEdge(v, u, w);
    }
    for (int i = 1, u, v; i <= Code05_TransportPlan1::m; i++) {
        cin >> u >> v;
        Code05_TransportPlan1::quesu[i] = u;
        Code05_TransportPlan1::quesv[i] = v;
        Code05_TransportPlan1::addQuery(u, v, i);
        Code05_TransportPlan1::addQuery(v, u, i);
    }
    cout << Code05_TransportPlan1::compute() << '\n';
    return 0;
}
#endif