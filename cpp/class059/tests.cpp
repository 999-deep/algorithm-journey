// ============================================================
// 第 059 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe 然后 .\tests.exe
// 内容：7 个 cpp 的暴力对拍 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_CreateGraph.cpp"
#include "Code02_TopoSortDynamicLeetcode.cpp"
#include "Code02_TopoSortDynamicNowcoder.cpp"
#include "Code02_TopoSortStaticNowcoder.cpp"
#include "Code03_TopoSortStaticLuogu.cpp"
#include "Code04_AlienDictionary.cpp"
#include "Code05_StampingTheSequence.cpp"

#include <random>
#include <set>
#include <functional>

static std::mt19937 rng(59);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

[[noreturn]] static void fail(const std::string& msg) {
    std::cout << msg << "\n";
    std::exit(1);
}

// ---------- 通用：独立的 Kahn，判断 1..n 是否有拓扑序 ----------
static bool hasTopo(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::vector<int>> g(n + 1);
    std::vector<int> indeg(n + 1, 0), q;
    for (const auto& e : edges) { g[e.first].push_back(e.second); indeg[e.second]++; }
    for (int i = 1; i <= n; i++) if (indeg[i] == 0) q.push_back(i);
    int cnt = 0;
    for (size_t h = 0; h < q.size(); h++) {
        int u = q[h];
        cnt++;
        for (int v : g[u]) if (--indeg[v] == 0) q.push_back(v);
    }
    return cnt == n;
}

// ---------- 通用：校验一个序列是不是 1..n 的合法拓扑序 ----------
static bool validTopoOrder(int n, const std::vector<std::pair<int, int>>& edges,
                           const std::vector<int>& ord) {
    if ((int)ord.size() != n) return false;
    std::vector<int> pos(n + 1, -1), seen(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int v = ord[i];
        if (v < 1 || v > n || seen[v]) return false;
        seen[v] = 1;
        pos[v] = i;
    }
    for (const auto& e : edges) {
        if (pos[e.first] >= pos[e.second]) return false;
    }
    return true;
}

// ============================================================
// Code01：三种建图方式的一致性
// ============================================================
struct Edge3 { int u, v, w; };

static void checkGraph01(int n, const std::vector<Edge3>& edges, bool directed) {
    using C = Code01_CreateGraph;
    std::vector<std::array<int, 3>> es;
    for (const auto& e : edges) es.push_back({e.u, e.v, e.w});
    C::build(n);
    if (directed) C::directGraph(es); else C::undirectGraph(es);

    // 期望的弧集合（有向 1 条，无向 2 条）
    std::multiset<std::array<int, 3>> want;
    for (const auto& e : edges) {
        if (directed) {
            want.insert({e.u, e.v, e.w});
        } else {
            want.insert({e.u, e.v, e.w});
            want.insert({e.v, e.u, e.w});
        }
    }
    // 邻接表
    std::multiset<std::array<int, 3>> got2;
    if ((int)C::graph2.size() != n + 1) fail("Code01 FAIL graph2 size");
    for (int i = 1; i <= n; i++) {
        for (const auto& pr : C::graph2[i]) got2.insert({i, pr[0], pr[1]});
    }
    if (got2 != want) fail("Code01 FAIL adjacency list");
    // 链式前向星
    std::multiset<std::array<int, 3>> got3;
    int arcs = 0;
    for (int i = 1; i <= n; i++) {
        for (int ei = C::head[i]; ei > 0; ei = C::next[ei]) {
            got3.insert({i, C::to[ei], C::weight[ei]});
            arcs++;
        }
    }
    if (got3 != want) fail("Code01 FAIL forward star");
    if (arcs != (int)want.size()) fail("Code01 FAIL forward star count");
    if (C::cnt != arcs + 1) fail("Code01 FAIL cnt");
    // 邻接矩阵：同一条边重复出现时，矩阵保留最后一条（原 java 的覆盖语义）
    std::vector<std::vector<int>> mat(n + 1, std::vector<int>(n + 1, 0));
    for (const auto& e : edges) {
        if (directed) {
            mat[e.u][e.v] = e.w;
        } else {
            mat[e.u][e.v] = e.w;
            mat[e.v][e.u] = e.w;
        }
    }
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (C::graph1[i][j] != mat[i][j]) fail("Code01 FAIL matrix");
}

static void test01() {
    // 小数据随机：点 1..10，有向最多 20 条弧、无向最多 10 条边（MAXM = 21）
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 10);
        bool directed = (tc % 2 == 0);
        int m = directed ? rnd(0, 20) : rnd(0, 10);
        std::vector<Edge3> edges;
        for (int i = 0; i < m; i++) {
            edges.push_back({rnd(1, n), rnd(1, n), rnd(0, 100)});
        }
        checkGraph01(n, edges, directed);
    }
    // 最大规模：n = 10, 有向 20 条弧（含重边、自环）
    {
        std::vector<Edge3> edges;
        for (int i = 0; i < 20; i++) edges.push_back({rnd(1, 10), rnd(1, 10), rnd(-5, 5)});
        checkGraph01(10, edges, true);
    }
    // 最大规模：n = 10, 无向 10 条边 -> 20 条弧，正好塞满 MAXM
    {
        std::vector<Edge3> edges;
        for (int i = 0; i < 10; i++) edges.push_back({rnd(1, 10), rnd(1, 10), rnd(-5, 5)});
        checkGraph01(10, edges, false);
    }
    // 空图：build 后三种结构都该是干净的
    {
        checkGraph01(10, {}, true);
        using C = Code01_CreateGraph;
        for (int i = 1; i <= 10; i++) {
            if (C::head[i] != 0) fail("Code01 FAIL empty head");
            if (!C::graph2[i].empty()) fail("Code01 FAIL empty list");
        }
        if (C::cnt != 1) fail("Code01 FAIL empty cnt");
    }
    std::cout << "Code01 ok\n";
}

// ============================================================
// Code02 系列：拓扑排序（LeetCode 版 + 牛客动态版 + 牛客静态版）
// ============================================================
static void test02Leetcode() {
    using C = Code02_TopoSortDynamicLeetcode;
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(1, 8);
        int m = rnd(0, 12);
        std::vector<std::pair<int, int>> edges;      // (bi -> ai)，即 bi 是 ai 的前置
        std::vector<std::vector<int>> pre;
        for (int i = 0; i < m; i++) {
            int a = rnd(0, n - 1), b = rnd(0, n - 1);
            if (a == b) continue;                    // 自环必成环，留给下面的专门测试
            pre.push_back({a, b});
            edges.push_back({b, a});
        }
        // 独立判断是否有拓扑序（把 0..n-1 转成 1..n）
        std::vector<std::pair<int, int>> e1;
        for (const auto& e : edges) e1.push_back({e.first + 1, e.second + 1});
        bool feasible = hasTopo(n, e1);
        std::vector<int> got = C::findOrder(n, pre);
        if (!feasible) {
            if (!got.empty()) fail("Code02L FAIL should be empty");
        } else {
            std::vector<int> ord1;
            for (int v : got) ord1.push_back(v + 1);
            if (!validTopoOrder(n, e1, ord1)) fail("Code02L FAIL bad order");
        }
    }
    // 自环：一定无解
    {
        std::vector<std::vector<int>> pre = {{0, 0}};
        if (!C::findOrder(2, pre).empty()) fail("Code02L FAIL self loop");
    }
    // 经典例子：2 门课，先学 1 再学 0
    {
        std::vector<std::vector<int>> pre = {{0, 1}};
        std::vector<int> got = C::findOrder(2, pre);
        if (got.size() != 2 || got[0] != 1 || got[1] != 0) fail("Code02L FAIL example");
    }
    // 大边界：n = 2000 的链 0->1->...->1999，答案必须恰好是 0..n-1
    {
        int n = 2000;
        std::vector<std::vector<int>> pre;
        for (int i = 1; i < n; i++) pre.push_back({i, i - 1});
        std::vector<int> got = C::findOrder(n, pre);
        if ((int)got.size() != n) fail("Code02L FAIL chain size");
        for (int i = 0; i < n; i++) if (got[i] != i) fail("Code02L FAIL chain order");
    }
    // 大边界：n = 2000 的环（0 依赖 1999），必须返回空
    {
        int n = 2000;
        std::vector<std::vector<int>> pre;
        for (int i = 1; i < n; i++) pre.push_back({i, i - 1});
        pre.push_back({0, n - 1});
        if (!C::findOrder(n, pre).empty()) fail("Code02L FAIL cycle");
    }
    std::cout << "Code02L ok\n";
}

static void test02Nowcoder(bool useStatic) {
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 9);
        int m = rnd(0, 14);
        std::vector<std::pair<int, int>> edges;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n);
            if (u == v) continue;
            edges.push_back({u, v});
        }
        bool feasible = hasTopo(n, edges);
        std::vector<int> got;
        bool ok;
        if (useStatic) {
            using C = Code02_TopoSortStaticNowcoder;
            C::n = n;
            C::m = (int)edges.size();
            C::build(n);
            for (const auto& e : edges) { C::addEdge(e.first, e.second); C::indegree[e.second]++; }
            ok = C::topoSort();
            for (int i = 0; i < n; i++) got.push_back(C::ans[i]);
        } else {
            using C = Code02_TopoSortDynamicNowcoder;
            C::n = n;
            C::m = (int)edges.size();
            for (int i = 0; i <= n; i++) C::indegree[i] = 0;
            std::vector<std::vector<int>> g(n + 1);
            for (const auto& e : edges) { g[e.first].push_back(e.second); C::indegree[e.second]++; }
            ok = C::topoSort(g);
            for (int i = 0; i < n; i++) got.push_back(C::ans[i]);
        }
        if (ok != feasible) fail("Code02NC FAIL feasibility");
        if (ok) {
            if (!validTopoOrder(n, edges, got)) fail("Code02NC FAIL bad order");
        }
    }
    // 大边界：n = 200000 的链，答案必须恰好 1..n
    {
        int n = 200000;
        std::vector<int> got;
        bool ok;
        if (useStatic) {
            using C = Code02_TopoSortStaticNowcoder;
            C::n = n;
            C::m = n - 1;
            C::build(n);
            for (int i = 1; i < n; i++) { C::addEdge(i, i + 1); C::indegree[i + 1]++; }
            ok = C::topoSort();
            for (int i = 0; i < n; i++) got.push_back(C::ans[i]);
        } else {
            using C = Code02_TopoSortDynamicNowcoder;
            C::n = n;
            C::m = n - 1;
            for (int i = 0; i <= n; i++) C::indegree[i] = 0;
            std::vector<std::vector<int>> g(n + 1);
            for (int i = 1; i < n; i++) { g[i].push_back(i + 1); C::indegree[i + 1]++; }
            ok = C::topoSort(g);
            for (int i = 0; i < n; i++) got.push_back(C::ans[i]);
        }
        if (!ok) fail("Code02NC FAIL chain feasibility");
        for (int i = 0; i < n; i++) if (got[i] != i + 1) fail("Code02NC FAIL chain order");
    }
    // 大边界：n = 200000 的环，必须判 false
    {
        int n = 200000;
        bool ok;
        if (useStatic) {
            using C = Code02_TopoSortStaticNowcoder;
            C::n = n;
            C::m = n;
            C::build(n);
            for (int i = 1; i < n; i++) { C::addEdge(i, i + 1); C::indegree[i + 1]++; }
            C::addEdge(n, 1);
            C::indegree[1]++;
            ok = C::topoSort();
        } else {
            using C = Code02_TopoSortDynamicNowcoder;
            C::n = n;
            C::m = n;
            for (int i = 0; i <= n; i++) C::indegree[i] = 0;
            std::vector<std::vector<int>> g(n + 1);
            for (int i = 1; i < n; i++) { g[i].push_back(i + 1); C::indegree[i + 1]++; }
            g[n].push_back(1);
            C::indegree[1]++;
            ok = C::topoSort(g);
        }
        if (ok) fail("Code02NC FAIL cycle");
    }
    std::cout << (useStatic ? "Code02NCS ok\n" : "Code02NCD ok\n");
}

// ============================================================
// Code03：字典序最小的拓扑排序（小根堆）
// ============================================================
// 暴力：枚举所有拓扑序，取字典序最小
static std::vector<int> bruteMinTopo(int n, const std::vector<std::pair<int, int>>& edges) {
    std::vector<std::vector<int>> g(n + 1);
    std::vector<int> indeg(n + 1, 0), cur, best;
    for (const auto& e : edges) { g[e.first].push_back(e.second); indeg[e.second]++; }
    std::function<void()> dfs = [&]() {
        if ((int)cur.size() == n) {
            if (best.empty() || cur < best) best = cur;
            return;
        }
        // 前缀已经比当前最优大，就没必要往下搜了
        for (size_t i = 0; !best.empty() && i < cur.size(); i++) {
            if (cur[i] != best[i]) {
                if (cur[i] > best[i]) return;
                break;
            }
        }
        for (int v = 1; v <= n; v++) {
            if (indeg[v] != 0) continue;
            indeg[v] = -1;
            for (int w : g[v]) indeg[w]--;
            cur.push_back(v);
            dfs();
            cur.pop_back();
            for (int w : g[v]) indeg[w]++;
            indeg[v] = 0;
        }
    };
    dfs();
    return best;
}

static std::vector<int> runLuogu(int n, const std::vector<std::pair<int, int>>& edges) {
    using C = Code03_TopoSortStaticLuogu;
    C::n = n;
    C::m = (int)edges.size();
    C::build(n);
    for (const auto& e : edges) { C::addEdge(e.first, e.second); C::indegree[e.second]++; }
    C::topoSort();
    std::vector<int> got;
    for (int i = 0; i < n; i++) got.push_back(C::ans[i]);
    return got;
}

static void test03() {
    // 小根堆本身：随机 push 后 pop 出来必须升序
    {
        using C = Code03_TopoSortStaticLuogu;
        C::build(1);
        std::vector<int> nums;
        for (int i = 0; i < 1000; i++) nums.push_back(rnd(-10000, 10000));
        for (int x : nums) C::push(x);
        std::vector<int> out;
        while (!C::isEmpty()) out.push_back(C::pop());
        std::vector<int> want = nums;
        std::sort(want.begin(), want.end());
        if (out != want) fail("Code03 FAIL heap");
    }
    // 小数据：与「枚举所有拓扑序取最小」对拍
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 6);
        int m = rnd(0, 9);
        std::vector<std::pair<int, int>> edges;
        for (int i = 0; i < m; i++) {
            int u = rnd(1, n), v = rnd(1, n);
            if (u == v) continue;
            edges.push_back({u, v});
        }
        // 只比有拓扑序的图（洛谷题保证有解）
        if (!hasTopo(n, edges)) continue;
        std::vector<int> want = bruteMinTopo(n, edges);
        std::vector<int> got = runLuogu(n, edges);
        if (got != want) fail("Code03 FAIL random");
    }
    // 无约束：字典序最小就是 1..n
    {
        int n = 6;
        std::vector<int> got = runLuogu(n, {});
        for (int i = 0; i < n; i++) if (got[i] != i + 1) fail("Code03 FAIL free");
    }
    // 大边界：n = 100000 的链 1->2->...->n，答案 1..n
    {
        int n = 100000;
        std::vector<std::pair<int, int>> edges;
        for (int i = 1; i < n; i++) edges.push_back({i, i + 1});
        std::vector<int> got = runLuogu(n, edges);
        for (int i = 0; i < n; i++) if (got[i] != i + 1) fail("Code03 FAIL chain");
    }
    // 大边界：n = 100000 的星形 i->1（i = 2..n），答案 2,3,...,n,1
    {
        int n = 100000;
        std::vector<std::pair<int, int>> edges;
        for (int i = 2; i <= n; i++) edges.push_back({i, 1});
        std::vector<int> got = runLuogu(n, edges);
        for (int i = 0; i < n - 1; i++) if (got[i] != i + 2) fail("Code03 FAIL star");
        if (got[n - 1] != 1) fail("Code03 FAIL star tail");
    }
    // 大边界：n = 100000 的倒链 n->n-1->...->1（唯一解 n..1，堆要连续下潜）
    {
        int n = 100000;
        std::vector<std::pair<int, int>> edges;
        for (int i = n; i > 1; i--) edges.push_back({i, i - 1});
        std::vector<int> got = runLuogu(n, edges);
        for (int i = 0; i < n; i++) if (got[i] != n - i) fail("Code03 FAIL revchain");
    }
    std::cout << "Code03 ok\n";
}

// ============================================================
// Code04：火星词典
// ============================================================
// 独立实现：建约束 + 判环（Kahn），返回是否可能存在字母序
static bool alienFeasible(const std::vector<std::string>& words) {
    bool has[26] = {false};
    for (const auto& w : words) for (char c : w) has[c - 'a'] = true;
    std::vector<std::set<int>> g(26);
    for (size_t i = 0; i + 1 < words.size(); i++) {
        const std::string& a = words[i];
        const std::string& b = words[i + 1];
        size_t j = 0, len = std::min(a.size(), b.size());
        for (; j < len; j++) {
            if (a[j] != b[j]) { g[a[j] - 'a'].insert(b[j] - 'a'); break; }
        }
        if (j < a.size() && j == b.size()) return false;   // 长串排在前缀串之前，非法
    }
    int kinds = 0;
    std::vector<int> indeg(26, 0);
    for (int i = 0; i < 26; i++) if (has[i]) kinds++;
    for (int i = 0; i < 26; i++) for (int v : g[i]) indeg[v]++;
    std::vector<int> q;
    for (int i = 0; i < 26; i++) if (has[i] && indeg[i] == 0) q.push_back(i);
    int cnt = 0;
    for (size_t h = 0; h < q.size(); h++) {
        int u = q[h];
        cnt++;
        for (int v : g[u]) if (--indeg[v] == 0) q.push_back(v);
    }
    return cnt == kinds;
}

// 校验返回值：所有出现过的字符各一次，且满足所有约束
static void checkAlienAnswer(const std::vector<std::string>& words, const std::string& ans) {
    bool has[26] = {false};
    for (const auto& w : words) for (char c : w) has[c - 'a'] = true;
    int kinds = 0;
    for (int i = 0; i < 26; i++) if (has[i]) kinds++;
    if ((int)ans.size() != kinds) fail("Code04 FAIL length");
    std::vector<int> pos(26, -1);
    for (int i = 0; i < (int)ans.size(); i++) {
        int c = ans[i] - 'a';
        if (!has[c] || pos[c] != -1) fail("Code04 FAIL char set");
        pos[c] = i;
    }
    for (size_t i = 0; i + 1 < words.size(); i++) {
        const std::string& a = words[i];
        const std::string& b = words[i + 1];
        size_t j = 0, len = std::min(a.size(), b.size());
        for (; j < len; j++) {
            if (a[j] != b[j]) {
                if (pos[a[j] - 'a'] >= pos[b[j] - 'a']) fail("Code04 FAIL constraint");
                break;
            }
        }
    }
}

static void test04() {
    using C = Code04_AlienDictionary;
    // 题面例子：["wrt","wrf","er","ett","rftt"] -> "wertf"
    {
        std::vector<std::string> words = {"wrt", "wrf", "er", "ett", "rftt"};
        std::string ans = C::alienOrder(words);
        if (ans != "wertf") fail("Code04 FAIL example1 got=" + ans);
    }
    // 题面例子：["z","x"] -> "zx"；["z","x","z"] 无解
    {
        std::vector<std::string> w1 = {"z", "x"};
        if (C::alienOrder(w1) != "zx") fail("Code04 FAIL example2");
        std::vector<std::string> w2 = {"z", "x", "z"};
        if (!C::alienOrder(w2).empty()) fail("Code04 FAIL example3");
    }
    // 前缀非法：["abc","ab"]
    {
        std::vector<std::string> w = {"abc", "ab"};
        if (!C::alienOrder(w).empty()) fail("Code04 FAIL prefix");
    }
    // 小数据随机：完全随机的单词表，和独立实现比「有没有解」
    for (int tc = 0; tc < 800; tc++) {
        int k = rnd(1, 4);            // 字母种类数
        int cnt = rnd(1, 6);          // 单词个数
        std::vector<std::string> words;
        for (int i = 0; i < cnt; i++) {
            int len = rnd(1, 3);
            std::string w;
            for (int j = 0; j < len; j++) w.push_back((char)('a' + rnd(0, k - 1)));
            words.push_back(w);
        }
        bool feasible = alienFeasible(words);
        std::string ans = C::alienOrder(words);
        if (ans.empty() != !feasible) fail("Code04 FAIL feasibility");
        if (feasible) checkAlienAnswer(words, ans);
    }
    // 小数据随机：按某个真实字母序排好，保证一定有解
    for (int tc = 0; tc < 800; tc++) {
        int k = rnd(1, 5);
        std::string alpha;
        for (int i = 0; i < k; i++) alpha.push_back((char)('a' + i));
        std::shuffle(alpha.begin(), alpha.end(), rng);
        std::vector<int> rank(26, 0);
        for (int i = 0; i < k; i++) rank[alpha[i] - 'a'] = i;
        int cnt = rnd(1, 6);
        std::vector<std::string> words;
        for (int i = 0; i < cnt; i++) {
            int len = rnd(1, 3);
            std::string w;
            for (int j = 0; j < len; j++) w.push_back((char)('a' + rnd(0, k - 1)));
            words.push_back(w);
        }
        std::sort(words.begin(), words.end(), [&](const std::string& a, const std::string& b) {
            size_t i = 0;
            while (i < a.size() && i < b.size() && a[i] == b[i]) i++;
            if (i == a.size() || i == b.size()) return a.size() < b.size();
            return rank[a[i] - 'a'] < rank[b[i] - 'a'];
        });
        bool feasible = alienFeasible(words);
        std::string ans = C::alienOrder(words);
        if (!feasible) fail("Code04 FAIL sorted list should be feasible");
        if (ans.empty()) fail("Code04 FAIL sorted list no answer");
        checkAlienAnswer(words, ans);
    }
    // 大边界：26 个字母全用上，单词表是 26 个单字母按某个序排好
    {
        std::string alpha = "abcdefghijklmnopqrstuvwxyz";
        std::shuffle(alpha.begin(), alpha.end(), rng);
        std::vector<std::string> words;
        for (char c : alpha) words.push_back(std::string(1, c));
        std::string ans = C::alienOrder(words);
        if (ans != alpha) fail("Code04 FAIL 26 letters got=" + ans);
    }
    // 大边界：100 个长度 20 的串，按 a<b<...<z 排好
    {
        std::vector<std::string> words;
        for (int i = 0; i < 100; i++) {
            std::string w;
            for (int j = 0; j < 20; j++) w.push_back((char)('a' + rnd(0, 25)));
            words.push_back(w);
        }
        std::sort(words.begin(), words.end());
        std::string ans = C::alienOrder(words);
        checkAlienAnswer(words, ans);
    }
    std::cout << "Code04 ok\n";
}

// ============================================================
// Code05：戳印序列
// ============================================================
// 独立的可行性判断：反向把能整段匹配的窗口抹成 '?'
static bool stampFeasible(const std::string& stamp, const std::string& target) {
    int m = (int)stamp.size(), n = (int)target.size();
    std::string cur = target;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i + m <= n; i++) {
            bool ok = true, any = false;
            for (int j = 0; j < m && ok; j++) {
                if (cur[i + j] != '?') {
                    any = true;
                    if (cur[i + j] != stamp[j]) ok = false;
                }
            }
            if (ok && any) {
                for (int j = 0; j < m; j++) cur[i + j] = '?';
                changed = true;
            }
        }
    }
    for (char c : cur) if (c != '?') return false;
    return true;
}

// 正向模拟：把返回的序列按顺序真盖一遍，必须得到 target
static bool simulateStamp(const std::string& stamp, const std::string& target,
                          const std::vector<int>& moves) {
    int m = (int)stamp.size(), n = (int)target.size();
    if ((int)moves.size() > 10 * n) return false;
    std::string cur(n, '?');
    for (int p : moves) {
        if (p < 0 || p + m > n) return false;
        for (int j = 0; j < m; j++) cur[p + j] = stamp[j];
    }
    return cur == target;
}

static void test05() {
    using C = Code05_StampingTheSequence;
    // 题面例子："abc"/"abcbc"：只要正向模拟能盖出 abcbc 就行
    {
        std::vector<int> mv = C::movesToStamp("abc", "abcbc");
        if (mv.empty()) fail("Code05 FAIL example empty");
        if (!simulateStamp("abc", "abcbc", mv)) fail("Code05 FAIL example sim");
    }
    // 小数据随机：小字母表，和独立的反向贪心比可行性
    for (int tc = 0; tc < 3000; tc++) {
        int n = rnd(1, 9);
        int m = rnd(1, n);
        std::string stamp, target;
        for (int i = 0; i < m; i++) stamp.push_back((char)('a' + rnd(0, 1)));
        for (int i = 0; i < n; i++) target.push_back((char)('a' + rnd(0, 1)));
        bool feasible = stampFeasible(stamp, target);
        std::vector<int> mv = C::movesToStamp(stamp, target);
        if (mv.empty()) {
            if (feasible) fail("Code05 FAIL missed " + stamp + "/" + target);
        } else {
            if (!feasible) fail("Code05 FAIL impossible but got moves");
            if (!simulateStamp(stamp, target, mv)) fail("Code05 FAIL sim " + stamp + "/" + target);
        }
    }
    // 小数据随机：先随机盖出 target，保证一定可行
    // 注意：必须保证每个位置都被盖到，否则 target 里会残留 '?'，那是盖不出来的状态
    for (int tc = 0; tc < 1500; tc++) {
        int n = rnd(1, 9);
        int m = rnd(1, n);
        std::string stamp;
        for (int i = 0; i < m; i++) stamp.push_back((char)('a' + rnd(0, 2)));
        std::string target(n, '?');
        // 所有窗口位置打乱顺序后全部盖一遍：必然覆盖整个序列
        std::vector<int> pos(n - m + 1);
        for (int i = 0; i <= n - m; i++) pos[i] = i;
        std::shuffle(pos.begin(), pos.end(), rng);
        for (int p : pos) {
            for (int j = 0; j < m; j++) target[p + j] = stamp[j];
        }
        for (char c : target) if (c == '?') fail("Code05 FAIL generated coverage");
        std::vector<int> mv = C::movesToStamp(stamp, target);
        if (mv.empty()) fail("Code05 FAIL feasible generated");
        if (!simulateStamp(stamp, target, mv)) fail("Code05 FAIL sim generated");
    }
    // 单字符印章：target 全是同一个字符才可行
    {
        std::vector<int> mv = C::movesToStamp("a", std::string(1000, 'a'));
        if ((int)mv.size() != 1000) fail("Code05 FAIL single char count");
        if (!simulateStamp("a", std::string(1000, 'a'), mv)) fail("Code05 FAIL single char sim");
        std::string bad(1000, 'a');
        bad[500] = 'b';
        if (!C::movesToStamp("a", bad).empty()) fail("Code05 FAIL single char bad");
    }
    // m == n：只有完全相等才可行
    {
        std::string s = "abc";
        std::vector<int> mv = C::movesToStamp(s, s);
        if (mv.size() != 1 || mv[0] != 0) fail("Code05 FAIL equal");
        if (!C::movesToStamp("abc", "abd").empty()) fail("Code05 FAIL not equal");
    }
    // 大边界：n = 1000，印章长度 500，target 由两次盖章拼出
    {
        std::string stamp;
        for (int i = 0; i < 500; i++) stamp.push_back((char)('a' + i % 26));
        std::string target(1000, '?');
        for (int j = 0; j < 500; j++) target[j] = stamp[j];
        for (int j = 0; j < 500; j++) target[500 + j] = stamp[j];
        std::vector<int> mv = C::movesToStamp(stamp, target);
        if (mv.empty()) fail("Code05 FAIL big empty");
        if (!simulateStamp(stamp, target, mv)) fail("Code05 FAIL big sim");
        if ((int)mv.size() > 10 * 1000) fail("Code05 FAIL big count");
    }
    // 大边界：n = 1000 全 'a'，印章 "aaaa"（大量等价窗口，堆/队列要顶住）
    {
        std::string stamp(4, 'a'), target(1000, 'a');
        std::vector<int> mv = C::movesToStamp(stamp, target);
        if (!simulateStamp(stamp, target, mv)) fail("Code05 FAIL big all-a");
    }
    std::cout << "Code05 ok\n";
}

int main() {
    test01();
    test02Leetcode();
    test02Nowcoder(false);
    test02Nowcoder(true);
    test03();
    test04();
    test05();
    std::cout << "all pass\n";
    return 0;
}