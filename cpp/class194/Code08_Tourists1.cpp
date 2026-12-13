// ============================================================
// 第 194 集【挺难】圆方树（点双 + LCA / 树剖）  ·  Code08_Tourists1
// 题目：游客 · CF487E Tourists
//   n 个城市、m 条双向道路全部连通，每个城市一个商品报价，q 条操作：
//     C x y：把城市 x 的报价改成 y
//     A x y：从 x 到 y 走一条不重复经过城市的路径，输出能遇到的最低报价
//   1 <= n、m、q <= 1e5，报价 <= 1e9
// 题目链接：https://www.luogu.com.cn/problem/CF487E
//           https://codeforces.com/problemset/problem/487/E
// 原文件  ：src/class194/Code08_Tourists1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_Tourists1.cpp -o Code08_Tourists1
// 说明    ：圆方树 + 树链剖分 + 线段树求路径最小值。
//           每个方点挂一个有序表，存它所有圆儿子（不含父亲）的报价，方点权 = 表最小值。
//           修改一个圆点时只影响它父亲的表，改的是「儿子」不含父亲，所以不用改整棵树。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code08_Tourists1 {

    static const int MAXN = 100001;
    static const int MAXM = 100001;
    static const int INF = 1000000001;

    inline static int n, m, q, cntn;
    inline static int arr[MAXN];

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
    inline static int cnts;

    // nid：圆方树节点的 dfn 序号；cnti：圆方树 dfn 计数
    inline static int fa[MAXN << 1];
    inline static int dep[MAXN << 1];
    inline static int siz[MAXN << 1];
    inline static int son[MAXN << 1];
    inline static int top[MAXN << 1];
    inline static int nid[MAXN << 1];
    inline static int cnti;

    // 每个方点分配一个有序表（java 是 HashMap<Integer, TreeMap>）
    inline static unordered_map<int, map<int, int>> maps;
    // 圆方树中每个点的点权
    inline static int val[MAXN << 1];
    // 线段树
    inline static int minv[MAXN << 3];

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

    static void addNum(int u, int num) {
        auto &mp = maps[u];
        auto it = mp.find(num);
        if (it == mp.end()) {
            mp.emplace(num, 1);
        } else {
            it->second++;
        }
    }

    static void delNum(int u, int num) {
        auto &mp = maps[u];
        int cnt = mp[num];
        if (cnt == 1) {
            mp.erase(num);
        } else {
            mp[num] = cnt - 1;
        }
    }

    static int getMin(int u) {
        return maps[u].begin()->first;
    }

    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++cnts] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    cntn++;
                    addEdge2(cntn, u);
                    addEdge2(u, cntn);
                    int pop_;
                    do {
                        pop_ = sta[cnts--];
                        addEdge2(cntn, pop_);
                        addEdge2(pop_, cntn);
                    } while (pop_ != v);
                }
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    static void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != f) {
                dfs1(v, u);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
                // 方点只收集圆儿子，父亲那个圆点交给父亲自己管
                if (u > n) {
                    addNum(u, arr[v]);
                }
            }
        }
    }

    static void dfs2(int u, int t) {
        top[u] = t;
        nid[u] = ++cnti;
        val[nid[u]] = u <= n ? arr[u] : getMin(u);
        if (son[u] == 0) {
            return;
        }
        dfs2(son[u], t);
        for (int e = head2[u], v; e > 0; e = next2[e]) {
            v = to2[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    static void up(int i) {
        minv[i] = min(minv[i << 1], minv[i << 1 | 1]);
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            minv[i] = val[l];
        } else {
            int mid = (l + r) / 2;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
    }

    static void update(int jobi, int jobv, int l, int r, int i) {
        if (l == r) {
            minv[i] = jobv;
        } else {
            int mid = (l + r) / 2;
            if (jobi <= mid) {
                update(jobi, jobv, l, mid, i << 1);
            } else {
                update(jobi, jobv, mid + 1, r, i << 1 | 1);
            }
            up(i);
        }
    }

    static int query(int jobl, int jobr, int l, int r, int i) {
        if (jobl <= l && r <= jobr) {
            return minv[i];
        }
        int mid = (l + r) / 2;
        int ans = INF;
        if (jobl <= mid) {
            ans = min(ans, query(jobl, jobr, l, mid, i << 1));
        }
        if (jobr > mid) {
            ans = min(ans, query(jobl, jobr, mid + 1, r, i << 1 | 1));
        }
        return ans;
    }

    static int pathMin(int x, int y) {
        int ans = INF;
        while (top[x] != top[y]) {
            if (dep[top[x]] < dep[top[y]]) {
                swap(x, y);
            }
            ans = min(ans, query(nid[top[x]], nid[x], 1, cnti, 1));
            x = fa[top[x]];
        }
        if (dep[x] < dep[y]) {
            swap(x, y);
        }
        ans = min(ans, query(nid[y], nid[x], 1, cnti, 1));
        // y 是 lca。如果 lca 是方点，它的表里没有父亲那个圆点，要单独补上
        if (y > n) {
            ans = min(ans, arr[fa[y]]);
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code08_Tourists1;
    cin >> C::n >> C::m >> C::q;
    C::cntn = C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1, u, v; i <= C::m; i++) {
        cin >> u >> v;
        C::addEdge1(u, v);
        C::addEdge1(v, u);
    }
    C::tarjan(1);
    C::dfs1(1, 0);
    C::dfs2(1, 1);
    C::build(1, C::cnti, 1);
    for (int i = 1; i <= C::q; i++) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'C') {
            int father = C::fa[x];
            if (father > 0) {
                // 父亲是方点：先把它表里的旧报价换掉，再更新方点权
                C::delNum(father, C::arr[x]);
                C::addNum(father, y);
                C::update(C::nid[father], C::getMin(father), 1, C::cnti, 1);
            }
            C::arr[x] = y;
            C::update(C::nid[x], y, 1, C::cnti, 1);
        } else {
            cout << C::pathMin(x, y) << "\n";
        }
    }
    return 0;
}
#endif