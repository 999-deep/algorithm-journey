// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code10_LandPlanning1
// 题目：国土规划 · 洛谷 P10517
//   无向连通图（可能有重边、无自环），所有点初始状态 0，q 次操作，每次给一个点 x：
//     先把 x 的状态翻转，然后问：如果删掉某一个状态为 0 的点，
//     剩下的状态为 1 的点仍然全连通，这样的「无所谓点」有几个，输出个数。
//   2 <= n <= 1e5，1 <= m、q <= 2e5
// 题目链接：https://www.luogu.com.cn/problem/P10517
// 原文件  ：src/class194/Code10_LandPlanning1.java（java 版，递归/迭代两套都有）
// 编译    ：g++ -std=c++17 -O2 -Wall Code10_LandPlanning1.cpp -o Code10_LandPlanning1
// 说明    ：圆方树 + 倍增 lca + set 维护「虚树周长」。每翻转一个点，用它的前驱、
//           后继增量更新周长，答案 = n - (周长/2 + extra)。
//           java 用的是 TreeSet.lower/higher，C++ 里对应 lower_bound/upper_bound。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code10_LandPlanning1 {

    static const int MAXN = 100001;
    static const int MAXM = 200001;
    static const int MAXP = 20;

    inline static int n, m, q, cntn;
    inline static bool arr[MAXN];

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

    // nid：圆方树节点的 dfn；seg：dfn 对应的圆方树节点编号；cnti：计数
    inline static int dist[MAXN << 1];
    inline static int dep[MAXN << 1];
    inline static int stjump[MAXN << 1][MAXP];
    inline static int nid[MAXN << 1];
    inline static int seg[MAXN << 1];
    inline static int cnti;

    // java 是 TreeSet，这里用 std::set
    inline static set<int> st;
    inline static int sumDist;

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
        seg[cnti] = u;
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
                seg[cnti] = u;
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

    // 对应 java 的 TreeSet.lower(id)：set 里小于 id 的最大元素，没有就绕回最后一个
    static int lowerKey(int id) {
        auto it = st.lower_bound(id);
        if (it == st.begin()) {
            it = st.end();
        }
        --it;
        return *it;
    }

    // 对应 java 的 TreeSet.higher(id)：set 里大于 id 的最小元素，没有就绕回第一个
    static int higherKey(int id) {
        auto it = st.upper_bound(id);
        if (it == st.end()) {
            it = st.begin();
        }
        return *it;
    }

    // 翻转 u 的状态，增量维护虚树周长，返回状态 1 的点的虚树周长（段数计数）
    static int compute(int u) {
        int id = nid[u];
        if (!arr[u]) {
            arr[u] = true;
            st.insert(id);
        } else {
            arr[u] = false;
            st.erase(id);
        }
        if (st.size() <= 1) {
            // 一个点或没有点，周长是 0
            sumDist = 0;
        } else {
            int low = seg[lowerKey(id)];
            int high = seg[higherKey(id)];
            int delta = getDist(u, low) + getDist(u, high) - getDist(low, high);
            if (arr[u]) {
                sumDist += delta;
            } else {
                sumDist -= delta;
            }
        }
        if (st.empty()) {
            return 0;
        }
        // dfn 最小和最大的两点是虚树边界的两个端点，lca 若是圆点可以单独删
        int extra = getLca(seg[*st.begin()], seg[*st.rbegin()]) <= n ? 1 : 0;
        return sumDist / 2 + extra;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code10_LandPlanning1;
    cin >> C::n >> C::m >> C::q;
    C::cntn = C::n;
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    // C::tarjan1(1);
    C::tarjan2(1);
    // C::dfs1(1, 0);
    C::dfs2(1, 0);
    for (int i = 1, x; i <= C::q; i++) {
        cin >> x;
        // 无所谓点 = 总点数 - 必须留下的点数
        cout << (C::n - C::compute(x)) << "\n";
    }
    return 0;
}
#endif