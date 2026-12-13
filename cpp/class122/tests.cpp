// ============================================================
// 第 122 集【扩展】树上问题专题5-树上差分  ·  tests.cpp
// 对拍思路：
//   1) 小数据（n <= 9）用「枚举路径 / 枚举点集 / 枚举切边」的暴力实现做标准答案，
//      把本集 10 个 cpp 的静态方法直接当函数调用，逐题比对；
//   2) 大数据边界用「另一份独立实现」交叉验证：
//      - 链（P3128 / P3258 / POJ3417）退化成区间问题，用差分数组独立算一遍；
//      - 运输计划（P2680）三个版本互相核对 + 独立暴力在中等数据上对拍。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：.\tests.exe   必须打印 all pass
// ============================================================
#define NO_MAIN

#include "Code01_MaxFlow1.cpp"
#include "Code01_MaxFlow2.cpp"
#include "Code02_SquirrelHome1.cpp"
#include "Code02_SquirrelHome2.cpp"
#include "Code03_MinimizePriceOfTrips1.cpp"
#include "Code03_MinimizePriceOfTrips2.cpp"
#include "Code04_Network.cpp"
#include "Code05_TransportPlan1.cpp"
#include "Code05_TransportPlan2.cpp"
#include "Code05_TransportPlan3.cpp"

static mt19937_64 rng(20261211ULL);

static int rndInt(int l, int r) {
    return l + (int) (rng() % (unsigned long long) (r - l + 1));
}

static int failCount = 0;

static void checkTrue(bool cond, const string& msg) {
    if (!cond) {
        ++failCount;
        cout << "[FAIL] " << msg << '\n';
    }
}

// ------------------------------------------------------------
// 暴力工具：一棵小树，支持取任意两点的路径（按 1 号点定根）
// ------------------------------------------------------------
struct BruteTree {
    int n;
    vector<vector<int>> adj;
    vector<vector<int>> wof;
    vector<int> par, dep;

    void init(int n_) {
        n = n_;
        adj.assign(n + 1, {});
        wof.assign(n + 1, vector<int>(n + 1, 0));
        par.assign(n + 1, 0);
        dep.assign(n + 1, 0);
    }

    void add(int u, int v, int w = 0) {
        adj[u].push_back(v);
        adj[v].push_back(u);
        wof[u][v] = w;
        wof[v][u] = w;
    }

    void rootAt(int r) {
        vector<int> q;
        q.reserve(n);
        q.push_back(r);
        par[r] = 0;
        dep[r] = 1;
        for (size_t i = 0; i < q.size(); ++i) {
            int u = q[i];
            for (int v : adj[u]) {
                if (v != par[u]) {
                    par[v] = u;
                    dep[v] = dep[u] + 1;
                    q.push_back(v);
                }
            }
        }
    }

    // 返回 a 到 b 的路径上的所有节点（含两端，从 a 开始）
    vector<int> path(int a, int b) const {
        vector<int> pa, pb;
        int x = a, y = b;
        while (dep[x] > dep[y]) {
            pa.push_back(x);
            x = par[x];
        }
        while (dep[y] > dep[x]) {
            pb.push_back(y);
            y = par[y];
        }
        while (x != y) {
            pa.push_back(x);
            pb.push_back(y);
            x = par[x];
            y = par[y];
        }
        pa.push_back(x);
        for (int i = (int) pb.size() - 1; i >= 0; --i) {
            pa.push_back(pb[i]);
        }
        return pa;
    }

    // 路径边权和
    int pathWeight(int a, int b) const {
        vector<int> p = path(a, b);
        int s = 0;
        for (size_t i = 1; i < p.size(); ++i) {
            s += wof[p[i - 1]][p[i]];
        }
        return s;
    }
};

// ------------------------------------------------------------
// 1) P3128 树上点差分
// ------------------------------------------------------------
static int runMaxFlow1(int n, const vector<pair<int, int>>& edges, const vector<pair<int, int>>& ops) {
    Code01_MaxFlow1::build(n);
    for (auto& e : edges) {
        Code01_MaxFlow1::addEdge(e.first, e.second);
        Code01_MaxFlow1::addEdge(e.second, e.first);
    }
    Code01_MaxFlow1::dfs1(1, 0);
    for (auto& o : ops) {
        int l = Code01_MaxFlow1::lca(o.first, o.second);
        int lf = Code01_MaxFlow1::stjump[l][0];
        Code01_MaxFlow1::num[o.first]++;
        Code01_MaxFlow1::num[o.second]++;
        Code01_MaxFlow1::num[l]--;
        Code01_MaxFlow1::num[lf]--;
    }
    Code01_MaxFlow1::dfs2(1, 0);
    int mx = 0;
    for (int i = 1; i <= n; ++i) {
        mx = max(mx, Code01_MaxFlow1::num[i]);
    }
    return mx;
}

static int runMaxFlow2(int n, const vector<pair<int, int>>& edges, const vector<pair<int, int>>& ops) {
    Code01_MaxFlow2::build(n);
    for (auto& e : edges) {
        Code01_MaxFlow2::addEdge(e.first, e.second);
        Code01_MaxFlow2::addEdge(e.second, e.first);
    }
    Code01_MaxFlow2::dfs1(1);
    for (auto& o : ops) {
        int l = Code01_MaxFlow2::lca(o.first, o.second);
        int lf = Code01_MaxFlow2::stjump[l][0];
        Code01_MaxFlow2::num[o.first]++;
        Code01_MaxFlow2::num[o.second]++;
        Code01_MaxFlow2::num[l]--;
        Code01_MaxFlow2::num[lf]--;
    }
    Code01_MaxFlow2::dfs2(1);
    int mx = 0;
    for (int i = 1; i <= n; ++i) {
        mx = max(mx, Code01_MaxFlow2::num[i]);
    }
    return mx;
}

static void testMaxFlow() {
    // 小数据对拍
    for (int round = 0; round < 300; ++round) {
        int n = rndInt(1, 9);
        vector<pair<int, int>> edges;
        BruteTree bt;
        bt.init(n);
        for (int i = 2; i <= n; ++i) {
            int p = rndInt(1, i - 1);
            edges.push_back({p, i});
            bt.add(p, i);
        }
        bt.rootAt(1);
        int m = rndInt(1, 10);
        vector<pair<int, int>> ops;
        vector<int> cov(n + 1, 0);
        for (int i = 0; i < m; ++i) {
            int a = rndInt(1, n), b = rndInt(1, n);
            ops.push_back({a, b});
            vector<int> p = bt.path(a, b);
            for (int v : p) {
                cov[v]++;
            }
        }
        int want = 0;
        for (int i = 1; i <= n; ++i) {
            want = max(want, cov[i]);
        }
        int got1 = runMaxFlow1(n, edges, ops);
        int got2 = runMaxFlow2(n, edges, ops);
        checkTrue(got1 == want, "MaxFlow1 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got1));
        checkTrue(got2 == want, "MaxFlow2 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got2));
    }

    // 最大数据边界：n = 50000 的链，两个版本互相核对，
    // 并且链上的路径就是区间，用差分数组独立算一遍标准答案
    {
        int n = 50000;
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; ++i) {
            edges.push_back({i - 1, i});
        }
        int m = 50000;
        vector<pair<int, int>> ops;
        vector<int> diff(n + 2, 0);
        for (int i = 0; i < m; ++i) {
            int a = rndInt(1, n), b = rndInt(1, n);
            ops.push_back({a, b});
            int l = min(a, b), r = max(a, b);
            diff[l]++;
            diff[r + 1]--;
        }
        int want = 0, cur = 0;
        for (int i = 1; i <= n; ++i) {
            cur += diff[i];
            want = max(want, cur);
        }
        int got1 = runMaxFlow1(n, edges, ops);
        int got2 = runMaxFlow2(n, edges, ops);
        checkTrue(got1 == want, "MaxFlow1 big want=" + to_string(want) + " got=" + to_string(got1));
        checkTrue(got2 == want, "MaxFlow2 big want=" + to_string(want) + " got=" + to_string(got2));
        cout << "  [P3128] n=50000 m=50000 -> " << got1 << '\n';
    }
}

// ------------------------------------------------------------
// 2) P3258 松鼠的新家
// ------------------------------------------------------------
static void runSquirrel1(int n, const vector<int>& travel, const vector<pair<int, int>>& edges, vector<int>& out) {
    Code02_SquirrelHome1::build(n);
    for (int i = 1; i <= n; ++i) {
        Code02_SquirrelHome1::travel[i] = travel[i];
    }
    for (auto& e : edges) {
        Code02_SquirrelHome1::addEdge(e.first, e.second);
        Code02_SquirrelHome1::addEdge(e.second, e.first);
    }
    for (int i = 1; i < n; ++i) {
        Code02_SquirrelHome1::addQuery(Code02_SquirrelHome1::travel[i], Code02_SquirrelHome1::travel[i + 1], i);
        Code02_SquirrelHome1::addQuery(Code02_SquirrelHome1::travel[i + 1], Code02_SquirrelHome1::travel[i], i);
    }
    Code02_SquirrelHome1::compute(n);
    out.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        out[i] = Code02_SquirrelHome1::num[i];
    }
}

static void runSquirrel2(int n, const vector<int>& travel, const vector<pair<int, int>>& edges, vector<int>& out) {
    Code02_SquirrelHome2::build(n);
    for (int i = 1; i <= n; ++i) {
        Code02_SquirrelHome2::travel[i] = travel[i];
    }
    for (auto& e : edges) {
        Code02_SquirrelHome2::addEdge(e.first, e.second);
        Code02_SquirrelHome2::addEdge(e.second, e.first);
    }
    for (int i = 1; i < n; ++i) {
        Code02_SquirrelHome2::addQuery(Code02_SquirrelHome2::travel[i], Code02_SquirrelHome2::travel[i + 1], i);
        Code02_SquirrelHome2::addQuery(Code02_SquirrelHome2::travel[i + 1], Code02_SquirrelHome2::travel[i], i);
    }
    Code02_SquirrelHome2::compute(n);
    out.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        out[i] = Code02_SquirrelHome2::num[i];
    }
}

// 暴力：直接按题意模拟——出发时吃一颗，每经过/到达一个节点吃一颗，最后一个目的地不吃
static vector<int> bruteSquirrel(int n, const vector<int>& travel, const BruteTree& bt) {
    vector<int> cnt(n + 1, 0);
    cnt[travel[1]] += 1;
    for (int i = 1; i < n; ++i) {
        vector<int> p = bt.path(travel[i], travel[i + 1]);
        for (size_t j = 1; j < p.size(); ++j) {
            int v = p[j];
            if (i == n - 1 && v == travel[n]) {
                continue;
            }
            cnt[v]++;
        }
    }
    return cnt;
}

static void testSquirrel() {
    for (int round = 0; round < 200; ++round) {
        int n = rndInt(2, 9);
        vector<pair<int, int>> edges;
        BruteTree bt;
        bt.init(n);
        for (int i = 2; i <= n; ++i) {
            int p = rndInt(1, i - 1);
            edges.push_back({p, i});
            bt.add(p, i);
        }
        bt.rootAt(1);
        vector<int> travel(n + 1);
        for (int i = 1; i <= n; ++i) {
            travel[i] = i;
        }
        shuffle(travel.begin() + 1, travel.end(), rng);
        vector<int> want = bruteSquirrel(n, travel, bt);
        vector<int> got1, got2;
        runSquirrel1(n, travel, edges, got1);
        runSquirrel2(n, travel, edges, got2);
        for (int i = 1; i <= n; ++i) {
            checkTrue(got1[i] == want[i], "Squirrel1 small n=" + to_string(n) + " node=" + to_string(i) + " want=" + to_string(want[i]) + " got=" + to_string(got1[i]));
            checkTrue(got2[i] == want[i], "Squirrel2 small n=" + to_string(n) + " node=" + to_string(i) + " want=" + to_string(want[i]) + " got=" + to_string(got2[i]));
        }
    }

    // 最大数据边界：n = 300000 的链 + 随机排列
    // 链上路径仍是区间，用区间差分 + 端点修正独立算一遍标准答案
    {
        int n = 300000;
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; ++i) {
            edges.push_back({i - 1, i});
        }
        vector<int> travel(n + 1);
        for (int i = 1; i <= n; ++i) {
            travel[i] = i;
        }
        shuffle(travel.begin() + 1, travel.end(), rng);
        vector<long long> diff(n + 3, 0);
        vector<int> sub(n + 2, 0);
        for (int i = 1; i < n; ++i) {
            int a = travel[i], b = travel[i + 1];
            int l = min(a, b), r = max(a, b);
            diff[l] += 1;
            diff[r + 1] -= 1;
            sub[a] -= 1;   // 段的起点不需要额外吃糖（它是上一段的终点）
        }
        vector<int> want(n + 1, 0);
        long long cur = 0;
        for (int i = 1; i <= n; ++i) {
            cur += diff[i];
            want[i] = (int) cur + sub[i];
        }
        want[travel[1]] += 1;   // 出发时吃一颗
        want[travel[n]] -= 1;   // 最后一个目的地不吃
        vector<int> got1, got2;
        runSquirrel1(n, travel, edges, got1);
        runSquirrel2(n, travel, edges, got2);
        bool ok1 = true, ok2 = true;
        for (int i = 1; i <= n; ++i) {
            if (got1[i] != want[i]) {
                ok1 = false;
                cout << "[FAIL] Squirrel1 big node=" << i << " want=" << want[i] << " got=" << got1[i] << '\n';
                break;
            }
            if (got2[i] != want[i]) {
                ok2 = false;
                cout << "[FAIL] Squirrel2 big node=" << i << " want=" << want[i] << " got=" << got2[i] << '\n';
                break;
            }
        }
        checkTrue(ok1, "Squirrel1 big mismatch");
        checkTrue(ok2, "Squirrel2 big mismatch");
        cout << "  [P3258] n=300000 chain ok\n";
    }
}

// ------------------------------------------------------------
// 3) 最小化旅行的价格总和（LeetCode 2359 系列）
// ------------------------------------------------------------
static int runTrips1(int n, vector<vector<int>>& es, vector<int>& ps, vector<vector<int>>& ts) {
    return Code03_MinimizePriceOfTrips1::minimumTotalPrice(n, es, ps, ts);
}

static int runTrips2(int n, vector<vector<int>>& es, vector<int>& ps, vector<vector<int>>& ts) {
    return Code03_MinimizePriceOfTrips2::minimumTotalPrice(n, es, ps, ts);
}

static int bruteTrips(int n, vector<vector<int>>& es, vector<int>& ps, vector<vector<int>>& ts) {
    BruteTree bt;
    bt.init(n);   // 这一题编号从 0 开始，工具用 n+1 个位置，0 号点当 1 号点用
    for (auto& e : es) {
        bt.add(e[0] + 1, e[1] + 1);
    }
    bt.rootAt(1);
    vector<int> cov(n + 1, 0);
    for (auto& t : ts) {
        vector<int> p = bt.path(t[0] + 1, t[1] + 1);
        for (int v : p) {
            cov[v - 1]++;
        }
    }
    int best = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        bool ok = true;
        for (auto& e : es) {
            if (((mask >> e[0]) & 1) && ((mask >> e[1]) & 1)) {
                ok = false;
                break;
            }
        }
        if (!ok) {
            continue;
        }
        int sum = 0;
        for (int v = 0; v < n; ++v) {
            sum += cov[v] * (((mask >> v) & 1) ? ps[v] / 2 : ps[v]);
        }
        best = min(best, sum);
    }
    return best;
}

static void testTrips() {
    // LeetCode 官方样例
    {
        vector<vector<int>> es = {{0, 1}, {1, 2}, {1, 3}};
        vector<int> ps = {2, 2, 10, 6};
        vector<vector<int>> ts = {{0, 3}, {2, 1}, {2, 3}};
        int a = runTrips1(4, es, ps, ts);
        int b = runTrips2(4, es, ps, ts);
        checkTrue(a == 23, "Trips1 sample1 want 23 got " + to_string(a));
        checkTrue(b == 23, "Trips2 sample1 want 23 got " + to_string(b));
        cout << "  [LeetCode sample1] " << a << '\n';
    }
    {
        vector<vector<int>> es = {{0, 1}};
        vector<int> ps = {2, 2};
        vector<vector<int>> ts = {{0, 0}};
        int a = runTrips1(2, es, ps, ts);
        int b = runTrips2(2, es, ps, ts);
        checkTrue(a == 1, "Trips1 sample2 want 1 got " + to_string(a));
        checkTrue(b == 1, "Trips2 sample2 want 1 got " + to_string(b));
    }

    // 小数据枚举点集对拍（n <= 12）
    for (int round = 0; round < 200; ++round) {
        int n = rndInt(1, 12);
        vector<vector<int>> es;
        for (int i = 1; i < n; ++i) {
            es.push_back({rndInt(0, i - 1), i});
        }
        vector<int> ps(n);
        for (int i = 0; i < n; ++i) {
            ps[i] = rndInt(0, 20);
        }
        int m = rndInt(1, 6);
        vector<vector<int>> ts;
        for (int i = 0; i < m; ++i) {
            ts.push_back({rndInt(0, n - 1), rndInt(0, n - 1)});
        }
        int want = bruteTrips(n, es, ps, ts);
        int got1 = runTrips1(n, es, ps, ts);
        int got2 = runTrips2(n, es, ps, ts);
        checkTrue(got1 == want, "Trips1 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got1));
        checkTrue(got2 == want, "Trips2 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got2));
    }

    // 边界：全题最大规模 n = 50（点数上限）、trips 数量 50，两个版本互相对照，
    // 同时用一个自洽的不变量：答案一定 <= 不选任何点时的总代价，也 >= 0
    {
        int n = 50;
        vector<vector<int>> es;
        for (int i = 1; i < n; ++i) {
            es.push_back({i - 1, i});   // 链，逼出最深的递归
        }
        vector<int> ps(n);
        for (int i = 0; i < n; ++i) {
            ps[i] = rndInt(1, 50);
        }
        vector<vector<int>> ts;
        for (int i = 0; i < 50; ++i) {
            ts.push_back({rndInt(0, n - 1), rndInt(0, n - 1)});
        }
        // 不选任何点的总代价，用最朴素的逐条路径求和算
        BruteTree bt;
        bt.init(n);
        for (auto& e : es) {
            bt.add(e[0] + 1, e[1] + 1);
        }
        bt.rootAt(1);
        long long plain = 0;
        for (auto& t : ts) {
            vector<int> p = bt.path(t[0] + 1, t[1] + 1);
            for (int v : p) {
                plain += ps[v - 1];
            }
        }
        int got1 = runTrips1(n, es, ps, ts);
        int got2 = runTrips2(n, es, ps, ts);
        checkTrue(got1 == got2, "Trips1/Trips2 big disagree " + to_string(got1) + " vs " + to_string(got2));
        checkTrue(got1 >= 0 && (long long) got1 <= plain, "Trips big out of range");
        cout << "  [LeetCode n=50] " << got1 << '\n';
    }
}

// ------------------------------------------------------------
// 4) POJ3417 Network（边差分）
// ------------------------------------------------------------
static long long runNetwork(int n, const vector<pair<int, int>>& edges, const vector<pair<int, int>>& newEdges) {
    Code04_Network::n = n;
    Code04_Network::build();
    Code04_Network::m = (int) newEdges.size();
    for (auto& e : edges) {
        Code04_Network::addEdge(e.first, e.second);
        Code04_Network::addEdge(e.second, e.first);
    }
    Code04_Network::dfs1(1, 0);
    for (auto& e : newEdges) {
        int l = Code04_Network::lca(e.first, e.second);
        Code04_Network::num[e.first]++;
        Code04_Network::num[e.second]++;
        Code04_Network::num[l] -= 2;
    }
    Code04_Network::dfs2(1, 0);
    return Code04_Network::ans;
}

// 暴力：真按题意，枚举「一条老边 + 一条新边」一起删掉，再判图是否还连通
static long long bruteNetwork(int n, const vector<pair<int, int>>& edges, const vector<pair<int, int>>& newEdges) {
    int total = (int) edges.size() + (int) newEdges.size();
    vector<vector<int>> adj(n + 1);
    vector<int> eu(total), ev(total);
    for (int i = 0; i < (int) edges.size(); ++i) {
        eu[i] = edges[i].first;
        ev[i] = edges[i].second;
    }
    for (int i = 0; i < (int) newEdges.size(); ++i) {
        eu[(int) edges.size() + i] = newEdges[i].first;
        ev[(int) edges.size() + i] = newEdges[i].second;
    }
    long long ans = 0;
    for (int te = 0; te < (int) edges.size(); ++te) {
        for (int ne = (int) edges.size(); ne < total; ++ne) {
            for (int i = 1; i <= n; ++i) {
                adj[i].clear();
            }
            for (int i = 0; i < total; ++i) {
                if (i == te || i == ne) {
                    continue;
                }
                adj[eu[i]].push_back(ev[i]);
                adj[ev[i]].push_back(eu[i]);
            }
            vector<char> vis(n + 1, 0);
            vector<int> q;
            q.push_back(1);
            vis[1] = 1;
            for (size_t h = 0; h < q.size(); ++h) {
                int u = q[h];
                for (int v : adj[u]) {
                    if (!vis[v]) {
                        vis[v] = 1;
                        q.push_back(v);
                    }
                }
            }
            if ((int) q.size() < n) {
                ++ans;
            }
        }
    }
    return ans;
}

static void testNetwork() {
    for (int round = 0; round < 200; ++round) {
        int n = rndInt(2, 8);
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; ++i) {
            edges.push_back({rndInt(1, i - 1), i});
        }
        int m = rndInt(0, 4);
        vector<pair<int, int>> ns;
        for (int i = 0; i < m; ++i) {
            int a = rndInt(1, n), b = rndInt(1, n);
            while (b == a) {
                b = rndInt(1, n);
            }
            ns.push_back({a, b});
        }
        long long want = bruteNetwork(n, edges, ns);
        long long got = runNetwork(n, edges, ns);
        checkTrue(got == want, "Network small n=" + to_string(n) + " m=" + to_string(m) + " want=" + to_string(want) + " got=" + to_string(got));
    }

    // 最大数据边界：n = 100000 的链 + m 条新边
    // 链上「老边 i 被多少条新边跨过」就是区间覆盖数，用差分独立算
    // 新边数量故意取得不大（2000），这样 cov==0 / cov==1 的老边都会出现，
    // 能同时验证 ans += m 和 ans += 1 两个分支
    {
        int n = 100000;
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; ++i) {
            edges.push_back({i - 1, i});
        }
        int m = 2000;
        vector<pair<int, int>> ns;
        vector<int> diff(n + 2, 0);
        for (int i = 0; i < m; ++i) {
            int a = rndInt(1, n), b = rndInt(1, n);
            while (b == a) {
                b = rndInt(1, n);
            }
            ns.push_back({a, b});
            int l = min(a, b), r = max(a, b);
            diff[l]++;
            diff[r]--;
        }
        long long want = 0;
        int cur = 0;
        for (int i = 1; i < n; ++i) {
            cur += diff[i];
            if (cur == 0) {
                want += m;
            } else if (cur == 1) {
                want += 1;
            }
        }
        long long got = runNetwork(n, edges, ns);
        checkTrue(got == want, "Network big want=" + to_string(want) + " got=" + to_string(got));
        cout << "  [POJ3417] n=100000 m=2000 -> " << got << '\n';
    }
}

// ------------------------------------------------------------
// 5) P2680 运输计划
// ------------------------------------------------------------
static int runTP1(int n, int m, const vector<pair<pair<int, int>, int>>& edges, const vector<pair<int, int>>& plans) {
    Code05_TransportPlan1::n = n;
    Code05_TransportPlan1::build();
    Code05_TransportPlan1::m = m;
    for (auto& e : edges) {
        Code05_TransportPlan1::addEdge(e.first.first, e.first.second, e.second);
        Code05_TransportPlan1::addEdge(e.first.second, e.first.first, e.second);
    }
    for (int i = 0; i < m; ++i) {
        Code05_TransportPlan1::quesu[i + 1] = plans[i].first;
        Code05_TransportPlan1::quesv[i + 1] = plans[i].second;
        Code05_TransportPlan1::addQuery(plans[i].first, plans[i].second, i + 1);
        Code05_TransportPlan1::addQuery(plans[i].second, plans[i].first, i + 1);
    }
    return Code05_TransportPlan1::compute();
}

static int runTP2(int n, int m, const vector<pair<pair<int, int>, int>>& edges, const vector<pair<int, int>>& plans) {
    Code05_TransportPlan2::n = n;
    Code05_TransportPlan2::build();
    Code05_TransportPlan2::m = m;
    for (auto& e : edges) {
        Code05_TransportPlan2::addEdge(e.first.first, e.first.second, e.second);
        Code05_TransportPlan2::addEdge(e.first.second, e.first.first, e.second);
    }
    for (int i = 0; i < m; ++i) {
        Code05_TransportPlan2::quesu[i + 1] = plans[i].first;
        Code05_TransportPlan2::quesv[i + 1] = plans[i].second;
        Code05_TransportPlan2::addQuery(plans[i].first, plans[i].second, i + 1);
        Code05_TransportPlan2::addQuery(plans[i].second, plans[i].first, i + 1);
    }
    return Code05_TransportPlan2::compute();
}

static int runTP3(int n, int m, const vector<pair<pair<int, int>, int>>& edges, const vector<pair<int, int>>& plans) {
    Code05_TransportPlan3::n = n;
    Code05_TransportPlan3::build();
    Code05_TransportPlan3::m = m;
    for (auto& e : edges) {
        Code05_TransportPlan3::addEdge(e.first.first, e.first.second, e.second);
        Code05_TransportPlan3::addEdge(e.first.second, e.first.first, e.second);
    }
    for (int i = 0; i < m; ++i) {
        Code05_TransportPlan3::quesu[i + 1] = plans[i].first;
        Code05_TransportPlan3::quesv[i + 1] = plans[i].second;
        Code05_TransportPlan3::addQuery(plans[i].first, plans[i].second, i + 1);
        Code05_TransportPlan3::addQuery(plans[i].second, plans[i].first, i + 1);
    }
    return Code05_TransportPlan3::compute();
}

// 暴力：枚举每一条边把它清零，重算所有计划的代价取最大，最后取最小
static int bruteTP(int n, const vector<pair<pair<int, int>, int>>& edges, const vector<pair<int, int>>& plans, const BruteTree& bt) {
    int m = (int) plans.size();
    vector<int> cost(m, 0);
    for (int i = 0; i < m; ++i) {
        cost[i] = bt.pathWeight(plans[i].first, plans[i].second);
    }
    int best = 0;
    for (int i = 0; i < m; ++i) {
        best = max(best, cost[i]);
    }
    if (n == 1) {
        return 0;
    }
    for (auto& e : edges) {
        int a = e.first.first, b = e.first.second, w = e.second;
        int mx = 0;
        for (int i = 0; i < m; ++i) {
            int c = cost[i];
            vector<int> p = bt.path(plans[i].first, plans[i].second);
            for (size_t j = 1; j < p.size(); ++j) {
                int x = p[j - 1], y = p[j];
                if ((x == a && y == b) || (x == b && y == a)) {
                    c -= w;
                    break;
                }
            }
            mx = max(mx, c);
        }
        best = min(best, mx);
    }
    return best;
}

static void testTransportPlan() {
    for (int round = 0; round < 200; ++round) {
        int n = rndInt(1, 8);
        vector<pair<pair<int, int>, int>> edges;
        BruteTree bt;
        bt.init(n);
        for (int i = 2; i <= n; ++i) {
            int p = rndInt(1, i - 1);
            int w = rndInt(1, 10);
            edges.push_back({{p, i}, w});
            bt.add(p, i, w);
        }
        bt.rootAt(1);
        int m = rndInt(1, 6);
        vector<pair<int, int>> plans;
        for (int i = 0; i < m; ++i) {
            plans.push_back({rndInt(1, n), rndInt(1, n)});
        }
        int want = bruteTP(n, edges, plans, bt);
        int got1 = runTP1(n, m, edges, plans);
        int got2 = runTP2(n, m, edges, plans);
        int got3 = runTP3(n, m, edges, plans);
        checkTrue(got1 == want, "TP1 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got1));
        checkTrue(got2 == want, "TP2 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got2));
        checkTrue(got3 == want, "TP3 small n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got3));
    }

    // 中等数据（n = 300, m = 300）再对拍一次，逼出多轮二分
    for (int round = 0; round < 5; ++round) {
        int n = 300;
        vector<pair<pair<int, int>, int>> edges;
        BruteTree bt;
        bt.init(n);
        for (int i = 2; i <= n; ++i) {
            int p = (round % 2 == 0) ? i - 1 : rndInt(1, i - 1);
            int w = rndInt(1, 1000);
            edges.push_back({{p, i}, w});
            bt.add(p, i, w);
        }
        bt.rootAt(1);
        int m = 300;
        vector<pair<int, int>> plans;
        for (int i = 0; i < m; ++i) {
            plans.push_back({rndInt(1, n), rndInt(1, n)});
        }
        int want = bruteTP(n, edges, plans, bt);
        int got1 = runTP1(n, m, edges, plans);
        int got2 = runTP2(n, m, edges, plans);
        int got3 = runTP3(n, m, edges, plans);
        checkTrue(got1 == want, "TP1 mid round=" + to_string(round) + " want=" + to_string(want) + " got=" + to_string(got1));
        checkTrue(got2 == want, "TP2 mid round=" + to_string(round) + " want=" + to_string(want) + " got=" + to_string(got2));
        checkTrue(got3 == want, "TP3 mid round=" + to_string(round) + " want=" + to_string(want) + " got=" + to_string(got3));
    }
    cout << "  [P2680] n<=300 对拍通过\n";

    // 最大数据边界：n = 300000 的链 + m = 300000 条计划
    // 链上代价就是前缀和之差，三个版本互相核对，并检查答案落在 [0, maxCost]
    {
        int n = 300000;
        vector<pair<pair<int, int>, int>> edges;
        vector<long long> pref(n + 1, 0);
        for (int i = 2; i <= n; ++i) {
            int w = rndInt(1, 1000);
            edges.push_back({{i - 1, i}, w});
            pref[i] = pref[i - 1] + w;
        }
        int m = 300000;
        vector<pair<int, int>> plans;
        long long maxCost = 0;
        for (int i = 0; i < m; ++i) {
            int a = rndInt(1, n), b = rndInt(1, n);
            plans.push_back({a, b});
            maxCost = max(maxCost, llabs(pref[a] - pref[b]));
        }
        int got1 = runTP1(n, m, edges, plans);
        int got2 = runTP2(n, m, edges, plans);
        int got3 = runTP3(n, m, edges, plans);
        checkTrue(got1 == got2, "TP1/TP2 big disagree " + to_string(got1) + " vs " + to_string(got2));
        checkTrue(got1 == got3, "TP1/TP3 big disagree " + to_string(got1) + " vs " + to_string(got3));
        checkTrue(got1 >= 0 && (long long) got1 <= maxCost, "TP big out of range");
        cout << "  [P2680] n=300000 m=300000 -> " << got1 << " (maxCost=" << maxCost << ")\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout << "[1/5] P3128 树上点差分 ...\n";
    testMaxFlow();
    cout << "[2/5] P3258 松鼠的新家 ...\n";
    testSquirrel();
    cout << "[3/5] LeetCode 最小化旅行的价格总和 ...\n";
    testTrips();
    cout << "[4/5] POJ3417 Network ...\n";
    testNetwork();
    cout << "[5/5] P2680 运输计划 ...\n";
    testTransportPlan();

    if (failCount == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "FAILED, count = " << failCount << '\n';
    return 1;
}