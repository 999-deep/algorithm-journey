// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code01_CutEdge1
// 题目：割边模版题1（多连通区、按边编号输出） · 洛谷 U582665
//   给定 n 个点、m 条边的无向图，可能有重边、自环、多个连通区，
//   先输出割边总数，再按边编号从小到大输出所有割边。
// 题目链接：https://www.luogu.com.cn/problem/U582665
// 原文件  ：src/class191/Code01_CutEdge1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CutEdge1.cpp -o Code01
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//           main 里跑的是迭代版 tarjan2（原 java 也注释掉了递归版），
//           递归版 tarjan1 一并保留在结构体里，方便对照。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 割边模版题1
// 测试链接 : https://www.luogu.com.cn/problem/U582665
struct Code01_CutEdge1 {

    static const int MAXN = 500001;
    static const int MAXM = 2000001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM << 1];
    inline static int to[MAXM << 1];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static bool cutEdge[MAXM];

    // 迭代版需要的栈，讲解118讲了递归改迭代的技巧
    inline static int stack[MAXN][4];
    inline static int u, preEdge, status, e;
    inline static int stacksize;

    static void push(int u, int preEdge, int status, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = preEdge;
        stack[stacksize][2] = status;
        stack[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        preEdge = stack[stacksize][1];
        status = stack[stacksize][2];
        e = stack[stacksize][3];
    }

    // 建边从 1 开始，成对建：2i-1 与 2i 互为反向边，
    // 所以 e ^ 1 是反向边、e >> 1 是题目里的边编号
    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版：n 最大 5 * 10^5，一条链就能让递归深度到 5 * 10^5，
    // C++ 在多数评测机上会直接爆栈，所以 main 里跑的是下面的迭代版。
    // 这里保留递归版是为了和讲解 118 的「递归改迭代」对照。
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) { // 从哪条边来的要忽略
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) { // 树边
                tarjan1(v, e);
                low[u] = min(low[u], low[v]);
                if (low[v] > dfn[u]) {
                    cutEdge[e >> 1] = true;
                }
            } else { // 回边或弃边
                // 回边是 dfn[v] < dfn[u]，弃边是 dfn[v] > dfn[u]
                // 因为 low[u] 初始值就是 dfn[u]，所以弃边出现时无法更新 low[u]
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版
    // u 表示当前节点，preEdge 表示来边，e 表示 u 当前处理的边
    //   如果 (e ^ 1) == preEdge，跳过当前边，对应递归版中的第一个 if
    //   如果 e == 0，说明所有边都处理完了
    // status 的说明：
    //   -1 表示 u 刚被访问，还没处理任何儿子（对应递归版函数开头）
    //    0 表示 u 遍历到儿子 v，发现 dfn[v] == 0，
    //      并且执行完了 tarjan(v, e)，对应递归版 for 循环的第二个 if
    //    1 表示 u 遍历到儿子 v，发现 dfn[v] != 0，对应递归版的 else 分支
    static void tarjan2(int node, int pree) {
        stacksize = 0;
        push(node, pree, -1, -1);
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
                    if (low[v] > dfn[u]) {
                        cutEdge[e >> 1] = true;
                    }
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
                e = nxt[e];
            }
            if ((e ^ 1) == preEdge) {
                e = nxt[e];
            }
            if (e != 0) {
                v = to[e];
                if (dfn[v] == 0) {
                    push(u, preEdge, 0, e);
                    push(v, e, -1, -1);
                } else {
                    push(u, preEdge, 1, e);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_CutEdge1;
    C::cntg = 1;
    cin >> C::n >> C::m;
    for (int i = 1, a, b; i <= C::m; i++) {
        cin >> a >> b;
        C::addEdge(a, b);
        C::addEdge(b, a);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i, 0);
            C::tarjan2(i, 0);
        }
    }
    int ansCnt = 0;
    for (int i = 1; i <= C::m; i++) {
        if (C::cutEdge[i]) {
            ansCnt++;
        }
    }
    cout << ansCnt << '\n';
    for (int i = 1; i <= C::m; i++) {
        if (C::cutEdge[i]) {
            cout << i << " ";
        }
    }
    cout << '\n';
    return 0;
}
#endif