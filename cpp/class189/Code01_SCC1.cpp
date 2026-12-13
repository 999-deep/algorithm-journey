// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code01_SCC1
// 题目：强连通分量模版题1 · 洛谷 B3609
//   给定 n 个点 m 条边的有向图，求出所有强连通分量。
//   先打印强连通分量数量，再按 1..n 的顺序打印每个点所在的强连通分量，
//   已经打印过就跳过；每个分量内的点按编号从小到大输出。
// 题目链接：https://www.luogu.com.cn/problem/B3609
// 原文件  ：src/class189/Code01_SCC1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SCC1.cpp -o Code01_SCC1
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 强连通分量模版题1
// 1 <= n <= 10^4
// 1 <= m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/B3609

// 保留原 Java 类名
struct Code01_SCC1 {

    static const int MAXN = 10001;

    static const int MAXM = 100001;

    inline static int n, m;

    // 链式前向星建图
    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static int cntg;

    // tarjan 需要
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    // tarjan 的栈
    inline static int sta[MAXN];
    inline static int top;

    // 每个点属于哪个强连通分量
    inline static int belong[MAXN];
    // 所有分量里的点按 tarjan 弹出顺序依次排在 sccArr 里
    inline static int sccArr[MAXN];
    // 第 i 个分量在 sccArr 上的区间 [sccl[i], sccr[i]]
    inline static int sccl[MAXN];
    inline static int sccr[MAXN];
    inline static int idx;
    inline static int sccCnt;

    inline static bool sccPrint[MAXN];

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
            if (dfn[v] == 0) { // 树边
                tarjan1(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) { // 回边
                    low[u] = min(low[u], dfn[v]);
                }
                // 如果 belong[v] != 0 就是遇到了弃边，什么也不做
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
            } while (pop != u);
            sccr[sccCnt] = idx;
        }
    }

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

    // 迭代版
    // u 表示当前节点
    // e 表示 u 当前处理的边，如果 e == 0，说明所有边都处理完了
    // status 的具体说明如下
    //     如果 status == -1，表示 u 没有遍历过任何儿子
    //     如果 status == 0，表示 u 遍历到儿子 v，然后发现 dfn[v] == 0
    //         并且执行完了 tarjan(v)，对应递归版 for 循环中的第一个分支
    //     如果 status == 1，表示 u 遍历到儿子 v，然后发现 dfn[v] != 0
    //         对应递归版 for 循环中的第二个分支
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
                    // (当前节点, 状态, 边)先进入栈
                    // (儿子节点, 状态, 边)再进入栈
                    // 那么儿子节点的 tarjan 过程会先执行
                    // 等到处理当前节点时，low[儿子节点]信息就生成好了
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
                    } while (pop != u);
                    sccr[sccCnt] = idx;
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 FastReader 手写读入，C++ 关同步的 cin 足够
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_SCC1;
    cin >> C::n >> C::m;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge(u, v);
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);   // 递归版，n 很大时注意栈深度
            C::tarjan2(i);
        }
    }
    cout << C::sccCnt << '\n';
    // 每个分量内部按编号从小到大排序
    for (int i = 1; i <= C::sccCnt; i++) {
        sort(C::sccArr + C::sccl[i], C::sccArr + C::sccr[i] + 1);
    }
    for (int i = 1; i <= C::n; i++) {
        int scc = C::belong[i];
        if (!C::sccPrint[scc]) {
            C::sccPrint[scc] = true;
            for (int j = C::sccl[scc]; j <= C::sccr[scc]; j++) {
                cout << C::sccArr[j] << ' ';
            }
            cout << '\n';
        }
    }
    return 0;
}
#endif