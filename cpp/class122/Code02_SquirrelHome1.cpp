// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  Code02_SquirrelHome1
// 题目：松鼠的新家(递归版)  P3258 [JLOI2014] 松鼠的新家
//   有n个节点形成一棵树
//   给定一个由点编号组成的数组，表示松鼠依次要去往的地点
//   松鼠每走到一个节点都必须拿一个糖果，否则松鼠就停止前进
//   松鼠来到最后一个地点时不需要吃糖果
//   打印每个节点上至少准备多少糖果才能让松鼠依次走完数组里的节点
// 题目链接：https://www.luogu.com.cn/problem/P3258
// 原文件  ：src/class122/Code02_SquirrelHome1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SquirrelHome1.cpp -o Code02_SquirrelHome1
// 说明    ：提交洛谷时请把类名改成 "Main"
//           C++这么写能通过，java会因为递归层数太多而爆栈
//           java能通过的写法参考本节课Code02_SquirrelHome2文件
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SquirrelHome1 {

    inline static int MAXN = 300001;

    // 依次去往节点的顺序
    inline static int travel[300001];

    // 每个节点需要分配多少糖果
    inline static int num[300001];

    // 链式前向星建图
    inline static int headEdge[300001];

    inline static int edgeNext[300001 << 1];

    inline static int edgeTo[300001 << 1];

    inline static int tcnt;

    // 以下结构都是tarjan算法所需要的
    inline static int headQuery[300001];

    inline static int queryNext[300001 << 1];

    inline static int queryTo[300001 << 1];

    inline static int queryIndex[300001 << 1];

    inline static int qcnt;

    inline static bool visited[300001];

    // unionfind数组是tarjan算法专用的并查集结构
    inline static int unionfind[300001];

    // father数组不用作并查集，就是记录每个节点的父亲节点
    inline static int father[300001];

    // ans数组是tarjan算法的输出结果，记录每次旅行两端点的最低公共祖先
    inline static int ans[300001];

    static void build(int n) {
        fill(num + 1, num + n + 1, 0);
        tcnt = qcnt = 1;
        fill(headEdge + 1, headEdge + n + 1, 0);
        fill(headQuery + 1, headQuery + n + 1, 0);
        fill(visited + 1, visited + n + 1, false);
        for (int i = 1; i <= n; i++) {
            unionfind[i] = i;
        }
    }

    static void addEdge(int u, int v) {
        edgeNext[tcnt] = headEdge[u];
        edgeTo[tcnt] = v;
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

    static void tarjan(int u, int f) {
        visited[u] = true;
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                tarjan(v, u);
            }
        }
        for (int e = headQuery[u], v; e != 0; e = queryNext[e]) {
            v = queryTo[e];
            if (visited[v]) {
                ans[queryIndex[e]] = find(v);
            }
        }
        unionfind[u] = f;
        father[u] = f;
    }

    static void dfs(int u, int f) {
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                dfs(v, u);
            }
        }
        for (int e = headEdge[u], v; e != 0; e = edgeNext[e]) {
            v = edgeTo[e];
            if (v != f) {
                num[u] += num[v];
            }
        }
    }

    static void compute(int n) {
        tarjan(1, 0);
        for (int i = 1, u, v, lca, lcafather; i < n; i++) {
            u = travel[i];
            v = travel[i + 1];
            lca = ans[i];
            lcafather = father[lca];
            num[u]++;
            num[v]++;
            num[lca]--;
            num[lcafather]--;
        }
        dfs(1, 0);
        for (int i = 2; i <= n; i++) {
            num[travel[i]]--;
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    Code02_SquirrelHome1::build(n);
    for (int i = 1; i <= n; i++) {
        cin >> Code02_SquirrelHome1::travel[i];
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        Code02_SquirrelHome1::addEdge(u, v);
        Code02_SquirrelHome1::addEdge(v, u);
    }
    for (int i = 1; i < n; i++) {
        Code02_SquirrelHome1::addQuery(Code02_SquirrelHome1::travel[i], Code02_SquirrelHome1::travel[i + 1], i);
        Code02_SquirrelHome1::addQuery(Code02_SquirrelHome1::travel[i + 1], Code02_SquirrelHome1::travel[i], i);
    }
    Code02_SquirrelHome1::compute(n);
    for (int i = 1; i <= n; i++) {
        cout << Code02_SquirrelHome1::num[i] << '\n';
    }
    return 0;
}
#endif