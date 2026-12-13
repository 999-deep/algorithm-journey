// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code04_Blockade1
// 题目：城市阻断 · 洛谷 P3469 [POI2008] BLO-Blockade
//   无向连通图，对每个点 i：把和 i 相连的边全删掉（i 本身保留），
//   图里有多少有序点对 (x, y) 不连通。(x,y) 和 (y,x) 算两对。
//   1 <= n <= 1e5，1 <= m <= 5e5
// 题目链接：https://www.luogu.com.cn/problem/P3469
// 原文件  ：src/class194/Code04_Blockade1.java（java 版，含迭代写法）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Blockade1.cpp -o Code04_Blockade1
// 说明    ：建圆方树，在树上统计每个圆点被删后裂成几块、每块多少点，两两相乘。
//           答案要开 long long：n=1e5 时答案量级到 1e10。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_Blockade1 {

    static const int MAXN = 100001;
    static const int MAXM = 500001;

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

    // dfs 过程中，子树中的圆点数量
    inline static int siz[MAXN << 1];

    // 每个原图中的点，如果把相邻的边删掉，所统计的答案
    inline static long long ans[MAXN];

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
                    int pop_;
                    do {
                        pop_ = sta[top--];
                        addEdge2(cntn, pop_);
                        addEdge2(pop_, cntn);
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
                        int pop_;
                        do {
                            pop_ = sta[top--];
                            addEdge2(cntn, pop_);
                            addEdge2(pop_, cntn);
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

    // 递归版：圆方树上统计
    static void dpOnTree1(int u, int fa) {
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dpOnTree1(v, u);
                if (u <= n) {
                    // 每个儿子块 v 和「外面的点」两两配
                    ans[u] += 1LL * siz[v] * (n - siz[v] - 1);
                }
                siz[u] += siz[v];
            }
        }
        siz[u] += u <= n ? 1 : 0;
        if (u <= n) {
            // 剩下的部分（自己 + 其它儿子之外）单独配一次，再加上自己和别的点
            ans[u] += 1LL * (n - siz[u]) * (siz[u] - 1);
            ans[u] += 2LL * (n - 1);
        }
    }

    // 迭代版：后序处理，先子树后自己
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
                // 所有儿子都处理完了，再扫一遍边做合并
                for (int ei = head2[u]; ei > 0; ei = next2[ei]) {
                    int v = to2[ei];
                    if (v != fa) {
                        if (u <= n) {
                            ans[u] += 1LL * siz[v] * (n - siz[v] - 1);
                        }
                        siz[u] += siz[v];
                    }
                }
                siz[u] += u <= n ? 1 : 0;
                if (u <= n) {
                    ans[u] += 1LL * (n - siz[u]) * (siz[u] - 1);
                    ans[u] += 2LL * (n - 1);
                }
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_Blockade1;
    cin >> C::n >> C::m;
    C::cntn = C::n;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    // C::tarjan1(1);
    C::tarjan2(1);
    // C::dpOnTree1(1, 0);
    C::dpOnTree2(1, 0);
    for (int i = 1; i <= C::n; i++) {
        cout << C::ans[i] << "\n";
    }
    return 0;
}
#endif