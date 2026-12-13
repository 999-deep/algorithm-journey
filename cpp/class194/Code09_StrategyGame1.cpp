// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code09_StrategyGame1
// 题目：战略游戏 · 洛谷 P4606 [SDOI2018] 战略游戏
//   无向连通图（可能有重边），q 次询问 s K1..Ks：只能删掉这 s 个点以外的一个点，
//   删掉后这 s 个点中只要有任意两点不连通就算成功，输出能删的点的个数。
//   2 <= n <= 1e5，1 <= m <= 2e5，1 <= q <= 1e5，所有询问的 s 之和 <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/P4606
// 原文件  ：src/class194/Code09_StrategyGame1.java（java 版，递归/迭代两套都有）
// 编译    ：g++ -std=c++17 -O2 -Wall Code09_StrategyGame1.cpp -o Code09_StrategyGame1
// 说明    ：圆方树 + 倍增 lca + 虚树周长。答案 = 虚树边权和/2 + extra - s，
//           extra 表示 lca 是圆点（本身可删）就 +1。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code09_StrategyGame1 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;
    static const int MAXP = 20;

    inline static int t, n, m, q, s, cntn;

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

    // nid 是圆方树点的 dfn 序号，cnti 是计数
    inline static int dist[MAXN << 1];
    inline static int dep[MAXN << 1];
    inline static int stjump[MAXN << 1][MAXP];
    inline static int nid[MAXN << 1];
    inline static int cnti;

    inline static int arr[MAXN];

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

    // 递归版
    static void dfs1(int u, int fa) {
        nid[u] = ++cnti;
        dist[u] = dist[fa] + (u <= n ? 1 : 0);
        dep[u] = dep[fa] + 1;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa) {
                dfs1(v, u);
            }
        }
    }

    // 迭代版
    static void dfs2(int cur, int father) {
        stacksize = 0;
        push(cur, 0, father, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                nid[u] = ++cnti;
                dist[u] = dist[fa] + (u <= n ? 1 : 0);
                dep[u] = dep[fa] + 1;
                stjump[u][0] = fa;
                for (int p = 1; p < MAXP; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                e = head2[u];
            } else {
                e = next2[e];
            }
            if (e != 0) {
                push(u, 0, fa, e);
                if (to2[e] != fa) {
                    push(to2[e], 0, u, -1);
                }
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            swap(a, b);
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (dep[stjump[a][p]] >= dep[b]) {
                a = stjump[a][p];
            }
        }
        if (a == b) {
            return a;
        }
        for (int p = MAXP - 1; p >= 0; p--) {
            if (stjump[a][p] != stjump[b][p]) {
                a = stjump[a][p];
                b = stjump[b][p];
            }
        }
        return stjump[a][0];
    }

    static int getDist(int x, int y) {
        return dist[x] + dist[y] - 2 * dist[getLca(x, y)];
    }

    // 按圆方树的 dfn 序号给关键点排序（java 手写快排，这里原样保留）
    static void sort(int nums[], int l, int r) {
        if (l >= r) return;
        int i = l, j = r;
        int pivot = nums[(l + r) >> 1];
        while (i <= j) {
            while (nid[nums[i]] < nid[pivot]) i++;
            while (nid[nums[j]] > nid[pivot]) j--;
            if (i <= j) {
                swap(nums[i], nums[j]);
                i++;
                j--;
            }
        }
        sort(nums, l, j);
        sort(nums, i, r);
    }

    // 虚树周长：相邻两点距离求和再首尾相连，除以 2 就是虚树边权和
    static int compute() {
        sort(arr, 1, s);
        int sumDist = 0;
        for (int i = 1; i < s; i++) {
            sumDist += getDist(arr[i], arr[i + 1]);
        }
        sumDist += getDist(arr[1], arr[s]);
        int extra = getLca(arr[1], arr[s]) <= n ? 1 : 0;
        return sumDist / 2 + extra - s;
    }

    static void prepare() {
        cnt1 = cnt2 = cntd = top = cnti = 0;
        for (int i = 1; i <= n; i++) {
            head1[i] = head2[i] = dfn[i] = 0;
            head2[i + n] = 0;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code09_StrategyGame1;
    cin >> C::t;
    for (int c = 1; c <= C::t; c++) {
        cin >> C::n >> C::m;
        C::cntn = C::n;
        C::prepare();
        for (int i = 1, u, v; i <= C::m; i++) {
            cin >> u >> v;
            C::addEdge1(u, v);
            C::addEdge1(v, u);
        }
        // C::tarjan1(1);
        C::tarjan2(1);
        // C::dfs1(1, 0);
        C::dfs2(1, 0);
        cin >> C::q;
        for (int i = 1; i <= C::q; i++) {
            cin >> C::s;
            for (int j = 1; j <= C::s; j++) {
                cin >> C::arr[j];
            }
            cout << C::compute() << "\n";
        }
    }
    return 0;
}
#endif