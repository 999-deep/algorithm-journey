// ============================================================
// 第 061 集【必备】最小生成树  ·  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe   期望输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_Kruskal.cpp"
#include "Code02_PrimDynamic.cpp"
#include "Code02_PrimStatic.cpp"
#include "Code03_Water_Leetcode.cpp"
#include "Code03_Water_Luogu.cpp"
#include "Code04_CheckingExistenceOfEdgeLengthLimit.cpp"
#include "Code05_BusyCities.cpp"

static int failures = 0;

static void check(bool ok, const string& what) {
    if (!ok) {
        failures++;
        cerr << "FAIL: " << what << "\n";
    }
}

// ---------------- 通用小工具 ----------------
struct TestDSU {
    vector<int> f;
    explicit TestDSU(int n) : f(n) { iota(f.begin(), f.end(), 0); }
    int find(int x) {
        while (f[x] != x) { f[x] = f[f[x]]; x = f[x]; }
        return x;
    }
    bool merge(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        f[a] = b;
        return true;
    }
};

// 暴力最小生成树：节点编号 first .. first+N-1，需要恰好 N-1 条边且连通
// 返回 MST 权值；不连通返回 LLONG_MAX；边太多（>20）返回 LLONG_MIN 表示不适用
static long long bruteMst(int first, int N, const vector<array<int, 3>>& es) {
    int m = (int)es.size();
    if (m > 20) return LLONG_MIN;
    if (N == 1) return 0;
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount((unsigned)mask) != N - 1) continue;
        TestDSU d(first + N);
        long long sum = 0;
        for (int i = 0; i < m; i++) {
            if ((mask >> i) & 1) {
                d.merge(es[i][0], es[i][1]);
                sum += es[i][2];
            }
        }
        bool ok = true;
        int r = d.find(first);
        for (int v = first; v < first + N && ok; v++) {
            if (d.find(v) != r) ok = false;
        }
        if (ok) best = min(best, sum);
    }
    return best;
}

// 暴力瓶颈：所有生成树里「最大边权」的最小值；不连通返回 LLONG_MAX
static long long bruteBottleneck(int N, const vector<array<int, 3>>& es) {
    int m = (int)es.size();
    if (N == 1) return 0;
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount((unsigned)mask) != N - 1) continue;
        TestDSU d(N + 1);
        int mx = 0;
        for (int i = 0; i < m; i++) {
            if ((mask >> i) & 1) {
                d.merge(es[i][0], es[i][1]);
                mx = max(mx, es[i][2]);
            }
        }
        bool ok = true;
        int r = d.find(1);
        for (int v = 1; v <= N && ok; v++) {
            if (d.find(v) != r) ok = false;
        }
        if (ok) best = min(best, (long long)mx);
    }
    return best;
}

// 独立实现的 Prim（节点 0..N-1），用于大数据的交叉验证
static long long primMstGeneric(int N, const vector<array<int, 3>>& es) {
    vector<vector<pair<int, int>>> g(N);
    for (const auto& e : es) {
        g[e[0]].push_back({e[1], e[2]});
        g[e[1]].push_back({e[0], e[2]});
    }
    vector<char> in(N, 0);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    pq.push({0, 0});
    long long ans = 0;
    int cnt = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (in[u]) continue;
        in[u] = 1;
        cnt++;
        ans += w;
        for (const auto& e : g[u]) {
            if (!in[e.first]) pq.push({e.second, e.first});
        }
    }
    return cnt == N ? ans : -1;
}

// ---------------- 四个实现各自的调用包装 ----------------
static string runKruskal(int n, const vector<array<int, 3>>& es) {
    Code01_Kruskal::n = n;
    Code01_Kruskal::m = (int)es.size();
    for (size_t i = 0; i < es.size(); i++) {
        Code01_Kruskal::edges[i][0] = es[i][0];
        Code01_Kruskal::edges[i][1] = es[i][1];
        Code01_Kruskal::edges[i][2] = es[i][2];
    }
    return Code01_Kruskal::compute();
}

static string runPrimDynamic(int n, const vector<array<int, 3>>& es) {
    vector<vector<pair<int, int>>> g(n + 1);
    for (const auto& e : es) {
        g[e[0]].push_back({e[1], e[2]});
        g[e[1]].push_back({e[0], e[2]});
    }
    return Code02_PrimDynamic::compute(n, g);
}

static string runPrimStatic(int n, const vector<array<int, 3>>& es) {
    Code02_PrimStatic::n = n;
    Code02_PrimStatic::m = (int)es.size();
    Code02_PrimStatic::build();
    for (const auto& e : es) {
        Code02_PrimStatic::addEdge(e[0], e[1], e[2]);
        Code02_PrimStatic::addEdge(e[1], e[0], e[2]);
    }
    return Code02_PrimStatic::compute();
}

static string runBusy(int n, const vector<array<int, 3>>& es) {
    Code05_BusyCities::n = n;
    Code05_BusyCities::m = (int)es.size();
    for (size_t i = 0; i < es.size(); i++) {
        Code05_BusyCities::edges[i][0] = es[i][0];
        Code05_BusyCities::edges[i][1] = es[i][1];
        Code05_BusyCities::edges[i][2] = es[i][2];
    }
    return Code05_BusyCities::compute();
}

int main() {
    ios::sync_with_stdio(false);
    mt19937 rng(20261031);

    // ---------- 1. 小图暴力对拍：Kruskal / Prim 两种写法 vs 子集枚举 ----------
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 5);
        vector<array<int, 3>> es;
        for (int u = 1; u <= n; u++) {
            for (int v = u + 1; v <= n; v++) {
                if (rng() % 100 < 60) es.push_back({u, v, 1 + (int)(rng() % 20)});
            }
        }
        shuffle(es.begin(), es.end(), rng);
        long long b = bruteMst(1, n, es);
        string exp = (b == LLONG_MAX) ? string("orz") : to_string(b);
        string a1 = runKruskal(n, es);
        string a2 = runPrimDynamic(n, es);
        string a3 = runPrimStatic(n, es);
        check(a1 == exp, "kruskal small n=" + to_string(n) + " got " + a1 + " exp " + exp);
        check(a2 == exp, "primDynamic small n=" + to_string(n) + " got " + a2 + " exp " + exp);
        check(a3 == exp, "primStatic small n=" + to_string(n) + " got " + a3 + " exp " + exp);
    }

    // ---------- 2. 稍大随机图：三个实现互相交叉验证 ----------
    for (int iter = 0; iter < 600; iter++) {
        int n = 1 + (int)(rng() % 8);
        vector<array<int, 3>> es;
        for (int u = 1; u <= n; u++) {
            for (int v = u + 1; v <= n; v++) {
                if (rng() % 100 < 50) es.push_back({u, v, 1 + (int)(rng() % 100)});
            }
        }
        string a1 = runKruskal(n, es);
        string a2 = runPrimDynamic(n, es);
        string a3 = runPrimStatic(n, es);
        check(a1 == a2, "cross kruskal/primDynamic n=" + to_string(n));
        check(a1 == a3, "cross kruskal/primStatic n=" + to_string(n));
    }

    // ---------- 3. 极端小数据 ----------
    {
        vector<array<int, 3>> none;
        check(runKruskal(1, none) == "0", "n=1 kruskal");
        check(runPrimDynamic(1, none) == "0", "n=1 primDynamic");
        check(runPrimStatic(1, none) == "0", "n=1 primStatic");
        vector<array<int, 3>> one = {{1, 2, 7}};
        check(runKruskal(3, one) == "orz", "disconnected kruskal");
        check(runPrimDynamic(3, one) == "orz", "disconnected primDynamic");
        check(runPrimStatic(3, one) == "orz", "disconnected primStatic");
        // 重边 + 大量同权边
        vector<array<int, 3>> dup = {{1, 2, 5}, {1, 2, 3}, {2, 3, 3}, {1, 3, 9}, {2, 3, 4}};
        check(runKruskal(3, dup) == "6", "duplicated edges kruskal");
        check(runPrimStatic(3, dup) == "6", "duplicated edges primStatic");
    }

    // ---------- 4. 最大规模边界：n=5000, m=200000 ----------
    {
        const int N = 5000, M = 200000;
        vector<array<int, 3>> es;
        es.reserve(M);
        for (int v = 2; v <= N; v++) {
            es.push_back({(int)(rng() % (v - 1)) + 1, v, 1 + (int)(rng() % 10000)});
        }
        while ((int)es.size() < M) {
            int u = 1 + (int)(rng() % N);
            int v = 1 + (int)(rng() % N);
            if (u == v) continue;
            es.push_back({u, v, 1 + (int)(rng() % 10000)});
        }
        string a1 = runKruskal(N, es);
        string a2 = runPrimDynamic(N, es);
        string a3 = runPrimStatic(N, es);
        check(a1 != "orz", "max kruskal connected");
        check(a1 == a2, "max kruskal/primDynamic");
        check(a1 == a3, "max kruskal/primStatic");
    }

    // ---------- 5. 水井（洛谷 P1550）：小数据暴力 + 大数据交叉验证 ----------
    for (int iter = 0; iter < 300; iter++) {
        int n = 1 + (int)(rng() % 5);
        vector<array<int, 3>> es;
        for (int i = 1; i <= n; i++) {
            Code03_Water_Luogu::cost[i] = (int)(rng() % 50);
            es.push_back({0, i, Code03_Water_Luogu::cost[i]});
        }
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                int w = (int)(rng() % 50);
                Code03_Water_Luogu::mat[i][j] = w;
                Code03_Water_Luogu::mat[j][i] = w;
                es.push_back({i, j, w});
            }
        }
        Code03_Water_Luogu::n = n;
        long long exp = bruteMst(0, n + 1, es);
        int got = Code03_Water_Luogu::compute();
        check(exp != LLONG_MAX && got == exp,
              "water luogu small n=" + to_string(n) + " got " + to_string(got) + " exp " + to_string(exp));
    }
    {
        // 最大 n=300，用独立 Prim 交叉验证
        const int N = 300;
        vector<array<int, 3>> es;
        for (int i = 1; i <= N; i++) {
            Code03_Water_Luogu::cost[i] = (int)(rng() % 100001);
            es.push_back({0, i, Code03_Water_Luogu::cost[i]});
        }
        for (int i = 1; i <= N; i++) {
            for (int j = i + 1; j <= N; j++) {
                int w = (int)(rng() % 100001);
                Code03_Water_Luogu::mat[i][j] = w;
                Code03_Water_Luogu::mat[j][i] = w;
                es.push_back({i, j, w});
            }
        }
        Code03_Water_Luogu::n = N;
        long long exp = primMstGeneric(N + 1, es);
        int got = Code03_Water_Luogu::compute();
        check(got == exp, "water luogu max n=300 got " + to_string(got) + " exp " + to_string(exp));
    }

    // ---------- 6. 水资源分配（LeetCode 1168）：暴力 + 大数据 ----------
    for (int iter = 0; iter < 300; iter++) {
        int n = 1 + (int)(rng() % 4);
        vector<int> wells(n);
        vector<vector<int>> pipes;
        vector<array<int, 3>> es;
        for (int i = 0; i < n; i++) {
            wells[i] = (int)(rng() % 50);
            es.push_back({0, i + 1, wells[i]});
        }
        for (int i = 0; i < 6; i++) {
            int u = 1 + (int)(rng() % n);
            int v = 1 + (int)(rng() % n);
            if (u == v) continue;
            int w = (int)(rng() % 50);
            pipes.push_back({u, v, w});
            es.push_back({u, v, w});
        }
        long long exp = bruteMst(0, n + 1, es);
        int got = Code03_Water_Leetcode::minCostToSupplyWater(n, wells, pipes);
        check(exp != LLONG_MAX && got == exp,
              "water leetcode small n=" + to_string(n) + " got " + to_string(got) + " exp " + to_string(exp));
    }
    {
        // 最大规模 n=10000, pipes=10000
        const int N = 10000;
        vector<int> wells(N);
        vector<vector<int>> pipes;
        vector<array<int, 3>> es;
        for (int i = 0; i < N; i++) {
            wells[i] = (int)(rng() % 100001);
            es.push_back({0, i + 1, wells[i]});
        }
        for (int i = 0; i < 10000; i++) {
            int u = 1 + (int)(rng() % N);
            int v = 1 + (int)(rng() % N);
            if (u == v) {
                i--;
                continue;
            }
            int w = (int)(rng() % 100001);
            pipes.push_back({u, v, w});
            es.push_back({u, v, w});
        }
        long long exp = primMstGeneric(N + 1, es);
        int got = Code03_Water_Leetcode::minCostToSupplyWater(N, wells, pipes);
        check(got == exp, "water leetcode max n=10000 got " + to_string(got) + " exp " + to_string(exp));
    }

    // ---------- 7. Code04 离线并查集：小数据暴力 DFS ----------
    {
        int checked = 0;
        for (int iter = 0; iter < 300; iter++) {
            int n = 1 + (int)(rng() % 6);
            vector<vector<int>> edges;
            int m = (int)(rng() % 10);
            if (n == 1) m = 0;   // 单点图没有合法的自环边
            for (int i = 0; i < m; i++) {
                int u = (int)(rng() % n);
                int v = (int)(rng() % n);
                while (u == v) v = (int)(rng() % n);
                edges.push_back({u, v, (int)(rng() % 10)});
            }
            int k = 1 + (int)(rng() % 8);
            vector<vector<int>> queries;
            for (int i = 0; i < k; i++) {
                queries.push_back({(int)(rng() % n), (int)(rng() % n), (int)(rng() % 12)});
            }
            // 暴力：每个查询做一次只走 w < limit 的 DFS
            vector<bool> exp(k, false);
            for (int qi = 0; qi < k; qi++) {
                int s = queries[qi][0], t = queries[qi][1], lim = queries[qi][2];
                vector<vector<int>> g(n);
                for (const auto& e : edges) {
                    if (e[2] < lim) {
                        g[e[0]].push_back(e[1]);
                        g[e[1]].push_back(e[0]);
                    }
                }
                vector<char> vis(n, 0);
                vector<int> st{s};
                vis[s] = 1;
                while (!st.empty()) {
                    int u = st.back();
                    st.pop_back();
                    for (int v : g[u]) {
                        if (!vis[v]) { vis[v] = 1; st.push_back(v); }
                    }
                }
                exp[qi] = vis[t];
            }
            vector<vector<int>> e2 = edges;
            vector<vector<int>> q2 = queries;
            vector<bool> got = Code04_CheckingExistenceOfEdgeLengthLimit::distanceLimitedPathsExist(n, e2, q2);
            checked++;
            check(got == exp, "code04 small n=" + to_string(n) + " query#" + to_string(iter));
        }
        check(checked == 300, "code04 small count");
    }
    {
        // 最大边界：n=100000 的链，边 (i,i+1) 的权为 i+1，
        // 则 p<q 连通当且仅当 max(p,q) < limit（全部边严格小于 limit）
        const int N = 100000;
        vector<vector<int>> edges;
        for (int i = 0; i + 1 < N; i++) {
            edges.push_back({i, i + 1, i + 1});
        }
        const int K = 100000;
        vector<vector<int>> queries;
        vector<bool> exp(K, false);
        for (int i = 0; i < K; i++) {
            int p = (int)(rng() % N);
            int q = (int)(rng() % N);
            int lim = (int)(rng() % 100002);
            queries.push_back({p, q, lim});
            if (p == q) exp[i] = true;
            else exp[i] = max(p, q) < lim;
        }
        vector<bool> got = Code04_CheckingExistenceOfEdgeLengthLimit::distanceLimitedPathsExist(N, edges, queries);
        check(got == exp, "code04 max chain n=100000");
        // 两个点之间有多条边的情况
        vector<vector<int>> e3 = {{0, 1, 5}, {0, 1, 2}, {1, 2, 2}};
        vector<vector<int>> q3 = {{0, 2, 3}, {0, 2, 6}, {0, 0, 0}};
        vector<bool> g3 = Code04_CheckingExistenceOfEdgeLengthLimit::distanceLimitedPathsExist(3, e3, q3);
        check(g3[0] == true, "code04 multi-edge tight");
        check(g3[1] == true, "code04 multi-edge loose");
        check(g3[2] == true, "code04 self query");
    }

    // ---------- 8. 繁忙的都市（P2330）：瓶颈边暴力 + 最大规模 ----------
    for (int iter = 0; iter < 200; iter++) {
        int n = 2 + (int)(rng() % 5);
        vector<array<int, 3>> es;
        // 先造一棵随机树保证连通
        for (int v = 2; v <= n; v++) {
            int u = 1 + (int)(rng() % (v - 1));
            es.push_back({u, v, 1 + (int)(rng() % 30)});
        }
        for (int i = 0; i < 4; i++) {
            int u = 1 + (int)(rng() % n);
            int v = 1 + (int)(rng() % n);
            if (u == v) continue;
            es.push_back({u, v, 1 + (int)(rng() % 30)});
        }
        long long b = bruteBottleneck(n, es);
        string got = runBusy(n, es);
        string exp = to_string(n - 1) + " " + to_string(b);
        check(got == exp, "busy small n=" + to_string(n) + " got " + got + " exp " + exp);
    }
    {
        const int N = 300, M = 8000;
        vector<array<int, 3>> es;
        es.reserve(M);
        for (int v = 2; v <= N; v++) {
            es.push_back({1 + (int)(rng() % (v - 1)), v, 1 + (int)(rng() % 100000)});
        }
        while ((int)es.size() < M) {
            int u = 1 + (int)(rng() % N);
            int v = 1 + (int)(rng() % N);
            if (u == v) continue;
            es.push_back({u, v, 1 + (int)(rng() % 100000)});
        }
        // 独立验证：最小瓶颈 = 把边升序加、首次连通时的边权
        vector<pair<int, pair<int, int>>> tmp;
        for (const auto& e : es) tmp.push_back({e[2], {e[0], e[1]}});
        sort(tmp.begin(), tmp.end());
        TestDSU d(N + 1);
        int mx = 0, cnt = 0;
        for (const auto& e : tmp) {
            if (d.merge(e.second.first, e.second.second)) {
                mx = e.first;
                if (++cnt == N - 1) break;
            }
        }
        string got = runBusy(N, es);
        string exp = to_string(N - 1) + " " + to_string(mx);
        check(got == exp, "busy max n=300 m=8000 got " + got + " exp " + exp);
    }

    if (failures == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed: " << failures << "\n";
    return 1;
}