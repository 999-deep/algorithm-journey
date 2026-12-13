// ============================================================
// 第 181 集 · 本集五道题的对拍与自测（不是课程原文件，仅用于验证转写）
//   1. 进程内对拍：暴力解法 vs 1 号 / 2 号两份实现（静态数组按上一轮用量清零）
//   2. 生成 5 组小样例落到 tmpdir/tmp/m0*.in / m0*.out，供各题 main 实跑比对
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：tests.exe（工作目录固定为本目录）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN
#include "Code01_PromotionCounting1.cpp"
#include "Code01_PromotionCounting2.cpp"
#include "Code02_NeverLand1.cpp"
#include "Code02_NeverLand2.cpp"
#include "Code03_RainyDayTail1.cpp"
#include "Code03_RainyDayTail2.cpp"
#include "Code04_LoveRunning1.cpp"
#include "Code04_LoveRunning2.cpp"
#include "Code05_MinimizeInversion1.cpp"
#include "Code05_MinimizeInversion2.cpp"
#undef NO_MAIN

static mt19937 rng(20261213u);

static int rnd(int lo, int hi) {
    return (int) uniform_int_distribution<int>(lo, hi)(rng);
}

static long long gPass = 0, gFail = 0;

static void check(bool ok, const string& msg) {
    if (ok) {
        gPass++;
    } else {
        gFail++;
        if (gFail <= 20) {
            printf("FAIL %s\n", msg.c_str());
        }
    }
}

static const char* DIR = "tmpdir/tmp/c181";

// ------------------------------------------------------------
// 树工具（暴力用，和题解实现无关）
// ------------------------------------------------------------
struct BTree {
    int n;
    vector<int> par, dep, sz;
    vector<vector<int>> ch;

    void init(int n_, const vector<int>& p) {
        n = n_;
        par = p;
        dep.assign(n + 1, 0);
        sz.assign(n + 1, 0);
        ch.assign(n + 1, vector<int>());
        for (int i = 2; i <= n; i++) {
            ch[p[i]].push_back(i);
            dep[i] = dep[p[i]] + 1;
        }
        for (int i = n; i >= 1; i--) {
            sz[i]++;
            if (par[i] != 0) {
                sz[par[i]] += sz[i];
            }
        }
    }

    int lca(int a, int b) const {
        while (dep[a] > dep[b]) a = par[a];
        while (dep[b] > dep[a]) b = par[b];
        while (a != b) {
            a = par[a];
            b = par[b];
        }
        return a;
    }

    bool isAnc(int u, int v) const {
        if (dep[v] <= dep[u]) return false;
        int w = v;
        while (dep[w] > dep[u]) w = par[w];
        return w == u;
    }
};

// ------------------------------------------------------------
// 1. P3605 Promotion Counting：子树里权值比自己大的个数
// ------------------------------------------------------------
static vector<int> solve01Brute(int n, const vector<int>& w, const vector<int>& par) {
    BTree t;
    t.init(n, par);
    vector<int> ans(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        for (int v = 1; v <= n; v++) {
            if (w[v] > w[u] && t.isAnc(u, v)) {
                ans[u]++;
            }
        }
    }
    return ans;
}

template <class C>
static void clear01(int n, int cntt, int cntg) {
    for (int i = 1; i <= n; i++) {
        C::head[i] = 0;
        C::arr[i] = 0;
        C::ans[i] = 0;
        C::root[i] = 0;
    }
    for (int i = 1; i <= cntg; i++) {
        C::nxt[i] = 0;
        C::to[i] = 0;
    }
    for (int i = 1; i <= cntt; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::siz[i] = 0;
    }
    C::cntg = 0;
    C::cntt = 0;
}

template <class C>
static void run01(int n, const vector<int>& w, const vector<int>& par, vector<int>& ans) {
    C::n = n;
    for (int i = 1; i <= n; i++) {
        C::arr[i] = w[i];
    }
    for (int i = 2; i <= n; i++) {
        C::addEdge(par[i], i);
        C::addEdge(i, par[i]);
    }
    C::compute();
    ans.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        ans[i] = C::ans[i];
    }
    clear01<C>(n, C::cntt, C::cntg);
}

static void test01(int rounds, int maxN) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, maxN);
        vector<int> w(n + 1), par(n + 1, 0);
        for (int i = 1; i <= n; i++) w[i] = rnd(1, max(1, n));
        for (int i = 2; i <= n; i++) par[i] = rnd(1, i - 1);
        vector<int> want = solve01Brute(n, w, par);
        vector<int> got1, got2;
        run01<Code01_PromotionCounting1>(n, w, par, got1);
        run01<Code01_PromotionCounting2>(n, w, par, got2);
        for (int i = 1; i <= n; i++) {
            check(got1[i] == want[i], "P3605 #1 n=" + to_string(n) + " node=" + to_string(i));
            check(got2[i] == want[i], "P3605 #2 n=" + to_string(n) + " node=" + to_string(i));
        }
    }
}

// ------------------------------------------------------------
// 2. P3224 永无乡：并查集 + 第 k 小
// ------------------------------------------------------------
struct Op {
    char kind;   // 'B' 建桥 / 'Q' 询问
    int x, y;
};

static vector<int> solve02Brute(int n, const vector<int>& val, const vector<pair<int, int>>& edges,
                                const vector<Op>& ops) {
    vector<int> fa(n + 1);
    vector<set<int>> comp(n + 1);
    vector<int> inv(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        fa[i] = i;
        comp[i].insert(val[i]);
        inv[val[i]] = i;
    }
    function<int(int)> find = [&](int x) {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    };
    auto unite = [&](int x, int y) {
        int a = find(x), b = find(y);
        if (a == b) return;
        if (comp[a].size() > comp[b].size()) swap(a, b);
        fa[a] = b;
        for (int v : comp[a]) comp[b].insert(v);
        comp[a].clear();
    };
    for (auto& e : edges) unite(e.first, e.second);
    vector<int> out;
    for (auto& o : ops) {
        if (o.kind == 'B') {
            unite(o.x, o.y);
        } else {
            int root = find(o.x);
            if ((int) comp[root].size() < o.y) {
                out.push_back(-1);
            } else {
                auto it = comp[root].begin();
                advance(it, o.y - 1);
                out.push_back(inv[*it]);
            }
        }
    }
    return out;
}

template <class C>
static void clear02(int n, int cntt) {
    for (int i = 1; i <= n; i++) {
        C::pos[i] = 0;
        C::father[i] = 0;
        C::root[i] = 0;
    }
    for (int i = 1; i <= cntt; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::siz[i] = 0;
    }
    C::cntt = 0;
}

template <class C>
static void run02(int n, const vector<int>& val, const vector<pair<int, int>>& edges,
                  const vector<Op>& ops, vector<int>& out) {
    C::n = n;
    for (int i = 1; i <= n; i++) {
        C::pos[val[i]] = i;
        C::father[i] = i;
        C::root[i] = C::add(val[i], 1, n, 0);
    }
    for (auto& e : edges) {
        C::Union(e.first, e.second);
    }
    out.clear();
    for (auto& o : ops) {
        if (o.kind == 'B') {
            C::Union(o.x, o.y);
        } else {
            out.push_back(C::query(o.y, 1, n, C::root[C::find(o.x)]));
        }
    }
    clear02<C>(n, C::cntt);
}

static void test02(int rounds, int maxN) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, maxN);
        vector<int> perm(n);
        for (int i = 0; i < n; i++) perm[i] = i + 1;
        shuffle(perm.begin(), perm.end(), rng);
        vector<int> val(n + 1);
        for (int i = 1; i <= n; i++) val[i] = perm[i - 1];
        int m = rnd(0, n + 2);
        vector<pair<int, int>> edges;
        for (int i = 0; i < m; i++) edges.push_back({rnd(1, n), rnd(1, n)});
        int q = rnd(1, maxN);
        vector<Op> ops;
        for (int i = 0; i < q; i++) {
            if (rnd(0, 1) == 0) {
                ops.push_back({'B', rnd(1, n), rnd(1, n)});
            } else {
                ops.push_back({'Q', rnd(1, n), rnd(1, n)});
            }
        }
        vector<int> want = solve02Brute(n, val, edges, ops);
        vector<int> got1, got2;
        run02<Code02_NeverLand1>(n, val, edges, ops, got1);
        run02<Code02_NeverLand2>(n, val, edges, ops, got2);
        check(got1 == want, "P3224 #1 n=" + to_string(n) + " round=" + to_string(r));
        check(got2 == want, "P3224 #2 n=" + to_string(n) + " round=" + to_string(r));
    }
}

// ------------------------------------------------------------
// 3. P4556 雨天的尾巴
// ------------------------------------------------------------
struct Q456 {
    int x, y, v;
};

static vector<int> solve03Brute(int n, const vector<int>& par, const vector<Q456>& qs) {
    BTree t;
    t.init(n, par);
    vector<int> cnt(n + 1, 0);
    for (auto& q : qs) {
        int l = t.lca(q.x, q.y);
        for (int u = q.x; u != l; u = t.par[u]) cnt[u]++;
        for (int u = q.y; u != l; u = t.par[u]) cnt[u]++;
        cnt[l]++;
    }
    // 每个点上出现次数最多的数字：这里数字就是 v，单独统计
    vector<vector<int>> per(n + 1, vector<int>(n + 1, 0));
    for (auto& q : qs) {
        int l = t.lca(q.x, q.y);
        for (int u = q.x; u != l; u = t.par[u]) per[u][q.v]++;
        for (int u = q.y; u != l; u = t.par[u]) per[u][q.v]++;
        per[l][q.v]++;
    }
    vector<int> ans(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        int best = 0, bestv = 0;
        for (int v = 1; v <= n; v++) {
            if (per[u][v] > best) {
                best = per[u][v];
                bestv = v;
            }
        }
        ans[u] = bestv;
    }
    return ans;
}

template <class C>
static void clear03(int n, int cntt, int cntg) {
    for (int i = 0; i <= n; i++) {
        C::head[i] = 0;
        C::root[i] = 0;
        C::ans[i] = 0;
        C::dep[i] = 0;
        for (int p = 0; p < 20; p++) C::stjump[i][p] = 0;
    }
    for (int i = 1; i <= cntg; i++) {
        C::nxt[i] = 0;
        C::to[i] = 0;
    }
    for (int i = 1; i <= cntt; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::maxCnt[i] = 0;
    }
    C::cntg = 0;
    C::cntt = 0;
}

// 1 号走迭代 dfs2/calc2，2 号走递归 dfs/calc
template <class C>
struct Prep03 {
    static void dfs() { C::dfs2(); }
    static void calc() { C::calc2(); }
};

template <>
struct Prep03<Code03_RainyDayTail2> {
    static void dfs() { Code03_RainyDayTail2::dfs(1, 0); }
    static void calc() { Code03_RainyDayTail2::calc(1, 0); }
};

template <class C>
static void run03(int n, const vector<int>& par, const vector<Q456>& qs, vector<int>& ans) {
    C::n = n;
    C::m = (int) qs.size();
    for (int i = 2; i <= n; i++) {
        C::addEdge(par[i], i);
        C::addEdge(i, par[i]);
    }
    Prep03<C>::dfs();
    for (auto& q : qs) {
        int l = C::getLca(q.x, q.y);
        int lf = C::stjump[l][0];
        C::root[q.x] = C::add(q.v, 1, 1, C::MAXV, C::root[q.x]);
        C::root[q.y] = C::add(q.v, 1, 1, C::MAXV, C::root[q.y]);
        C::root[l] = C::add(q.v, -1, 1, C::MAXV, C::root[l]);
        C::root[lf] = C::add(q.v, -1, 1, C::MAXV, C::root[lf]);
    }
    Prep03<C>::calc();
    ans.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) ans[i] = C::ans[i];
    clear03<C>(n, C::cntt, C::cntg);
}
static void test03(int rounds, int maxN, int maxM) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, maxN);
        vector<int> par(n + 1, 0);
        for (int i = 2; i <= n; i++) par[i] = rnd(1, i - 1);
        int m = rnd(0, maxM);
        vector<Q456> qs;
        for (int i = 0; i < m; i++) qs.push_back({rnd(1, n), rnd(1, n), rnd(1, max(1, n))});
        vector<int> want = solve03Brute(n, par, qs);
        vector<int> got1, got2;
        run03<Code03_RainyDayTail1>(n, par, qs, got1);
        run03<Code03_RainyDayTail2>(n, par, qs, got2);
        for (int i = 1; i <= n; i++) {
            check(got1[i] == want[i], "P4556 #1 n=" + to_string(n) + " node=" + to_string(i) + " round=" + to_string(r));
            check(got2[i] == want[i], "P4556 #2 n=" + to_string(n) + " node=" + to_string(i) + " round=" + to_string(r));
        }
    }
}

// ------------------------------------------------------------
// 4. P1600 天天爱跑步
// ------------------------------------------------------------
static vector<int> solve04Brute(int n, const vector<int>& par, const vector<int>& w,
                                const vector<pair<int, int>>& runners) {
    BTree t;
    t.init(n, par);
    vector<int> ans(n + 1, 0);
    for (auto& run : runners) {
        int a = run.first, b = run.second;
        int l = t.lca(a, b);
        vector<int> path;
        for (int u = a; u != l; u = t.par[u]) path.push_back(u);
        vector<int> down;
        for (int u = b; u != l; u = t.par[u]) down.push_back(u);
        path.push_back(l);
        for (int i = (int) down.size() - 1; i >= 0; i--) path.push_back(down[i]);
        for (int i = 0; i < (int) path.size(); i++) {
            if (w[path[i]] == i) ans[path[i]]++;
        }
    }
    return ans;
}

template <class C>
static void clear04(int n, int cntt, int cntg) {
    for (int i = 0; i <= n; i++) {
        C::head[i] = 0;
        C::rtUp[i] = 0;
        C::rtDown[i] = 0;
        C::ans[i] = 0;
        C::dep[i] = 0;
        C::w[i] = 0;
        for (int p = 0; p < 20; p++) C::stjump[i][p] = 0;
    }
    for (int i = 1; i <= cntg; i++) {
        C::nxt[i] = 0;
        C::to[i] = 0;
    }
    for (int i = 1; i <= cntt; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::sum[i] = 0;
    }
    C::cntg = 0;
    C::cntt = 0;
}

// 1 号走迭代 dfs2/calc2，2 号走递归 dfs/calc
template <class C>
struct Prep04 {
    static void dfs() { C::dfs2(); }
    static void calc() { C::calc2(); }
};

template <>
struct Prep04<Code04_LoveRunning2> {
    static void dfs() { Code04_LoveRunning2::dfs(1, 0); }
    static void calc() { Code04_LoveRunning2::calc(1, 0); }
};

template <class C>
static void run04(int n, const vector<int>& par, const vector<int>& w,
                  const vector<pair<int, int>>& runners, vector<int>& ans) {
    C::n = n;
    C::m = (int) runners.size();
    for (int i = 2; i <= n; i++) {
        C::addEdge(par[i], i);
        C::addEdge(i, par[i]);
    }
    for (int i = 1; i <= n; i++) C::w[i] = w[i];
    Prep04<C>::dfs();
    for (auto& run : runners) {
        int x = run.first, y = run.second;
        int l = C::getLca(x, y);
        int lf = C::stjump[l][0];
        C::rtUp[x] = C::add(C::dep[x], 1, 1, C::n, C::rtUp[x]);
        C::rtUp[lf] = C::add(C::dep[x], -1, 1, C::n, C::rtUp[lf]);
        C::rtDown[y] = C::add(2 * C::dep[l] - C::dep[x], 1, -C::n, C::n, C::rtDown[y]);
        C::rtDown[l] = C::add(2 * C::dep[l] - C::dep[x], -1, -C::n, C::n, C::rtDown[l]);
    }
    Prep04<C>::calc();
    ans.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) ans[i] = C::ans[i];
    clear04<C>(n, C::cntt, C::cntg);
}

static void test04(int rounds, int maxN, int maxM) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, maxN);
        vector<int> par(n + 1, 0), w(n + 1, 0);
        for (int i = 2; i <= n; i++) par[i] = rnd(1, i - 1);
        for (int i = 1; i <= n; i++) w[i] = rnd(0, n + 2);
        int m = rnd(0, maxM);
        vector<pair<int, int>> runners;
        for (int i = 0; i < m; i++) runners.push_back({rnd(1, n), rnd(1, n)});
        vector<int> want = solve04Brute(n, par, w, runners);
        vector<int> got1, got2;
        run04<Code04_LoveRunning1>(n, par, w, runners, got1);
        run04<Code04_LoveRunning2>(n, par, w, runners, got2);
        for (int i = 1; i <= n; i++) {
            check(got1[i] == want[i], "P1600 #1 n=" + to_string(n) + " node=" + to_string(i) + " round=" + to_string(r));
            check(got2[i] == want[i], "P1600 #2 n=" + to_string(n) + " node=" + to_string(i) + " round=" + to_string(r));
        }
    }
}

// ------------------------------------------------------------
// 5. P3521 ROT：最小化逆序对
// ------------------------------------------------------------
struct Node5 {
    int l = 0, r = 0, val = 0;
};

static int buildShape(int leaves, vector<Node5>& tr) {
    int id = (int) tr.size();
    tr.push_back(Node5());
    if (leaves == 1) return id;
    int leftLeaves = rnd(1, leaves - 1);
    tr[id].l = buildShape(leftLeaves, tr);
    tr[id].r = buildShape(leaves - leftLeaves, tr);
    return id;
}

static void collectLeaves(int id, const vector<Node5>& tr, vector<int>& leaves) {
    if (tr[id].l == 0 && tr[id].r == 0) {
        leaves.push_back(id);
        return;
    }
    collectLeaves(tr[id].l, tr, leaves);
    collectLeaves(tr[id].r, tr, leaves);
}

static void preorder(int id, const vector<Node5>& tr, vector<int>& out) {
    if (tr[id].l == 0 && tr[id].r == 0) {
        out.push_back(tr[id].val);
        return;
    }
    out.push_back(0);
    preorder(tr[id].l, tr, out);
    preorder(tr[id].r, tr, out);
}

static void preorderLeaves(int id, const vector<Node5>& tr, vector<int>& out);

// 暴力：每个节点用左右孩子的叶子序列两两数跨树逆序对
static long long bruteCross(int id, const vector<Node5>& tr) {
    if (tr[id].l == 0 && tr[id].r == 0) return 0;
    long long leftMin = bruteCross(tr[id].l, tr);
    long long rightMin = bruteCross(tr[id].r, tr);
    vector<int> lv, rv;
    {
        vector<int> all;
        preorderLeaves(tr[id].l, tr, all);
        lv = all;
    }
    {
        vector<int> all;
        preorderLeaves(tr[id].r, tr, all);
        rv = all;
    }
    long long no = 0, yes = 0;
    for (int a : lv)
        for (int b : rv) {
            if (a > b) no++;
            else if (b > a) yes++;
        }
    return leftMin + rightMin + min(no, yes);
}

static void preorderLeaves(int id, const vector<Node5>& tr, vector<int>& out) {
    if (tr[id].l == 0 && tr[id].r == 0) {
        out.push_back(tr[id].val);
        return;
    }
    preorderLeaves(tr[id].l, tr, out);
    preorderLeaves(tr[id].r, tr, out);
}

static long long run05_1(const string& file) {
    using C = Code05_MinimizeInversion1;
    for (int i = 1; i <= C::cntt; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::siz[i] = 0;
    }
    C::cntt = 0;
    C::ans = 0;
    C::no = 0;
    C::yes = 0;
    if (freopen(file.c_str(), "r", stdin) == nullptr) {
        printf("cannot open %s\n", file.c_str());
        return -1;
    }
    scanf("%d", &C::n);
    C::build();
    return C::ans;
}

static long long run05_2(const string& file) {
    using C = Code05_MinimizeInversion2;
    for (int i = 1; i <= C::cntt; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::siz[i] = 0;
    }
    C::cntt = 0;
    if (freopen(file.c_str(), "r", stdin) == nullptr) {
        printf("cannot open %s\n", file.c_str());
        return -1;
    }
    cin.clear();
    cin >> C::n;
    long long ans = 0;
    C::build(ans);
    return ans;
}

static void test05(int rounds, int maxLeaves) {
    string file = string(DIR) + "/r3521.in";
    for (int r = 0; r < rounds; r++) {
        int leaves = rnd(2, maxLeaves);
        vector<Node5> tr;
        tr.reserve(2 * leaves + 1);
        int root = buildShape(leaves, tr);
        vector<int> ids;
        collectLeaves(root, tr, ids);
        vector<int> perm(leaves);
        for (int i = 0; i < leaves; i++) perm[i] = i + 1;
        shuffle(perm.begin(), perm.end(), rng);
        for (int i = 0; i < (int) ids.size(); i++) tr[ids[i]].val = perm[i];
        vector<int> order;
        preorder(root, tr, order);
        long long want = bruteCross(root, tr);
        {
            ofstream fo(file);
            fo << leaves << "\n";
            for (int v : order) fo << v << "\n";
        }
        long long got1 = run05_1(file);
        long long got2 = run05_2(file);
        check(got1 == want, "P3521 #1 leaves=" + to_string(leaves) + " round=" + to_string(r) +
                                 " got=" + to_string(got1) + " want=" + to_string(want));
        check(got2 == want, "P3521 #2 leaves=" + to_string(leaves) + " round=" + to_string(r) +
                                 " got=" + to_string(got2) + " want=" + to_string(want));
    }
}

// ------------------------------------------------------------
// 生成 5 组固定小样例，供各题 main 实跑
// ------------------------------------------------------------
static void makeMainFiles() {
    filesystem::create_directories(DIR);

    // --- m01: P3605 ---
    {
        int n = 8;
        vector<int> w(n + 1, 0), par(n + 1, 0);
        int ww[9] = {0, 1, 5, 4, 1, 3, 7, 2, 6};
        int pp[9] = {0, 0, 1, 1, 2, 2, 3, 3, 4};
        for (int i = 1; i <= n; i++) w[i] = ww[i];
        for (int i = 1; i <= n; i++) par[i] = pp[i];
        vector<int> ans = solve01Brute(n, w, par);
        ofstream fi(string(DIR) + "/m01.in");
        fi << n << "\n";
        for (int i = 1; i <= n; i++) fi << w[i] << "\n";
        for (int i = 2; i <= n; i++) fi << par[i] << "\n";
        ofstream fo(string(DIR) + "/m01.out");
        for (int i = 1; i <= n; i++) fo << ans[i] << "\n";
    }

    // --- m02: P3224 ---
    {
        int n = 6;
        vector<int> val(n + 1, 0);
        int vv[7] = {0, 2, 4, 1, 6, 3, 5};
        for (int i = 1; i <= n; i++) val[i] = vv[i];
        vector<pair<int, int>> edges = {{1, 2}, {3, 5}};
        vector<Op> ops = {{'Q', 1, 1}, {'B', 4, 6}, {'Q', 6, 1}, {'B', 2, 5}, {'Q', 1, 4}, {'Q', 3, 2}};
        vector<int> ans = solve02Brute(n, val, edges, ops);
        ofstream fi(string(DIR) + "/m02.in");
        fi << n << " " << edges.size() << "\n";
        for (int i = 1; i <= n; i++) fi << val[i] << (i == n ? "\n" : " ");
        for (auto& e : edges) fi << e.first << " " << e.second << "\n";
        fi << ops.size() << "\n";
        for (auto& o : ops) {
            if (o.kind == 'B') fi << "B " << o.x << " " << o.y << "\n";
            else fi << "Q " << o.x << " " << o.y << "\n";
        }
        ofstream fo(string(DIR) + "/m02.out");
        for (int v : ans) fo << v << "\n";
    }

    // --- m03: P4556 ---
    {
        int n = 6;
        vector<int> par(n + 1, 0);
        int pp[7] = {0, 0, 1, 1, 2, 2, 3};
        for (int i = 1; i <= n; i++) par[i] = pp[i];
        vector<Q456> qs = {{4, 5, 1}, {6, 6, 2}, {3, 4, 2}, {1, 1, 1}};
        vector<int> ans = solve03Brute(n, par, qs);
        ofstream fi(string(DIR) + "/m03.in");
        fi << n << " " << qs.size() << "\n";
        for (int i = 2; i <= n; i++) fi << par[i] << " " << i << "\n";
        for (auto& q : qs) fi << q.x << " " << q.y << " " << q.v << "\n";
        ofstream fo(string(DIR) + "/m03.out");
        for (int i = 1; i <= n; i++) fo << ans[i] << "\n";
    }

    // --- m04: P1600 ---
    {
        int n = 6;
        vector<int> par(n + 1, 0);
        int pp[7] = {0, 0, 1, 1, 2, 2, 3};
        for (int i = 1; i <= n; i++) par[i] = pp[i];
        vector<int> w(n + 1, 0);
        int ww[7] = {0, 0, 1, 0, 2, 1, 1};
        for (int i = 1; i <= n; i++) w[i] = ww[i];
        vector<pair<int, int>> runners = {{4, 5}, {6, 1}, {1, 4}};
        vector<int> ans = solve04Brute(n, par, w, runners);
        ofstream fi(string(DIR) + "/m04.in");
        fi << n << " " << runners.size() << "\n";
        for (int i = 2; i <= n; i++) fi << par[i] << " " << i << "\n";
        for (int i = 1; i <= n; i++) fi << w[i] << (i == n ? "\n" : " ");
        for (auto& r : runners) fi << r.first << " " << r.second << "\n";
        ofstream fo(string(DIR) + "/m04.out");
        for (int i = 1; i <= n; i++) fo << ans[i] << (i == n ? "\n" : " ");
    }

    // --- m05: P3521 ---
    {
        int leaves = 5;
        vector<Node5> tr;
        tr.reserve(2 * leaves + 1);
        int root = buildShape(leaves, tr);
        vector<int> ids;
        collectLeaves(root, tr, ids);
        vector<int> perm = {3, 1, 5, 2, 4};
        for (int i = 0; i < (int) ids.size(); i++) tr[ids[i]].val = perm[i];
        vector<int> order;
        preorder(root, tr, order);
        long long want = bruteCross(root, tr);
        ofstream fi(string(DIR) + "/m05.in");
        fi << leaves << "\n";
        for (int v : order) fi << v << "\n";
        ofstream fo(string(DIR) + "/m05.out");
        fo << want << "\n";
    }
}

int main(int argc, char** argv) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    filesystem::create_directories(DIR);
    string only = argc > 1 ? argv[1] : "";
    bool all = only.empty();
    auto pick = [&](const string& t) { return all || only == t; };

    if (pick("01")) {
        test01(200, 60);
        printf("test01 small PASS=%lld FAIL=%lld\n", gPass, gFail);
    }
    if (pick("02")) {
        test02(200, 20);
        printf("test02 small PASS=%lld FAIL=%lld\n", gPass, gFail);
    }
    if (pick("03")) {
        test03(200, 50, 30);
        printf("test03 small PASS=%lld FAIL=%lld\n", gPass, gFail);
    }
    if (pick("04")) {
        test04(200, 50, 25);
        printf("test04 small PASS=%lld FAIL=%lld\n", gPass, gFail);
    }
    if (pick("05")) {
        test05(120, 60);
        printf("test05 small PASS=%lld FAIL=%lld\n", gPass, gFail);
    }
    if (pick("big")) {
        test01(3, 400);
        test02(3, 300);
        test03(3, 300, 200);
        test04(3, 300, 200);
        test05(3, 400);
        printf("big rounds PASS=%lld FAIL=%lld\n", gPass, gFail);
    }
    if (pick("main") || all) {
        makeMainFiles();
        printf("main case files written to %s\n", DIR);
    }
    printf("SUMMARY PASS=%lld FAIL=%lld\n", gPass, gFail);
    return gFail == 0 ? 0 : 1;
}
