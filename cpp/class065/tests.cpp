// ============================================================
// 第 065 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：4 个 cpp 的暴力对拍 + 题目最大数据边界检查
//   Code01_AStarAlgorithm : BFS 独立实现对拍（单权网格，BFS 即最短路）
//                           + Dijkstra 版 vs A* 版互拍 + 大网格边界
//   Code02_Floyd          : 全源 Dijkstra 独立实现对拍 + n=100/m=10000 边界
//   Code03_BellmanFord    : 暴力枚举简单路径对拍 + 分层 Dijkstra 大边界
//   Code04_SPFA           : 朴素 Bellman-Ford 独立实现对拍 + n=2000/m=3000 边界
// ============================================================
#define NO_MAIN
#include "Code01_AStarAlgorithm.cpp"
#include "Code02_Floyd.cpp"
#include "Code03_BellmanFord.cpp"
#include "Code04_SPFA.cpp"

#include <random>

static std::mt19937 rng(65);
static int rnd(int l, int r) { return (int) (rng() % (unsigned) (r - l + 1)) + l; }

static void fail(const char* what, const char* extra = "") {
    std::cout << "FAIL: " << what << " " << extra << "\n";
    std::exit(1);
}

static const int BIG = INT_MAX / 4;

// ============================================================
// Code01 的独立实现：单权网格 BFS
// 起点算 1 步，所以答案 = 边数 + 1
// ============================================================
static int refGridBfs(const std::vector<std::vector<int>>& g, int sx, int sy, int tx, int ty) {
    int n = (int) g.size(), m = (int) g[0].size();
    if (g[sx][sy] == 0 || g[tx][ty] == 0) return -1;
    static const int dx[4] = { -1, 0, 1, 0 };
    static const int dy[4] = { 0, 1, 0, -1 };
    std::vector<std::vector<int>> d(n, std::vector<int>(m, -1));
    std::vector<std::array<int, 2>> q;
    d[sx][sy] = 1;
    q.push_back({ sx, sy });
    for (size_t h = 0; h < q.size(); h++) {
        int x = q[h][0], y = q[h][1];
        if (x == tx && y == ty) return d[x][y];
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if (g[nx][ny] == 0 || d[nx][ny] != -1) continue;
            d[nx][ny] = d[x][y] + 1;
            q.push_back({ nx, ny });
        }
    }
    return -1;
}

// ============================================================
// Code02 的独立实现：对每个源点跑一遍朴素 Dijkstra
// ============================================================
static std::vector<std::vector<int>> refAllPairs(const std::vector<std::vector<int>>& w) {
    int n = (int) w.size();
    std::vector<std::vector<int>> d(n, std::vector<int>(n, BIG));
    for (int s = 0; s < n; s++) {
        std::vector<bool> done(n, false);
        d[s][s] = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int i = 0; i < n; i++) {
                if (!done[i] && d[s][i] < BIG && (u == -1 || d[s][i] < d[s][u])) u = i;
            }
            if (u == -1) break;
            done[u] = true;
            for (int v = 0; v < n; v++) {
                if (w[u][v] >= BIG) continue;
                if (d[s][u] + w[u][v] < d[s][v]) d[s][v] = d[s][u] + w[u][v];
            }
        }
    }
    return d;
}

// ============================================================
// Code03 的独立实现 1：暴力枚举所有简单路径（价格非负，最优解必是简单路）
// ============================================================
static int refCheapestDfs(int n, const std::vector<std::vector<int>>& flights, int src, int dst, int k) {
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (const auto& e : flights) adj[e[0]].push_back({ e[1], e[2] });
    int best = BIG;
    std::vector<bool> used(n, false);
    std::function<void(int, int, int)> dfs = [&](int u, int cost, int edges) {
        if (cost >= best) return;
        if (u == dst) {
            best = cost;
            return;
        }
        if (edges == k + 1) return;
        for (const auto& pr : adj[u]) {
            if (used[pr.first]) continue;
            used[pr.first] = true;
            dfs(pr.first, cost + pr.second, edges + 1);
            used[pr.first] = false;
        }
    };
    used[src] = true;
    dfs(src, 0, 0);
    return best >= BIG ? -1 : best;
}

// ============================================================
// Code03 的独立实现 2：状态 (城市, 已用边数) 上的 Dijkstra，用于大边界
// ============================================================
static int refCheapestDijkstra(int n, const std::vector<std::vector<int>>& flights, int src, int dst, int k) {
    int S = k + 2;                       // 已用边数 0..k+1
    std::vector<std::vector<int>> dist(n, std::vector<int>(S, BIG));
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (const auto& e : flights) adj[e[0]].push_back({ e[1], e[2] });
    using P = std::pair<int, std::pair<int, int>>;   // cost, (node, edges)
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    dist[src][0] = 0;
    pq.push({ 0, { src, 0 } });
    while (!pq.empty()) {
        P cur = pq.top();
        pq.pop();
        int cost = cur.first, u = cur.second.first, e = cur.second.second;
        if (cost > dist[u][e]) continue;
        if (e == k + 1) continue;
        for (const auto& nx : adj[u]) {
            int v = nx.first, w = nx.second;
            if (cost + w < dist[v][e + 1]) {
                dist[v][e + 1] = cost + w;
                pq.push({ cost + w, { v, e + 1 } });
            }
        }
    }
    int best = BIG;
    for (int e = 0; e <= k + 1; e++) best = std::min(best, dist[dst][e]);
    return best >= BIG ? -1 : best;
}

// ============================================================
// Code04 的独立实现：朴素 Bellman-Ford 判负环（只关心从 1 可达的部分）
// ============================================================
static bool refNegCycle(int n, const std::vector<std::array<int, 3>>& edges) {
    std::vector<int> d(n + 1, BIG);
    d[1] = 0;
    for (int round = 0; round < n; round++) {
        bool changed = false;
        for (const auto& e : edges) {
            if (d[e[0]] >= BIG) continue;
            if (d[e[0]] + e[2] < d[e[1]]) {
                d[e[1]] = d[e[0]] + e[2];
                changed = true;
            }
        }
        if (!changed) return false;
    }
    return true;
}

// ============================================================
// Code01：BFS 对拍 + 两版互拍 + 大网格
// ============================================================
static void test01() {
    using C = Code01_AStarAlgorithm;

    // 三个启发函数的基本性质
    if (C::f1(0, 0, 3, 4) != 7) fail("Code01 f1");
    if (C::f2(0, 0, 3, 4) != 4) fail("Code01 f2");
    if (std::fabs(C::f3(0, 0, 3, 4) - 5.0) > 1e-9) fail("Code01 f3");

    // 1x1 起点即终点：距离是 1
    {
        std::vector<std::vector<int>> g = { { 1 } };
        if (C::minDistance1(g, 0, 0, 0, 0) != 1) fail("Code01 1x1 v1");
        if (C::minDistance2(g, 0, 0, 0, 0) != 1) fail("Code01 1x1 v2");
    }
    // 起点或终点是障碍：-1
    {
        std::vector<std::vector<int>> g = { { 0, 1 }, { 1, 1 } };
        if (C::minDistance1(g, 0, 0, 1, 1) != -1) fail("Code01 block start v1");
        if (C::minDistance2(g, 0, 0, 1, 1) != -1) fail("Code01 block start v2");
    }

    // 随机小网格，和 BFS 对拍
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(1, 7), m = rnd(1, 7);
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = (rnd(0, 9) < 3) ? 0 : 1;   // 30% 概率是障碍
        }
        int sx = rnd(0, n - 1), sy = rnd(0, m - 1);
        int tx = rnd(0, n - 1), ty = rnd(0, m - 1);
        int want = refGridBfs(g, sx, sy, tx, ty);
        int got1 = C::minDistance1(g, sx, sy, tx, ty);
        int got2 = C::minDistance2(g, sx, sy, tx, ty);
        if (got1 != want || got2 != want) {
            std::cout << "Code01 FAIL tc=" << tc << " want=" << want
                      << " got1=" << got1 << " got2=" << got2 << "\n";
            for (const auto& row : g) {
                for (int x : row) std::cout << x;
                std::cout << "\n";
            }
            std::cout << "  start=(" << sx << "," << sy << ") target=(" << tx << "," << ty << ")\n";
            std::exit(1);
        }
    }

    // 边界 1：1200 x 1200 全道路，答案必然是 2399 步（马路上没有障碍，只能走最短路）
    {
        int n = 1200;
        std::vector<std::vector<int>> g(n, std::vector<int>(n, 1));
        int want = 2 * (n - 1) + 1;
        if (C::minDistance1(g, 0, 0, n - 1, n - 1) != want) fail("Code01 BIG open v1");
        if (C::minDistance2(g, 0, 0, n - 1, n - 1) != want) fail("Code01 BIG open v2");
    }

    // 边界 2：600 x 600、25% 障碍，和 BFS 对拍（A* 在可通行图上必须给出同样的答案）
    {
        int n = 600, m = 600;
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = (rnd(0, 99) < 25) ? 0 : 1;
        }
        g[0][0] = 1;
        g[n - 1][m - 1] = 1;
        int want = refGridBfs(g, 0, 0, n - 1, m - 1);
        int got1 = C::minDistance1(g, 0, 0, n - 1, m - 1);
        int got2 = C::minDistance2(g, 0, 0, n - 1, m - 1);
        if (got1 != want || got2 != want) {
            std::cout << "Code01 BIG random FAIL want=" << want
                      << " got1=" << got1 << " got2=" << got2 << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code01_AStarAlgorithm    ok\n";
}

// ============================================================
// Code02：全源 Dijkstra 对拍 + 最大规模边界
// ============================================================
static void test02() {
    using C = Code02_Floyd;

    // n = 1：只有自己，走多少步都是 0
    {
        C::n = 1; C::m = 3;
        C::path[0] = 0; C::path[1] = 0; C::path[2] = 0;
        C::build();
        C::distance[0][0] = 0;
        C::floyd();
        int ans = 0;
        for (int i = 1; i < C::m; i++) ans += C::distance[C::path[i - 1]][C::path[i]];
        if (ans != 0) fail("Code02 n=1");
    }

    for (int tc = 0; tc < 200; tc++) {
        int n = rnd(1, 6), m = rnd(1, 12);
        std::vector<std::vector<int>> w(n, std::vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // 邻接矩阵形式：对角线 0，其余是正权
                w[i][j] = (i == j) ? 0 : rnd(1, 20);
            }
        }
        std::vector<int> p(m);
        for (int i = 0; i < m; i++) p[i] = rnd(0, n - 1);

        C::n = n; C::m = m;
        for (int i = 0; i < m; i++) C::path[i] = p[i];
        C::build();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) C::distance[i][j] = w[i][j];
        }
        C::floyd();

        std::vector<std::vector<int>> ref = refAllPairs(w);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (C::distance[i][j] != ref[i][j]) {
                    std::cout << "Code02 FAIL tc=" << tc << " pair=(" << i << "," << j << ")"
                              << " want=" << ref[i][j] << " got=" << C::distance[i][j] << "\n";
                    std::exit(1);
                }
            }
        }
        int ans = 0;
        for (int i = 1; i < m; i++) ans += ref[p[i - 1]][p[i]];
        int got = 0;
        for (int i = 1; i < C::m; i++) got += C::distance[C::path[i - 1]][C::path[i]];
        if (got != ans) {
            std::cout << "Code02 FAIL ans tc=" << tc << " want=" << ans << " got=" << got << "\n";
            std::exit(1);
        }
    }

    // 边界：n = 100（MAXN-1）、m = 10000（MAXM-1），邻接矩阵随机 1..20
    {
        int n = 100, m = 10000;
        std::vector<std::vector<int>> w(n, std::vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) w[i][j] = (i == j) ? 0 : rnd(1, 20);
        }
        for (int i = 0; i < m; i++) C::path[i] = rnd(0, n - 1);
        C::n = n; C::m = m;
        C::build();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) C::distance[i][j] = w[i][j];
        }
        C::floyd();
        std::vector<std::vector<int>> ref = refAllPairs(w);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (C::distance[i][j] != ref[i][j]) {
                    std::cout << "Code02 BIG FAIL pair=(" << i << "," << j << ")\n";
                    std::exit(1);
                }
            }
        }
        int ans = 0, got = 0;
        for (int i = 1; i < m; i++) {
            ans += ref[C::path[i - 1]][C::path[i]];
            got += C::distance[C::path[i - 1]][C::path[i]];
        }
        if (ans != got) {
            std::cout << "Code02 BIG ans FAIL want=" << ans << " got=" << got << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code02_Floyd             ok\n";
}

// ============================================================
// Code03：暴力枚举对拍 + 官方样例 + 分层 Dijkstra 大边界
// ============================================================
static void test03() {
    using C = Code03_BellmanFord;

    // LeetCode 787 官方样例
    {
        std::vector<std::vector<int>> f = { { 0, 1, 100 }, { 1, 2, 100 }, { 2, 0, 100 },
                                            { 1, 3, 600 }, { 2, 3, 200 } };
        if (C::findCheapestPrice(4, f, 0, 3, 1) != 700) fail("Code03 sample1 k=1");
        if (C::findCheapestPrice(4, f, 0, 3, 0) != -1) fail("Code03 sample1 k=0");
    }
    {
        std::vector<std::vector<int>> f = { { 0, 1, 100 }, { 1, 2, 100 }, { 0, 2, 500 } };
        if (C::findCheapestPrice(3, f, 0, 2, 1) != 200) fail("Code03 sample2 k=1");
        if (C::findCheapestPrice(3, f, 0, 2, 0) != 500) fail("Code03 sample2 k=0");
    }
    {
        std::vector<std::vector<int>> f = { { 0, 1, 100 } };
        if (C::findCheapestPrice(2, f, 0, 1, 0) != 100) fail("Code03 sample3");
        std::vector<std::vector<int>> empty;
        if (C::findCheapestPrice(2, empty, 0, 1, 5) != -1) fail("Code03 no edge");
        if (C::findCheapestPrice(5, empty, 3, 3, 0) != 0) fail("Code03 self");
    }

    // 随机小图：暴力枚举所有简单路径对拍
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 6);
        int e = rnd(0, 10);
        std::vector<std::vector<int>> f;
        for (int i = 0; i < e; i++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), w = rnd(0, 10);
            if (a == b) continue;
            f.push_back({ a, b, w });
        }
        int src = rnd(0, n - 1), dst = rnd(0, n - 1), k = rnd(0, 3);
        int want = refCheapestDfs(n, f, src, dst, k);
        int got = C::findCheapestPrice(n, f, src, dst, k);
        if (got != want) {
            std::cout << "Code03 FAIL tc=" << tc << " n=" << n << " src=" << src << " dst=" << dst
                      << " k=" << k << " want=" << want << " got=" << got << "\n";
            for (const auto& x : f) std::cout << "  " << x[0] << "->" << x[1] << " " << x[2] << "\n";
            std::exit(1);
        }
    }

    // 边界：n = 100，每次 k = 0 / 1 / 50 / 99 都跑一遍，和分层 Dijkstra 对拍
    {
        int n = 100;
        std::vector<std::vector<int>> f;
        for (int i = 0; i + 1 < n; i++) f.push_back({ i, i + 1, rnd(1, 1000) });   // 保证有通路
        for (int i = 0; i < 400; i++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (a == b) continue;
            f.push_back({ a, b, rnd(1, 10000) });
        }
        int ks[4] = { 0, 1, 50, 99 };
        for (int t = 0; t < 4; t++) {
            int want = refCheapestDijkstra(n, f, 0, n - 1, ks[t]);
            int got = C::findCheapestPrice(n, f, 0, n - 1, ks[t]);
            if (got != want) {
                std::cout << "Code03 BIG FAIL k=" << ks[t] << " want=" << want
                          << " got=" << got << "\n";
                std::exit(1);
            }
        }
        // 单调性：k 变大答案只能不变或更小（-1 表示不可达，按无穷大处理）
        auto norm = [](int v) { return v < 0 ? BIG : v; };
        int last = norm(refCheapestDijkstra(n, f, 0, n - 1, 0));
        for (int k = 1; k <= 99; k += 7) {
            int now = norm(C::findCheapestPrice(n, f, 0, n - 1, k));
            if (now > last) fail("Code03 BIG monotone");
            last = now;
        }
        // k 足够大时，答案等于不加中转限制的最短路
        {
            int big = norm(C::findCheapestPrice(n, f, 0, n - 1, n - 1));
            int ref = norm(refCheapestDijkstra(n, f, 0, n - 1, n - 1));
            if (big != ref) fail("Code03 BIG unlimited");
        }
    }
    std::cout << "Code03_BellmanFord      ok\n";
}

// ============================================================
// Code04：朴素 Bellman-Ford 对拍 + 最大规模边界
// ============================================================
// 把 input 三元组按原 java 的规则转成有向边（w >= 0 加双向，w < 0 只加单向），
// 同时喂给 Code04_SPFA 与参考实现
static bool runSpfa(int n, const std::vector<std::array<int, 3>>& input,
                    std::vector<std::array<int, 3>>& directed) {
    using C = Code04_SPFA;
    C::build(n);
    directed.clear();
    for (const auto& e : input) {
        int u = e[0], v = e[1], w = e[2];
        if (w >= 0) {
            C::addEdge(u, v, w);
            C::addEdge(v, u, w);
            directed.push_back({ u, v, w });
            directed.push_back({ v, u, w });
        } else {
            C::addEdge(u, v, w);
            directed.push_back({ u, v, w });
        }
    }
    return C::spfa(n);
}

static void test04() {
    // n = 1、无边
    {
        std::vector<std::array<int, 3>> input, directed;
        if (runSpfa(1, input, directed)) fail("Code04 n=1");
        if (refNegCycle(1, directed)) fail("Code04 ref n=1");
    }
    // 自环负边：1 -> 1，权 -5
    {
        std::vector<std::array<int, 3>> input = { { 1, 1, -5 } }, directed;
        if (!runSpfa(2, input, directed)) fail("Code04 self loop");
        if (!refNegCycle(2, directed)) fail("Code04 ref self loop");
    }

    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 8);
        int m = rnd(0, 12);
        std::vector<std::array<int, 3>> input;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = rnd(-5, 10);
            input.push_back({ u, v, w });
        }
        std::vector<std::array<int, 3>> directed;
        bool got = runSpfa(n, input, directed);
        bool want = refNegCycle(n, directed);
        if (got != want) {
            std::cout << "Code04 FAIL tc=" << tc << " n=" << n << " want=" << want
                      << " got=" << got << "\n";
            for (const auto& e : input) {
                std::cout << "  " << e[0] << " " << e[1] << " " << e[2] << "\n";
            }
            std::exit(1);
        }
    }

    // 边界 1：n = 2000、m = 3000 全是非负权，必无负环
    {
        int n = 2000, m = 3000;
        std::vector<std::array<int, 3>> input;
        for (int i = 1; i < n; i++) input.push_back({ i, i + 1, rnd(0, 5) });   // 一条长链
        while ((int) input.size() < m) {
            input.push_back({ rnd(1, n), rnd(1, n), rnd(0, 1000) });
        }
        std::vector<std::array<int, 3>> directed;
        if (runSpfa(n, input, directed)) fail("Code04 BIG nonneg");
        if (refNegCycle(n, directed)) fail("Code04 BIG nonneg ref");
    }

    // 边界 2：n = 300、m = 3000，只在 1->2->3->1 造一个 -3 的负环
    // （原 java 的队列 MAXQ = 4000001，负环上每轮都会把可达点全部压一遍，
    //   n 取太大会把这 4M 的队列顶满，所以这里用 n = 300 触发同一套判定逻辑）
    {
        int n = 300, m = 3000;
        std::vector<std::array<int, 3>> input = { { 1, 2, -1 }, { 2, 3, -1 }, { 3, 1, -1 } };
        while ((int) input.size() < m) {
            int u = rnd(1, n), v = rnd(1, n);
            input.push_back({ u, v, rnd(0, 1000) });
        }
        std::vector<std::array<int, 3>> directed;
        if (!runSpfa(n, input, directed)) fail("Code04 BIG negcycle");
        if (!refNegCycle(n, directed)) fail("Code04 BIG negcycle ref");
    }

    // 边界 3：n = 2000 的纯负权链（没有回路），不能误判成负环
    {
        int n = 2000;
        std::vector<std::array<int, 3>> input, directed;
        for (int i = 1; i < n; i++) input.push_back({ i, i + 1, -1000 });
        if (runSpfa(n, input, directed)) fail("Code04 BIG negchain");
        if (refNegCycle(n, directed)) fail("Code04 BIG negchain ref");
    }
    std::cout << "Code04_SPFA              ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    std::cout << "all pass\n";
    return 0;
}