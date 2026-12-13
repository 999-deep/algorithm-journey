// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code02_SCC1
// 题目：强连通分量模版题2 · 洛谷 U224391
//   给定 n 个点 m 条边的有向图，求出所有强连通分量。
//   先打印分量数量，每个分量先打印大小，再打印节点编号（顺序随意）。
// 题目链接：https://www.luogu.com.cn/problem/U224391
// 原文件  ：src/class189/Code02_SCC1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SCC1.cpp -o Code02_SCC1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 强连通分量模版题2
// 1 <= n <= 5 * 10^4
// 1 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/U224391

struct Code02_SCC1 {

    static const int MAXN = 50001;

    static const int MAXM = 100001;

    inline static int n, m;

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    inline static int belong[MAXN];
    inline static int sccArr[MAXN];
    inline static int sccSiz[MAXN];
    inline static int sccl[MAXN];
    inline static int sccr[MAXN];
    inline static int idx;
    inline static int sccCnt;

    // 迭代版需要的栈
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
    static void tarjan1(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            sccl[sccCnt] = idx + 1;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                sccArr[++idx] = pop;
                sccSiz[sccCnt]++;
            } while (pop != u);
            sccr[sccCnt] = idx;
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
                    sccl[sccCnt] = idx + 1;
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = sccCnt;
                        sccArr[++idx] = pop;
                        sccSiz[sccCnt]++;
                    } while (pop != u);
                    sccr[sccCnt] = idx;
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_SCC1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);
            C::tarjan2(i);
        }
    }
    cout << C::sccCnt << '\n';
    for (int i = 1; i <= C::sccCnt; i++) {
        cout << C::sccSiz[i] << ' ';
        for (int j = C::sccl[i]; j <= C::sccr[i]; j++) {
            cout << C::sccArr[j] << ' ';
        }
        cout << '\n';
    }
    return 0;
}
#endif