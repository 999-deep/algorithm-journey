// ============================================================
// 第 189 集 强连通分量（Tarjan） ·  Code03_SCC1
// 题目：强连通分量模版题3 · 洛谷 P1726 上白泽慧音
//   一共 n 个节点、m 条边，边格式 a b t：t=1 是 a→b 的单向边，
//   t=2 是 a、b 之间的双向边。求最大的强连通分量，先打印大小，
//   再按编号从小到大打印点；多个同样大时打印字典序最小的那个。
// 题目链接：https://www.luogu.com.cn/problem/P1726
// 原文件  ：src/class189/Code03_SCC1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SCC1.cpp -o Code03_SCC1
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 强连通分量模版题3
// 1 <= n <= 5 * 10^3
// 0 <= m <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P1726

struct Code03_SCC1 {

    static const int MAXN = 5001;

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
    inline static int sccSiz[MAXN];
    inline static int sccCnt;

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
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
                sccSiz[sccCnt]++;
            } while (pop != u);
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
                    int pop;
                    do {
                        pop = sta[top--];
                        belong[pop] = sccCnt;
                        sccSiz[sccCnt]++;
                    } while (pop != u);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_SCC1;
    cin >> C::n >> C::m;
    for (int i = 1, a, b, t; i <= C::m; i++) {
        cin >> a >> b >> t;
        if (t == 1) {
            C::addEdge(a, b);
        } else {
            C::addEdge(a, b);
            C::addEdge(b, a);
        }
    }
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            // C::tarjan1(i);
            C::tarjan2(i);
        }
    }
    int largest = 0;
    for (int i = 1; i <= C::sccCnt; i++) {
        largest = max(largest, C::sccSiz[i]);
    }
    cout << largest << '\n';
    // 从小编号开始找第一个大小为 largest 的分量，
    // 它里面最小编号就是全局最小的起点，天然字典序最小
    for (int i = 1; i <= C::n; i++) {
        if (C::sccSiz[C::belong[i]] == largest) {
            int scc = C::belong[i];
            for (int j = i; j <= C::n; j++) {
                if (C::belong[j] == scc) {
                    cout << j << ' ';
                }
            }
            break;
        }
    }
    cout << '\n';
    return 0;
}
#endif