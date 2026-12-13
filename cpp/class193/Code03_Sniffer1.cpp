// ============================================================
// 第 193 集  割点与点双连通分量  ·  Code03_Sniffer1
// 题目：嗅探器 · 洛谷 P5058 [ZJOI2004] 嗅探器
//   给定 n 个点、m 条边的无向连通图，再给两个点 a、b。
//   若删掉某个点（不含 a、b）能让 a 与 b 不连通，称其为关键点。
//   输出编号最小的关键点，不存在输出 "No solution"。
// 题目链接：https://www.luogu.com.cn/problem/P5058
// 原文件  ：src/class193/Code03_Sniffer1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Sniffer1.cpp -o Code03_1
// 说明    ：ACM 模式，边表以 "0 0" 结束，最后一行是 a b；
//           提交时类名改 Main。main 调迭代版 tarjan2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_Sniffer1 {

    static const int MAXN = 200001;

    static const int MAXM = 500001;

    inline static int n, a, b;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static bool isKey[MAXN];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][3];
    inline static int u, status, e;
    inline static int stacksize;

    static void push(int u, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = status;
        stack[stacksize][2] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        status = stack[stacksize][1];
        e = stack[stacksize][2];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版
    // 从 a 出发做 Tarjan。u 是关键点要同时满足：
    //   1) u 是割点：存在儿子 v 使 low[v] >= dfn[u]
    //   2) u 不是 a、b 本身
    //   3) b 在 v 这棵子树里：dfn[b] >= dfn[v]
    //      （否则删掉 u 也切不断 a 和 b）
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u] && u != a && u != b && dfn[b] >= dfn[v]) {
                    isKey[u] = true;
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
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
                e = head[u];
            } else {
                v = to[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u] && u != a && u != b && dfn[b] >= dfn[v]) {
                        isKey[u] = true;
                    }
                } else {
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
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_Sniffer1;
    cin >> C::n;
    int u, v;
    cin >> u >> v;
    while (u != 0 || v != 0) {
        C::addEdge(u, v);
        C::addEdge(v, u);
        cin >> u >> v;
    }
    cin >> C::a >> C::b;
    // tarjan1(a);
    C::tarjan2(C::a);
    int ans = 0;
    for (int i = 1; i <= C::n; i++) {
        if (C::isKey[i]) {
            ans = i;
            break;
        }
    }
    if (ans == 0) {
        cout << "No solution" << "\n";
    } else {
        cout << ans << "\n";
    }
    return 0;
}
#endif