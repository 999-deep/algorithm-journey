// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code01_LongestPathTree1
// 题目：最长道路tree（BZOJ P2870）
//   一共 n 个点，每个点给定点权，n-1 条边构成一棵树。
//   树上一条链的指标 = 链的节点数 × 链上点权的最小值，打印最大指标。
//   1 <= n <= 5 * 10^4
// 题目链接：https://hydro.ac/p/bzoj-P2870
// 原文件  ：src/class187/Code01_LongestPathTree1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LongestPathTree1.cpp -o Code01_1
// 说明    ：主流程调用迭代版（rebuild2 / getSize2 / dfs2），
//           原作者的递归版（rebuild1 / getSize1 / dfs1）原样留在类里对照。
//           递归版在 C++ 里也能跑，但链状树深度可达 5*10^4，作者的 java 会爆栈，
//           所以这一份 java 用了手写栈；这是原作者的选择，这里不改。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

// 边分治的套路：
// 1）先把普通树「三度化」——每个点的儿子数压到 <= 2，多出来的叉拿点权相同的虚点串起来
// 2）每次找重心边（拆掉它两边的最大块最小），统计所有跨这条边的路径
// 3）递归两侧
// 跨重心边的路径 = 左边一条「从端点往下的链」+ 右边一条，排序后双指针合并。
struct Code01_LongestPathTree1 {

    inline static const int MAXN = 100001;
    inline static int n, cntn;
    inline static int arr[MAXN];

    // 原树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    inline static int weight1[MAXN << 1];
    inline static int cnt1;

    // 三度化之后的树（边分治在这棵树上跑）
    inline static int head2[MAXN];
    inline static int next2[MAXN << 1];
    inline static int to2[MAXN << 1];
    inline static int weight2[MAXN << 1];
    inline static int cnt2;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // 重心边左边收集到的 (距离, 路径最小值)
    inline static int ledge[MAXN];
    inline static int lminv[MAXN];
    inline static int cntl;

    // 重心边右边收集到的
    inline static int redge[MAXN];
    inline static int rminv[MAXN];
    inline static int cntr;

    inline static ll ans;

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack_[MAXN][6];
    inline static int u, f, edge, minv, op, e;
    inline static int stacksize;

    static void push(int u, int f, int edge, int minv, int op, int e) {
        stack_[stacksize][0] = u;
        stack_[stacksize][1] = f;
        stack_[stacksize][2] = edge;
        stack_[stacksize][3] = minv;
        stack_[stacksize][4] = op;
        stack_[stacksize][5] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack_[stacksize][0];
        f = stack_[stacksize][1];
        edge = stack_[stacksize][2];
        minv = stack_[stacksize][3];
        op = stack_[stacksize][4];
        e = stack_[stacksize][5];
    }

    static void addEdge1(int u, int v, int w) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        weight1[cnt1] = w;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v, int w) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        weight2[cnt2] = w;
        head2[u] = cnt2;
    }

    // 普通树进行三度化的重构，递归版
    // 第一个儿子直接接上去，之后的每个儿子都新开一个虚点挂上去，
    // 虚点的点权抄父节点，虚边权为 0，这样链的节点数和最小值都不变。
    static void rebuild1(int u, int fa) {
        int last = 0;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            int w = weight1[e];
            if (v != fa) {
                if (last == 0) {
                    last = u;
                    addEdge2(u, v, w);
                    addEdge2(v, u, w);
                } else {
                    int add = ++cntn;
                    arr[add] = arr[u];
                    addEdge2(last, add, 0);
                    addEdge2(add, last, 0);
                    addEdge2(add, v, w);
                    addEdge2(v, add, w);
                    last = add;
                }
                rebuild1(v, u);
            }
        }
    }

    // rebuild1 的迭代版
    static void rebuild2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                int last = 0;
                for (int ei = head1[u]; ei > 0; ei = next1[ei]) {
                    int v = to1[ei];
                    int w = weight1[ei];
                    if (v != f) {
                        if (last == 0) {
                            last = u;
                            addEdge2(u, v, w);
                            addEdge2(v, u, w);
                        } else {
                            int add = ++cntn;
                            arr[add] = arr[u];
                            addEdge2(last, add, 0);
                            addEdge2(add, last, 0);
                            addEdge2(add, v, w);
                            addEdge2(v, add, w);
                            last = add;
                        }
                    }
                }
                e = head1[u];
            } else {
                e = next1[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, 0, e);
                int v = to1[e];
                if (v != f) {
                    push(v, u, 0, 0, 0, -1);
                }
            }
        }
    }

    // 得到子树大小，递归版
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa && !vis[e >> 1]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // getSize1 的迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head2[u];
            } else {
                e = next2[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, 0, e);
                int v = to2[e];
                if (v != f && !vis[e >> 1]) {
                    push(v, u, 0, 0, 0, -1);
                }
            } else {
                for (int ei = head2[u]; ei > 0; ei = next2[ei]) {
                    int v = to2[ei];
                    if (v != f && !vis[ei >> 1]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    // 找寻重心边，返回重心边的序号
    static int getCentroidEdge(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int total = siz[u];
        int half = total >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head2[u]; e > 0; e = next2[e]) {
                int v = to2[e];
                if (v != fa && !vis[e >> 1] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        int best = 0, edge = 0;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            if (!vis[e >> 1]) {
                int v = to2[e];
                int sub = v == fa ? (total - siz[u]) : siz[v];
                if (sub > best) {
                    best = sub;
                    edge = e;
                }
            }
        }
        return edge;
    }

    // 收集信息，递归版
    static void dfs1(int u, int fa, int edge, int minv, int op) {
        if (op == 0) {
            ledge[++cntl] = edge;
            lminv[cntl] = minv;
        } else {
            redge[++cntr] = edge;
            rminv[cntr] = minv;
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa && !vis[e >> 1]) {
                dfs1(v, u, edge + weight2[e], min(minv, arr[v]), op);
            }
        }
    }

    // dfs1 的迭代版
    static void dfs2(int cur, int fa, int pedge, int pminv, int opt) {
        stacksize = 0;
        push(cur, fa, pedge, pminv, opt, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                if (op == 0) {
                    ledge[++cntl] = edge;
                    lminv[cntl] = minv;
                } else {
                    redge[++cntr] = edge;
                    rminv[cntr] = minv;
                }
                e = head2[u];
            } else {
                e = next2[e];
            }
            if (e != 0) {
                push(u, f, edge, minv, op, e);
                int v = to2[e];
                if (v != f && !vis[e >> 1]) {
                    push(v, u, edge + weight2[e], min(minv, arr[v]), op, -1);
                }
            }
        }
    }

    // 根据 minv 的值从小到大排序
    // 原 java 用手撸双指针快排（自带排序慢），C++ 这里保留同一份快排，逻辑一致
    static void sort(int* edge, int* minv, int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = minv[(l + r) >> 1], tmp;
        while (i <= j) {
            while (minv[i] < pivot) i++;
            while (minv[j] > pivot) j--;
            if (i <= j) {
                tmp = edge[i]; edge[i] = edge[j]; edge[j] = tmp;
                tmp = minv[i]; minv[i] = minv[j]; minv[j] = tmp;
                i++; j--;
            }
        }
        sort(edge, minv, l, j);
        sort(edge, minv, i, r);
    }

    // 统计所有跨重心边 edge 的路径
    static void calc(int edge) {
        cntl = cntr = 0;
        int v1 = to2[edge];
        int v2 = to2[edge ^ 1];
        // dfs1(v1, 0, 0, arr[v1], 0);
        // dfs1(v2, 0, weight2[edge], arr[v2], 1);
        dfs2(v1, 0, 0, arr[v1], 0);
        dfs2(v2, 0, weight2[edge], arr[v2], 1);
        sort(ledge, lminv, 1, cntl);
        sort(redge, rminv, 1, cntr);
        // 两边都按 minv 升序了，从大到小扫左边，
        // 把右边所有 minv >= 当前左边 minv 的路径压进来，只维护它们的最大距离
        ll maxEdge = 0;
        for (int i = cntl, j = cntr; i >= 1; i--) {
            while (j >= 1 && rminv[j] >= lminv[i]) {
                maxEdge = max(maxEdge, (ll) redge[j]);
                j--;
            }
            if (j < cntr) {
                ans = max(ans, (ll) lminv[i] * (maxEdge + ledge[i] + 1));
            }
        }
        // 反过来再做一遍，保证每种「最小值挂在左边」的情况都被算到
        maxEdge = 0;
        for (int i = cntr, j = cntl; i >= 1; i--) {
            while (j >= 1 && lminv[j] >= rminv[i]) {
                maxEdge = max(maxEdge, (ll) ledge[j]);
                j--;
            }
            if (j < cntl) {
                ans = max(ans, (ll) rminv[i] * (maxEdge + redge[i] + 1));
            }
        }
    }

    // 边分治主过程
    static void solve(int u) {
        int edge = getCentroidEdge(u, 0);
        if (edge > 0) {
            vis[edge >> 1] = true;
            calc(edge);
            solve(to2[edge]);
            solve(to2[edge ^ 1]);
        }
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_LongestPathTree1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1, u, v; i < C::n; i++) {
        cin >> u >> v;
        C::addEdge1(u, v, 1);
        C::addEdge1(v, u, 1);
    }
    C::cntn = C::n;
    C::cnt2 = 1;
    // C::rebuild1(1, 0);
    C::rebuild2(1, 0);
    C::solve(1);
    cout << C::ans << '\n';
    return 0;
}
