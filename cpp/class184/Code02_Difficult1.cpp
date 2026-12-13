// ============================================================
// 第 184 集 静态点分治-下 · Code02_Difficult1
// 题目：树的难题（边有色，路径按连续同色段计权，求边数在 [limitl,limitr]
//       范围内的路径最大权）
//   1 <= n、m <= 2 * 10^5，颜色权值可能为负
// 题目链接：https://www.luogu.com.cn/problem/P3714
// 原文件  ：src/class184/Code02_Difficult1.java（java 版，dfs/getSize 递归改迭代）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Difficult1.cpp -o Code02_Difficult1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树的难题，C++版
// 一共有n个节点，给定n-1条边，每条边给定颜色，所有节点组成一棵树
// 颜色一共有m种，val[i]表示第i种颜色的权值，可能为负数
// 树上的一条简单路径，依次经过的边收集其颜色，可以组成一个颜色序列
// 颜色序列划分成若干个连续同色段，比如AABAACC，有4个连续同色段
// 每个连续同色段只算一次颜色权值，颜色权值的累加和作为路径的权
// 请计算边数在[limitl, limitr]范围的所有路径中，最大的权是多少
// 1 <= n、m <= 2 * 10^5
// 题目保证一定存在边数在[limitl, limitr]的路径
// 测试链接 : https://www.luogu.com.cn/problem/P3714

struct Code02_Difficult1 {

    // java 里是 int edgeArr[MAXN][2]，两列分别是 连接的点、边的颜色
    struct Edge {
        int node, color;
    };

    static bool EdgeCmp(const Edge& a, const Edge& b) {
        return a.color < b.color;
    }

    static const int MAXN = 200001;
    static const long long INF = 1LL << 60;
    inline static int n, m, limitl, limitr;
    inline static int val[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int color[MAXN << 1];
    inline static int cntg;

    // 之前颜色的子树形成的线段树，维护最大值信息
    inline static long long preTree[MAXN << 2];
    // 当前颜色的子树形成的线段树，维护最大值信息
    inline static long long curTree[MAXN << 2];

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // 每条边信息(连接的点，边的颜色)，根据边的颜色排序
    inline static Edge edgeArr[MAXN];
    inline static int cnte;

    inline static int edgeCnt[MAXN];
    inline static long long pathSum[MAXN];

    inline static int subtreeNode[MAXN];
    inline static int cnts;
    inline static int colorNode[MAXN];
    inline static int cntc;

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stk[MAXN][5];
    inline static long long sumst[MAXN];
    inline static int u, f, preColor, edge, e;
    inline static long long sum;
    inline static int stacksize;

    static void push(int u, int f, int preColor, int edge, long long sum, int e) {
        stk[stacksize][0] = u;
        stk[stacksize][1] = f;
        stk[stacksize][2] = preColor;
        stk[stacksize][3] = edge;
        stk[stacksize][4] = e;
        sumst[stacksize] = sum;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stk[stacksize][0];
        f = stk[stacksize][1];
        preColor = stk[stacksize][2];
        edge = stk[stacksize][3];
        e = stk[stacksize][4];
        sum = sumst[stacksize];
    }

    static void addEdge(int u, int v, int c) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        color[cntg] = c;
        head[u] = cntg;
    }

    static void build(long long* tree, int l, int r, int i) {
        tree[i] = -INF;
        if (l < r) {
            int mid = (l + r) >> 1;
            build(tree, l, mid, i << 1);
            build(tree, mid + 1, r, i << 1 | 1);
        }
    }

    static void clear(long long* tree, int l, int r, int i) {
        if (tree[i] == -INF) {
            return;
        }
        tree[i] = -INF;
        if (l < r) {
            int mid = (l + r) >> 1;
            clear(tree, l, mid, i << 1);
            clear(tree, mid + 1, r, i << 1 | 1);
        }
    }

    static void update(long long* tree, int jobi, long long jobv, int l, int r, int i) {
        if (l == r) {
            tree[i] = max(tree[i], jobv);
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                update(tree, jobi, jobv, l, mid, i << 1);
            } else {
                update(tree, jobi, jobv, mid + 1, r, i << 1 | 1);
            }
            tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
        }
    }

    static long long query(long long* tree, int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return tree[i];
        }
        int mid = (l + r) >> 1;
        long long ans = -INF;
        if (jobl <= mid) {
            ans = max(ans, query(tree, jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            ans = max(ans, query(tree, jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return ans;
    }

    // 得到子树大小递归版，java会爆栈，C++可以通过
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // 得到子树大小迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, 0, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    // 收集信息递归版，java会爆栈，C++可以通过
    static void dfs1(int u, int fa, int preColor, int edge, long long sum) {
        if (edge > limitr) {
            return;
        }
        edgeCnt[u] = edge;
        pathSum[u] = sum;
        subtreeNode[++cnts] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int c = color[e];
            if (v != fa && !vis[v]) {
                dfs1(v, u, c, edge + 1, sum + (preColor == c ? 0 : val[c]));
            }
        }
    }

    // 收集信息迭代版
    static void dfs2(int cur, int fa, int pcolor, int pedge, long long psum) {
        stacksize = 0;
        push(cur, fa, pcolor, pedge, psum, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                if (edge > limitr) {
                    continue;
                }
                edgeCnt[u] = edge;
                pathSum[u] = sum;
                subtreeNode[++cnts] = u;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, preColor, edge, sum, e);
                int v = to[e];
                int c = color[e];
                if (v != f && !vis[v]) {
                    push(v, u, c, edge + 1, sum + (preColor == c ? 0 : val[c]), -1);
                }
            }
        }
    }

    static long long calc(int u) {
        cnte = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int c = color[e];
            if (!vis[v]) {
                edgeArr[++cnte].node = v;
                edgeArr[cnte].color = c;
            }
        }
        sort(edgeArr + 1, edgeArr + cnte + 1, EdgeCmp);
        update(preTree, 0, 0, 0, n, 1);
        long long ans = -INF;
        cntc = 0;
        for (int k = 1; k <= cnte; k++) {
            int v = edgeArr[k].node;
            int c = edgeArr[k].color;
            if (k > 1 && edgeArr[k - 1].color != c) {
                clear(curTree, 0, n, 1);
                for (int i = 1; i <= cntc; i++) {
                    int node = colorNode[i];
                    update(preTree, edgeCnt[node], pathSum[node], 0, n, 1);
                }
                cntc = 0;
            }
            cnts = 0;
            // dfs1(v, u, c, 1, val[c]);
            dfs2(v, u, c, 1, val[c]);
            for (int i = 1; i <= cnts; i++) {
                int node = subtreeNode[i];
                int l = max(0, limitl - edgeCnt[node]);
                int r = limitr - edgeCnt[node];
                ans = max(ans, query(preTree, l, r, 0, n, 1) + pathSum[node]);
                ans = max(ans, query(curTree, l, r, 0, n, 1) + pathSum[node] - val[c]);
            }
            for (int i = 1; i <= cnts; i++) {
                int node = subtreeNode[i];
                colorNode[++cntc] = node;
                update(curTree, edgeCnt[node], pathSum[node], 0, n, 1);
            }
        }
        clear(preTree, 0, n, 1);
        clear(curTree, 0, n, 1);
        return ans;
    }

    static long long solve(int u) {
        vis[u] = true;
        long long ans = calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                ans = max(ans, solve(getCentroid(v, u)));
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Difficult1;
    cin >> C::n >> C::m >> C::limitl >> C::limitr;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::val[i];
    }
    for (int i = 1, u, v, c; i < C::n; i++) {
        cin >> u >> v >> c;
        C::addEdge(u, v, c);
        C::addEdge(v, u, c);
    }
    C::build(C::preTree, 0, C::n, 1);
    C::build(C::curTree, 0, C::n, 1);
    cout << C::solve(C::getCentroid(1, 0)) << '\n';
    return 0;
}
#endif
