// ============================================================
// 第 191 集 Tarjan：割边与边双连通分量  ·  Code05_EBCC1
// 题目：边双连通分量模版题 · 洛谷 P8436 【模板】边双连通分量
//   n 个点、m 条边的无向图，可能有重边、自环、多个连通区。
//   先输出边双连通分量总数，再逐个输出：该分量的点数 + 任意顺序的点编号。
// 题目链接：https://www.luogu.com.cn/problem/P8436
// 原文件  ：src/class191/Code05_EBCC1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_EBCC1.cpp -o Code05
// 说明    ：ACM 模式，提交时把结构体名改成 Main。main 跑迭代版 tarjan2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 边双连通分量模版题
// 测试链接 : https://www.luogu.com.cn/problem/P8436
struct Code05_EBCC1 {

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

    // sta：dfs 栈，top 指向栈顶元素（top == 0 表示空）
    inline static int sta[MAXN];
    inline static int top;

    // 每个分量在 ebccArr 里占用 [ebccl, ebccr] 一段
    inline static int ebccSiz[MAXN];
    inline static int ebccArr[MAXN];
    inline static int ebccl[MAXN];
    inline static int ebccr[MAXN];
    inline static int idx;
    inline static int ebccCnt;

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

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归版：n 最大 5 * 10^5，链上会爆栈，main 里跑迭代版
    static void tarjan1(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v, e);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
        // u 的所有边都处理完了，此时 dfn[u] == low[u] 就弹出一个边双连通分量
        if (dfn[u] == low[u]) {
            ebccCnt++;
            ebccSiz[ebccCnt] = 0;
            ebccl[ebccCnt] = idx + 1;
            int pop;
            do {
                pop = sta[top--];
                ebccSiz[ebccCnt]++;
                ebccArr[++idx] = pop;
            } while (pop != u);
            ebccr[ebccCnt] = idx;
        }
    }

    // 迭代版
    static void tarjan2(int node, int pree) {
        stacksize = 0;
        push(node, pree, -1, -1);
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
            } else {
                // e == 0：u 的边处理完了，等价于递归版函数末尾的弹栈
                if (dfn[u] == low[u]) {
                    ebccCnt++;
                    ebccSiz[ebccCnt] = 0;
                    ebccl[ebccCnt] = idx + 1;
                    int pop;
                    do {
                        pop = sta[top--];
                        ebccSiz[ebccCnt]++;
                        ebccArr[++idx] = pop;
                    } while (pop != u);
                    ebccr[ebccCnt] = idx;
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_EBCC1;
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
    cout << C::ebccCnt << '\n';
    for (int i = 1; i <= C::ebccCnt; i++) {
        cout << C::ebccSiz[i] << '\n';
        for (int j = C::ebccl[i]; j <= C::ebccr[i]; j++) {
            cout << C::ebccArr[j] << " ";
        }
        cout << '\n';
    }
    return 0;
}
#endif