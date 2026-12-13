// ============================================================
// 第 120 集【扩展】树上问题专题3-树的重心  ·  对拍 + 最大数据边界测试
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：-- 所有实现文件都被 #define NO_MAIN 屏蔽了 main，
//       测试直接调用各结构体的静态成员函数，不走标准输入输出。
// ============================================================
#define NO_MAIN
#include "Code01_BalancingAct.cpp"
#include "Code02_Godfather.cpp"
#include "Code03_GreatCowGathering1.cpp"
#include "Code03_GreatCowGathering2.cpp"
#include "Code04_LinkCutCentroids.cpp"

static std::mt19937 rng(120120120u);
static int checks = 0;

static void check(bool ok, const std::string& msg) {
    checks++;
    if (!ok) {
        printf("FAIL: %s\n", msg.c_str());
        fflush(stdout);
        exit(1);
    }
}

// ------------------------- 通用工具 -------------------------

// 随机递归树：i 的父亲在 [1, i-1] 里均匀取，再随机重标号（避免"父节点编号更小"的结构偏好）
static std::vector<std::pair<int, int>> randomTree(int n) {
    std::vector<int> perm(n + 1);
    for (int i = 1; i <= n; i++) perm[i] = i;
    std::shuffle(perm.begin() + 1, perm.end(), rng);
    std::vector<std::pair<int, int>> edges;
    edges.reserve(n > 1 ? n - 1 : 0);
    for (int i = 2; i <= n; i++) {
        int p = 1 + (int)(rng() % (unsigned)(i - 1));
        edges.push_back({perm[i], perm[p]});
    }
    return edges;
}

static std::vector<std::vector<int>> toAdj(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::vector<int>> adj(n + 1);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }
    return adj;
}

// 以 1 为根做一次迭代 DFS，求出所有点的 maxsub[i]
// （f[i] = 删掉 i 之后最大的连通块大小，等价于"以 i 为根时的最大子树"）
static std::vector<int> allMaxSub(int n, const std::vector<std::vector<int>>& adj, int root = 1) {
    std::vector<int> par(n + 1, 0), ord;
    ord.reserve(n);
    par[root] = -1;
    ord.push_back(root);
    for (size_t i = 0; i < ord.size(); i++) {
        int u = ord[i];
        for (int v : adj[u]) {
            if (v != par[u]) {
                par[v] = u;
                ord.push_back(v);
            }
        }
    }
    std::vector<int> sz(n + 1, 0), f(n + 1, 0);
    for (int i = (int)ord.size() - 1; i >= 0; i--) {
        int u = ord[i];
        sz[u] = 1;
        int mx = 0;
        for (int v : adj[u]) {
            if (v != par[u]) {
                sz[u] += sz[v];
                mx = std::max(mx, sz[v]);
            }
        }
        if (u != root) mx = std::max(mx, n - sz[u]);
        f[u] = mx;
    }
    return f;
}

// 暴力：枚举每个点当根，求出重心集合和最优 maxsub（多重心时返回编号最小的那个）
struct BruteCenter {
    std::vector<int> centers;  // 升序
    int bestMaxSub;
    int minIdCenter;
};

static BruteCenter bruteCenter(int n, const std::vector<std::vector<int>>& adj) {
    BruteCenter r;
    r.bestMaxSub = INT_MAX;
    r.minIdCenter = 0;
    for (int root = 1; root <= n; root++) {
        std::vector<int> par(n + 1, 0), ord;
        ord.reserve(n);
        par[root] = -1;
        ord.push_back(root);
        for (size_t i = 0; i < ord.size(); i++) {
            int u = ord[i];
            for (int v : adj[u]) {
                if (v != par[u]) { par[v] = u; ord.push_back(v); }
            }
        }
        std::vector<int> sz(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            int u = ord[i];
            sz[u] = 1;
            for (int v : adj[u]) if (v != par[u]) sz[u] += sz[v];
        }
        int mx = 0;
        for (int v : adj[root]) mx = std::max(mx, sz[v]);
        if (mx < r.bestMaxSub) {
            r.bestMaxSub = mx;
            r.minIdCenter = root;
        }
    }
    for (int i = 1; i <= n; i++) {
        // 再算一遍 f[i]，收所有重心（n 很小，暴力即可）
        std::vector<int> par(n + 1, 0), ord;
        par[i] = -1;
        ord.push_back(i);
        for (size_t k = 0; k < ord.size(); k++) {
            int u = ord[k];
            for (int v : adj[u]) if (v != par[u]) { par[v] = u; ord.push_back(v); }
        }
        std::vector<int> sz(n + 1, 0);
        for (int k = n - 1; k >= 0; k--) {
            int u = ord[k];
            sz[u] = 1;
            for (int v : adj[u]) if (v != par[u]) sz[u] += sz[v];
        }
        int mx = 0;
        for (int v : adj[i]) mx = std::max(mx, sz[v]);
        if (mx == r.bestMaxSub) r.centers.push_back(i);
    }
    return r;
}

template <typename T>
static void loadTree(int n, const std::vector<std::pair<int, int>>& edges) {
    T::n = n;
    T::build();
    for (auto& e : edges) {
        T::addEdge(e.first, e.second);
        T::addEdge(e.second, e.first);
    }
}

// ============================================================
// 一、Code01_BalancingAct：单重心 + 最大子树，多重心取编号最小
// ============================================================
static void testCode01() {
    // 1) 小数据暴力对拍
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 12u);
        auto edges = randomTree(n);
        auto adj = toAdj(n, edges);
        auto b = bruteCenter(n, adj);

        loadTree<Code01_BalancingAct>(n, edges);
        Code01_BalancingAct::dfs(1, 0);

        check(Code01_BalancingAct::best == b.bestMaxSub, "Code01: best 与暴力不一致, n=" + std::to_string(n));
        check(Code01_BalancingAct::center == b.minIdCenter,
              "Code01: center 应为编号最小的重心, n=" + std::to_string(n) +
              " got=" + std::to_string(Code01_BalancingAct::center) +
              " want=" + std::to_string(b.minIdCenter));
    }

    // 2) n = 1
    {
        std::vector<std::pair<int, int>> noEdge;
        loadTree<Code01_BalancingAct>(1, noEdge);
        Code01_BalancingAct::dfs(1, 0);
        check(Code01_BalancingAct::center == 1 && Code01_BalancingAct::best == 0, "Code01: n=1 应为 1 0");
    }

    // 3) 最大数据边界：链 n=20000（MAXN-1）-> 重心 10000，maxsub 10000
    //    星形 n=20000 -> 重心 1，maxsub 1
    {
        int n = Code01_BalancingAct::MAXN - 1;
        std::vector<std::pair<int, int>> edges;
        for (int i = 2; i <= n; i++) edges.push_back({i - 1, i});
        loadTree<Code01_BalancingAct>(n, edges);
        Code01_BalancingAct::dfs(1, 0);
        check(Code01_BalancingAct::best == n / 2, "Code01: 20000 链 best 应为 10000");
        check(Code01_BalancingAct::center == n / 2, "Code01: 20000 链重心应为 10000（平局取小编号）");

        std::vector<std::pair<int, int>> star;
        for (int i = 2; i <= n; i++) star.push_back({1, i});
        loadTree<Code01_BalancingAct>(n, star);
        Code01_BalancingAct::dfs(1, 0);
        check(Code01_BalancingAct::center == 1 && Code01_BalancingAct::best == 1, "Code01: 20000 星形应为 1 1");
    }
    printf("  [Code01] brute-force + n=20000 boundary ok\n");
}

// ============================================================
// 二、Code02_Godfather：输出全部重心
// ============================================================
static void testCode02() {
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 13u);
        auto edges = randomTree(n);
        auto adj = toAdj(n, edges);
        auto b = bruteCenter(n, adj);

        loadTree<Code02_Godfather>(n, edges);
        Code02_Godfather::dfs(1, 0);

        std::vector<int> got;
        for (int i = 1; i <= n; i++) {
            if (Code02_Godfather::maxsub[i] <= n / 2) got.push_back(i);
        }
        check(got == b.centers, "Code02: 重心集合与暴力不一致, n=" + std::to_string(n));
        check(got.size() <= 2, "Code02: 树的中心不应超过 2 个");
    }

    // 边界：链 n=50000 -> 两个重心 25000 25001；星形 n=50000 -> 只有 1
    {
        int n = Code02_Godfather::MAXN - 1;
        std::vector<std::pair<int, int>> edges;
        for (int i = 2; i <= n; i++) edges.push_back({i - 1, i});
        loadTree<Code02_Godfather>(n, edges);
        Code02_Godfather::dfs(1, 0);
        std::vector<int> got;
        for (int i = 1; i <= n; i++) if (Code02_Godfather::maxsub[i] <= n / 2) got.push_back(i);
        check(got.size() == 2 && got[0] == n / 2 && got[1] == n / 2 + 1,
              "Code02: 50000 链应输出 25000 25001");

        std::vector<std::pair<int, int>> star;
        for (int i = 2; i <= n; i++) star.push_back({1, i});
        loadTree<Code02_Godfather>(n, star);
        Code02_Godfather::dfs(1, 0);
        got.clear();
        for (int i = 1; i <= n; i++) if (Code02_Godfather::maxsub[i] <= n / 2) got.push_back(i);
        check(got.size() == 1 && got[0] == 1, "Code02: 50000 星形只有重心 1");
        // 星形以 1 为根时，每棵子树都只有 1 个点，所以 maxsub[1] = 1
        check(Code02_Godfather::maxsub[1] == 1, "Code02: 星形根的最大子树应为 1");
        // 反过来，叶子被删掉后剩下的 49999 个点是一个连通块，所以 maxsub[叶子] = n-1
        check(Code02_Godfather::maxsub[2] == n - 1, "Code02: 星形叶子的最大连通块应为 n-1");
    }
    printf("  [Code02] brute-force + n=50000 boundary ok\n");
}

// ============================================================
// 三、Code03_GreatCowGathering1/2：带点权、边权的重心汇聚
// ============================================================
struct Wedge { int u, v, w; };

// 暴力：每个点当汇聚点，O(n^2) 累加
static long long bruteGather(int n, const std::vector<int>& cow, const std::vector<Wedge>& wedges) {
    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
    for (auto& e : wedges) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});
    }
    long long best = LLONG_MAX;
    for (int r = 1; r <= n; r++) {
        std::vector<long long> dist(n + 1, -1);
        std::vector<int> st;
        st.push_back(r);
        dist[r] = 0;
        long long sum = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            sum += (long long)cow[u] * dist[u];
            for (auto& pr : adj[u]) {
                if (dist[pr.first] == -1) {
                    dist[pr.first] = dist[u] + pr.second;
                    st.push_back(pr.first);
                }
            }
        }
        best = std::min(best, sum);
    }
    return best;
}

static void loadGather(int n, const std::vector<int>& cow, const std::vector<Wedge>& wedges) {
    using T = Code03_GreatCowGathering1;
    T::n = n;
    T::build();
    for (int i = 1; i <= n; i++) T::cow[i] = cow[i];
    for (auto& e : wedges) {
        T::addEdge(e.u, e.v, e.w);
        T::addEdge(e.v, e.u, e.w);
    }
}

static void loadGather2(int n, const std::vector<int>& cow, const std::vector<Wedge>& wedges) {
    using T = Code03_GreatCowGathering2;
    T::n = n;
    T::build();
    for (int i = 1; i <= n; i++) T::cow[i] = cow[i];
    for (auto& e : wedges) {
        T::addEdge(e.u, e.v, e.w);
        T::addEdge(e.v, e.u, e.w);
    }
}

// 链上全部 1 头牛、边权全 1 的最小总距离（独立公式，不依赖算法）
static long long chainExpected(int n) {
    long long s = 0;
    int m = n / 2;
    for (int i = 1; i <= n; i++) s += std::llabs((long long)i - m);
    return s;
}

static void testCode03() {
    // 1) 两个版本一起和暴力对拍
    for (int iter = 0; iter < 300; iter++) {
        int n = 1 + (int)(rng() % 11u);
        std::vector<int> cow(n + 1, 0);
        for (int i = 1; i <= n; i++) cow[i] = (int)(rng() % 6u);

        auto plain = randomTree(n);
        std::vector<Wedge> wedges;
        for (auto& e : plain) wedges.push_back({e.first, e.second, 1 + (int)(rng() % 10u)});

        long long want = bruteGather(n, cow, wedges);

        loadGather(n, cow, wedges);
        long long got1 = Code03_GreatCowGathering1::compute();

        loadGather2(n, cow, wedges);
        long long got2 = Code03_GreatCowGathering2::compute();

        check(got1 == want, "Code03 v1(递归): 与暴力不一致, n=" + std::to_string(n) +
                            " got=" + std::to_string(got1) + " want=" + std::to_string(want));
        check(got2 == want, "Code03 v2(迭代): 与暴力不一致, n=" + std::to_string(n) +
                            " got=" + std::to_string(got2) + " want=" + std::to_string(want));
    }

    // 2) n = 1（牛全在唯一节点，答案 0）
    {
        std::vector<int> cow(2, 0);
        cow[1] = 7;
        std::vector<Wedge> noEdge;
        loadGather(1, cow, noEdge);
        check(Code03_GreatCowGathering1::compute() == 0, "Code03 v1: n=1 应为 0");
        loadGather2(1, cow, noEdge);
        check(Code03_GreatCowGathering2::compute() == 0, "Code03 v2: n=1 应为 0");
    }

    // 3) 中等规模交叉验证：3000 个点随机树，两个版本必须相同
    {
        int n = 3000;
        std::vector<int> cow(n + 1, 0);
        for (int i = 1; i <= n; i++) cow[i] = (int)(rng() % 100u);
        auto plain = randomTree(n);
        std::vector<Wedge> wedges;
        for (auto& e : plain) wedges.push_back({e.first, e.second, 1 + (int)(rng() % 1000u)});
        loadGather(n, cow, wedges);
        long long got1 = Code03_GreatCowGathering1::compute();
        loadGather2(n, cow, wedges);
        long long got2 = Code03_GreatCowGathering2::compute();
        check(got1 == got2, "Code03: 3000 点随机树上递归版与迭代版不一致");
    }

    // 4) 最大数据：n=100000 的链，牛全 1、边权全 1
    //    v2（迭代版）跑满 n=MAXN-1；v1（递归版）在 Windows 默认 8MB 栈下约 7 万层溢出，
    //    链深度改用 60000，另外用小/中数据与 v2 交叉验证来保证 correctness。
    {
        int n = 100000;
        std::vector<int> cow(n + 1, 1);
        std::vector<Wedge> wedges;
        for (int i = 2; i <= n; i++) wedges.push_back({i - 1, i, 1});
        loadGather2(n, cow, wedges);
        long long got = Code03_GreatCowGathering2::compute();
        check(got == chainExpected(n), "Code03 v2: 100000 链答案错误 got=" + std::to_string(got) +
                                       " want=" + std::to_string(chainExpected(n)));

        int m = 60000;
        std::vector<int> cow2(m + 1, 1);
        std::vector<Wedge> wedges2;
        for (int i = 2; i <= m; i++) wedges2.push_back({i - 1, i, 1});
        loadGather(m, cow2, wedges2);
        long long got1 = Code03_GreatCowGathering1::compute();
        check(got1 == chainExpected(m), "Code03 v1: 60000 链答案错误 got=" + std::to_string(got1) +
                                        " want=" + std::to_string(chainExpected(m)));
        loadGather2(m, cow2, wedges2);
        check(Code03_GreatCowGathering2::compute() == got1, "Code03: 60000 链两个版本不一致");
    }
    printf("  [Code03] brute-force + cross-check + n=100000 boundary ok\n");
}

// ============================================================
// 四、Code04_LinkCutCentroids：删一条边 + 加一条边使重心唯一
// ============================================================
// 校验一对输出边是否真的把树变成"重心唯一"的树
static void verifyLinkCut(int n, const std::vector<std::pair<int, int>>& edges,
                          std::pair<int, int> delEdge, std::pair<int, int> addEdge,
                          const std::string& tag) {
    std::multiset<std::pair<int, int>> st;
    for (auto& e : edges) st.insert({std::min(e.first, e.second), std::max(e.first, e.second)});

    auto norm = [](std::pair<int, int> e) {
        return std::make_pair(std::min(e.first, e.second), std::max(e.first, e.second));
    };
    auto d = norm(delEdge), a = norm(addEdge);

    check(st.count(d) > 0, tag + ": 删除的边不存在于原树中");
    check(st.count(a) == 0 || a == d, tag + ": 新增的边在原树中已存在");
    st.erase(st.find(d));
    st.insert(a);
    check((int)st.size() == n - 1, tag + ": 调整后边数不是 n-1");

    std::vector<std::pair<int, int>> ne(st.begin(), st.end());
    auto adj = toAdj(n, ne);
    // 连通性
    std::vector<char> vis(n + 1, 0);
    std::vector<int> stk;
    stk.push_back(1);
    vis[1] = 1;
    int seen = 1;
    while (!stk.empty()) {
        int u = stk.back();
        stk.pop_back();
        for (int v : adj[u]) {
            if (!vis[v]) { vis[v] = 1; seen++; stk.push_back(v); }
        }
    }
    check(seen == n, tag + ": 调整后图不连通（不是树）");

    auto f = allMaxSub(n, adj);
    int cnt = 0;
    for (int i = 1; i <= n; i++) if (f[i] <= n / 2) cnt++;
    check(cnt == 1, tag + ": 调整后重心数量为 " + std::to_string(cnt) + "，应为 1");
}

// 按 Code04 的 main 逻辑取出两对边
static void runCode04(int n, const std::vector<std::pair<int, int>>& edges,
                      std::pair<int, int>& delEdge, std::pair<int, int>& addEdge, int& m) {
    using C = Code04_LinkCutCentroids;
    loadTree<C>(n, edges);
    C::dfs(1, 0);
    m = C::centerCnt();
    if (m == 1) {
        delEdge = {C::centers[0], C::to[C::head[C::centers[0]]]};
        addEdge = delEdge;
    } else {
        C::find(C::centers[1], C::centers[0]);
        delEdge = {C::leafFather, C::leaf};
        addEdge = {C::centers[0], C::leaf};
    }
}

static void testCode04() {
    // 1) 小数据：随机树，验证调整后重心唯一
    for (int iter = 0; iter < 300; iter++) {
        // n=2 时本题无解：删掉唯一的边再加边只能得到原树，重心依旧两个；
        // 原题数据不含这种退化规模，所以从 n=3 开始测。
        int n = 3 + (int)(rng() % 9u);
        auto edges = randomTree(n);
        std::pair<int, int> de, ae;
        int m = 0;
        runCode04(n, edges, de, ae, m);
        check(m == 1 || m == 2, "Code04: 重心数量异常");
        verifyLinkCut(n, edges, de, ae, "Code04 随机 n=" + std::to_string(n));
    }

    // 2) 特殊形状：星形（1 个重心）、双星（2 个重心）、链（2 个重心）、n=2
    {
        // 星形 n=10
        int n = 10;
        std::vector<std::pair<int, int>> star;
        for (int i = 2; i <= n; i++) star.push_back({1, i});
        std::pair<int, int> de, ae;
        int m = 0;
        runCode04(n, star, de, ae, m);
        check(m == 1, "Code04: 星形应只有 1 个重心");
        verifyLinkCut(n, star, de, ae, "Code04 星形");

        // n=3 的链：1-2-3，重心唯一（2），走"删了再加同一条边"分支
        std::vector<std::pair<int, int>> three = {{1, 2}, {2, 3}};
        runCode04(3, three, de, ae, m);
        check(m == 1, "Code04: 3 点链应只有 1 个重心");
        verifyLinkCut(3, three, de, ae, "Code04 3点链");

        // 完全二叉树形状 n=15：唯一重心 1
        std::vector<std::pair<int, int>> bt;
        for (int i = 2; i <= 15; i++) bt.push_back({i / 2, i});
        runCode04(15, bt, de, ae, m);
        verifyLinkCut(15, bt, de, ae, "Code04 完全二叉树");
    }

    // 3) 最大数据边界
    {
        // 10 万点的随机树（深度约 log 级，递归安全）
        int n = Code04_LinkCutCentroids::MAXN - 1;
        auto edges = randomTree(n);
        std::pair<int, int> de, ae;
        int m = 0;
        runCode04(n, edges, de, ae, m);
        check(m >= 1 && m <= 2, "Code04: 10 万随机树重心数量异常");
        verifyLinkCut(n, edges, de, ae, "Code04 10万随机树");

        // 6 万点链：两个重心（递归深度 6 万，Windows 8MB 栈可承受）
        int cn = 60000;
        std::vector<std::pair<int, int>> chain;
        for (int i = 2; i <= cn; i++) chain.push_back({i - 1, i});
        runCode04(cn, chain, de, ae, m);
        check(m == 2, "Code04: 60000 链应有两个重心");
        verifyLinkCut(cn, chain, de, ae, "Code04 6万链");

        // 10 万点星形：唯一重心 1，走"删了再加同一条边"分支
        int sn = Code04_LinkCutCentroids::MAXN - 1;
        std::vector<std::pair<int, int>> star;
        for (int i = 2; i <= sn; i++) star.push_back({1, i});
        runCode04(sn, star, de, ae, m);
        check(m == 1, "Code04: 10 万星形应只有 1 个重心");
        check(de == ae, "Code04: 单重心分支应删除再加同一条边");
        verifyLinkCut(sn, star, de, ae, "Code04 10万星形");
    }
    printf("  [Code04] brute-force verify + n=100000 boundary ok\n");
}

int main() {
    printf("class120 tests start (checks so far: %d)\n", checks);
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    printf("total checks: %d\n", checks);
    printf("all pass\n");
    return 0;
}