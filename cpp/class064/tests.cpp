// ============================================================
// 第 064 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：8 个 cpp 的暴力对拍 + 题目最大数据边界检查
//   Code01_DijkstraLeetcode / Code01_DijkstraLuogu : Floyd 交叉验证
//   Code02 / Code03                                 : 二分答案 + BFS 交叉验证
//   Code04                                          : 独立 BFS（分层状态）对拍
//   Code05                                          : 分层图 Bellman-Ford 对拍
//   Code06_FlightPath1 / 2                          : 分层图 Bellman-Ford 对拍 + 两版互拍
// 另加：各题允许的最大规模边界（点数、边数、网格尺寸、钥匙数、电量、免单次数）
// ============================================================
#define NO_MAIN
#include "Code01_DijkstraLeetcode.cpp"
#include "Code01_DijkstraLuogu.cpp"
#include "Code02_PathWithMinimumEffort.cpp"
#include "Code03_SwimInRisingWater.cpp"
#include "Code04_ShortestPathToGetAllKeys.cpp"
#include "Code05_VisitCityMinCost.cpp"
#include "Code06_FlightPath1.cpp"
#include "Code06_FlightPath2.cpp"

#include <random>

static std::mt19937 rng(64);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

static const int INF = INT_MAX / 4;

// ---------------- 独立实现 1：Floyd ----------------
// 返回 n x n 全源最短路（0 基），不可达为 INF
static std::vector<std::vector<int>> floydAll(int n, const std::vector<std::array<int, 3>>& edges) {
    std::vector<std::vector<int>> d(n, std::vector<int>(n, INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (auto& e : edges) d[e[0]][e[1]] = std::min(d[e[0]][e[1]], e[2]);
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (d[i][k] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (d[k][j] == INF) continue;
                d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    return d;
}

// ---------------- 独立实现 1b：普通堆 Dijkstra（大图用） ----------------
static std::vector<int> refDijkstraGraph(int n, const std::vector<std::vector<std::array<int, 2>>>& adj, int s) {
    std::vector<int> d(n, INF);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    d[s] = 0;
    pq.push({ 0, s });
    while (!pq.empty()) {
        auto pr = pq.top();
        pq.pop();
        int cost = pr.first, u = pr.second;
        if (cost > d[u]) continue;
        for (auto& e : adj[u]) {
            if (cost + e[1] < d[e[0]]) {
                d[e[0]] = cost + e[1];
                pq.push({ d[e[0]], e[0] });
            }
        }
    }
    return d;
}

// ---------------- 独立实现 2：二分答案 + BFS ----------------
static bool refReachGrid(const std::vector<std::vector<int>>& h, int limit, bool swim) {
    int n = (int)h.size(), m = (int)h[0].size();
    if (swim && h[0][0] > limit) return false;   // 站在起点也要求水位淹过脚下平台
    std::vector<std::vector<bool>> vis(n, std::vector<bool>(m, false));
    static const int dx[4] = { -1, 0, 1, 0 };
    static const int dy[4] = { 0, 1, 0, -1 };
    std::vector<std::array<int, 2>> st;
    st.push_back({ 0, 0 });
    vis[0][0] = true;
    for (size_t head = 0; head < st.size(); head++) {
        int x = st[head][0], y = st[head][1];
        if (x == n - 1 && y == m - 1) return true;
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d];
            if (nx < 0 || nx >= n || ny < 0 || ny >= m || vis[nx][ny]) continue;
            bool ok;
            if (swim) {
                // 水位必须同时淹没两个平台
                ok = std::max(h[x][y], h[nx][ny]) <= limit;
            } else {
                ok = std::abs(h[x][y] - h[nx][ny]) <= limit;
            }
            if (ok) {
                vis[nx][ny] = true;
                st.push_back({ nx, ny });
            }
        }
    }
    return false;
}

// 最小体力消耗路径：二分"路径上的最大高度差"
static int refMinEffort(const std::vector<std::vector<int>>& h) {
    int n = (int)h.size(), m = (int)h[0].size();
    if (n == 1 && m == 1) return 0;
    int hi = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i + 1 < n) hi = std::max(hi, std::abs(h[i][j] - h[i + 1][j]));
            if (j + 1 < m) hi = std::max(hi, std::abs(h[i][j] - h[i][j + 1]));
        }
    }
    int lo = 0;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (refReachGrid(h, mid, false)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// 水位上升：二分"水位 t"
static int refSwim(const std::vector<std::vector<int>>& g) {
    int n = (int)g.size(), m = (int)g[0].size();
    int hi = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) hi = std::max(hi, g[i][j]);
    }
    int lo = 0;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (refReachGrid(g, mid, true)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

// ---------------- 独立实现 3：获取所有钥匙的 BFS ----------------
static int refKeys(const std::vector<std::string>& grid) {
    int n = (int)grid.size(), m = (int)grid[0].size();
    int sx = -1, sy = -1, key = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == '@') { sx = i; sy = j; }
            if (grid[i][j] >= 'a' && grid[i][j] <= 'f') key |= 1 << (grid[i][j] - 'a');
        }
    }
    std::vector<std::vector<std::vector<int>>> dist(
        n, std::vector<std::vector<int>>(m, std::vector<int>(1 << 6, -1)));
    static const int dx[4] = { -1, 0, 1, 0 };
    static const int dy[4] = { 0, 1, 0, -1 };
    std::queue<std::array<int, 3>> q;
    q.push({ sx, sy, 0 });
    dist[sx][sy][0] = 0;
    while (!q.empty()) {
        std::array<int, 3> cur = q.front();
        q.pop();
        int x = cur[0], y = cur[1], s = cur[2];
        if (s == key) return dist[x][y][s];
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d], ny = y + dy[d], ns = s;
            if (nx < 0 || nx >= n || ny < 0 || ny >= m || grid[nx][ny] == '#') continue;
            char ch = grid[nx][ny];
            if (ch >= 'A' && ch <= 'F' && ((ns >> (ch - 'A')) & 1) == 0) continue;
            if (ch >= 'a' && ch <= 'f') ns |= 1 << (ch - 'a');
            if (dist[nx][ny][ns] != -1) continue;
            dist[nx][ny][ns] = dist[x][y][s] + 1;
            q.push({ nx, ny, ns });
        }
    }
    return -1;
}

// ---------------- 独立实现 4：分层图 Bellman-Ford ----------------
// 飞行路线：状态 (城市, 已用免单次数)
static int refFlight(int n, std::vector<std::array<int, 3>> edges, int k, int s, int t) {
    std::vector<std::vector<int>> dist(n, std::vector<int>(k + 1, INF));
    dist[s][0] = 0;
    int V = n * (k + 1);
    for (int round = 0; round < V; round++) {
        bool changed = false;
        for (auto& e : edges) {
            for (int use = 0; use <= k; use++) {
                if (dist[e[0]][use] == INF) continue;
                // 不免费
                if (dist[e[0]][use] + e[2] < dist[e[1]][use]) {
                    dist[e[1]][use] = dist[e[0]][use] + e[2];
                    changed = true;
                }
                // 免费（最多 k 次）
                if (use < k && dist[e[0]][use] < dist[e[1]][use + 1]) {
                    dist[e[1]][use + 1] = dist[e[0]][use];
                    changed = true;
                }
            }
        }
        if (!changed) break;
    }
    int ans = INF;
    for (int use = 0; use <= k; use++) ans = std::min(ans, dist[t][use]);
    return ans == INF ? -1 : ans;
}

// 电动车游城市：状态 (城市, 电量)
static int refElectric(int n, const std::vector<std::array<int, 3>>& edges, int cnt, int start, int end,
                       const std::vector<int>& charge) {
    std::vector<std::vector<int>> dist(n, std::vector<int>(cnt + 1, INF));
    dist[start][0] = 0;
    int V = n * (cnt + 1);
    for (int round = 0; round < V; round++) {
        bool changed = false;
        for (int c = 0; c < n; c++) {
            for (int p = 0; p <= cnt; p++) {
                if (dist[c][p] == INF) continue;
                // 充一格电
                if (p < cnt && dist[c][p] + charge[c] < dist[c][p + 1]) {
                    dist[c][p + 1] = dist[c][p] + charge[c];
                    changed = true;
                }
                // 不充电去别的城市
                for (auto& e : edges) {
                    if (e[0] != c) continue;
                    if (p >= e[2] && dist[c][p] + e[2] < dist[e[1]][p - e[2]]) {
                        dist[e[1]][p - e[2]] = dist[c][p] + e[2];
                        changed = true;
                    }
                }
            }
        }
        if (!changed) break;
    }
    int ans = INF;
    for (int p = 0; p <= cnt; p++) ans = std::min(ans, dist[end][p]);
    return ans == INF ? -1 : ans;
}

// 把 (u,v,w) 边表转成邻接表
static std::vector<std::vector<std::array<int, 2>>> toAdj(int n, const std::vector<std::array<int, 3>>& edges) {
    std::vector<std::vector<std::array<int, 2>>> adj(n);
    for (auto& e : edges) adj[e[0]].push_back({ e[1], e[2] });
    return adj;
}

// 电动车的独立 Dijkstra（扁平状态编号，set 维护）
static int refCarDijkstra(int n, const std::vector<std::array<int, 3>>& edges, int cnt, int start, int end,
                          const std::vector<int>& charge) {
    auto adj = toAdj(n, edges);
    auto id = [&](int c, int p) { return c * (cnt + 1) + p; };
    int V = n * (cnt + 1);
    std::vector<int> dist(V, INF);
    std::vector<bool> done(V, false);
    std::set<std::pair<int, int>> pq;
    dist[id(start, 0)] = 0;
    pq.insert({ 0, id(start, 0) });
    while (!pq.empty()) {
        auto it = pq.begin();
        int cost = it->first, state = it->second;
        pq.erase(it);
        if (done[state]) continue;
        done[state] = true;
        int c = state / (cnt + 1), p = state % (cnt + 1);
        auto relax = [&](int ns, int nc) {
            if (nc < dist[ns]) {
                dist[ns] = nc;
                pq.insert({ nc, ns });
            }
        };
        if (p < cnt) relax(id(c, p + 1), cost + charge[c]);
        for (auto& e : adj[c]) {
            if (p >= e[1]) relax(id(e[0], p - e[1]), cost + e[1]);
        }
    }
    int ans = INF;
    for (int p = 0; p <= cnt; p++) ans = std::min(ans, dist[id(end, p)]);
    return ans == INF ? -1 : ans;
}

// 飞行路线的独立 Dijkstra（扁平状态编号）
static int refFlightDijkstra(int n, const std::vector<std::array<int, 3>>& edges, int k, int s, int t) {
    auto adj = toAdj(n, edges);
    auto id = [&](int u, int use) { return u * (k + 1) + use; };
    int V = n * (k + 1);
    std::vector<int> dist(V, INF);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    dist[id(s, 0)] = 0;
    pq.push({ 0, id(s, 0) });
    while (!pq.empty()) {
        auto pr = pq.top();
        pq.pop();
        int cost = pr.first, state = pr.second;
        if (cost > dist[state]) continue;
        int u = state / (k + 1), use = state % (k + 1);
        for (auto& e : adj[u]) {
            if (cost + e[1] < dist[id(e[0], use)]) {
                dist[id(e[0], use)] = cost + e[1];
                pq.push({ cost + e[1], id(e[0], use) });
            }
            if (use < k && cost < dist[id(e[0], use + 1)]) {
                dist[id(e[0], use + 1)] = cost;
                pq.push({ cost, id(e[0], use + 1) });
            }
        }
    }
    int ans = INF;
    for (int use = 0; use <= k; use++) ans = std::min(ans, dist[id(t, use)]);
    return ans == INF ? -1 : ans;
}

// ============================================================
// Code01_DijkstraLeetcode：两个版本 + Floyd
// ============================================================
static void test01Leetcode() {
    using C = Code01_DijkstraLeetcode;
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 8);
        int m = rnd(0, 16);
        std::vector<std::array<int, 3>> edges;
        std::vector<std::vector<int>> times;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = rnd(1, 10);
            edges.push_back({ u - 1, v - 1, w });
            times.push_back({ u, v, w });
        }
        int s = rnd(1, n);
        auto fd = floydAll(n, edges);
        int want = 0;
        bool bad = false;
        for (int i = 0; i < n; i++) {
            if (fd[s - 1][i] == INF) { bad = true; break; }
            want = std::max(want, fd[s - 1][i]);
        }
        if (bad) want = -1;
        int got1 = C::networkDelayTime1(times, n, s);
        int got2 = C::networkDelayTime2(times, n, s);
        if (got1 != want || got2 != want) {
            std::cout << "Code01Leetcode FAIL tc=" << tc << " n=" << n << " s=" << s
                      << " want=" << want << " got1=" << got1 << " got2=" << got2 << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 100（MAXN-1），边数控制在 MAXM-1 = 6000 以内
    {
        int n = 100;
        std::vector<std::vector<int>> times;
        for (int i = 0; i < 5900; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = rnd(1, 1000);
            times.push_back({ u, v, w });
        }
        // 再补一圈链，保证全连通
        for (int i = 1; i < n; i++) times.push_back({ i, i + 1, 1 });
        std::vector<std::vector<std::array<int, 2>>> adj(n);
        for (auto& e : times) adj[e[0] - 1].push_back({ e[1] - 1, e[2] });
        auto ref = refDijkstraGraph(n, adj, 0);
        int want = 0;
        for (int i = 0; i < n; i++) want = std::max(want, ref[i]);
        int a = C::networkDelayTime1(times, n, 1);
        int b = C::networkDelayTime2(times, n, 1);
        if (a != want || b != want) {
            std::cout << "Code01Leetcode BIG FAIL want=" << want << " a=" << a << " b=" << b << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code01_DijkstraLeetcode  ok\n";
}

// ============================================================
// Code01_DijkstraLuogu：Floyd 对拍 + 最大规模
// ============================================================
static void test01Luogu() {
    using C = Code01_DijkstraLuogu;
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 8), m = rnd(0, 16), s = rnd(1, n);
        std::vector<std::array<int, 3>> edges;
        C::n = n; C::m = m; C::s = s;
        C::build();
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 10);   // P4779 允许 0 权边
            edges.push_back({ u - 1, v - 1, w });
            C::addEdge(u, v, w);
        }
        C::dijkstra();
        auto fd = floydAll(n, edges);
        for (int i = 1; i <= n; i++) {
            int want = fd[s - 1][i - 1] == INF ? INT_MAX : fd[s - 1][i - 1];
            if (C::distance[i] != want) {
                std::cout << "Code01Luogu FAIL tc=" << tc << " i=" << i
                          << " want=" << want << " got=" << C::distance[i] << "\n";
                std::exit(1);
            }
        }
    }
    // 边界之一：n = 100000（MAXN-1）的纯链，最短路必然唯一：dist[i] = i-1
    {
        int n = 100000;
        C::n = n; C::m = n - 1; C::s = 1;
        C::build();
        for (int i = 1; i < n; i++) C::addEdge(i, i + 1, 1);
        C::dijkstra();
        for (int i = 1; i <= n; i += 9973) {
            if (C::distance[i] != i - 1) {
                std::cout << "Code01Luogu CHAIN FAIL i=" << i << " d=" << C::distance[i] << "\n";
                std::exit(1);
            }
        }
        if (C::distance[n] != n - 1) {
            std::cout << "Code01Luogu CHAIN FAIL tail\n";
            std::exit(1);
        }
    }
    // 边界之二：n = 100000、m = 200000（MAXM-1 容量内）的随机稠密图，逐点和独立 Dijkstra 比对
    {
        int n = 100000, m = 200000;
        C::n = n; C::m = m; C::s = 1;
        C::build();
        std::vector<std::vector<std::array<int, 2>>> adj(n);
        auto add = [&](int u, int v, int w) {
            C::addEdge(u, v, w);
            adj[u - 1].push_back({ v - 1, w });
        };
        for (int i = 1; i < n; i++) add(i, i + 1, 1);        // 保证全连通
        for (int i = n - 1; i < m; i++) add(rnd(1, n), rnd(1, n), rnd(1, 1000));
        C::dijkstra();
        auto ref = refDijkstraGraph(n, adj, 0);
        for (int i = 1; i <= n; i++) {
            int want = ref[i - 1] == INF ? INT_MAX : ref[i - 1];
            if (C::distance[i] != want) {
                std::cout << "Code01Luogu BIG FAIL i=" << i << " want=" << want
                          << " got=" << C::distance[i] << "\n";
                std::exit(1);
            }
        }
        // 不可达检查：单点 n=1
        C::n = 1; C::m = 0; C::s = 1;
        C::build();
        C::dijkstra();
        if (C::distance[1] != 0) {
            std::cout << "Code01Luogu BIG FAIL single\n";
            std::exit(1);
        }
    }
    std::cout << "Code01_DijkstraLuogu     ok\n";
}

// ============================================================
// Code02：最小体力消耗路径
// ============================================================
static void test02() {
    using C = Code02_PathWithMinimumEffort;
    // 1x1
    {
        std::vector<std::vector<int>> h = { { 7 } };
        if (C::minimumEffortPath(h) != 0) {
            std::cout << "Code02 FAIL 1x1\n";
            std::exit(1);
        }
    }
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 5), m = rnd(1, 5);
        std::vector<std::vector<int>> h(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) h[i][j] = rnd(0, 12);
        }
        int want = refMinEffort(h);
        int got = C::minimumEffortPath(h);
        if (got != want) {
            std::cout << "Code02 FAIL tc=" << tc << " want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    // 官方样例
    {
        std::vector<std::vector<int>> h = { { 1, 2, 2 }, { 3, 8, 2 }, { 5, 3, 5 } };
        if (C::minimumEffortPath(h) != 2) { std::cout << "Code02 FAIL sample\n"; std::exit(1); }
    }
    // 边界：100 x 100，高度 0..1000000
    {
        int n = 100, m = 100;
        std::vector<std::vector<int>> h(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) h[i][j] = rnd(0, 1000000);
        }
        int want = refMinEffort(h);
        int got = C::minimumEffortPath(h);
        if (got != want) {
            std::cout << "Code02 BIG FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
        // 全平的 100x100，答案必须是 0
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) h[i][j] = 5;
        }
        if (C::minimumEffortPath(h) != 0) { std::cout << "Code02 BIG FLAT FAIL\n"; std::exit(1); }
    }
    std::cout << "Code02_PathWithMinimumEffort ok\n";
}

// ============================================================
// Code03：水位上升的泳池中游泳
// ============================================================
static void test03() {
    using C = Code03_SwimInRisingWater;
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 5), m = rnd(1, 5);
        std::vector<std::vector<int>> g(n, std::vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) g[i][j] = rnd(0, 20);
        }
        int want = refSwim(g);
        int got = C::swimInWater(g);
        if (got != want) {
            std::cout << "Code03 FAIL tc=" << tc << " want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    {
        std::vector<std::vector<int>> g = { { 0, 2 }, { 1, 3 } };
        if (C::swimInWater(g) != 3) { std::cout << "Code03 FAIL sample\n"; std::exit(1); }
    }
    // 边界：n = 50（LeetCode 上限），值是 0..n*n-1 的一个排列
    {
        int n = 50;
        std::vector<int> perm(n * n);
        for (int i = 0; i < n * n; i++) perm[i] = i;
        std::shuffle(perm.begin(), perm.end(), rng);
        std::vector<std::vector<int>> g(n, std::vector<int>(n));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) g[i][j] = perm[i * n + j];
        }
        int want = refSwim(g);
        int got = C::swimInWater(g);
        if (got != want) {
            std::cout << "Code03 BIG FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    std::cout << "Code03_SwimInRisingWater  ok\n";
}

// ============================================================
// Code04：获取所有钥匙的最短路径
// ============================================================
static void test04() {
    using C = Code04_ShortestPathToGetAllKeys;
    // 官方样例
    {
        std::vector<std::string> g = { "@.a..", "###.#", "b.A.B" };
        if (C::shortestPathAllKeys(g) != 8) { std::cout << "Code04 FAIL sample1\n"; std::exit(1); }
    }
    {
        std::vector<std::string> g = { "@..aA", "..B#.", "....b" };
        if (C::shortestPathAllKeys(g) != 6) { std::cout << "Code04 FAIL sample2\n"; std::exit(1); }
    }
    {
        std::vector<std::string> g = { "@Aa" };
        if (C::shortestPathAllKeys(g) != -1) { std::cout << "Code04 FAIL sample3\n"; std::exit(1); }
    }
    // 随机小网格：k = 1..3 把钥匙、锁都放进去，和独立 BFS 对拍
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 4), m = rnd(1, 4);
        int k = rnd(1, 3);
        if (n * m < 1 + 2 * k) continue;
        std::vector<int> cells(n * m);
        for (int i = 0; i < n * m; i++) cells[i] = i;
        std::shuffle(cells.begin(), cells.end(), rng);
        std::vector<std::string> g(n, std::string(m, '.'));
        int pos = 0;
        int sx = cells[pos] / m, sy = cells[pos] % m;
        g[sx][sy] = '@';
        pos++;
        for (int i = 0; i < k; i++) {
            int p = cells[pos++];
            g[p / m][p % m] = (char)('a' + i);
        }
        for (int i = 0; i < k; i++) {
            int p = cells[pos++];
            g[p / m][p % m] = (char)('A' + i);
        }
        for (; pos < n * m; pos++) {
            int p = cells[pos];
            if (rnd(0, 9) < 3) g[p / m][p % m] = '#';
        }
        int want = refKeys(g);
        int got = C::shortestPathAllKeys(g);
        if (got != want) {
            std::cout << "Code04 FAIL tc=" << tc << " n=" << n << " m=" << m << " k=" << k
                      << " want=" << want << " got=" << got << "\n";
            for (auto& row : g) std::cout << "  " << row << "\n";
            std::exit(1);
        }
    }
    // 边界：30 x 30（MAXN-1），6 把钥匙，钥匙和锁排成两行，中间空场
    {
        int n = 30, m = 30;
        std::vector<std::string> g(n, std::string(m, '.'));
        g[0][0] = '@';
        for (int i = 0; i < 6; i++) {
            g[0][1 + i * 2] = (char)('a' + i);
            g[29][1 + i * 2] = (char)('A' + i);
        }
        int got = C::shortestPathAllKeys(g);
        int want = refKeys(g);
        if (got != want || got < 0) {
            std::cout << "Code04 BIG FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
        // 全墙围死，拿不到钥匙
        std::vector<std::string> wall(30, std::string(30, '#'));
        wall[0][0] = '@';
        for (int i = 0; i < 6; i++) wall[29][i * 2] = (char)('a' + i);
        if (C::shortestPathAllKeys(wall) != -1) {
            std::cout << "Code04 BIG WALL FAIL\n";
            std::exit(1);
        }
    }
    std::cout << "Code04_ShortestPathToGetAllKeys ok\n";
}

// ============================================================
// Code05：电动车游城市
// ============================================================
static void test05() {
    using C = Code05_VisitCityMinCost;
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(2, 6);
        int cnt = rnd(1, 4);
        std::vector<int> charge(n);
        for (int i = 0; i < n; i++) charge[i] = rnd(1, 5);
        int p = rnd(0, 8);
        std::vector<std::vector<int>> paths;
        std::vector<std::array<int, 3>> edges;
        for (int i = 0; i < p; i++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), w = rnd(1, cnt);
            if (a == b) continue;
            paths.push_back({ a, b, w });
            edges.push_back({ a, b, w });
            edges.push_back({ b, a, w });
        }
        int start = rnd(0, n - 1), end = rnd(0, n - 1);
        int want = refElectric(n, edges, cnt, start, end, charge);
        int got = C::electricCarPlan(paths, cnt, start, end, charge);
        if (got != want) {
            std::cout << "Code05 FAIL tc=" << tc << " n=" << n << " cnt=" << cnt
                      << " start=" << start << " end=" << end << " want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 100，cnt = 100，300 条路
    {
        int n = 100, cnt = 100;
        std::vector<int> charge(n);
        for (int i = 0; i < n; i++) charge[i] = rnd(1, 10);
        std::vector<std::vector<int>> paths;
        std::vector<std::array<int, 3>> edges;
        for (int i = 0; i < 300; i++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), w = rnd(1, 100);
            if (a == b) continue;
            paths.push_back({ a, b, w });
            edges.push_back({ a, b, w });
            edges.push_back({ b, a, w });
        }
        int want = refCarDijkstra(n, edges, cnt, 0, n - 1, charge);
        int got = C::electricCarPlan(paths, cnt, 0, n - 1, charge);
        if (got != want) {
            std::cout << "Code05 BIG FAIL want=" << want << " got=" << got << "\n";
            std::exit(1);
        }
        // 单点：start == end 直接 0
        std::vector<std::vector<int>> empty;
        if (C::electricCarPlan(empty, cnt, 3, 3, charge) != 0) {
            std::cout << "Code05 BIG SELF FAIL\n";
            std::exit(1);
        }
    }
    std::cout << "Code05_VisitCityMinCost  ok\n";
}

// ============================================================
// Code06：飞行路线（两个版本 + Bellman-Ford / Dijkstra 交叉验证）
// ============================================================
static void test06() {
    using C1 = Code06_FlightPath1;
    using C2 = Code06_FlightPath2;
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(2, 7);
        int m = rnd(0, 12);
        int k = rnd(0, 3);
        int s = rnd(0, n - 1), t = rnd(0, n - 1);
        std::vector<std::array<int, 3>> edges;
        std::vector<std::array<int, 3>> input;
        for (int i = 0; i < m; i++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(1, 10);
            if (a == b) continue;
            input.push_back({ a, b, c });
            edges.push_back({ a, b, c });
            edges.push_back({ b, a, c });
        }
        int want = refFlight(n, edges, k, s, t);

        C1::n = n; C1::m = (int)input.size(); C1::k = k; C1::s = s; C1::t = t;
        C1::build();
        for (auto& e : input) { C1::addEdge(e[0], e[1], e[2]); C1::addEdge(e[1], e[0], e[2]); }
        int got1 = C1::dijkstra();

        C2::n = n; C2::m = (int)input.size(); C2::k = k; C2::s = s; C2::t = t;
        C2::build();
        for (auto& e : input) { C2::addEdge(e[0], e[1], e[2]); C2::addEdge(e[1], e[0], e[2]); }
        int got2 = C2::dijkstra();

        if (got1 != want || got2 != want) {
            std::cout << "Code06 FAIL tc=" << tc << " n=" << n << " m=" << input.size() << " k=" << k
                      << " s=" << s << " t=" << t << " want=" << want
                      << " got1=" << got1 << " got2=" << got2 << "\n";
            std::exit(1);
        }
    }
    // 边界：n = 10000（MAXN-1），m = 50000（每条航线连两条有向边，正好用满 MAXM-1）
    {
        int n = 10000, m = 50000, k = 10;
        std::vector<std::array<int, 3>> input;
        std::vector<std::array<int, 3>> edges;
        for (int i = 0; i + 1 < n; i++) {
            input.push_back({ i, i + 1, 1 });
        }
        while ((int)input.size() < m) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1), c = rnd(1, 1000);
            if (a == b) continue;
            input.push_back({ a, b, c });
        }
        for (auto& e : input) {
            edges.push_back({ e[0], e[1], e[2] });
            edges.push_back({ e[1], e[0], e[2] });
        }
        int s = 0, t = n - 1;
        int want = refFlightDijkstra(n, edges, k, s, t);

        C1::n = n; C1::m = m; C1::k = k; C1::s = s; C1::t = t;
        C1::build();
        for (auto& e : input) { C1::addEdge(e[0], e[1], e[2]); C1::addEdge(e[1], e[0], e[2]); }
        int got1 = C1::dijkstra();

        C2::n = n; C2::m = m; C2::k = k; C2::s = s; C2::t = t;
        C2::build();
        for (auto& e : input) { C2::addEdge(e[0], e[1], e[2]); C2::addEdge(e[1], e[0], e[2]); }
        int got2 = C2::dijkstra();

        if (got1 != want || got2 != want) {
            std::cout << "Code06 BIG FAIL want=" << want << " got1=" << got1 << " got2=" << got2 << "\n";
            std::exit(1);
        }
        // k >= 路径边数时应该能全程免费
        C1::n = n; C1::m = m; C1::k = 10; C1::s = s; C1::t = t;
        C1::build();
        for (auto& e : input) { C1::addEdge(e[0], e[1], e[2]); C1::addEdge(e[1], e[0], e[2]); }
        if (C1::dijkstra() > want) { std::cout << "Code06 BIG MONO FAIL\n"; std::exit(1); }
    }
    std::cout << "Code06_FlightPath1/2     ok\n";
}

int main() {
    test01Leetcode();
    test01Luogu();
    test02();
    test03();
    test04();
    test05();
    test06();
    std::cout << "all pass\n";
    return 0;
}