// ============================================================
// 第 199 集【必备】基环树 · FollowUp1
// 题目：有向图的基环树找环（课上没讲，补充内容，无对应题库）
//   前面所有题都是无向图：边是双向的，所以在 dfn 小的一端看到回边就能
//   认出环（dfn[u] < dfn[v]）。有向图不行——环的末尾 d 到入口 a 有边，
//   但 a 到 d 不一定有边，d 根本不在 a 的邻居表里。
//   所以有向图把判断时机放在「环的末尾」：u 有一条边指向还在递归路径上
//   的 v，说明 v 是入口、u 是末尾，顺着 from 就找回整条环。
// 原文件  ：src/class199/FollowUp1.java
// 编译    ：g++ -std=c++17 -O2 -Wall FollowUp1.cpp -o FollowUp1
// 说明    ：原文件只有 dfs，没有建图和 main（课上由调用方建图）。
//           这里补一个 addEdge 和一段 main 自测入口，读 n m + m 条有向边，
//           输出环上的点。递归深度 O(n)，按课程要求保留递归。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct FollowUp1 {

    static const int MAXN = 100001;

    // 建图
    inline static int head[MAXN];
    inline static int nxt[MAXN];
    inline static int to[MAXN];
    inline static int cntg;

    // 0表示没访问过，1表示在递归路径上，2表示递归执行完了
    inline static int state[MAXN];

    // 记录每个点在递归路径的前一个节点
    inline static int from[MAXN];

    // 标记环上节点
    inline static bool cycle[MAXN];

    // 原文件没有这个函数，补上只为了 main 能建图
    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 返回值表示是否找到了环
    static bool dfs(int u) {
        state[u] = 1;
        bool find = false;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (state[v] == 0) {
                from[v] = u;
                if (dfs(v)) {
                    find = true;
                }
            } else if (state[v] == 1) {
                // u -> v，此时v在递归路径上，说明发现了环
                // v是入环节点，u是环末尾点，利用from得到整个环
                // 这里执行的操作是标记环上节点，当然也可以生成环的其他信息
                cycle[v] = true;
                for (int i = u; i != v; i = from[i]) {
                    cycle[i] = true;
                }
                find = true;
            }
            if (find) {
                break;
            }
        }
        state[u] = 2;
        return find;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = FollowUp1;
    int n, m;
    cin >> n >> m;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
    }
    // 扫过所有节点，没访问过的去调用 dfs，直到环被找到
    for (int i = 1; i <= n; i++) {
        if (C::state[i] == 0) {
            C::dfs(i);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (C::cycle[i]) {
            cout << i << " ";
        }
    }
    cout << '\n';
    return 0;
}
#endif