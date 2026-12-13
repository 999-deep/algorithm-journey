// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code02_NetworkDamage1
// 题目：通讯网破坏 · 洛谷 P3854
//   无向连通图，q 次询问 x y z：删掉点 z 之后，x 和 y 是否还连通。
//   是输出 yes，断连输出 no。
//   1 <= n <= 2e4，1 <= m <= 1e5，1 <= q <= 1e5
// 题目链接：https://www.luogu.com.cn/problem/P3854
// 原文件  ：src/class194/Code02_NetworkDamage1.java（java 版，含迭代写法）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NetworkDamage1.cpp -o Code02_NetworkDamage1
// 说明    ：建圆方树后，删点 z 就是删掉圆方树上的圆点 z。
//           判据：dist(x,y) == dist(x,z) + dist(y,z) 说明 z 在 x-y 的树上路径上。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_NetworkDamage1 {

    static const int MAXN = 20001;
    static const int MAXM = 100001;
    static const int MAXP = 18;

    inline static int n, m, q, cntn;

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

    inline static int dep[MAXN << 1];
    inline static int stjump[MAXN << 1][MAXP];

    // 迭代版需要的栈，每行：节点、状态(-1/0/1)、当前边
    inline static int stack[MAXN << 1][3];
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
        push(node, -1, -1);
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
                    push(u, 0, e);
                    push(v, -1, -1);
                } else {
                    push(u, 1, e);
                }
            }
        }
    }

    // 圆方树上建立深度和倍增表
    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }

    // 圆方树上任意两点的最低公共祖先
    static int getLca(int x, int y) {
        if (dep[x] < dep[y]) {
            swap(x, y);
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[x][p]] >= dep[y]) {
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return x;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        return stjump[x][0];
    }

    // 圆方树上任意两点间的距离
    static int getDist(int x, int y) {
        return dep[x] + dep[y] - 2 * dep[getLca(x, y)];
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_NetworkDamage1;
    cin >> C::n >> C::m;
    C::cntn = C::n;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    // C::tarjan1(1);
    C::tarjan2(1);
    C::dfs(1, 0);
    cin >> C::q;
    for (int i = 1, x, y, z; i <= C::q; i++) {
        cin >> x >> y >> z;
        // z 落在 x-y 路径上 <=> 距离等式成立，此时删掉 z 必然断连
        if (C::getDist(x, y) == C::getDist(x, z) + C::getDist(y, z)) {
            cout << "yes\n";
        } else {
            cout << "no\n";
        }
    }
    return 0;
}
#endif