// ============================================================
// 第 184 集 静态点分治-下 · Code06_TreeDistance1
// 题目：支配点对距离（区间 [x,y] 内所有点对中 dist(a,b) 的最小值）
//   1 <= n <= 2 * 10^5，1 <= m <= 10^6，1 <= 边权 <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P9678
// 原文件  ：src/class184/Code06_TreeDistance1.java（java 版，dfs/getSize 递归改迭代）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_TreeDistance1.cpp -o Code06_TreeDistance1
//           大数组加 -Wl,--stack,268435456
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 支配点对距离，C++版
// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 节点i到节点j的简单路径，边权的累加和，定义为dist(i, j)
// 编号区间[x, y]，考虑所有点对(a, b)，要求 x <= a < b <= y
// 如果dist(a, b)是所有情况中最小的，则称(a, b)为区间[x, y]的支配点对
// 也可以说，区间[x, y]的支配点对距离为dist(a, b)
// 特别的，如果x == y，那么不存在满足要求的点对，此时支配点对距离为-1
// 一共有m次查询，格式 x y : 保证x <= y，打印[x, y]的支配点对距离
// 1 <= n <= 2 * 10^5    1 <= m <= 10^6    1 <= 边权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P9678

struct Code06_TreeDistance1 {

    static const int MAXN = 200001;
    static const int MAXM = 1000001;
    static const int MAXP = 10000001;
    static const long long INF = 1LL << 60;
    inline static int n, m;

    // 所有查询
    inline static int qx[MAXM];
    inline static int qy[MAXM];
    inline static int qid[MAXM];

    // 保留的点对
    inline static int pa[MAXP];
    inline static int pb[MAXP];
    inline static long long pdist[MAXP];
    inline static int cntp;

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static long long dist[MAXN];
    inline static int nodeArr[MAXN];
    inline static int cnta;

    // 单调栈
    inline static int sta[MAXN];
    inline static int top;

    // 维护最小值的线段树
    inline static long long minTree[MAXN << 2];

    // 查询的答案
    inline static long long ansArr[MAXM];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack_[MAXN][3];
    inline static long long distst[MAXN];
    inline static int u, f, e;
    inline static long long dis;
    inline static int stacksize;

    static void push(int u, int f, long long dis, int e) {
        stack_[stacksize][0] = u;
        stack_[stacksize][1] = f;
        stack_[stacksize][2] = e;
        distst[stacksize] = dis;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack_[stacksize][0];
        f = stack_[stacksize][1];
        e = stack_[stacksize][2];
        dis = distst[stacksize];
    }

    // java自带的排序慢，手撸双指针快排
    static void sortQuery(int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = qy[(l + r) >> 1], tmp;
        while (i <= j) {
            while (qy[i] < pivot) i++;
            while (qy[j] > pivot) j--;
            if (i <= j) {
                tmp = qx[i]; qx[i] = qx[j]; qx[j] = tmp;
                tmp = qy[i]; qy[i] = qy[j]; qy[j] = tmp;
                tmp = qid[i]; qid[i] = qid[j]; qid[j] = tmp;
                i++; j--;
            }
        }
        sortQuery(l, j);
        sortQuery(i, r);
    }

    // java自带的排序慢，手撸双指针快排
    static void sortPair(int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = pb[(l + r) >> 1], t1;
        long long t2;
        while (i <= j) {
            while (pb[i] < pivot) i++;
            while (pb[j] > pivot) j--;
            if (i <= j) {
                t1 = pa[i]; pa[i] = pa[j]; pa[j] = t1;
                t1 = pb[i]; pb[i] = pb[j]; pb[j] = t1;
                t2 = pdist[i]; pdist[i] = pdist[j]; pdist[j] = t2;
                i++; j--;
            }
        }
        sortPair(l, j);
        sortPair(i, r);
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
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
        push(cur, fa, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, -1);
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
    static void dfs1(int u, int fa, long long dis) {
        dist[u] = dis;
        nodeArr[++cnta] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa && !vis[v]) {
                dfs1(v, u, dis + w);
            }
        }
    }

    // 收集信息迭代版
    static void dfs2(int cur, int fa, long long d) {
        stacksize = 0;
        push(cur, fa, d, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                dist[u] = dis;
                nodeArr[++cnta] = u;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, dis, e);
                int v = to[e];
                int w = weight[e];
                if (v != f && !vis[v]) {
                    push(v, u, dis + w, -1);
                }
            }
        }
    }

    static void stackAdd(int cur) {
        while (top > 0 && dist[sta[top]] >= dist[cur]) {
            pa[++cntp] = min(sta[top], cur);
            pb[cntp] = max(sta[top], cur);
            pdist[cntp] = dist[sta[top]] + dist[cur];
            top--;
        }
        sta[++top] = cur;
    }

    static void calc(int u) {
        cnta = 0;
        // dfs1(u, 0, 0);
        dfs2(u, 0, 0);
        sort(nodeArr + 1, nodeArr + cnta + 1);
        top = 0;
        // 所有点的编号，从左往右遍历
        // 找右侧最近的、距离 <= dist的点，去生成点对
        for (int i = 1; i <= cnta; i++) {
            stackAdd(nodeArr[i]);
        }
        top = 0;
        // 所有点的编号，从右往左遍历
        // 找左侧最近的、距离 <= dist的点，去生成点对
        for (int i = cnta; i >= 1; i--) {
            stackAdd(nodeArr[i]);
        }
    }

    static void solve(int u) {
        vis[u] = true;
        calc(u);
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                solve(getCentroid(v, u));
            }
        }
    }

    static void up(int i) {
        minTree[i] = min(minTree[i << 1], minTree[i << 1 | 1]);
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            minTree[i] = INF;
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
    }

    static void update(int jobi, long long jobv, int l, int r, int i) {
        if (l == r) {
            minTree[i] = min(minTree[i], jobv);
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                update(jobi, jobv, l, mid, i << 1);
            } else {
                update(jobi, jobv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }

    static long long query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return minTree[i];
        }
        long long res = INF;
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            res = min(res, query(jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            res = min(res, query(jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return res;
    }

    static void compute() {
        solve(getCentroid(1, 0));
        sortQuery(1, m);
        sortPair(1, cntp);
        build(1, n, 1);
        for (int i = 1, j = 1; i <= m; i++) {
            for (; j <= cntp && pb[j] <= qy[i]; j++) {
                update(pa[j], pdist[j], 1, n, 1);
            }
            if (qx[i] == qy[i]) {
                ansArr[qid[i]] = -1;
            } else {
                ansArr[qid[i]] = query(qx[i], qy[i], 1, n, 1);
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_TreeDistance1;
    cin >> C::n;
    for (int i = 1, u, v, w; i < C::n; i++) {
        cin >> u >> v >> w;
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::qx[i] >> C::qy[i];
        C::qid[i] = i;
    }
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ansArr[i] << '\n';
    }
    return 0;
}
#endif
