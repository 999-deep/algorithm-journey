// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code05_TransportPlan3
// 题目：运输计划，C++版，递归不用改迭代  P2680 [NOIP2015 提高组] 运输计划
//   有n个节点，给定n-1条边使其连接成一棵树，每条边有正数边权
//   给定很多运输计划，每个运输计划(a,b)表示从a去往b
//   每个运输计划的代价就是沿途边权和，运输计划之间完全互不干扰
//   你只能选择一条边，将其边权变成0
//   你的目的是让所有运输计划代价的最大值尽量小
//   返回所有运输计划代价的最大值最小能是多少
// 题目链接：https://www.luogu.com.cn/problem/P2680
// 原文件  ：src/class122/Code05_TransportPlan3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TransportPlan3.cpp -o Code05_TransportPlan3
// 说明    ：如下实现是C++的版本，C++版本和java版本逻辑完全一样
//           提交如下代码，可以通过所有测试用例
// ============================================================
//
// 注意：原 Java 文件 Code05_TransportPlan3.java 的正文本身就是一段
// 「被整段注释掉的 C++ 代码」（原作者直接贴的 C++ 版本）。
// 为了不丢失原作者留下的内容，下面先原样保留那段注释，
// 再把它转成 struct Code05_TransportPlan3 的形式，使其能独立编译。
//
// ===== 以下为原文件注释块，原样保留 =====
//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAXN = 300001;
//const int MAXM = 300001;
//int n, m;
//int num[MAXN];
//int headEdge[MAXN];
//int edgeNext[MAXN << 1];
//int edgeTo[MAXN << 1];
//int edgeWeight[MAXN << 1];
//int tcnt;
//int headQuery[MAXN];
//int queryNext[MAXM << 1];
//int queryTo[MAXM << 1];
//int queryIndex[MAXM << 1];
//int qcnt;
//bool visited[MAXN];
//int unionfind[MAXN];
//int quesu[MAXM];
//int quesv[MAXM];
//int dist[MAXN];
//int lca[MAXM];
//int cost[MAXM];
//int maxCost;
//int atLeast;
//int beyond;
//
//void build() {
//    tcnt = 1;
//    qcnt = 1;
//    for(int i = 1; i <= n; i++) {
//        headEdge[i] = 0;
//        headQuery[i] = 0;
//        visited[i] = false;
//        unionfind[i] = i;
//    }
//    maxCost = 0;
//}
//
//void addEdge(int u, int v, int w) {
//    edgeNext[tcnt] = headEdge[u];
//    edgeTo[tcnt] = v;
//    edgeWeight[tcnt] = w;
//    headEdge[u] = tcnt++;
//}
//
//void addQuery(int u, int v, int i) {
//    queryNext[qcnt] = headQuery[u];
//    queryTo[qcnt] = v;
//    queryIndex[qcnt] = i;
//    headQuery[u] = qcnt++;
//}
//
//int find(int i) {
//    if(i != unionfind[i]) {
//        unionfind[i] = find(unionfind[i]);
//    }
//    return unionfind[i];
//}
//
//void tarjan(int u, int f, int w) {
//    visited[u] = true;
//    dist[u] = dist[f] + w;
//    for(int e = headEdge[u]; e != 0; e = edgeNext[e]) {
//        int v = edgeTo[e];
//        if(v != f) {
//            tarjan(v, u, edgeWeight[e]);
//        }
//    }
//    for(int e = headQuery[u]; e != 0; e = queryNext[e]) {
//        int v = queryTo[e];
//        if(visited[v]) {
//            int i = queryIndex[e];
//            lca[i] = find(v);
//            cost[i] = dist[u] + dist[v] - 2 * dist[lca[i]];
//            maxCost = max(maxCost, cost[i]);
//        }
//    }
//    unionfind[u] = f;
//}
//
//bool dfs(int u, int f, int w) {
//    for(int e = headEdge[u]; e != 0; e = edgeNext[e]) {
//        int v = edgeTo[e];
//        if(v != f) {
//            if(dfs(v, u, edgeWeight[e])) {
//                return true;
//            }
//        }
//    }
//    for(int e = headEdge[u]; e != 0; e = edgeNext[e]) {
//        int v = edgeTo[e];
//        if(v != f) {
//            num[u] += num[v];
//        }
//    }
//    return (num[u] == beyond && w >= atLeast);
//}
//
//bool f(int limit) {
//    atLeast = maxCost - limit;
//    for(int i = 1; i <= n; i++) {
//        num[i] = 0;
//    }
//    beyond = 0;
//    for(int i = 1; i <= m; i++) {
//        if(cost[i] > limit) {
//            num[quesu[i]]++;
//            num[quesv[i]]++;
//            num[lca[i]] -= 2;
//            beyond++;
//        }
//    }
//    if(beyond == 0) return true;
//    return dfs(1, 0, 0);
//}
//
//int compute() {
//    tarjan(1, 0, 0);
//    int l = 0;
//    int r = maxCost;
//    int ans = 0;
//    while(l <= r) {
//        int mid = (l + r) / 2;
//        if(f(mid)) {
//            ans = mid;
//            r = mid - 1;
//        } else {
//            l = mid + 1;
//        }
//    }
//    return ans;
//}
//
//int main(){
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    cin >> n;
//    build();
//    cin >> m;
//    for(int i = 1; i < n; i++){
//        int u,v,w;
//        cin >> u >> v >> w;
//        addEdge(u,v,w);
//        addEdge(v,u,w);
//    }
//    for(int i = 1; i <= m; i++){
//        int u,v;
//        cin >> u >> v;
//        quesu[i] = u;
//        quesv[i] = v;
//        addQuery(u,v,i);
//        addQuery(v,u,i);
//    }
//    cout << compute() << "\n";
//    return 0;
//}
// ===== 原文件注释块结束 =====

#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_TransportPlan3 {

    inline static int MAXN = 300001;

    inline static int MAXM = 300001;

    inline static int n, m;

    inline static int num[300001];

    inline static int headEdge[300001];

    inline static int edgeNext[300001 << 1];

    inline static int edgeTo[300001 << 1];

    inline static int edgeWeight[300001 << 1];

    inline static int tcnt;

    inline static int headQuery[300001];

    inline static int queryNext[300001 << 1];

    inline static int queryTo[300001 << 1];

    inline static int queryIndex[300001 << 1];

    inline static int qcnt;

    inline static bool visited[300001];

    inline static int unionfind[300001];

    inline static int quesu[300001];

    inline static int quesv[300001];

    // 原注释块里叫 dist，这里保留原块里的命名
    inline static int dist[300001];

    inline static int lca[300001];

    inline static int cost[300001];

    inline static int maxCost;

    inline static int atLeast;

    inline static int beyond;

    static void build() {
        tcnt = 1;
        qcnt = 1;
        for (int i = 1; i <= n; i++) {
            headEdge[i] = 0;
            headQuery[i] = 0;
            visited[i] = false;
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
        dist[u] = dist[f] + w;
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
                cost[i] = dist[u] + dist[v] - 2 * dist[lca[i]];
                maxCost = max(maxCost, cost[i]);
            }
        }
        unionfind[u] = f;
    }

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
        return (num[u] == beyond && w >= atLeast);
    }

    static bool f(int limit) {
        atLeast = maxCost - limit;
        for (int i = 1; i <= n; i++) {
            num[i] = 0;
        }
        beyond = 0;
        for (int i = 1; i <= m; i++) {
            if (cost[i] > limit) {
                num[quesu[i]]++;
                num[quesv[i]]++;
                num[lca[i]] -= 2;
                beyond++;
            }
        }
        if (beyond == 0) {
            return true;
        }
        return dfs(1, 0, 0);
    }

    static int compute() {
        tarjan(1, 0, 0);
        int l = 0;
        int r = maxCost;
        int ans = 0;
        while (l <= r) {
            int mid = (l + r) / 2;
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
    cin >> Code05_TransportPlan3::n;
    Code05_TransportPlan3::build();
    cin >> Code05_TransportPlan3::m;
    for (int i = 1, u, v, w; i < Code05_TransportPlan3::n; i++) {
        cin >> u >> v >> w;
        Code05_TransportPlan3::addEdge(u, v, w);
        Code05_TransportPlan3::addEdge(v, u, w);
    }
    for (int i = 1, u, v; i <= Code05_TransportPlan3::m; i++) {
        cin >> u >> v;
        Code05_TransportPlan3::quesu[i] = u;
        Code05_TransportPlan3::quesv[i] = v;
        Code05_TransportPlan3::addQuery(u, v, i);
        Code05_TransportPlan3::addQuery(v, u, i);
    }
    cout << Code05_TransportPlan3::compute() << '\n';
    return 0;
}
#endif