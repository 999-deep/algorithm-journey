// ============================================================
// 第 184 集 静态点分治-下 · Code05_Freezing1
// 题目：最大中位数路径（边数在 [limitl,limitr] 的路径里，中位数最大（偶数长度取偏大值））
//   1 <= n <= 10^5，0 <= 边权 <= 10^9，打印端点
// 题目链接：https://www.luogu.com.cn/problem/CF150E
// 原文件  ：src/class184/Code05_Freezing1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Freezing1.cpp -o Code05_Freezing1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大中位数路径，C++版
// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 一条简单路径上，收集所有边权组成序列，取排序后 0 起下标 k / 2 的边权（k 为路径边数）作为路径的权
// 边数在[limitl, limitr]范围的所有路径中，找到最大权的路径
// 如果有多条路径，找到其中一个方案即可，打印两个端点
// 1 <= n <= 10^5    0 <= 边权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/CF150E
// 测试链接 : https://codeforces.com/problemset/problem/150/E

struct Code05_Freezing1 {

    // 输入的三元组：端点u、端点v、边权w
    struct Input {
        int u, v, w;
    };

    static bool InputCmp(const Input& a, const Input& b) {
        return a.w < b.w;
    }

    // 边的编号eid、边连接的子树大小size
    struct Edge {
        int eid, size;
    };

    static bool EdgeCmp(const Edge& a, const Edge& b) {
        return a.size < b.size;
    }

    static const int MAXN = 100001;
    static const int INF = 1000000001;
    inline static int n, limitl, limitr, cntw;

    inline static Input arr[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    inline static Edge edgeArr[MAXN];
    inline static int cnte;

    inline static int preVal[MAXN];
    inline static int preNode[MAXN];
    inline static int preLen;

    inline static int curVal[MAXN];
    inline static int curNode[MAXN];
    inline static int curLen;

    inline static int que[MAXN];

    inline static int ans, ansu, ansv;

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroid(int u, int fa) {
        getSize(u, fa);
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

    static void dfs(int u, int fa, int edge, int sum, int limit) {
        curLen = max(curLen, edge);
        if (sum > curVal[edge]) {
            curVal[edge] = sum;
            curNode[edge] = u;
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa && !vis[v]) {
                dfs(v, u, edge + 1, sum + (w >= limit ? 1 : -1), limit);
            }
        }
    }

    static bool check(int u, int limit) {
        preVal[0] = 0;
        preNode[0] = u;
        preLen = 0;
        for (int k = 1; k <= cnte; k++) {
            int v = to[edgeArr[k].eid];
            int w = weight[edgeArr[k].eid];
            for (int i = 1; i <= siz[v]; i++) {
                curVal[i] = -INF;
            }
            curLen = 0;
            dfs(v, u, 1, w >= limit ? 1 : -1, limit);
            int ql = 1, qr = 0;
            // 根据之前的信息，初步建立窗口，子树按秩处理非常重要
            for (int i = min(preLen, limitr); i >= limitl; i--) {
                while (ql <= qr && preVal[que[qr]] <= preVal[i]) {
                    qr--;
                }
                que[++qr] = i;
            }
            int down = limitr, up = limitl;
            for (int i = 1; i <= curLen; i++) {
                up--;
                if (up >= 0 && up <= preLen) {
                    while (ql <= qr && preVal[que[qr]] <= preVal[up]) {
                        qr--;
                    }
                    que[++qr] = up;
                }
                if (ql <= qr && que[ql] == down) {
                    ql++;
                }
                down--;
                if (ql <= qr && preVal[que[ql]] + curVal[i] >= 0) {
                    if (limit > ans) {
                        ans = limit;
                        ansu = curNode[i];
                        ansv = preNode[que[ql]];
                    }
                    return true;
                }
            }
            for (int i = 1; i <= curLen; i++) {
                if (i > preLen || curVal[i] > preVal[i]) {
                    preVal[i] = curVal[i];
                    preNode[i] = curNode[i];
                }
            }
            preLen = max(preLen, curLen);
        }
        return false;
    }

    static void calc(int u) {
        getSize(u, 0);
        cnte = 0;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                edgeArr[++cnte].eid = e;
                edgeArr[cnte].size = siz[v];
            }
        }
        // 子树按大小或者高度排序，然后依次处理
        // 如果不按秩处理，建立窗口阶段，复杂度会炸
        // 课上会重点解释
        sort(edgeArr + 1, edgeArr + cnte + 1, EdgeCmp);
        int l = 1, r = cntw, mid;
        while (l <= r) {
            mid = (l + r) >> 1;
            if (check(u, mid)) {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
            if (r <= ans) {
                break;
            }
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
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_Freezing1;
    cin >> C::n >> C::limitl >> C::limitr;
    for (int i = 1; i < C::n; i++) {
        cin >> C::arr[i].u >> C::arr[i].v >> C::arr[i].w;
    }
    sort(C::arr + 1, C::arr + C::n, C::InputCmp);
    C::cntw = 0;
    for (int i = 1; i < C::n; i++) {
        if (i == 1 || C::arr[i - 1].w != C::arr[i].w) {
            C::cntw++;
        }
        C::addEdge(C::arr[i].u, C::arr[i].v, C::cntw);
        C::addEdge(C::arr[i].v, C::arr[i].u, C::cntw);
    }
    C::solve(C::getCentroid(1, 0));
    cout << C::ansu << " " << C::ansv << '\n';
    return 0;
}
#endif
