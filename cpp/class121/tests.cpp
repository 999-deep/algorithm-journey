// ============================================================
// 第 121 集【扩展】树上问题专题4-树的直径  ·  tests.cpp
// 对拍思路：
//   1) 小数据（n <= 9）用「枚举所有点对路径」的暴力实现做标准答案，
//      把本集 9 个 cpp 的静态方法直接当函数调用，逐题比对；
//   2) 大数据（MAXN-1）用另一份独立实现 / 同题两个版本互相对照，
//      同时验证没有越界、不会崩。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe   必须打印 all pass
// ============================================================
#define NO_MAIN

#include "Code01_Diameter1.cpp"
#include "Code01_Diameter2.cpp"
#include "Code01_Diameter3.cpp"
#include "Code02_DiameterAndCommonEdges1.cpp"
#include "Code02_DiameterAndCommonEdges2.cpp"
#include "Code03_BuildPark.cpp"
#include "Code04_Patrol.cpp"
#include "Code05_FireFighting1.cpp"
#include "Code05_FireFighting2.cpp"

static mt19937_64 rng(20241211ULL);

static int rndInt(int l, int r) {
    return l + (int)(rng() % (unsigned long long)(r - l + 1));
}

static int failCount = 0;

static void checkTrue(bool cond, const string& msg) {
    if (!cond) {
        ++failCount;
        cout << "[FAIL] " << msg << '\n';
    }
}

// ------------------------------------------------------------
// 暴力工具：一棵小树，支持取任意两点的路径、路径边权和
// ------------------------------------------------------------
struct Edge {
    int u, v, w;
};

struct BruteTree {
    int n;
    vector<vector<pair<int, int>>> adj;

    BruteTree() : n(0) {}
    explicit BruteTree(int n_) { init(n_); }

    void init(int n_) {
        n = n_;
        adj.assign(n + 1, {});
    }

    void add(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int wOf(int a, int b) const {
        for (auto& pr : adj[a]) {
            if (pr.first == b) {
                return pr.second;
            }
        }
        return 0;
    }

    // s 到 t 的节点序列（含两端）
    vector<int> path(int s, int t) const {
        vector<int> par(n + 1, 0);
        vector<char> vis(n + 1, 0);
        vector<int> st;
        st.push_back(s);
        vis[s] = 1;
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            for (auto& pr : adj[x]) {
                if (!vis[pr.first]) {
                    vis[pr.first] = 1;
                    par[pr.first] = x;
                    st.push_back(pr.first);
                }
            }
        }
        vector<int> res;
        for (int x = t; x != 0; x = par[x]) {
            res.push_back(x);
        }
        reverse(res.begin(), res.end());
        return res;
    }

    int sumOf(const vector<int>& nd) const {
        int s = 0;
        for (size_t i = 1; i < nd.size(); ++i) {
            s += wOf(nd[i - 1], nd[i]);
        }
        return s;
    }

    int dist(int a, int b) const {
        return sumOf(path(a, b));
    }
};

// 直径：allowEmpty = true 允许“一条边都不选”（结果至少 0）
//       allowEmpty = false 至少选一条边
static int bruteDiameter(const BruteTree& t, bool allowEmpty) {
    int best = allowEmpty ? 0 : INT_MIN;
    for (int u = 1; u <= t.n; ++u) {
        for (int v = u + 1; v <= t.n; ++v) {
            best = max(best, t.dist(u, v));
        }
    }
    return best;
}

static vector<Edge> randomTreeEdges(int n, int wl, int wr) {
    vector<Edge> es;
    for (int i = 2; i <= n; ++i) {
        es.push_back({rndInt(1, i - 1), i, rndInt(wl, wr)});
    }
    return es;
}

// ------------------------------------------------------------
// 1) Code01：树的直径三个版本
// ------------------------------------------------------------
static void testDiameterSmall() {
    for (int iter = 0; iter < 400; ++iter) {
        int n = rndInt(2, 9);
        // 偶数轮：非负边（三个版本都该对）
        // 奇数轮：带负边（两遍 dfs 的两个性质要知道：允许空路径 / 至少一条边）
        bool nonNegative = (iter % 2 == 0);
        vector<Edge> es = randomTreeEdges(n, nonNegative ? 0 : -5, 5);
        BruteTree bt(n);
        for (auto& e : es) {
            bt.add(e.u, e.v, e.w);
        }

        int dEmpty = bruteDiameter(bt, true);
        int dNonEmpty = bruteDiameter(bt, false);

        string tag = " n=" + to_string(n) + " iter=" + to_string(iter);

        if (nonNegative) {
            Code01_Diameter1::n = n;
            Code01_Diameter1::build();
            for (auto& e : es) {
                Code01_Diameter1::addEdge(e.u, e.v, e.w);
                Code01_Diameter1::addEdge(e.v, e.u, e.w);
            }
            Code01_Diameter1::road();
            checkTrue(Code01_Diameter1::diameter == dEmpty, "Diameter1(两遍dfs)" + tag);
        }

        // 树型dp：dist 初值 0，所以结果等价于“允许空路径”
        Code01_Diameter2::n = n;
        Code01_Diameter2::build();
        for (auto& e : es) {
            Code01_Diameter2::addEdge(e.u, e.v, e.w);
            Code01_Diameter2::addEdge(e.v, e.u, e.w);
        }
        Code01_Diameter2::dp(1, 0);
        int got2 = INT_MIN;
        for (int i = 1; i <= n; ++i) {
            got2 = max(got2, Code01_Diameter2::ans[i]);
        }
        checkTrue(got2 == dEmpty, "Diameter2(树型dp)" + tag);

        // 树型dp化简版：diameter 初值 INT_MIN，只有边上的组合能更新它，
        // 所以结果等价于“至少选一条边”
        Code01_Diameter3::n = n;
        Code01_Diameter3::build();
        for (auto& e : es) {
            Code01_Diameter3::addEdge(e.u, e.v, e.w);
            Code01_Diameter3::addEdge(e.v, e.u, e.w);
        }
        Code01_Diameter3::dp(1, 0);
        checkTrue(Code01_Diameter3::diameter == dNonEmpty, "Diameter3(树型dp化简)" + tag);
    }
}

// ------------------------------------------------------------
// 2) Code02：直径长度 + 所有直径的公共边数
// ------------------------------------------------------------
static void testCommonEdgesSmall() {
    for (int iter = 0; iter < 300; ++iter) {
        int n = rndInt(2, 9);
        vector<Edge> es = randomTreeEdges(n, 1, 6);
        BruteTree bt(n);
        for (auto& e : es) {
            bt.add(e.u, e.v, e.w);
        }
        string tag = " n=" + to_string(n) + " iter=" + to_string(iter);

        // 收集所有点对路径
        vector<vector<int>> paths;
        vector<int> sums;
        int best = INT_MIN;
        for (int u = 1; u <= n; ++u) {
            for (int v = u + 1; v <= n; ++v) {
                paths.push_back(bt.path(u, v));
                sums.push_back(bt.sumOf(paths.back()));
                best = max(best, sums.back());
            }
        }

        // 所有直径路径的边集求交
        vector<pair<int, int>> inter;
        bool first = true;
        for (size_t i = 0; i < paths.size(); ++i) {
            if (sums[i] != best) {
                continue;
            }
            vector<pair<int, int>> cur;
            for (size_t k = 1; k < paths[i].size(); ++k) {
                int a = paths[i][k - 1], b = paths[i][k];
                cur.push_back({min(a, b), max(a, b)});
            }
            sort(cur.begin(), cur.end());
            if (first) {
                inter = cur;
                first = false;
            } else {
                vector<pair<int, int>> nx;
                for (auto& e : inter) {
                    if (binary_search(cur.begin(), cur.end(), e)) {
                        nx.push_back(e);
                    }
                }
                inter = nx;
            }
        }

        Code02_DiameterAndCommonEdges1::n = n;
        Code02_DiameterAndCommonEdges1::build();
        for (auto& e : es) {
            Code02_DiameterAndCommonEdges1::addEdge(e.u, e.v, e.w);
            Code02_DiameterAndCommonEdges1::addEdge(e.v, e.u, e.w);
        }
        Code02_DiameterAndCommonEdges1::compute();

        Code02_DiameterAndCommonEdges2::n = n;
        Code02_DiameterAndCommonEdges2::build();
        for (auto& e : es) {
            Code02_DiameterAndCommonEdges2::addEdge(e.u, e.v, e.w);
            Code02_DiameterAndCommonEdges2::addEdge(e.v, e.u, e.w);
        }
        Code02_DiameterAndCommonEdges2::compute();

        checkTrue(Code02_DiameterAndCommonEdges1::diameter == best, "Common1 直径" + tag);
        checkTrue(Code02_DiameterAndCommonEdges1::commonEdges == (int)inter.size(), "Common1 公共边数" + tag);
        checkTrue(Code02_DiameterAndCommonEdges2::diameter == best, "Common2 直径" + tag);
        checkTrue(Code02_DiameterAndCommonEdges2::commonEdges == (int)inter.size(), "Common2 公共边数" + tag);
        checkTrue(Code02_DiameterAndCommonEdges1::commonEdges == Code02_DiameterAndCommonEdges2::commonEdges,
                  "Common1 与 Common2 公共边数一致" + tag);
    }
}

// ------------------------------------------------------------
// 3) Code03：造公园
//    暴力：并查集维护集合成员，merge 时枚举所有连边方式，
//          真的把边连上、用 BFS 算出新直径，取最小。
// ------------------------------------------------------------
struct BrutePark {
    int n;
    vector<vector<int>> mat;   // 邻接矩阵，0/1
    vector<int> cid;
    vector<vector<int>> members;
    vector<int> compDiam;

    BrutePark(int n_, const vector<Edge>& es) {
        n = n_;
        mat.assign(n + 1, vector<int>(n + 1, 0));
        vector<int> fa(n + 1);
        iota(fa.begin(), fa.end(), 0);
        // 迭代版并查集，避免 lambda 递归写法
        function<int(int)> findRoot = [&](int x) {
            while (fa[x] != x) {
                fa[x] = fa[fa[x]];
                x = fa[x];
            }
            return x;
        };
        for (auto& e : es) {
            mat[e.u][e.v] = mat[e.v][e.u] = 1;
            int a = findRoot(e.u), b = findRoot(e.v);
            if (a != b) {
                fa[a] = b;
            }
        }
        cid.assign(n + 1, 0);
        map<int, int> id;
        for (int i = 1; i <= n; ++i) {
            int r = findRoot(i);
            if (!id.count(r)) {
                id[r] = (int)members.size();
                members.push_back({});
                compDiam.push_back(0);
            }
            cid[i] = id[r];
            members[cid[i]].push_back(i);
        }
        for (size_t c = 0; c < members.size(); ++c) {
            compDiam[c] = diamWith(members[c]);
        }
    }

    int diamWith(const vector<int>& mem) const {
        vector<char> in(n + 1, 0);
        for (int x : mem) {
            in[x] = 1;
        }
        int best = 0;
        for (int a : mem) {
            vector<int> d(n + 1, -1);
            queue<int> q;
            q.push(a);
            d[a] = 0;
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                for (int y = 1; y <= n; ++y) {
                    if (mat[x][y] && in[y] && d[y] < 0) {
                        d[y] = d[x] + 1;
                        q.push(y);
                    }
                }
            }
            for (int b : mem) {
                best = max(best, d[b]);
            }
        }
        return best;
    }

    int query(int x) const {
        return compDiam[cid[x]];
    }

    void mergeComp(int x, int y) {
        int a = cid[x], b = cid[y];
        if (a == b) {
            return;
        }
        vector<int> merged = members[a];
        merged.insert(merged.end(), members[b].begin(), members[b].end());
        int bestD = INT_MAX, bu = 0, bv = 0;
        for (int u : members[a]) {
            for (int v : members[b]) {
                mat[u][v] = mat[v][u] = 1;
                int d = diamWith(merged);
                mat[u][v] = mat[v][u] = 0;
                if (d < bestD) {
                    bestD = d;
                    bu = u;
                    bv = v;
                }
            }
        }
        mat[bu][bv] = mat[bv][bu] = 1;
        members[a] = merged;
        for (int v : members[b]) {
            cid[v] = a;
        }
        members[b].clear();
        compDiam[a] = bestD;
    }
};

static void testBuildParkSmall() {
    for (int iter = 0; iter < 250; ++iter) {
        int n = rndInt(2, 8);
        // 随机森林：每个点要么新开一棵树，要么接到前面某个点下
        vector<Edge> es;
        for (int i = 2; i <= n; ++i) {
            if (rndInt(0, 3) == 0) {
                continue;
            }
            es.push_back({rndInt(1, i - 1), i, 1});
        }
        BrutePark bp(n, es);

        Code03_BuildPark::build(n);
        for (auto& e : es) {
            Code03_BuildPark::addEdge(e.u, e.v);
            Code03_BuildPark::addEdge(e.v, e.u);
            int a = Code03_BuildPark::find(e.u);
            int b = Code03_BuildPark::find(e.v);
            Code03_BuildPark::father[a] = b;
        }
        for (int i = 1; i <= n; ++i) {
            if (i == Code03_BuildPark::father[i]) {
                Code03_BuildPark::dp(i, 0);
            }
        }

        string tag = " n=" + to_string(n) + " iter=" + to_string(iter);
        for (int step = 0; step < 24; ++step) {
            if (rndInt(0, 1) == 0) {
                int x = rndInt(1, n);
                int want = bp.query(x);
                int got = Code03_BuildPark::query(x);
                checkTrue(got == want, "BuildPark 查询 x=" + to_string(x) + " got=" + to_string(got)
                                           + " want=" + to_string(want) + tag);
            } else {
                int x = rndInt(1, n), y = rndInt(1, n);
                bp.mergeComp(x, y);
                Code03_BuildPark::merge(x, y);
                int want = bp.query(x);
                int got = Code03_BuildPark::query(x);
                checkTrue(got == want, "BuildPark 合并后查询 x=" + to_string(x) + " y=" + to_string(y)
                                           + " got=" + to_string(got) + " want=" + to_string(want) + tag);
            }
        }
    }
}

// ------------------------------------------------------------
// 4) Code04：巡逻
//    暴力：枚举所有路径对，节省量 = |P1| + |P2| - 2*|P1 ∩ P2|
//    k=1 时答案 2(n-1) - 直径 + 1，k=2 时 2(n-1) - max节省 + 2
// ------------------------------------------------------------
static void testPatrolSmall() {
    for (int iter = 0; iter < 250; ++iter) {
        int n = rndInt(2, 8);
        vector<Edge> es = randomTreeEdges(n, 1, 1);
        BruteTree bt(n);
        for (auto& e : es) {
            bt.add(e.u, e.v, e.w);
        }
        string tag = " n=" + to_string(n) + " iter=" + to_string(iter);

        vector<vector<pair<int, int>>> sets;
        vector<vector<int>> paths;
        for (int u = 1; u <= n; ++u) {
            for (int v = u; v <= n; ++v) {
                paths.push_back(bt.path(u, v));
                vector<pair<int, int>> s;
                for (size_t k = 1; k < paths.back().size(); ++k) {
                    int a = paths.back()[k - 1], b = paths.back()[k];
                    s.push_back({min(a, b), max(a, b)});
                }
                sort(s.begin(), s.end());
                sets.push_back(s);
            }
        }

        int best1 = 0, best2 = 0;
        for (size_t i = 0; i < sets.size(); ++i) {
            best1 = max(best1, (int)sets[i].size());
            for (size_t j = 0; j < sets.size(); ++j) {
                vector<pair<int, int>> common;
                set_intersection(sets[i].begin(), sets[i].end(), sets[j].begin(), sets[j].end(),
                                 back_inserter(common));
                int saving = (int)sets[i].size() + (int)sets[j].size() - 2 * (int)common.size();
                best2 = max(best2, saving);
            }
        }

        int expect1 = 2 * (n - 1) - best1 + 1;
        int expect2 = 2 * (n - 1) - best2 + 2;

        for (int k = 1; k <= 2; ++k) {
            Code04_Patrol::n = n;
            Code04_Patrol::k = k;
            Code04_Patrol::build();
            for (auto& e : es) {
                Code04_Patrol::addEdge(e.u, e.v);
                Code04_Patrol::addEdge(e.v, e.u);
            }
            int got = Code04_Patrol::compute();
            int want = (k == 1 ? expect1 : expect2);
            checkTrue(got == want, "Patrol k=" + to_string(k) + " got=" + to_string(got)
                                       + " want=" + to_string(want) + tag);
        }
    }
}

// ------------------------------------------------------------
// 5) Code05：消防
//    暴力：枚举树上所有路径（不假设最优路径在直径上），
//          路径长度 <= s，答案 = max over 点 的「到路径最近距离」的最小值
// ------------------------------------------------------------
static void testFireFightingSmall() {
    for (int iter = 0; iter < 250; ++iter) {
        int n = rndInt(2, 8);
        bool unit = (iter % 2 == 0);
        vector<Edge> es = randomTreeEdges(n, unit ? 1 : 1, unit ? 1 : 3);
        BruteTree bt(n);
        for (auto& e : es) {
            bt.add(e.u, e.v, e.w);
        }
        int diam = bruteDiameter(bt, true);
        // s 从 0 到直径都测：s 很小时窗口只能覆盖单点，最容易暴露边界问题
        int s = rndInt(0, diam);
        string tag = " n=" + to_string(n) + " s=" + to_string(s) + " iter=" + to_string(iter);

        int best = INT_MAX;
        for (int u = 1; u <= n; ++u) {
            for (int v = u; v <= n; ++v) {
                vector<int> nd = bt.path(u, v);
                if (bt.sumOf(nd) > s) {
                    continue;
                }
                int worst = 0;
                for (int x = 1; x <= n; ++x) {
                    int mn = INT_MAX;
                    for (int y : nd) {
                        mn = min(mn, bt.dist(x, y));
                    }
                    worst = max(worst, mn);
                }
                best = min(best, worst);
            }
        }

        // 两遍 dfs 版本
        Code05_FireFighting1::n = n;
        Code05_FireFighting1::s = s;
        Code05_FireFighting1::build();
        for (auto& e : es) {
            Code05_FireFighting1::addEdge(e.u, e.v, e.w);
            Code05_FireFighting1::addEdge(e.v, e.u, e.w);
        }
        Code05_FireFighting1::road();
        Code05_FireFighting1::distance();
        int got1 = Code05_FireFighting1::compute();

        Code05_FireFighting2::n = n;
        Code05_FireFighting2::s = s;
        Code05_FireFighting2::build();
        for (auto& e : es) {
            Code05_FireFighting2::addEdge(e.u, e.v, e.w);
            Code05_FireFighting2::addEdge(e.v, e.u, e.w);
        }
        Code05_FireFighting2::road();
        Code05_FireFighting2::distance();
        int got2 = Code05_FireFighting2::compute();

        checkTrue(got1 == best, "FireFighting1 got=" + to_string(got1) + " want=" + to_string(best) + tag);
        checkTrue(got2 == best, "FireFighting2 got=" + to_string(got2) + " want=" + to_string(best) + tag);
    }
}

// ------------------------------------------------------------
// 6) 大数据边界：n 取 MAXN-1
// ------------------------------------------------------------
template <class T>
static int bigDiameter1(int n, const vector<int>& par, const vector<int>& pw) {
    T::n = n;
    T::build();
    for (int i = 2; i <= n; ++i) {
        T::addEdge(par[i], i, pw[i]);
        T::addEdge(i, par[i], pw[i]);
    }
    T::road();
    return T::diameter;
}

template <class T>
static int bigDiameter3(int n, const vector<int>& par, const vector<int>& pw) {
    T::n = n;
    T::build();
    for (int i = 2; i <= n; ++i) {
        T::addEdge(par[i], i, pw[i]);
        T::addEdge(i, par[i], pw[i]);
    }
    T::dp(1, 0);
    return T::diameter;
}

static void testBigDiameter() {
    cout << "[big] Code01 三版本对照 n=500000 ...\n";
    const int n = 500000;
    vector<int> par(n + 1, 0), pw(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        par[i] = rndInt(1, i - 1);
        pw[i] = rndInt(0, 10);
    }
    int a1 = bigDiameter1<Code01_Diameter1>(n, par, pw);

    Code01_Diameter2::n = n;
    Code01_Diameter2::build();
    for (int i = 2; i <= n; ++i) {
        Code01_Diameter2::addEdge(par[i], i, pw[i]);
        Code01_Diameter2::addEdge(i, par[i], pw[i]);
    }
    Code01_Diameter2::dp(1, 0);
    int a2 = INT_MIN;
    for (int i = 1; i <= n; ++i) {
        a2 = max(a2, Code01_Diameter2::ans[i]);
    }

    int a3 = bigDiameter3<Code01_Diameter3>(n, par, pw);
    checkTrue(a1 == a2 && a2 == a3,
              "Code01 大数据三版本一致: " + to_string(a1) + " / " + to_string(a2) + " / " + to_string(a3));
}

static void testBigCommonEdges() {
    cout << "[big] Code02 递归/迭代对照 n=200000 ...\n";
    const int n = 200000;
    vector<int> par(n + 1, 0), pw(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        par[i] = rndInt(1, i - 1);
        pw[i] = rndInt(1, 10);
    }
    Code02_DiameterAndCommonEdges1::n = n;
    Code02_DiameterAndCommonEdges1::build();
    for (int i = 2; i <= n; ++i) {
        Code02_DiameterAndCommonEdges1::addEdge(par[i], i, pw[i]);
        Code02_DiameterAndCommonEdges1::addEdge(i, par[i], pw[i]);
    }
    Code02_DiameterAndCommonEdges1::compute();

    Code02_DiameterAndCommonEdges2::n = n;
    Code02_DiameterAndCommonEdges2::build();
    for (int i = 2; i <= n; ++i) {
        Code02_DiameterAndCommonEdges2::addEdge(par[i], i, pw[i]);
        Code02_DiameterAndCommonEdges2::addEdge(i, par[i], pw[i]);
    }
    Code02_DiameterAndCommonEdges2::compute();

    checkTrue(Code02_DiameterAndCommonEdges1::diameter == Code02_DiameterAndCommonEdges2::diameter,
              "Code02 大数据直径一致");
    checkTrue(Code02_DiameterAndCommonEdges1::commonEdges == Code02_DiameterAndCommonEdges2::commonEdges,
              "Code02 大数据公共边数一致");
}

static void testBigBuildPark() {
    cout << "[big] Code03 n=300000 + 100000 次操作 ...\n";
    const int n = 300000;
    vector<vector<int>> adj(n + 1);
    vector<Edge> es;
    for (int i = 2; i <= n; ++i) {
        if (rndInt(0, 9) < 1) {
            continue;
        }
        int p = rndInt(1, i - 1);
        es.push_back({p, i, 1});
        adj[p].push_back(i);
        adj[i].push_back(p);
    }

    // 独立实现：先按连通块两遍 BFS 求初始直径
    vector<int> cidOf(n + 1, -1);
    vector<int> compDiam;
    vector<int> nodes;
    vector<int> distStart(n + 1, 0);
    for (int s = 1; s <= n; ++s) {
        if (cidOf[s] != -1) {
            continue;
        }
        int c = (int)compDiam.size();
        nodes.clear();
        // 收集整块
        vector<int> st;
        st.push_back(s);
        cidOf[s] = c;
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            nodes.push_back(x);
            for (int y : adj[x]) {
                if (cidOf[y] == -1) {
                    cidOf[y] = c;
                    st.push_back(y);
                }
            }
        }
        // 两遍 BFS
        int far = s, bestD = 0;
        for (int round = 0; round < 2; ++round) {
            for (int x : nodes) {
                distStart[x] = -1;
            }
            queue<int> q;
            q.push(far);
            distStart[far] = 0;
            int last = far;
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                for (int y : adj[x]) {
                    if (distStart[y] < 0) {
                        distStart[y] = distStart[x] + 1;
                        q.push(y);
                        if (distStart[y] > bestD) {
                            bestD = distStart[y];
                            last = y;
                        }
                    }
                }
            }
            far = last;
        }
        compDiam.push_back(bestD);
    }

    // 参考并查集
    vector<int> fa(n + 1);
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
    }
    function<int(int)> findRef = [&](int x) {
        while (fa[x] != x) {
            fa[x] = fa[fa[x]];
            x = fa[x];
        }
        return x;
    };

    Code03_BuildPark::build(n);
    for (auto& e : es) {
        Code03_BuildPark::addEdge(e.u, e.v);
        Code03_BuildPark::addEdge(e.v, e.u);
        int a = Code03_BuildPark::find(e.u);
        int b = Code03_BuildPark::find(e.v);
        Code03_BuildPark::father[a] = b;
        int ra = findRef(e.u), rb = findRef(e.v);
        if (ra != rb) {
            fa[ra] = rb;
        }
    }

    // dia 按“代表点”编号存（不是连通块编号），先把初始直径写到各块的代表点上
    vector<int> dia(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        dia[findRef(i)] = compDiam[cidOf[i]];
    }
    for (int i = 1; i <= n; ++i) {
        if (i == Code03_BuildPark::father[i]) {
            Code03_BuildPark::dp(i, 0);
        }
    }

    int bad = 0;
    for (int step = 0; step < 100000; ++step) {
        if (rndInt(0, 1) == 0) {
            int x = rndInt(1, n);
            int want = dia[findRef(x)];
            int got = Code03_BuildPark::query(x);
            if (got != want) {
                ++bad;
            }
        } else {
            int x = rndInt(1, n), y = rndInt(1, n);
            Code03_BuildPark::merge(x, y);
            int rx = findRef(x), ry = findRef(y);
            if (rx != ry) {
                fa[rx] = ry;
                dia[ry] = max((dia[rx] + 1) / 2 + (dia[ry] + 1) / 2 + 1, max(dia[rx], dia[ry]));
            }
        }
    }
    checkTrue(bad == 0, "Code03 大数据与参考并查集不一致次数: " + to_string(bad));
}

static void testBigPatrol() {
    cout << "[big] Code04 n=100000 唯一直径树 ...\n";
    // 构造：中心 1，四条长度互不相同的长臂 + 一堆叶子，
    // 直径唯一（最长两臂），所以第二次 dp 的结果与实现细节无关，可以独立算。
    const int n = 100000;
    vector<Edge> es;
    int armLen[4] = {3000, 2999, 1500, 1499};
    int nodeCnt = 1;
    for (int a = 0; a < 4; ++a) {
        int pre = 1;
        for (int t = 0; t < armLen[a]; ++t) {
            es.push_back({pre, ++nodeCnt, 1});
            pre = nodeCnt;
        }
    }
    int nextNode = nodeCnt + 1;
    while (nodeCnt < n) {
        es.push_back({1, nextNode++, 1});
        ++nodeCnt;
    }
    checkTrue((int)es.size() == n - 1, "Code04 构造边数正确");
    checkTrue(nodeCnt == n && nextNode == n + 1, "Code04 构造节点数正确");

    // 独立计算：两遍 BFS 求直径（邻接表）
    vector<vector<int>> adj(n + 1);
    for (auto& e : es) {
        adj[e.u].push_back(e.v);
        adj[e.v].push_back(e.u);
    }
    vector<int> par(n + 1, 0), order;
    order.reserve(n);
    order.push_back(1);
    par[1] = 0;
    for (size_t i = 0; i < order.size(); ++i) {
        int x = order[i];
        for (int y : adj[x]) {
            if (y != par[x]) {
                par[y] = x;
                order.push_back(y);
            }
        }
    }
    checkTrue((int)order.size() == n, "Code04 构造是连通树");

    vector<int> dep(n + 1, 0);
    int s1 = 1;
    for (int x : order) {
        dep[x] = (x == 1) ? 0 : dep[par[x]] + 1;
        if (dep[x] > dep[s1]) {
            s1 = x;
        }
    }
    // 从 s1 再求一次最远
    vector<int> par2(n + 1, 0), order2;
    order2.push_back(s1);
    par2[s1] = 0;
    for (size_t i = 0; i < order2.size(); ++i) {
        int x = order2[i];
        for (int y : adj[x]) {
            if (y != par2[x]) {
                par2[y] = x;
                order2.push_back(y);
            }
        }
    }
    vector<int> dep2(n + 1, 0);
    int s2 = s1;
    for (int x : order2) {
        dep2[x] = (x == s1) ? 0 : dep2[par2[x]] + 1;
        if (dep2[x] > dep2[s2]) {
            s2 = x;
        }
    }
    int d1 = dep2[s2];
    vector<char> onPath(n + 1, 0);
    for (int x = s2; x != 0; x = par2[x]) {
        onPath[x] = 1;
    }
    // 标记直径上的边后，第二直径：深度反向算
    vector<int> best(n + 1, 0);
    int d2 = INT_MIN;
    for (int i = (int)order.size() - 1; i >= 0; --i) {
        int u = order[i];
        for (int v : adj[u]) {
            if (v == par[u]) {
                continue;
            }
            int w = (onPath[u] && onPath[v]) ? -1 : 1;
            d2 = max(d2, best[u] + best[v] + w);
            best[u] = max(best[u], best[v] + w);
        }
    }

    for (int k = 1; k <= 2; ++k) {
        Code04_Patrol::n = n;
        Code04_Patrol::k = k;
        Code04_Patrol::build();
        for (auto& e : es) {
            Code04_Patrol::addEdge(e.u, e.v);
            Code04_Patrol::addEdge(e.v, e.u);
        }
        int got = Code04_Patrol::compute();
        int want = 2 * (n - 1) - d1 + 1;
        if (k == 2) {
            want = 2 * (n - 1) - d1 - d2 + 2;
        }
        checkTrue(got == want, "Code04 大数据 k=" + to_string(k) + " got=" + to_string(got)
                                   + " want=" + to_string(want));
    }
}

static void testBigFireFighting() {
    cout << "[big] Code05 递归/迭代对照 n=300000 ...\n";
    const int n = 300000;
    vector<int> par(n + 1, 0), pw(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        par[i] = rndInt(1, i - 1);
        pw[i] = rndInt(0, 5);
    }
    int s = 2000;

    Code05_FireFighting1::n = n;
    Code05_FireFighting1::s = s;
    Code05_FireFighting1::build();
    for (int i = 2; i <= n; ++i) {
        Code05_FireFighting1::addEdge(par[i], i, pw[i]);
        Code05_FireFighting1::addEdge(i, par[i], pw[i]);
    }
    Code05_FireFighting1::road();
    Code05_FireFighting1::distance();
    int a1 = Code05_FireFighting1::compute();

    Code05_FireFighting2::n = n;
    Code05_FireFighting2::s = s;
    Code05_FireFighting2::build();
    for (int i = 2; i <= n; ++i) {
        Code05_FireFighting2::addEdge(par[i], i, pw[i]);
        Code05_FireFighting2::addEdge(i, par[i], pw[i]);
    }
    Code05_FireFighting2::road();
    Code05_FireFighting2::distance();
    int a2 = Code05_FireFighting2::compute();

    checkTrue(a1 == a2, "Code05 大数据两版本一致: " + to_string(a1) + " / " + to_string(a2));
    checkTrue(a1 >= 0, "Code05 大数据答案非负");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << unitbuf;   // 崩溃时也能看到进度

    testDiameterSmall();
    cout << "[ok] Code01_Diameter1/2/3 小数据对拍 400 组\n";
    testCommonEdgesSmall();
    cout << "[ok] Code02_DiameterAndCommonEdges1/2 小数据对拍 300 组\n";
    testBuildParkSmall();
    cout << "[ok] Code03_BuildPark 小数据对拍 250 组\n";
    testPatrolSmall();
    cout << "[ok] Code04_Patrol 小数据对拍 250 组\n";
    testFireFightingSmall();
    cout << "[ok] Code05_FireFighting1/2 小数据对拍 250 组\n";

    testBigDiameter();
    testBigCommonEdges();
    testBigBuildPark();
    testBigPatrol();
    testBigFireFighting();

    if (failCount != 0) {
        cout << "FAILED: " << failCount << " 处不一致\n";
        return 1;
    }
    cout << "all pass\n";
    return 0;
}