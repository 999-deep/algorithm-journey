// ============================================================
// 第 207 集 正确性验证（随机对拍）
//   把本目录下 14 个 cpp 全部用 #define NO_MAIN 引入，
//   每个算法都用「另一套独立写法」当标准答案对拍：
//     - 闭包类：每个源点做一次 BFS/DFS，和 bitset 闭包逐位比对
//     - Code06：按阈值 k 从小到大建子图 BFS，和「边做闭包边回答」比对
//     - Code07：每加一条关系就用 DFS 重算闭包，和 bitset + check 比对
//     - Code01：每个源点跑朴素 Bellman-Ford（顺便判负环），和 Johnson 比对
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN
#include "Code01_JohnsonAlgorithm1.cpp"
#include "Code01_JohnsonAlgorithm2.cpp"
#include "Code02_TransitiveClosure1.cpp"
#include "Code02_TransitiveClosure2.cpp"
#include "Code03_Connectivity1.cpp"
#include "Code03_Connectivity2.cpp"
#include "Code04_Contest1.cpp"
#include "Code04_Contest2.cpp"
#include "Code05_Ranking1.cpp"
#include "Code05_Ranking2.cpp"
#include "Code06_DirectedGraphAndQuery1.cpp"
#include "Code06_DirectedGraphAndQuery2.cpp"
#include "Code07_Sorting1.cpp"
#include "Code07_Sorting2.cpp"

static mt19937 rng(20261212);
static int fails = 0;
static int checks = 0;

static void expect(bool ok, const string &msg) {
    checks++;
    if (!ok) {
        fails++;
        if (fails <= 20) {
            cout << "FAIL: " << msg << '\n';
        }
    }
}

static int rnd(int lo, int hi) {  // [lo, hi]
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

// ---------------- 标准答案：按邻接表做 BFS/DFS 求传递闭包 ----------------
static vector<bitset<64>> oracleReach(int n, const vector<vector<int>> &adj) {
    vector<bitset<64>> r(n + 1);
    for (int s = 1; s <= n; s++) {
        vector<int> st;
        for (int v : adj[s]) {
            st.push_back(v);
        }
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (!r[s][u]) {
                r[s][u] = true;
                for (int v : adj[u]) {
                    st.push_back(v);
                }
            }
        }
    }
    return r;
}

// ---------------- 小题 1：传递闭包 ----------------
static void testTransitiveClosure() {
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 8);
        vector<vector<int>> adj(n + 1);
        vector<vector<int>> mat(n + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j && rnd(0, 3) == 0) {
                    mat[i][j] = 1;
                    adj[i].push_back(j);
                }
            }
        }
        vector<bitset<64>> want = oracleReach(n, adj);
        // 版本 1
        {
            using C = Code02_TransitiveClosure1;
            C::n = n;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                for (int j = 1; j <= n; j++) {
                    C::dp[i][j] = (mat[i][j] == 1);
                }
            }
            C::floyd();
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= n; j++) {
                    expect(C::dp[i][j] == want[i][j], "B3611 v1 mismatch");
                }
            }
        }
        // 版本 2
        {
            using C = Code02_TransitiveClosure2;
            C::n = n;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                for (int j = 1; j <= n; j++) {
                    C::dp[i][j] = mat[i][j];
                }
            }
            C::floyd();
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= n; j++) {
                    expect(C::dp[i][j] == want[i][j], "B3611 v2 mismatch");
                }
            }
        }
    }
}

// ---------------- 小题 2：连通数（含自己） ----------------
static void testConnectivity() {
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 9);
        vector<vector<int>> adj(n + 1);
        vector<vector<int>> mat(n + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j && rnd(0, 2) == 0) {
                    mat[i][j] = 1;
                    adj[i].push_back(j);
                }
            }
        }
        vector<bitset<64>> want = oracleReach(n, adj);
        int wantAns = 0;
        for (int i = 1; i <= n; i++) {
            // 自己算一个；若闭包里已经包含自己（成环），不重复计
            wantAns += (int)want[i].count() + (want[i][i] ? 0 : 1);
        }
        {
            using C = Code03_Connectivity1;
            C::n = n;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                for (int j = 1; j <= n; j++) {
                    C::dp[i][j] = (mat[i][j] == 1);
                }
                C::dp[i][i] = true;
            }
            C::floyd();
            int got = 0;
            for (int i = 1; i <= n; i++) {
                got += (int)C::dp[i].count();
            }
            expect(got == wantAns, "P4306 v1 mismatch");
        }
        {
            using C = Code03_Connectivity2;
            C::n = n;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                for (int j = 1; j <= n; j++) {
                    C::dp[i][j] = mat[i][j];
                }
                C::dp[i][i] = true;
            }
            C::floyd();
            int got = 0;
            for (int i = 1; i <= n; i++) {
                got += (int)C::dp[i].count();
            }
            expect(got == wantAns, "P4306 v2 mismatch");
        }
    }
}

// ---------------- 小题 3：确定能力（P2419） ----------------
static void testContest() {
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 9);
        vector<vector<int>> adj(n + 1);
        vector<pair<int, int>> rel;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j && rnd(0, 5) == 0) {
                    adj[i].push_back(j);
                    rel.push_back({i, j});
                }
            }
        }
        vector<bitset<64>> want = oracleReach(n, adj);
        int wantAns = 0;
        vector<int> wantCnt(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j && (want[i][j] || want[j][i])) {
                    wantCnt[i]++;
                }
            }
            if (wantCnt[i] == n - 1) {
                wantAns++;
            }
        }
        {
            using C = Code04_Contest1;
            C::n = n;
            C::m = (int)rel.size();
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                C::cnt[i] = 0;
            }
            for (auto &e : rel) {
                C::dp[e.first][e.second] = true;
            }
            C::floyd();
            for (int i = 1; i <= n; i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (C::dp[i][j] || C::dp[j][i]) {
                        C::cnt[i]++;
                        C::cnt[j]++;
                    }
                }
            }
            int got = 0;
            for (int i = 1; i <= n; i++) {
                expect(C::cnt[i] == wantCnt[i], "P2419 cnt mismatch");
                if (C::cnt[i] == n - 1) {
                    got++;
                }
            }
            expect(got == wantAns, "P2419 v1 mismatch");
        }
        {
            using C = Code04_Contest2;
            C::n = n;
            C::m = (int)rel.size();
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                C::cnt[i] = 0;
            }
            for (auto &e : rel) {
                C::dp[e.first][e.second] = true;
            }
            C::floyd();
            int got = 0;
            for (int i = 1; i <= n; i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (C::dp[i][j] || C::dp[j][i]) {
                        C::cnt[i]++;
                        C::cnt[j]++;
                    }
                }
            }
            for (int i = 1; i <= n; i++) {
                if (C::cnt[i] == n - 1) {
                    got++;
                }
            }
            expect(got == wantAns, "P2419 v2 mismatch");
        }
    }
}

// ---------------- 小题 4：需要关系（P2881） ----------------
static void testRanking() {
    for (int tc = 0; tc < 300; tc++) {
        int n = rnd(1, 10);
        vector<vector<int>> adj(n + 1);
        vector<pair<int, int>> rel;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j && rnd(0, 6) == 0) {
                    adj[i].push_back(j);
                    rel.push_back({i, j});
                }
            }
        }
        vector<bitset<64>> want = oracleReach(n, adj);
        int wantAns = 0;
        for (int i = 1; i <= n; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (!want[i][j] && !want[j][i]) {
                    wantAns++;
                }
            }
        }
        {
            using C = Code05_Ranking1;
            C::n = n;
            C::m = (int)rel.size();
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
            }
            for (auto &e : rel) {
                C::dp[e.first][e.second] = true;
            }
            C::floyd();
            int got = 0;
            for (int i = 1; i <= n; i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (!C::dp[i][j] && !C::dp[j][i]) {
                        got++;
                    }
                }
            }
            expect(got == wantAns, "P2881 v1 mismatch");
        }
        {
            using C = Code05_Ranking2;
            C::n = n;
            C::m = (int)rel.size();
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
            }
            for (auto &e : rel) {
                C::dp[e.first][e.second] = true;
            }
            C::floyd();
            int got = 0;
            for (int i = 1; i <= n; i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (!C::dp[i][j] && !C::dp[j][i]) {
                        got++;
                    }
                }
            }
            expect(got == wantAns, "P2881 v2 mismatch");
        }
    }
}

// 标准答案：答案 = 满足「s 在只含 <= k 的点的子图里能到 t」的最小 k（k >= max(s, t)）
static int oracleQuery(int n, const vector<vector<int>> &adj, int s, int t) {
    int lo = max(s, t);
    for (int k = lo; k <= n; k++) {
        vector<char> vis(n + 1, 0);
        vector<int> st;
        st.push_back(s);
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : adj[u]) {
                if (v <= k && !vis[v]) {
                    vis[v] = 1;
                    st.push_back(v);
                }
            }
        }
        if (vis[t]) {
            return k;
        }
    }
    return -1;
}

// ---------------- 小题 5：有向图与查询（ABC287H） ----------------
static void testQuery() {
    for (int tc = 0; tc < 200; tc++) {
        int n = rnd(2, 10);
        vector<vector<int>> adj(n + 1);
        vector<pair<int, int>> es;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j && rnd(0, 4) == 0) {
                    adj[i].push_back(j);
                    es.push_back({i, j});
                }
            }
        }
        int q = rnd(1, 10);
        vector<pair<int, int>> qs;
        for (int i = 0; i < q; i++) {
            int s = rnd(1, n);
            int t = rnd(1, n);
            while (t == s) {
                t = rnd(1, n);
            }
            qs.push_back({s, t});
        }
        vector<int> want(q + 1);
        for (int i = 1; i <= q; i++) {
            want[i] = oracleQuery(n, adj, qs[i - 1].first, qs[i - 1].second);
        }
        {
            using C = Code06_DirectedGraphAndQuery1;
            C::n = n;
            C::m = (int)es.size();
            C::q = q;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
            }
            for (auto &e : es) {
                C::dp[e.first][e.second] = true;
            }
            for (int i = 1; i <= q; i++) {
                C::s[i] = qs[i - 1].first;
                C::t[i] = qs[i - 1].second;
            }
            C::floyd();
            for (int i = 1; i <= q; i++) {
                expect(C::ans[i] == want[i], "ABC287H v1 mismatch");
            }
        }
        {
            using C = Code06_DirectedGraphAndQuery2;
            C::n = n;
            C::m = (int)es.size();
            C::q = q;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
            }
            for (auto &e : es) {
                C::dp[e.first][e.second] = true;
            }
            for (int i = 1; i <= q; i++) {
                C::s[i] = qs[i - 1].first;
                C::t[i] = qs[i - 1].second;
            }
            C::floyd();
            for (int i = 1; i <= q; i++) {
                expect(C::ans[i] == want[i], "ABC287H v2 mismatch");
            }
        }
    }
}

// ---------------- 小题 6：排序（P1347） ----------------
struct SortRes {
    int ans;
    int kth;
    string ord;
};

// 标准答案：每加一条关系，就用 DFS 从头重算一遍闭包
static SortRes oracleSort(int n, const vector<pair<int, int>> &rel) {
    int m = (int)rel.size();
    SortRes res{0, 0, ""};
    for (int k = 1; k <= m; k++) {
        vector<bitset<64>> r(n + 1);
        for (int s = 1; s <= n; s++) {
            vector<int> st;
            for (int e = 0; e < k; e++) {
                if (rel[e].first == s) {
                    st.push_back(rel[e].second);
                }
            }
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                if (!r[s][u]) {
                    r[s][u] = true;
                    for (int e = 0; e < k; e++) {
                        if (rel[e].first == u) {
                            st.push_back(rel[e].second);
                        }
                    }
                }
            }
        }
        bool cycle = false;
        for (int i = 1; i <= n; i++) {
            if (r[i][i]) {
                cycle = true;
            }
        }
        if (cycle) {
            res.ans = 2;
            res.kth = k;
            return res;
        }
        bool total = true;
        for (int i = 1; i <= n && total; i++) {
            for (int j = i + 1; j <= n; j++) {
                if (!r[i][j] && !r[j][i]) {
                    total = false;
                    break;
                }
            }
        }
        if (total) {
            res.ans = 1;
            res.kth = k;
            string o(n, ' ');
            for (int i = 1; i <= n; i++) {
                o[n - (int)r[i].count() - 1] = (char)('A' + i - 1);
            }
            res.ord = o;
            return res;
        }
    }
    return res;
}

static void testSorting() {
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(2, 6);
        int m = rnd(1, 8);
        vector<pair<int, int>> rel;
        for (int i = 0; i < m; i++) {
            int a = rnd(1, n);
            int b = rnd(1, n);
            while (b == a) {
                b = rnd(1, n);
            }
            rel.push_back({a, b});
        }
        SortRes want = oracleSort(n, rel);
        {
            using C = Code07_Sorting1;
            C::n = n;
            C::m = m;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                C::order[i] = 0;
            }
            for (int i = 1; i <= m; i++) {
                C::a[i] = rel[i - 1].first;
                C::b[i] = rel[i - 1].second;
            }
            C::compute();
            expect(C::ans == want.ans, "P1347 v1 ans mismatch");
            if (want.ans != 0) {
                expect(C::kth == want.kth, "P1347 v1 kth mismatch");
            }
            if (want.ans == 1) {
                string got(n, ' ');
                for (int i = 1; i <= n; i++) {
                    got[i - 1] = C::order[i];
                }
                expect(got == want.ord, "P1347 v1 order mismatch: " + got + " vs " + want.ord);
            }
        }
        {
            using C = Code07_Sorting2;
            C::n = n;
            C::m = m;
            for (int i = 1; i <= n; i++) {
                C::dp[i].reset();
                C::order[i] = 0;
            }
            for (int i = 1; i <= m; i++) {
                C::a[i] = rel[i - 1].first;
                C::b[i] = rel[i - 1].second;
            }
            C::compute();
            expect(C::ans == want.ans, "P1347 v2 ans mismatch");
            if (want.ans != 0) {
                expect(C::kth == want.kth, "P1347 v2 kth mismatch");
            }
            if (want.ans == 1) {
                string got(n, ' ');
                for (int i = 1; i <= n; i++) {
                    got[i - 1] = C::order[i];
                }
                expect(got == want.ord, "P1347 v2 order mismatch: " + got + " vs " + want.ord);
            }
        }
    }
}

// ---------------- 小题 7：Johnson（P5905） ----------------
static const int OINF = 1000000000;

// 朴素 Bellman-Ford，返回 false 表示有可达负环
static bool bellman(int n, const vector<array<int, 3>> &es, int s, vector<int> &dist) {
    dist.assign(n + 1, OINF);
    dist[s] = 0;
    for (int it = 0; it < n - 1; it++) {
        for (auto &e : es) {
            if (dist[e[0]] != OINF && dist[e[1]] > dist[e[0]] + e[2]) {
                dist[e[1]] = dist[e[0]] + e[2];
            }
        }
    }
    for (auto &e : es) {
        if (dist[e[0]] != OINF && dist[e[1]] > dist[e[0]] + e[2]) {
            return false;
        }
    }
    return true;
}

// 标准答案：任一点存在可达负环 -> 只输出一行 -1；否则按题意累加
static vector<long long> oracleJohnson(int n, const vector<array<int, 3>> &es) {
    vector<long long> res;
    vector<vector<int>> dists(n + 1);
    for (int s = 1; s <= n; s++) {
        if (!bellman(n, es, s, dists[s])) {
            res.push_back(-1);
            return res;
        }
    }
    for (int i = 1; i <= n; i++) {
        long long ans = 0;
        for (int j = 1; j <= n; j++) {
            int d = dists[i][j];
            ans += 1LL * j * (d == OINF ? OINF : d);
        }
        res.push_back(ans);
    }
    return res;
}

// 直接调用 Code01 的内部函数，复现 main 的流程
template <typename C>
static vector<long long> runJohnson(int n, const vector<array<int, 3>> &es) {
    C::n = n;
    C::cntg = 0;
    for (int i = 0; i <= n; i++) {
        C::head[i] = 0;
        C::update[i] = 0;
        C::enter[i] = false;
    }
    for (auto &e : es) {
        C::addEdge(e[0], e[1], e[2]);
    }
    for (int i = 1; i <= n; i++) {
        C::addEdge(0, i, 0);
    }
    vector<long long> res;
    if (C::spfa(0)) {
        res.push_back(-1);
        return res;
    }
    for (int u = 1; u <= n; u++) {
        for (int e = C::head[u]; e > 0; e = C::nxt[e]) {
            C::weight[e] += C::h[u] - C::h[C::to[e]];
        }
    }
    for (int i = 1; i <= n; i++) {
        C::dijkstra(i);
        long long ans = 0;
        for (int j = 1; j <= n; j++) {
            if (C::dist[j] == C::INF) {
                ans += 1LL * j * C::INF;
            } else {
                ans += 1LL * j * (C::dist[j] - C::h[i] + C::h[j]);
            }
        }
        res.push_back(ans);
    }
    return res;
}

static void testJohnson() {
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 6);
        vector<array<int, 3>> es;
        int m = rnd(0, 9);
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n);
            int v = rnd(1, n);
            int w = rnd(-5, 8);
            es.push_back({u, v, w});
        }
        vector<long long> want = oracleJohnson(n, es);
        vector<long long> got1 = runJohnson<Code01_JohnsonAlgorithm1>(n, es);
        vector<long long> got2 = runJohnson<Code01_JohnsonAlgorithm2>(n, es);
        expect(got1 == want, "P5905 v1 mismatch");
        expect(got2 == want, "P5905 v2 mismatch");
    }
    // 已知答案的两组手算数据
    {
        vector<array<int, 3>> es = {{1, 2, -1}, {2, 3, -2}, {1, 3, 5}};
        vector<long long> want = {-11, 999999994, 3000000000LL};
        expect(runJohnson<Code01_JohnsonAlgorithm1>(3, es) == want, "P5905 hand case 1");
        expect(runJohnson<Code01_JohnsonAlgorithm2>(3, es) == want, "P5905 hand case 2");
    }
    {
        vector<array<int, 3>> es = {{1, 2, 1}, {2, 1, -3}};
        vector<long long> want = {-1};
        expect(runJohnson<Code01_JohnsonAlgorithm1>(2, es) == want, "P5905 neg cycle 1");
        expect(runJohnson<Code01_JohnsonAlgorithm2>(2, es) == want, "P5905 neg cycle 2");
    }
}

int main() {
    testTransitiveClosure();
    testConnectivity();
    testContest();
    testRanking();
    testQuery();
    testSorting();
    testJohnson();
    if (fails == 0) {
        cout << "all pass (" << checks << " checks)" << '\n';
    } else {
        cout << fails << " FAILED of " << checks << " checks" << '\n';
    }
    return fails == 0 ? 0 : 1;
}
