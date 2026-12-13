// ============================================================
// 第 123 集【扩展】树上问题专题6-换根dp  ·  tests.cpp
// 对拍思路：
//   1) 小数据（n <= 8）：随机树，用暴力当标准答案
//      —— Code01：对每个根算深度和；
//      —— Code02：枚举所有合法染色顺序（首点任意、之后必须贴着黑块）；
//      —— Code03：对每个根独立数要翻转的边；
//      —— Code04：对每个根独立做一次「叶节点流量」DFS；
//      —— Code05：对每个点做一次限距 BFS 求和；
//      —— Code06：枚举删哪条边、再枚举跨两连通块加哪条边，真的重建树判重心；
//      —— Code07：枚举送人的所有顺序，取最短路线。
//   2) 大数据（MAXN-1）：用独立实现 / 闭式公式 / 同题两版本互相对照，
//      同时验证不会越界、不会崩。
// 递归深度大的题必须加 -Wl,--stack,268435456
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：.\tests.exe   必须打印 all pass
// ============================================================
#define NO_MAIN

#include "Code01_MaximizeSumOfDeeps1.cpp"
#include "Code01_MaximizeSumOfDeeps2.cpp"
#include "Code02_TreePainting.cpp"
#include "Code03_ChooseCapital.cpp"
#include "Code04_MaximizeFlow1.cpp"
#include "Code04_MaximizeFlow2.cpp"
#include "Code05_SumOfNearby1.cpp"
#include "Code05_SumOfNearby2.cpp"
#include "Code06_Centroids.cpp"
#include "Code07_Kamp.cpp"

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
// 小工具：带权无向图（树），以及随机树
// ------------------------------------------------------------
struct BGraph {
    int n = 0;
    vector<vector<pair<int, int>>> adj;   // (邻居, 这条方向上的权)

    void init(int n_) {
        n = n_;
        adj.assign(n_ + 1, {});
    }

    void add(int u, int v, int w = 1) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // u->v 的权为 cu，v->u 的权为 cv（用于有向边的翻转代价）
    void addOneWay(int u, int v, int cu, int cv) {
        adj[u].push_back({v, cu});
        adj[v].push_back({u, cv});
    }

    int degree(int u) const {
        return (int) adj[u].size();
    }

    // 树上单源距离（迭代，不递归）
    vector<long long> distFrom(int s) const {
        vector<long long> d(n + 1, -1);
        vector<int> st;
        d[s] = 0;
        st.push_back(s);
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            for (auto& pr : adj[x]) {
                if (d[pr.first] < 0) {
                    d[pr.first] = d[x] + pr.second;
                    st.push_back(pr.first);
                }
            }
        }
        return d;
    }
};

// 随机树：先定结构 i -> [1, i-1]，再把标号随机打乱
static vector<pair<int, int>> randomTree(int n) {
    vector<pair<int, int>> e;
    if (n <= 1) {
        return e;
    }
    vector<int> id(n + 1);
    for (int i = 1; i <= n; i++) {
        id[i] = i;
    }
    shuffle(id.begin() + 1, id.end(), rng);
    for (int i = 2; i <= n; i++) {
        int p = rndInt(1, i - 1);
        e.push_back({id[p], id[i]});
    }
    return e;
}

// 链 1 - 2 - ... - n
static vector<pair<int, int>> chainEdges(int n) {
    vector<pair<int, int>> e;
    for (int i = 1; i < n; i++) {
        e.push_back({i, i + 1});
    }
    return e;
}

// 菊花：1 是中心
static vector<pair<int, int>> starEdges(int n) {
    vector<pair<int, int>> e;
    for (int i = 2; i <= n; i++) {
        e.push_back({1, i});
    }
    return e;
}

// ============================================================
// 暴力 1：最大深度和（Code01）
// ============================================================
static int bruteCode01(const BGraph& g) {
    long long best = LLONG_MIN;
    int ans = 1;
    for (int r = 1; r <= g.n; r++) {
        vector<long long> d = g.distFrom(r);
        long long s = 0;
        for (int i = 1; i <= g.n; i++) {
            s += d[i];
        }
        if (s > best) {
            best = s;
            ans = r;
        }
    }
    return ans;
}

// ============================================================
// 暴力 2：染色最大收益（Code02）
//   枚举所有合法染色顺序：第一个点任意，之后必须与已染黑的点相邻；
//   每步收益 = 当前染色点的白色连通块大小
// ============================================================
static int pbN;
static vector<vector<int>> pbAdj;
static long long pbBest;

static void pbDfs(vector<char>& black, int blackCnt, long long gain) {
    if (blackCnt == pbN) {
        if (gain > pbBest) {
            pbBest = gain;
        }
        return;
    }
    for (int x = 1; x <= pbN; x++) {
        if (black[x]) {
            continue;
        }
        bool ok = (blackCnt == 0);
        if (!ok) {
            for (int y : pbAdj[x]) {
                if (black[y]) {
                    ok = true;
                    break;
                }
            }
        }
        if (!ok) {
            continue;
        }
        // x 所在的白色连通块大小
        vector<char> vis(pbN + 1, 0);
        vector<int> st;
        st.push_back(x);
        vis[x] = 1;
        int cnt = 0;
        while (!st.empty()) {
            int a = st.back();
            st.pop_back();
            cnt++;
            for (int b : pbAdj[a]) {
                if (!black[b] && !vis[b]) {
                    vis[b] = 1;
                    st.push_back(b);
                }
            }
        }
        black[x] = 1;
        pbDfs(black, blackCnt + 1, gain + cnt);
        black[x] = 0;
    }
}

static long long bruteCode02(int n, const vector<pair<int, int>>& E) {
    pbN = n;
    pbAdj.assign(n + 1, {});
    for (auto& p : E) {
        pbAdj[p.first].push_back(p.second);
        pbAdj[p.second].push_back(p.first);
    }
    pbBest = 0;
    vector<char> black(n + 1, 0);
    pbDfs(black, 0, 0);
    return pbBest;
}

// ============================================================
// 暴力 3：最少翻转的首都（Code03）
// ============================================================
static pair<int, vector<int>> bruteCode03(const BGraph& g) {
    int best = INT_MAX;
    vector<int> nodes;
    for (int r = 1; r <= g.n; r++) {
        vector<int> cost(g.n + 1, -1);
        vector<int> st;
        cost[r] = 0;
        st.push_back(r);
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            for (auto& pr : g.adj[x]) {
                if (cost[pr.first] < 0) {
                    cost[pr.first] = cost[x] + pr.second;
                    st.push_back(pr.first);
                }
            }
        }
        int total = 0;
        for (int i = 1; i <= g.n; i++) {
            total += cost[i];
        }
        if (total < best) {
            best = total;
            nodes.clear();
            nodes.push_back(r);
        } else if (total == best) {
            nodes.push_back(r);
        }
    }
    return {best, nodes};
}

// ============================================================
// 暴力 4：以每个点为根时的最大流量（Code04）
// ============================================================
static long long flowFrom(const BGraph& g, int root) {
    vector<int> par(g.n + 1, 0), order;
    vector<long long> f(g.n + 1, 0);
    order.reserve(g.n);
    par[root] = -1;
    vector<int> st;
    st.push_back(root);
    while (!st.empty()) {
        int x = st.back();
        st.pop_back();
        order.push_back(x);
        for (auto& pr : g.adj[x]) {
            if (pr.first != par[x]) {
                par[pr.first] = x;
                st.push_back(pr.first);
            }
        }
    }
    for (int i = (int) order.size() - 1; i >= 0; i--) {
        int u = order[i];
        long long s = 0;
        for (auto& pr : g.adj[u]) {
            int v = pr.first;
            int w = pr.second;
            if (v == par[u]) {
                continue;
            }
            if (g.degree(v) == 1) {
                s += w;              // 子节点是叶子，整条边都能流
            } else {
                s += min<long long>(f[v], w);
            }
        }
        f[u] = s;
    }
    return f[root];
}

static long long bruteCode04(const BGraph& g) {
    long long best = 0;
    for (int r = 1; r <= g.n; r++) {
        best = max(best, flowFrom(g, r));
    }
    return best;
}

// ============================================================
// 暴力 5：每个点距离 k 以内的点权和（Code05）
// ============================================================
static long long nearbySum(const BGraph& g, const vector<int>& w, int root, int k) {
    vector<long long> d = g.distFrom(root);
    long long s = 0;
    for (int i = 1; i <= g.n; i++) {
        if (d[i] <= k) {
            s += w[i];
        }
    }
    return s;
}

// ============================================================
// 暴力 6：能否一次换边变成重心（Code06）
//   真的枚举「删哪条边 + 跨两连通块加哪条边」，重建树后判重心
// ============================================================
static bool isCentroid(const vector<vector<int>>& adj, int n, int u) {
    for (int v : adj[u]) {
        vector<char> vis(n + 1, 0);
        vis[u] = 1;
        vector<int> st;
        st.push_back(v);
        vis[v] = 1;
        int cnt = 0;
        while (!st.empty()) {
            int x = st.back();
            st.pop_back();
            cnt++;
            for (int y : adj[x]) {
                if (!vis[y]) {
                    vis[y] = 1;
                    st.push_back(y);
                }
            }
        }
        if (cnt > n / 2) {
            return false;
        }
    }
    return true;
}

static vector<char> bruteCode06(int n, const vector<pair<int, int>>& E) {
    vector<vector<int>> adj(n + 1);
    for (auto& p : E) {
        adj[p.first].push_back(p.second);
        adj[p.second].push_back(p.first);
    }
    vector<char> res(n + 1, 0);
    for (int u = 1; u <= n; u++) {
        if (isCentroid(adj, n, u)) {
            res[u] = 1;
            continue;
        }
        bool ok = false;
        for (size_t ei = 0; ei < E.size() && !ok; ei++) {
            vector<vector<int>> g2(n + 1);
            for (size_t j = 0; j < E.size(); j++) {
                if (j == ei) {
                    continue;
                }
                g2[E[j].first].push_back(E[j].second);
                g2[E[j].second].push_back(E[j].first);
            }
            vector<int> comp(n + 1, -1);
            int cid = 0;
            for (int s = 1; s <= n; s++) {
                if (comp[s] >= 0) {
                    continue;
                }
                vector<int> st;
                st.push_back(s);
                comp[s] = cid;
                while (!st.empty()) {
                    int x = st.back();
                    st.pop_back();
                    for (int y : g2[x]) {
                        if (comp[y] < 0) {
                            comp[y] = cid;
                            st.push_back(y);
                        }
                    }
                }
                cid++;
            }
            for (int a = 1; a <= n && !ok; a++) {
                for (int b = a + 1; b <= n && !ok; b++) {
                    if (comp[a] == comp[b]) {
                        continue;
                    }
                    vector<vector<int>> g3 = g2;
                    g3[a].push_back(b);
                    g3[b].push_back(a);
                    if (isCentroid(g3, n, u)) {
                        ok = true;
                    }
                }
            }
        }
        res[u] = ok;
    }
    return res;
}

// ============================================================
// 暴力 7：聚会后送人（Code07）
//   枚举送人的所有顺序，路线长度取最小（车从聚会点出发，最后一个人不用返回）
// ============================================================
static vector<long long> bruteCode07(int n, const vector<pair<int, int>>& E,
                                     const vector<int>& ew, const vector<int>& homes) {
    BGraph g;
    g.init(n);
    for (size_t i = 0; i < E.size(); i++) {
        g.add(E[i].first, E[i].second, ew[i]);
    }
    vector<vector<long long>> D(n + 1);
    for (int i = 1; i <= n; i++) {
        D[i] = g.distFrom(i);
    }
    vector<long long> res(n + 1, 0);
    for (int p = 1; p <= n; p++) {
        if (homes.empty()) {
            res[p] = 0;
            continue;
        }
        vector<int> idx(homes.size());
        iota(idx.begin(), idx.end(), 0);
        long long best = LLONG_MAX;
        do {
            long long c = 0;
            int prev = p;
            for (int x : idx) {
                c += D[prev][homes[x]];
                prev = homes[x];
            }
            best = min(best, c);
        } while (next_permutation(idx.begin(), idx.end()));
        res[p] = best;
    }
    return res;
}

// ============================================================
// 把每道题的静态方法串成一次调用（模拟各题 main 的流程）
// ============================================================
static int run01_1(int n, const vector<pair<int, int>>& E) {
    using T = Code01_MaximizeSumOfDeeps1;
    T::n = n;
    T::build();
    for (auto& p : E) {
        T::addEdge(p.first, p.second);
        T::addEdge(p.second, p.first);
    }
    T::dfs1(1, 0);
    T::dp[1] = T::sum[1];
    T::dfs2(1, 0);
    long long best = LLONG_MIN;
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (T::dp[i] > best) {
            best = T::dp[i];
            ans = i;
        }
    }
    return ans;
}

static int run01_2(int n, const vector<pair<int, int>>& E) {
    using T = Code01_MaximizeSumOfDeeps2;
    T::n = n;
    T::build();
    for (auto& p : E) {
        T::addEdge(p.first, p.second);
        T::addEdge(p.second, p.first);
    }
    T::dfs1(1);
    T::dp[1] = T::sum[1];
    T::dfs2(1);
    long long best = LLONG_MIN;
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        if (T::dp[i] > best) {
            best = T::dp[i];
            ans = i;
        }
    }
    return ans;
}

static long long run02(int n, const vector<pair<int, int>>& E) {
    using T = Code02_TreePainting;
    T::n = n;
    T::build();
    for (auto& p : E) {
        T::addEdge(p.first, p.second);
        T::addEdge(p.second, p.first);
    }
    T::dfs1(1, 0);
    T::dfs2(1, 0);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max(ans, T::dp[i]);
    }
    return ans;
}

// E 里每条边 (u, v) 表示方向 u -> v，(u,v) 走向代价 0，反向代价 1
static pair<int, vector<int>> run03(int n, const vector<pair<int, int>>& E) {
    using T = Code03_ChooseCapital;
    T::n = n;
    T::build();
    for (auto& p : E) {
        T::addEdge(p.first, p.second, 0);
        T::addEdge(p.second, p.first, 1);
    }
    T::dfs1(1, 0);
    T::dp[1] = T::reverse[1];
    T::dfs2(1, 0);
    int best = INT_MAX;
    for (int i = 1; i <= n; i++) {
        best = min(best, T::dp[i]);
    }
    vector<int> nodes;
    for (int i = 1; i <= n; i++) {
        if (T::dp[i] == best) {
            nodes.push_back(i);
        }
    }
    return {best, nodes};
}

static long long run04_1(int n, const vector<pair<int, int>>& E, const vector<int>& ew) {
    using T = Code04_MaximizeFlow1;
    T::n = n;
    T::build();
    for (size_t i = 0; i < E.size(); i++) {
        T::addEdge(E[i].first, E[i].second, ew[i]);
        T::addEdge(E[i].second, E[i].first, ew[i]);
        T::degree[E[i].first]++;
        T::degree[E[i].second]++;
    }
    T::dfs1(1, 0);
    T::dp[1] = T::flow[1];
    T::dfs2(1, 0);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max<long long>(ans, T::dp[i]);
    }
    return ans;
}

static long long run04_2(int n, const vector<pair<int, int>>& E, const vector<int>& ew) {
    using T = Code04_MaximizeFlow2;
    T::n = n;
    T::build();
    for (size_t i = 0; i < E.size(); i++) {
        T::addEdge(E[i].first, E[i].second, ew[i]);
        T::addEdge(E[i].second, E[i].first, ew[i]);
        T::degree[E[i].first]++;
        T::degree[E[i].second]++;
    }
    T::dfs1(1);
    T::dp[1] = T::flow[1];
    T::dfs2(1);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max<long long>(ans, T::dp[i]);
    }
    return ans;
}

// Code05 的 build() 只清 head（原 java 是单次运行），这里手动把 sum / dp 清零
template <typename T>
static void clear05(int n) {
    memset(T::sum + 1, 0, sizeof(int) * (size_t) T::MAXK * (size_t) n);
    memset(T::dp + 1, 0, sizeof(int) * (size_t) T::MAXK * (size_t) n);
    for (int i = 1; i <= n; i++) {
        T::sum[i][0] = 0;
    }
}

static vector<long long> run05(int n, int k, const vector<pair<int, int>>& E,
                               const vector<int>& w, bool iterative) {
    vector<long long> res(n + 1);
    for (int pass = 0; pass < 2; pass++) {
        bool it = (pass == 1);
        if (it != iterative) {
            continue;
        }
        if (!it) {
            using T = Code05_SumOfNearby1;
            clear05<T>(n);
            T::n = n;
            T::k = k;
            T::build();
            for (auto& p : E) {
                T::addEdge(p.first, p.second);
                T::addEdge(p.second, p.first);
            }
            for (int i = 1; i <= n; i++) {
                T::sum[i][0] = w[i];
            }
            T::dfs1(1, 0);
            for (int i = 0; i <= k; i++) {
                T::dp[1][i] = T::sum[1][i];
            }
            T::dfs2(1, 0);
            for (int i = 1; i <= n; i++) {
                long long s = 0;
                for (int j = 0; j <= k; j++) {
                    s += T::dp[i][j];
                }
                res[i] = s;
            }
        } else {
            using T = Code05_SumOfNearby2;
            clear05<T>(n);
            T::n = n;
            T::k = k;
            T::build();
            for (auto& p : E) {
                T::addEdge(p.first, p.second);
                T::addEdge(p.second, p.first);
            }
            for (int i = 1; i <= n; i++) {
                T::sum[i][0] = w[i];
            }
            T::dfs1(1);
            for (int i = 0; i <= k; i++) {
                T::dp[1][i] = T::sum[1][i];
            }
            T::dfs2(1);
            for (int i = 1; i <= n; i++) {
                long long s = 0;
                for (int j = 0; j <= k; j++) {
                    s += T::dp[i][j];
                }
                res[i] = s;
            }
        }
    }
    return res;
}

static vector<char> run06(int n, const vector<pair<int, int>>& E) {
    using T = Code06_Centroids;
    T::n = n;
    T::build();
    for (auto& p : E) {
        T::addEdge(p.first, p.second);
        T::addEdge(p.second, p.first);
    }
    T::dfs1(1, 0);
    T::dfs2(1, 0);
    vector<char> res(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        res[i] = T::check(i) ? 1 : 0;
    }
    return res;
}

static vector<long long> run07(int n, int k, const vector<pair<int, int>>& E,
                               const vector<int>& ew, const vector<int>& homes) {
    using T = Code07_Kamp;
    T::n = n;
    T::build();
    T::k = k;
    for (size_t i = 0; i < E.size(); i++) {
        T::addEdge(E[i].first, E[i].second, ew[i]);
        T::addEdge(E[i].second, E[i].first, ew[i]);
    }
    for (int h : homes) {
        T::people[h]++;
    }
    T::dfs1(1, 0);
    T::dfs2(1, 0);
    vector<long long> res(n + 1);
    for (int i = 1; i <= n; i++) {
        res[i] = T::incost[i] + T::outcost[i] - max(T::inner1[i], T::outer[i]);
    }
    return res;
}

// ============================================================
// main
// ============================================================
int main() {
    // ---------------- 1) Code01 / Code02 小数据对拍 ----------------
    for (int tc = 0; tc < 120; tc++) {
        int n = rndInt(1, 7);
        vector<pair<int, int>> E = randomTree(n);
        BGraph g;
        g.init(n);
        for (auto& p : E) {
            g.add(p.first, p.second, 1);
        }
        int b1 = bruteCode01(g);
        checkTrue(run01_1(n, E) == b1, "Code01 递归版 n=" + to_string(n) + " tc=" + to_string(tc));
        checkTrue(run01_2(n, E) == b1, "Code01 迭代版 n=" + to_string(n) + " tc=" + to_string(tc));
        long long b2 = bruteCode02(n, E);
        checkTrue(run02(n, E) == b2, "Code02 n=" + to_string(n) + " tc=" + to_string(tc));
    }

    // ---------------- 2) Code03 小数据对拍 ----------------
    for (int tc = 0; tc < 120; tc++) {
        int n = rndInt(1, 8);
        vector<pair<int, int>> E = randomTree(n);
        BGraph g;
        g.init(n);
        for (auto& p : E) {
            g.addOneWay(p.first, p.second, 0, 1);
        }
        auto b = bruteCode03(g);
        auto a = run03(n, E);
        checkTrue(a.first == b.first, "Code03 min n=" + to_string(n) + " tc=" + to_string(tc));
        checkTrue(a.second == b.second, "Code03 nodes n=" + to_string(n) + " tc=" + to_string(tc));
    }

    // ---------------- 3) Code04 小数据对拍 ----------------
    for (int tc = 0; tc < 120; tc++) {
        int n = rndInt(1, 8);
        vector<pair<int, int>> E = randomTree(n);
        vector<int> ew(E.size());
        BGraph g;
        g.init(n);
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 20);
            g.add(E[i].first, E[i].second, ew[i]);
        }
        long long b = bruteCode04(g);
        checkTrue(run04_1(n, E, ew) == b, "Code04 递归版 n=" + to_string(n) + " tc=" + to_string(tc));
        checkTrue(run04_2(n, E, ew) == b, "Code04 迭代版 n=" + to_string(n) + " tc=" + to_string(tc));
    }

    // ---------------- 4) Code05 小数据对拍 ----------------
    for (int tc = 0; tc < 120; tc++) {
        int n = rndInt(1, 8);
        int k = rndInt(0, 3);
        vector<pair<int, int>> E = randomTree(n);
        vector<int> w(n + 1);
        BGraph g;
        g.init(n);
        for (auto& p : E) {
            g.add(p.first, p.second, 1);
        }
        for (int i = 1; i <= n; i++) {
            w[i] = rndInt(0, 10);
        }
        vector<long long> b(n + 1);
        for (int i = 1; i <= n; i++) {
            b[i] = nearbySum(g, w, i, k);
        }
        vector<long long> a1 = run05(n, k, E, w, false);
        vector<long long> a2 = run05(n, k, E, w, true);
        checkTrue(a1 == b, "Code05 递归版 n=" + to_string(n) + " k=" + to_string(k) + " tc=" + to_string(tc));
        checkTrue(a2 == b, "Code05 迭代版 n=" + to_string(n) + " k=" + to_string(k) + " tc=" + to_string(tc));
    }

    // ---------------- 5) Code06 小数据对拍 ----------------
    for (int tc = 0; tc < 120; tc++) {
        int n = rndInt(1, 8);
        vector<pair<int, int>> E = randomTree(n);
        vector<char> b = bruteCode06(n, E);
        vector<char> a = run06(n, E);
        checkTrue(a == b, "Code06 n=" + to_string(n) + " tc=" + to_string(tc));
    }

    // ---------------- 6) Code07 小数据对拍 ----------------
    for (int tc = 0; tc < 100; tc++) {
        int n = rndInt(1, 8);
        int k = rndInt(0, 4);
        vector<pair<int, int>> E = randomTree(n);
        vector<int> ew(E.size());
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 10);
        }
        vector<int> homes(k);
        for (int i = 0; i < k; i++) {
            homes[i] = rndInt(1, n);
        }
        vector<long long> b = bruteCode07(n, E, ew, homes);
        vector<long long> a = run07(n, k, E, ew, homes);
        checkTrue(a == b, "Code07 n=" + to_string(n) + " k=" + to_string(k) + " tc=" + to_string(tc));
    }

    // ---------------- 6b) 加强：Code06 更大规模 + 特殊形状 ----------------
    {
        for (int tc = 0; tc < 25; tc++) {
            int n = rndInt(9, 12);
            vector<pair<int, int>> E = randomTree(n);
            checkTrue(run06(n, E) == bruteCode06(n, E),
                      "Code06 加强随机 n=" + to_string(n) + " tc=" + to_string(tc));
        }
        for (int n = 9; n <= 13; n++) {
            vector<pair<int, int>> shapes[4] = {
                chainEdges(n), starEdges(n),
                // 扫帚：1..n-4 是一条链，尾部挂 3 个叶子
                vector<pair<int, int>>(), vector<pair<int, int>>()
            };
            for (int i = 1; i <= n - 4; i++) {
                shapes[2].push_back({i, i + 1});
            }
            for (int i = 0; i < 3; i++) {
                shapes[2].push_back({n - 3, n - i});
            }
            // 毛毛虫：链 1..m，链上每个点再挂一个叶子，多出来的叶子也挂上去
            int m = n / 2;
            for (int i = 1; i < m; i++) {
                shapes[3].push_back({i, i + 1});
            }
            int nxt = m + 1;
            for (int i = 1; i <= m && nxt <= n; i++, nxt++) {
                shapes[3].push_back({i, nxt});
            }
            while (nxt <= n) {
                shapes[3].push_back({1, nxt});
                nxt++;
            }
            for (int s = 0; s < 4; s++) {
                checkTrue(run06(n, shapes[s]) == bruteCode06(n, shapes[s]),
                          "Code06 形状 " + to_string(s) + " n=" + to_string(n));
            }
        }
    }

    // ---------------- 6c) 加强：Code05 k 到 4、Code07 k 到 5 ----------------
    {
        for (int tc = 0; tc < 60; tc++) {
            int n = rndInt(1, 9);
            int k = rndInt(0, 4);
            vector<pair<int, int>> E = randomTree(n);
            vector<int> w(n + 1);
            BGraph g;
            g.init(n);
            for (auto& p : E) {
                g.add(p.first, p.second, 1);
            }
            for (int i = 1; i <= n; i++) {
                w[i] = rndInt(0, 10);
            }
            vector<long long> b(n + 1);
            for (int i = 1; i <= n; i++) {
                b[i] = nearbySum(g, w, i, k);
            }
            checkTrue(run05(n, k, E, w, false) == b,
                      "Code05 加强 n=" + to_string(n) + " k=" + to_string(k) + " tc=" + to_string(tc));
            checkTrue(run05(n, k, E, w, true) == b,
                      "Code05 加强迭代 n=" + to_string(n) + " k=" + to_string(k) + " tc=" + to_string(tc));
        }
        for (int tc = 0; tc < 50; tc++) {
            int n = rndInt(1, 9);
            int k = rndInt(0, 5);
            vector<pair<int, int>> E = randomTree(n);
            vector<int> ew(E.size());
            for (size_t i = 0; i < E.size(); i++) {
                ew[i] = rndInt(1, 10);
            }
            vector<int> homes(k);
            for (int i = 0; i < k; i++) {
                homes[i] = rndInt(1, n);
            }
            checkTrue(run07(n, k, E, ew, homes) == bruteCode07(n, E, ew, homes),
                      "Code07 加强 n=" + to_string(n) + " k=" + to_string(k) + " tc=" + to_string(tc));
        }
    }

    // ============================================================
    // 7) 大数据边界（贴近 MAXN）
    // ============================================================

    // ---- Code01：链 n = MAXN-1，用闭式公式核对 ----
    {
        using T = Code01_MaximizeSumOfDeeps2;
        int n = T::MAXN - 1;
        vector<pair<int, int>> E = chainEdges(n);
        T::n = n;
        T::build();
        for (auto& p : E) {
            T::addEdge(p.first, p.second);
            T::addEdge(p.second, p.first);
        }
        T::dfs1(1);
        long long expectDepthSum = (long long) n * (n - 1) / 2;
        checkTrue(T::sum[1] == expectDepthSum, "Code01 大链 sum[1] == n(n-1)/2");
        T::dp[1] = T::sum[1];
        T::dfs2(1);
        for (int i : {1, 2, n / 3, n / 2, n - 1, n}) {
            long long expect = (long long) (i - 1) * i / 2
                             + (long long) (n - i) * (n - i + 1) / 2;
            checkTrue(T::dp[i] == expect, "Code01 大链 dp[" + to_string(i) + "] 闭式");
        }
        long long best = LLONG_MIN;
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (T::dp[i] > best) {
                best = T::dp[i];
                ans = i;
            }
        }
        checkTrue(ans == 1, "Code01 大链 答案是最小端点 1");
    }

    // ---- Code01 / Code04 / Code05：随机大树，两版本互相对照 ----
    {
        int n = 200000;
        vector<pair<int, int>> E = randomTree(n);
        checkTrue(run01_1(n, E) == run01_2(n, E), "Code01 随机大树 递归版 == 迭代版");

        vector<int> ew(E.size());
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 1000);
        }
        checkTrue(run04_1(n, E, ew) == run04_2(n, E, ew), "Code04 随机大树 递归版 == 迭代版");

        // Code05 的 MAXN-1 只有 100000，单独用一棵小一点的树
        int n5 = 100000;
        int k = 20;
        vector<pair<int, int>> E5 = randomTree(n5);
        vector<int> w(n5 + 1);
        for (int i = 1; i <= n5; i++) {
            w[i] = rndInt(0, 1000);
        }
        checkTrue(run05(n5, k, E5, w, false) == run05(n5, k, E5, w, true),
                  "Code05 随机大树 递归版 == 迭代版");
    }

    // ---- Code02：菊花、链的闭式答案 ----
    {
        using T = Code02_TreePainting;
        int n = 200000;
        vector<pair<int, int>> E = starEdges(n);
        long long expectStar = 3LL * n - 3;   // 从叶子开始染最优
        checkTrue(run02(n, E) == expectStar, "Code02 大菊花 == 3n-3");

        E = chainEdges(n);
        long long expectChain = (long long) n * (n + 1) / 2;   // 从端点开始染
        checkTrue(run02(n, E) == expectChain, "Code02 大链 == n(n+1)/2");
        checkTrue(T::dp[1] <= expectChain, "Code02 大链 dp[1] 不越界");
    }

    // ---- Code03：大链全同向，dp[i] 应为 i-1 ----
    {
        using T = Code03_ChooseCapital;
        int n = 200000;
        vector<pair<int, int>> E = chainEdges(n);   // 方向 i -> i+1
        T::n = n;
        T::build();
        for (auto& p : E) {
            T::addEdge(p.first, p.second, 0);
            T::addEdge(p.second, p.first, 1);
        }
        T::dfs1(1, 0);
        T::dp[1] = T::reverse[1];
        T::dfs2(1, 0);
        bool ok = (T::dp[1] == 0);
        for (int i = 1; i <= n && ok; i++) {
            ok = (T::dp[i] == i - 1);
        }
        checkTrue(ok, "Code03 大链 dp[i] == i-1");
        int best = INT_MAX;
        for (int i = 1; i <= n; i++) {
            best = min(best, T::dp[i]);
        }
        checkTrue(best == 0, "Code03 大链 最少翻转 0");
    }

    // ---- Code04：大菊花 sum(w)，大链用「两侧前缀最小值」核对 ----
    {
        int n = 200000;
        vector<pair<int, int>> E = starEdges(n);
        vector<int> ew(E.size());
        long long total = 0;
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 1000);
            total += ew[i];
        }
        checkTrue(run04_1(n, E, ew) == total, "Code04 大菊花 == sum(w)");
        checkTrue(run04_2(n, E, ew) == total, "Code04 大菊花(迭代) == sum(w)");

        E = chainEdges(n);
        ew.assign(E.size(), 0);
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 1000);
        }
        // 独立算：以 i 为根时，左半是 w[1..i-1] 的前缀最小值，右半是 w[i..n-1] 的后缀最小值
        vector<int> preMin(n, INT_MAX), sufMin(n + 1, INT_MAX);
        for (int i = 1; i <= n - 1; i++) {
            preMin[i] = min(preMin[i - 1], ew[i - 1]);
        }
        for (int i = n - 1; i >= 1; i--) {
            sufMin[i] = min(sufMin[i + 1], ew[i - 1]);
        }
        long long expect = 0;
        for (int i = 1; i <= n; i++) {
            long long left = (i >= 2) ? preMin[i - 1] : 0;
            long long right = (i <= n - 1) ? sufMin[i] : 0;
            expect = max(expect, left + right);
        }
        checkTrue(run04_1(n, E, ew) == expect, "Code04 大链 前缀最小值公式");
        checkTrue(run04_2(n, E, ew) == expect, "Code04 大链(迭代) 前缀最小值公式");
    }

    // ---- Code05：大链 k=20，用前缀和核对 ----
    {
        int n = 100000;
        int k = 20;
        vector<pair<int, int>> E = chainEdges(n);
        vector<int> w(n + 1);
        for (int i = 1; i <= n; i++) {
            w[i] = rndInt(0, 1000);
        }
        vector<long long> pre(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1] + w[i];
        }
        vector<long long> a1 = run05(n, k, E, w, false);
        vector<long long> a2 = run05(n, k, E, w, true);
        bool ok1 = true, ok2 = true;
        for (int i = 1; i <= n; i++) {
            int l = max(1, i - k);
            int r = min(n, i + k);
            long long expect = pre[r] - pre[l - 1];
            if (a1[i] != expect) {
                ok1 = false;
                break;
            }
            if (a2[i] != expect) {
                ok2 = false;
                break;
            }
        }
        checkTrue(ok1, "Code05 大链 k=20 前缀和核对(递归版)");
        checkTrue(ok2, "Code05 大链 k=20 前缀和核对(迭代版)");
    }

    // ---- Code06：大链全 1；大菊花只有中心是 1；随机大树里已有重心必须是 1 ----
    {
        int n = 400000;
        vector<pair<int, int>> E = chainEdges(n);
        vector<char> a = run06(n, E);
        bool allOne = true;
        for (int i = 1; i <= n && allOne; i++) {
            allOne = (a[i] == 1);
        }
        checkTrue(allOne, "Code06 大链 全部可变成重心");

        E = starEdges(n);
        a = run06(n, E);
        bool okStar = (a[1] == 1);
        for (int i = 2; i <= n && okStar; i++) {
            okStar = (a[i] == 0);
        }
        checkTrue(okStar, "Code06 大菊花 只有中心是 1");

        E = randomTree(n);
        a = run06(n, E);
        using T = Code06_Centroids;
        bool centroidOk = true;
        for (int u = 1; u <= n && centroidOk; u++) {
            bool already = (n - T::size[u] <= n / 2);
            for (int e = T::head[u]; e != 0 && already; e = T::next[e]) {
                int v = T::to[e];
                if (v != 0 && T::size[v] < T::size[u] && T::size[v] > n / 2) {
                    already = false;
                }
            }
            if (already && a[u] != 1) {
                centroidOk = false;
            }
        }
        checkTrue(centroidOk, "Code06 随机大树 原重心必须能保持");
    }

    // ---- Code07：大链 k=5 用闭式公式核对；随机大树 k=1 答案应为单源距离 ----
    {
        int n = 500000;
        int k = 5;
        vector<pair<int, int>> E = chainEdges(n);
        vector<int> ew(E.size());
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 1000);
        }
        // D[i] = 从 1 到 i 的距离
        vector<long long> D(n + 1, 0);
        for (int i = 1; i <= n - 1; i++) {
            D[i + 1] = D[i] + ew[i - 1];
        }
        vector<int> homes(k);
        int hmin = n + 1, hmax = 0;
        for (int i = 0; i < k; i++) {
            homes[i] = rndInt(1, n);
            hmin = min(hmin, homes[i]);
            hmax = max(hmax, homes[i]);
        }
        vector<long long> a = run07(n, k, E, ew, homes);
        bool ok = true;
        for (int p = 1; p <= n && ok; p++) {
            int lo = min(p, hmin);
            int hi = max(p, hmax);
            long long e = D[hi] - D[lo];
            long long longest = max(D[p] - D[hmin], D[hmax] - D[p]);
            long long expect = 2 * e - longest;
            if (a[p] != expect) {
                ok = false;
            }
        }
        checkTrue(ok, "Code07 大链 k=5 闭式公式");

        // k = 1：答案就是聚会点到那个人的距离
        int k1 = 1;
        vector<int> home1(1);
        home1[0] = rndInt(1, n);
        vector<long long> b = run07(n, k1, E, ew, home1);
        // 用链的前缀距离代替 BFS
        bool ok2 = true;
        for (int p = 1; p <= n && ok2; p++) {
            ok2 = (b[p] == llabs(D[p] - D[home1[0]]));
        }
        checkTrue(ok2, "Code07 k=1 答案 == 到该人的距离");
    }

    // ---- Code07：随机大树 k=1，用一次 DFS 的单源距离核对 ----
    {
        int n = 300000;
        vector<pair<int, int>> E = randomTree(n);
        vector<int> ew(E.size());
        BGraph g;
        g.init(n);
        for (size_t i = 0; i < E.size(); i++) {
            ew[i] = rndInt(1, 1000);
            g.add(E[i].first, E[i].second, ew[i]);
        }
        int home = rndInt(1, n);
        vector<long long> d = g.distFrom(home);
        vector<int> homes(1, home);
        vector<long long> a = run07(n, 1, E, ew, homes);
        bool ok = true;
        for (int p = 1; p <= n && ok; p++) {
            ok = (a[p] == d[p]);
        }
        checkTrue(ok, "Code07 随机大树 k=1 答案 == 单源距离");
    }

    // ---- 单点 / 边界 ----
    {
        vector<pair<int, int>> noEdge;
        checkTrue(run01_1(1, noEdge) == 1, "n=1 Code01 递归版");
        checkTrue(run01_2(1, noEdge) == 1, "n=1 Code01 迭代版");
        checkTrue(run02(1, noEdge) == 1, "n=1 Code02");
        auto c3 = run03(1, noEdge);
        checkTrue(c3.first == 0 && c3.second == vector<int>{1}, "n=1 Code03");
        checkTrue(run04_1(1, noEdge, {}) == 0, "n=1 Code04 递归版");
        checkTrue(run04_2(1, noEdge, {}) == 0, "n=1 Code04 迭代版");
        vector<int> w1{0, 7};
        vector<long long> n5 = run05(1, 3, noEdge, w1, false);
        checkTrue(n5[1] == 7, "n=1 Code05");
        vector<char> c6 = run06(1, noEdge);
        checkTrue(c6[1] == 1, "n=1 Code06");
        vector<int> h1{0, 1};
        vector<long long> k7 = run07(1, 1, noEdge, {}, h1);
        checkTrue(k7[1] == 0, "n=1 Code07");
    }

    if (failCount == 0) {
        cout << "all pass\n";
    } else {
        cout << "failed: " << failCount << '\n';
    }
    return failCount == 0 ? 0 : 1;
}