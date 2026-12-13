// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code05_Duathlon1
// 题目：铁人两项 · 洛谷 P4630 [APIO2018] 铁人两项
//   无向图（可能多个连通区），统计三元组 (a,b,c) 数量：三点互不相同，
//   且存在一条从 a 出发、经过 b、到达 c、途中不重复点的路径。
//   1 <= n <= 1e5，1 <= m <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/P4630
// 原文件  ：src/class194/Code05_Duathlon1.java（java 版，含迭代写法）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Duathlon1.cpp -o Code05_Duathlon1
// 说明    ：每个连通区单独建圆方树、单独统计，答案累加。方点权值 = 点双点数-2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code05_Duathlon1 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;

    inline static int n, m, cntn;

    inline static int head1[MAXN];
    inline static int next1[MAXM << 1];
    inline static int to1[MAXM << 1];
    inline static int cnt1;

    inline static int head2[MAXN << 1];
    inline static int next2[MAXM << 2];
    inline static int to2[MAXM << 2];
    inline static int cnt2;

    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;

    inline static int sta[MAXN];
    inline static int top;

    // 方点才有 deg，点双连通分量的节点数，也就是度
    inline static int deg[MAXN << 1];

    // dfs 过程中，子树中的圆点数量
    inline static int siz[MAXN << 1];

    // 当前连通区的总节点数
    inline static int total;

    // 答案
    inline static long long ans;

    // 迭代版需要的栈，每行：节点、状态、父亲、当前边
    inline static int stack[MAXN << 1][4];
    inline static int u, status, fa, e;
    inline static int stacksize;

    static void push(int u, int status, int fa, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = status;
        stack[stacksize][2] = fa;
        stack[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = stack[stacksize][0];
        status = stack[stacksize][1];
        fa = stack[stacksize][2];
        e = stack[stacksize][3];
    }

    static void addEdge1(int u, int v) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        head2[u] = cnt2;
    }

    // 递归版
    static void tarjan1(int u) {
        total++;
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (dfn[v] == 0) {
                tarjan1(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    cntn++;
                    addEdge2(cntn, u);
                    addEdge2(u, cntn);
                    deg[cntn]++;
                    int pop_;
                    do {
                        pop_ = sta[top--];
                        addEdge2(cntn, pop_);
                        addEdge2(pop_, cntn);
                        deg[cntn]++;
                    } while (pop_ != v);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    // 迭代版
    static void tarjan2(int node) {
        stacksize = 0;
        push(node, -1, 0, -1);
        int v;
        while (stacksize > 0) {
            pop();
            if (status == -1) {
                total++;
                dfn[u] = low[u] = ++cntd;
                sta[++top] = u;
                e = head1[u];
            } else {
                v = to1[e];
                if (status == 0) {
                    low[u] = min(low[u], low[v]);
                    if (low[v] >= dfn[u]) {
                        cntn++;
                        addEdge2(cntn, u);
                        addEdge2(u, cntn);
                        deg[cntn]++;
                        int pop_;
                        do {
                            pop_ = sta[top--];
                            addEdge2(cntn, pop_);
                            addEdge2(pop_, cntn);
                            deg[cntn]++;
                        } while (pop_ != v);
                    }
                } else {
                    low[u] = min(low[u], dfn[v]);
                }
                e = next1[e];
            }
            if (e != 0) {
                v = to1[e];
                if (dfn[v] == 0) {
                    push(u, 0, 0, e);
                    push(v, -1, 0, -1);
                } else {
                    push(u, 1, 0, e);
                }
            }
        }
    }

    // 递归版
    static void dpOnTree1(int u, int fa) {
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dpOnTree1(v, u);
                if (u <= n) {
                    // 圆点 b：两边分别取一个点
                    ans += 1LL * siz[v] * (total - siz[v] - 1);
                } else {
                    // 方点 b：点双里有 deg[u]-2 个点能当中间点
                    ans += 1LL * siz[v] * (deg[u] - 2) * (total - siz[v]);
                }
                siz[u] += siz[v];
            }
        }
        siz[u] += u <= n ? 1 : 0;
        if (u <= n) {
            ans += 1LL * (siz[u] - 1) * (total - siz[u]);
        } else {
            ans += 1LL * siz[u] * (deg[u] - 2) * (total - siz[u]);
        }
    }

    // 迭代版
    static void dpOnTree2(int cur, int father) {
        stacksize = 0;
        push(cur, 0, father, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                e = head2[u];
            } else {
                e = next2[e];
            }
            if (e != 0) {
                push(u, 0, fa, e);
                if (to2[e] != fa) {
                    push(to2[e], 0, u, -1);
                }
            } else {
                for (int ei = head2[u]; ei > 0; ei = next2[ei]) {
                    int v = to2[ei];
                    if (v != fa) {
                        if (u <= n) {
                            ans += 1LL * siz[v] * (total - siz[v] - 1);
                        } else {
                            ans += 1LL * siz[v] * (deg[u] - 2) * (total - siz[v]);
                        }
                        siz[u] += siz[v];
                    }
                }
                siz[u] += u <= n ? 1 : 0;
                if (u <= n) {
                    ans += 1LL * (siz[u] - 1) * (total - siz[u]);
                } else {
                    ans += 1LL * siz[u] * (deg[u] - 2) * (total - siz[u]);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Duathlon1;
    cin >> C::n >> C::m;
    C::cntn = C::n;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    // 图可能不连通，每个连通区单独处理
    for (int i = 1; i <= C::n; i++) {
        if (C::dfn[i] == 0) {
            C::total = 0;
            // C::tarjan1(i);
            C::tarjan2(i);
            // C::dpOnTree1(i, 0);
            C::dpOnTree2(i, 0);
        }
    }
    cout << C::ans << "\n";
    return 0;
}
#endif