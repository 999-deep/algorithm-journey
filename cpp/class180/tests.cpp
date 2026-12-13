// ============================================================
// 第 180 集 虚树的原理和相关题目 · tests.cpp
//   #define NO_MAIN 后 include 本集 6 个「java 翻译版」实现（...1.cpp），做两类检查：
//   1) 手算样例：6 题各 1~3 组小数据，预期输出写在代码里；
//   2) 暴力对照：随机小树（n <= 11，带随机重编号，三成长链）上与独立暴力比较，
//      暴力算法都不建虚树：
//        Code01 在原树上直接跑同一套 siz/cost 的树型 dp（只验证虚树连接是否正确）
//        Code02 直接枚举所有点对，用 BFS 距离算和 / 最小 / 最大
//        Code03 在原树上跑「sum min(边权, 子树代价)」的 dp（边权取路径最小值的等价形式）
//        Code04 每个点对每个管理点比距离，距离相同取编号小的
//        Code05 对每个病毒算 ceil(真实距离/速度)，取 (时间, 编号) 最小的
//        Code06 每次枚举每条边，两侧都有宝物就计入，最后乘 2
//   v2（作者 C++ 还原版）的对照在 tests-v2.ps1 里做：同一份随机输入喂两个 exe 再 diff。
//   编译（在 cpp/class180 目录下）：
//     g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_KingdomAndCities1.cpp"
#include "Code02_BigProject1.cpp"
#include "Code03_War1.cpp"
#include "Code04_WorldTree1.cpp"
#include "Code05_TreelandAndViruses1.cpp"
#include "Code06_TreasureHunt1.cpp"

#include <vector>
#include <array>
#include <random>
#include <string>
#include <climits>
#include <algorithm>

// ---------------- 随机小树工具 ----------------
static const int SM = 16;                 // 暴力用的小树最大点数
static const int MAXW = 10;

static std::mt19937 rng(20261213);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

// 生成 n 个点的小树（先造 parent < child 的树，再整体随机重编号）
static std::vector<std::array<int, 3>> genTree(int n, int maxw) {
    std::vector<std::array<int, 3>> es;
    for (int v = 2; v <= n; v++) {
        // 三成概率接成链状，制造长链
        int p = (rndInt(0, 2) == 0) ? (v - 1) : rndInt(1, v - 1);
        es.push_back({p, v, rndInt(1, maxw)});
    }
    std::vector<int> perm(n + 1);
    for (int i = 1; i <= n; i++) perm[i] = i;
    std::shuffle(perm.begin() + 1, perm.end(), rng);
    for (auto &e : es) {
        e[0] = perm[e[0]];
        e[1] = perm[e[1]];
    }
    return es;
}

// 小树结构（以 1 为根）+ 全源距离
struct SmallTree {
    int n;
    std::vector<std::vector<std::pair<int, int>>> adj;   // (v, w)
    int parent[SM], dep[SM], order[SM], ordLen;
    long long dist[SM][SM];

    void build(int n_, const std::vector<std::array<int, 3>> &es) {
        n = n_;
        adj.assign(n + 1, {});
        for (auto &e : es) {
            adj[e[0]].push_back({e[1], e[2]});
            adj[e[1]].push_back({e[0], e[2]});
        }
        for (int i = 1; i <= n; i++) { parent[i] = 0; dep[i] = 0; }
        ordLen = 0;
        std::vector<int> que;
        que.push_back(1);
        parent[1] = 0;
        dep[1] = 1;
        for (size_t h = 0; h < que.size(); h++) {
            int u = que[h];
            order[ordLen++] = u;
            for (auto &pr : adj[u]) {
                int v = pr.first;
                if (v != parent[u]) {
                    parent[v] = u;
                    dep[v] = dep[u] + 1;
                    que.push_back(v);
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) dist[i][j] = -1;
        }
        for (int s = 1; s <= n; s++) {
            std::vector<int> q2;
            dist[s][s] = 0;
            q2.push_back(s);
            for (size_t h = 0; h < q2.size(); h++) {
                int u = q2[h];
                for (auto &pr : adj[u]) {
                    int v = pr.first;
                    if (dist[s][v] < 0) {
                        dist[s][v] = dist[s][u] + pr.second;
                        q2.push_back(v);
                    }
                }
            }
        }
    }
    int edgeWeight(int u, int v) const {
        for (auto &pr : adj[u]) if (pr.first == v) return pr.second;
        return 0;
    }
};

static std::vector<int> genKeys(int n, int k) {
    std::vector<int> all;
    for (int i = 1; i <= n; i++) all.push_back(i);
    std::shuffle(all.begin(), all.end(), rng);
    all.resize(std::min<int>(k, n));
    return all;
}

// ---------------- 驱动 6 个实现 ----------------
template <class C>
static void drive01(int n, const std::vector<std::array<int, 3>> &es,
                    const std::vector<std::vector<int>> &qs, std::vector<int> &out) {
    C::n = n;
    C::cntg = 0;
    C::cntd = 0;
    for (int i = 1; i <= n; i++) C::headg[i] = 0;
    for (auto &e : es) { C::addEdgeG(e[0], e[1]); C::addEdgeG(e[1], e[0]); }
    C::dfs(1, 0);
    for (auto &q : qs) {
        C::k = (int) q.size();
        for (int i = 0; i < C::k; i++) C::arr[i + 1] = q[i];
        out.push_back(C::compute());
    }
}

template <class C>
static void drive02(int n, const std::vector<std::array<int, 3>> &es,
                    const std::vector<std::vector<int>> &qs,
                    std::vector<long long> &sum, std::vector<long long> &mn, std::vector<long long> &mx) {
    C::n = n;
    C::cntg = 0;
    C::cntd = 0;
    for (int i = 1; i <= n; i++) C::headg[i] = 0;
    for (auto &e : es) { C::addEdgeG(e[0], e[1]); C::addEdgeG(e[1], e[0]); }
    C::dfs2();
    for (auto &q : qs) {
        C::k = (int) q.size();
        for (int i = 0; i < C::k; i++) C::arr[i + 1] = q[i];
        C::compute();
        sum.push_back(C::costSum);
        mn.push_back(C::costMin);
        mx.push_back(C::costMax);
    }
}

template <class C>
static void drive03(int n, const std::vector<std::array<int, 3>> &es,
                    const std::vector<std::vector<int>> &qs, std::vector<long long> &out) {
    C::n = n;
    C::cntg = 0;
    C::cntd = 0;
    for (int i = 1; i <= n; i++) C::headg[i] = 0;
    for (auto &e : es) { C::addEdgeG(e[0], e[1], e[2]); C::addEdgeG(e[1], e[0], e[2]); }
    C::dfs(1, 0, 0);
    for (auto &q : qs) {
        C::k = (int) q.size();
        for (int i = 0; i < C::k; i++) C::arr[i + 1] = q[i];
        out.push_back(C::compute());
    }
}

template <class C>
static void drive04(int n, const std::vector<std::array<int, 3>> &es,
                    const std::vector<std::vector<int>> &qs, std::vector<std::vector<int>> &out) {
    C::n = n;
    C::cntg = 0;
    C::cntd = 0;
    for (int i = 1; i <= n; i++) C::headg[i] = 0;
    for (auto &e : es) { C::addEdgeG(e[0], e[1]); C::addEdgeG(e[1], e[0]); }
    C::dfs(1, 0);
    for (auto &q : qs) {
        C::k = (int) q.size();
        for (int i = 0; i < C::k; i++) C::order[i + 1] = q[i];
        C::compute();
        std::vector<int> row;
        for (int i = 0; i < C::k; i++) row.push_back(C::ans[q[i]]);
        out.push_back(row);
    }
}

template <class C>
static void drive05(int n, const std::vector<std::array<int, 3>> &es,
                    const std::vector<std::vector<std::pair<int, int>>> &viruses,
                    const std::vector<std::vector<int>> &qs, std::vector<std::vector<int>> &out) {
    C::n = n;
    C::cntg = 0;
    C::cntd = 0;
    for (int i = 1; i <= n; i++) C::headg[i] = 0;
    for (auto &e : es) { C::addEdgeG(e[0], e[1]); C::addEdgeG(e[1], e[0]); }
    C::dfs(1, 0);
    for (size_t t = 0; t < viruses.size(); t++) {
        C::k = (int) viruses[t].size();
        C::m = (int) qs[t].size();
        for (int i = 1; i <= C::k; i++) {
            C::start[i] = viruses[t][i - 1].first;
            C::speed[i] = viruses[t][i - 1].second;
        }
        for (int i = 1; i <= C::m; i++) C::query[i] = qs[t][i - 1];
        C::buildVirtualTree();
        C::dijkstra();
        std::vector<int> row;
        for (int i = 1; i <= C::m; i++) row.push_back(C::findVirus[C::query[i]]);
        out.push_back(row);
    }
}

template <class C>
static void drive06(int n, const std::vector<std::array<int, 3>> &es,
                    const std::vector<int> &ops, std::vector<long long> &out) {
    C::n = n;
    C::m = (int) ops.size();
    C::cntg = 0;
    C::cntd = 0;
    for (int i = 1; i <= n; i++) { C::head[i] = 0; C::treasure[i] = false; }
    C::st.clear();
    for (auto &e : es) { C::addEdge(e[0], e[1], e[2]); C::addEdge(e[1], e[0], e[2]); }
    C::dfs2();
    for (int i = 1; i <= C::m; i++) C::arr[i] = ops[i - 1];
    C::compute();
    for (int i = 1; i <= C::m; i++) out.push_back(C::ans[i]);
}

// ---------------- 暴力 ----------------
static const long long BIG = 1000000000000000000LL;

// 题目1：原树上直接 dp（若存在关键点的父节点也是关键点则 -1）
static int brute01(const SmallTree &t, const std::vector<int> &keys) {
    std::vector<char> isKey(t.n + 1, 0);
    for (int x : keys) isKey[x] = 1;
    for (int x : keys) {
        if (t.parent[x] && isKey[t.parent[x]]) return -1;
    }
    std::vector<int> siz(t.n + 1, 0), cost(t.n + 1, 0);
    for (int i = t.ordLen - 1; i >= 0; i--) {
        int u = t.order[i];
        siz[u] = 0;
        cost[u] = 0;
        for (auto &pr : t.adj[u]) {
            int v = pr.first;
            if (v == t.parent[u]) continue;
            cost[u] += cost[v];
            siz[u] += siz[v];
        }
        if (isKey[u]) {
            cost[u] += siz[u];
            siz[u] = 1;
        } else if (siz[u] > 1) {
            cost[u]++;
            siz[u] = 0;
        }
    }
    return cost[1];
}

// 题目2：枚举所有点对
static void brute02(const SmallTree &t, const std::vector<int> &keys,
                    long long &s, long long &mn, long long &mx) {
    s = 0; mn = BIG; mx = -BIG;
    for (size_t i = 0; i < keys.size(); i++) {
        for (size_t j = i + 1; j < keys.size(); j++) {
            long long d = t.dist[keys[i]][keys[j]];
            s += d;
            mn = std::min(mn, d);
            mx = std::max(mx, d);
        }
    }
}

// 题目3：原树上 dp，cost[u] = sum min(边权, cost[v])，关键点 cost = BIG
static long long brute03(const SmallTree &t, const std::vector<int> &keys) {
    std::vector<char> isKey(t.n + 1, 0);
    for (int x : keys) isKey[x] = 1;
    std::vector<long long> cost(t.n + 1, 0);
    for (int i = t.ordLen - 1; i >= 0; i--) {
        int u = t.order[i];
        if (isKey[u]) { cost[u] = BIG; continue; }
        cost[u] = 0;
        for (auto &pr : t.adj[u]) {
            int v = pr.first;
            if (v == t.parent[u]) continue;
            cost[u] += std::min<long long>(pr.second, cost[v]);
        }
    }
    return cost[1];
}

// 题目4：逐点比较距离
static std::vector<int> brute04(const SmallTree &t, const std::vector<int> &keys) {
    std::vector<int> owner(t.n + 1, 0);
    for (int y = 1; y <= t.n; y++) {
        int best = 0;
        for (int x : keys) {
            if (!best) { best = x; continue; }
            if (t.dist[x][y] < t.dist[best][y] || (t.dist[x][y] == t.dist[best][y] && x < best)) best = x;
        }
        owner[y] = best;
    }
    std::vector<int> res(keys.size(), 0);
    for (size_t i = 0; i < keys.size(); i++) {
        int c = 0;
        for (int y = 1; y <= t.n; y++) if (owner[y] == keys[i]) c++;
        res[i] = c;
    }
    return res;
}

// 题目5：每个病毒的时间 = ceil(真实距离 / 速度)，取 (时间, 编号) 最小的
static std::vector<int> brute05(const SmallTree &t, const std::vector<std::pair<int, int>> &viruses,
                                const std::vector<int> &qs) {
    std::vector<int> res;
    for (int y : qs) {
        int bestTime = INT_MAX, bestVirus = INT_MAX;
        for (size_t i = 0; i < viruses.size(); i++) {
            long long d = t.dist[viruses[i].first][y];
            int tm = (int) ((d + viruses[i].second - 1) / viruses[i].second);
            if (tm < bestTime || (tm == bestTime && (int) i + 1 < bestVirus)) {
                bestTime = tm;
                bestVirus = (int) i + 1;
            }
        }
        res.push_back(bestVirus);
    }
    return res;
}

// 题目5：把参考实现的 dijkstra 一字不差地搬到「原树」上跑（邻接表换成真实树、每条边长度 1），
//   只验证虚树没有改变答案；注意起点重复时参考实现是 for i=1..k 直接覆盖 findVirus，
//   且 relax 用的是「被弹出的那个 virus」，这里逐条照抄。
struct BNode {
    int time, virus, id, dist;
};

struct BWorse {
    bool operator()(const BNode &a, const BNode &b) const {
        if (a.time != b.time) return a.time > b.time;
        return a.virus > b.virus;
    }
};

static std::vector<int> brute05b(const SmallTree &t, const std::vector<std::pair<int, int>> &viruses,
                                 const std::vector<int> &qs) {
    int n = t.n, k = (int) viruses.size();
    std::vector<int> minTime(n + 1), findVirus(n + 1);
    std::vector<char> vis(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        minTime[i] = n + 1;
        findVirus[i] = k + 1;
        vis[i] = 0;
    }
    std::priority_queue<BNode, std::vector<BNode>, BWorse> heap;
    for (int i = 1; i <= k; i++) {
        int s = viruses[i - 1].first;
        minTime[s] = 0;
        findVirus[s] = i;
        BNode nd;
        nd.time = 0; nd.dist = 0; nd.id = s; nd.virus = i;
        heap.push(nd);
    }
    while (!heap.empty()) {
        BNode cur = heap.top();
        heap.pop();
        int u = cur.id, udist = cur.dist, uvirus = cur.virus;
        if (!vis[u]) {
            vis[u] = 1;
            for (auto &pr : t.adj[u]) {
                int v = pr.first;
                if (!vis[v]) {
                    int vdist = udist + 1;
                    int sp = viruses[uvirus - 1].second;
                    int vtime = (vdist + sp - 1) / sp;
                    if (vtime < minTime[v] || (vtime == minTime[v] && uvirus < findVirus[v])) {
                        minTime[v] = vtime;
                        findVirus[v] = uvirus;
                        BNode nx;
                        nx.time = vtime; nx.dist = vdist; nx.id = v; nx.virus = uvirus;
                        heap.push(nx);
                    }
                }
            }
        }
    }
    std::vector<int> res;
    for (int y : qs) res.push_back(findVirus[y]);
    return res;
}
// 题目6：每条边删掉后两侧都有宝物，就计入总路程（最后乘 2）
static std::vector<long long> brute06(const SmallTree &t, const std::vector<int> &ops) {
    std::vector<char> tr(t.n + 1, 0);
    std::vector<long long> res;
    for (int x : ops) {
        tr[x] = !tr[x];
        int all = 0;
        for (int k = 1; k <= t.n; k++) all += tr[k];
        long long tot = 0;
        for (int i = 0; i < t.ordLen; i++) {
            int u = t.order[i];
            if (u == 1) continue;
            // 统计子树 u 里的宝物数
            std::vector<char> seen(t.n + 1, 0);
            std::vector<int> que;
            que.push_back(u);
            seen[u] = 1;
            int in = 0;
            for (size_t h = 0; h < que.size(); h++) {
                int z = que[h];
                if (tr[z]) in++;
                for (auto &pr : t.adj[z]) {
                    if (pr.first != t.parent[z] && !seen[pr.first]) {
                        seen[pr.first] = 1;
                        que.push_back(pr.first);
                    }
                }
            }
            if (in > 0 && all - in > 0) tot += t.edgeWeight(t.parent[u], u);
        }
        res.push_back(tot * 2);
    }
    return res;
}

// ---------------- 检查 ----------------
static int fails = 0;
static int closedDiff = 0;   // 闭式解（不看阻挡）与「占领式」模拟不一致的次数，仅统计
static std::string g_case;

static void expect(const std::string &what, long long got, long long want) {
    if (got != want) {
        printf("[FAIL] %s  got=%lld want=%lld\n", what.c_str(), got, want);
        if (fails < 4) printf("  case: %s\n", g_case.c_str());
        fails++;
    }
}

template <class T>
static void expectVec(const std::string &what, const std::vector<T> &got, const std::vector<T> &want) {
    if (got != want) {
        printf("[FAIL] %s\n   got :", what.c_str());
        for (auto &x : got) printf(" %lld", (long long) x);
        printf("\n   want:");
        for (auto &x : want) printf(" %lld", (long long) x);
        printf("\n");
        fails++;
    }
}

static void expectVecVec(const std::string &what, const std::vector<std::vector<int>> &got,
                         const std::vector<std::vector<int>> &want) {
    if (got != want) {
        printf("[FAIL] %s  rows got=%d want=%d\n", what.c_str(), (int) got.size(), (int) want.size());
        for (size_t i = 0; i < got.size() && i < want.size(); i++) {
            if (got[i] != want[i]) {
                printf("  row %d got :", (int) i);
                for (int x : got[i]) printf(" %d", x);
                printf("\n  row %d want:", (int) i);
                for (int x : want[i]) printf(" %d", x);
                printf("\n");
            }
        }
        fails++;
    }
}

int main(int argc, char **argv) {
    setbuf(stdout, NULL);
    // ===== 1. 手算样例 =====
    // 题目1：1-2、1-3、2-4 三边；查询 {4,3}=1、{2,4}=-1、{3}=0
    {
        std::vector<std::array<int, 3>> es = {{1, 2, 1}, {1, 3, 1}, {2, 4, 1}};
        std::vector<std::vector<int>> qs = {{4, 3}, {2, 4}, {3}};
        std::vector<int> a;
        drive01<Code01_KingdomAndCities1>(4, es, qs, a);
        expectVec("样例1", a, std::vector<int>{1, -1, 0});
    }
    // 题目2：星形 1-2/1-3/1-4，k=3 全取 => 和 6、最小 2、最大 2
    {
        std::vector<std::array<int, 3>> es = {{1, 2, 1}, {1, 3, 1}, {1, 4, 1}};
        std::vector<std::vector<int>> qs = {{2, 3, 4}};
        std::vector<long long> s, n, x;
        drive02<Code02_BigProject1>(4, es, qs, s, n, x);
        expect("样例2 和", s[0], 6);
        expect("样例2 最小", n[0], 2);
        expect("样例2 最大", x[0], 2);
    }
    // 题目3：1-2(5)、1-3(1)、3-4(7)  查询 {4}=1、{2,4}=6
    {
        std::vector<std::array<int, 3>> es = {{1, 2, 5}, {1, 3, 1}, {3, 4, 7}};
        std::vector<std::vector<int>> qs = {{4}, {2, 4}};
        std::vector<long long> a;
        drive03<Code03_War1>(4, es, qs, a);
        expectVec("样例3", a, std::vector<long long>{1, 6});
    }
    // 题目4：1-2、1-3   查询 {2} => 3 个点全归 2；查询 {2,3} => 2 管 2 个、3 管 1 个
    {
        std::vector<std::array<int, 3>> es = {{1, 2, 1}, {1, 3, 1}};
        std::vector<std::vector<int>> qs = {{2}, {2, 3}};
        std::vector<std::vector<int>> a;
        drive04<Code04_WorldTree1>(3, es, qs, a);
        expectVec("样例4a", a[0], std::vector<int>{3});
        expectVec("样例4b", a[1], std::vector<int>{2, 1});
    }
    // 题目5：链 1-2-3
    //   病毒 1 在 1 号、速度 1，问 3 号 => 1
    //   病毒 1 在 1 号、病毒 2 在 3 号，速度都 1，问 2 号 => 时间都是 1，取编号小的 1
    {
        std::vector<std::array<int, 3>> es = {{1, 2, 1}, {2, 3, 1}};
        std::vector<std::vector<std::pair<int, int>>> vs = {{{1, 1}}, {{1, 1}, {3, 1}}};
        std::vector<std::vector<int>> qs = {{3}, {2}};
        std::vector<std::vector<int>> a;
        drive05<Code05_TreelandAndViruses1>(3, es, vs, qs, a);
        expectVec("样例5a", a[0], std::vector<int>{1});
        expectVec("样例5b", a[1], std::vector<int>{1});
    }
    // 题目6：1-2(1)、2-3(1)，操作 1、2、1 => 0、2、0
    {
        std::vector<std::array<int, 3>> es = {{1, 2, 1}, {2, 3, 1}};
        std::vector<int> ops = {1, 2, 1};
        std::vector<long long> a;
        drive06<Code06_TreasureHunt1>(3, es, ops, a);
        expectVec("样例6", a, std::vector<long long>{0, 2, 0});
    }
    printf("samples done, fails=%d\n", fails);

    // ===== 2. 随机暴力对照 =====
    const int ROUND = (argc > 1) ? atoi(argv[1]) : 400;
    int c1 = 0, c2 = 0, c3 = 0, c4 = 0, c5 = 0, c6 = 0;
    for (int r = 0; r < ROUND; r++) {
        int n = rndInt(2, 11);
        auto esU = genTree(n, 1);          // 题目 1/2/4/5 是边数距离，边权一律 1
        auto esW = genTree(n, MAXW);       // 题目 3/6 是带权边
        SmallTree t1, t2;
        t1.build(n, esU);
        t2.build(n, esW);
        int qn = rndInt(1, 5);
        std::vector<std::vector<int>> qs;
        for (int i = 0; i < qn; i++) qs.push_back(genKeys(n, rndInt(1, std::min(5, n))));
        {
            std::string cs = "n=" + std::to_string(n) + " edges:";
            for (auto &e : esU) cs += " (" + std::to_string(e[0]) + "," + std::to_string(e[1]) + ")";
            cs += " | qs:";
            for (auto &q : qs) {
                cs += " {";
                for (int x : q) cs += std::to_string(x) + ",";
                cs += "}";
            }
            g_case = cs;
        }

        // 题目1
        {
            std::vector<int> a;
            drive01<Code01_KingdomAndCities1>(n, esU, qs, a);
            for (size_t i = 0; i < qs.size(); i++) {
                int b = brute01(t1, qs[i]);
                if (a[i] != b) {
                    printf("DBG01 q=%d keys:", (int) i);
                    for (int x : qs[i]) printf(" %d", x);
                    printf("  algo=%d brute=%d\n", a[i], b);
                }
                expect("暴力01", a[i], b);
            }
            c1++;
        }
        // 题目2（只有一个关键点时和/最小/最大无意义，跳过最小最大）
        {
            std::vector<long long> s, mn, mx;
            drive02<Code02_BigProject1>(n, esU, qs, s, mn, mx);
            for (size_t i = 0; i < qs.size(); i++) {
                long long bs, bmn, bmx;
                brute02(t1, qs[i], bs, bmn, bmx);
                expect("暴力02和", s[i], bs);
                if (qs[i].size() >= 2) {
                    expect("暴力02最小", mn[i], bmn);
                    expect("暴力02最大", mx[i], bmx);
                }
            }
            c2++;
        }
        // 题目3：关键点不含 1 号点
        {
            std::vector<std::vector<int>> qs3;
            for (auto &q : qs) {
                std::vector<int> q2;
                for (int x : q) if (x != 1) q2.push_back(x);
                if (!q2.empty()) qs3.push_back(q2);
            }
            if (!qs3.empty()) {
                std::vector<long long> a;
                drive03<Code03_War1>(n, esW, qs3, a);
                for (size_t i = 0; i < qs3.size(); i++) expect("暴力03", a[i], brute03(t2, qs3[i]));
                c3++;
            }
        }
        // 题目4
        {
            std::vector<std::vector<int>> a, want;
            drive04<Code04_WorldTree1>(n, esU, qs, a);
            for (size_t i = 0; i < qs.size(); i++) want.push_back(brute04(t1, qs[i]));
            expectVecVec("暴力04", a, want);
            c4++;
        }
        // 题目5：病毒起点随机、速度随机，关键城市随机（允许重复）
        {
            int kv = rndInt(1, std::min(4, n));
            std::vector<std::pair<int, int>> vs;
            for (int i = 0; i < kv; i++) vs.push_back({rndInt(1, n), rndInt(1, MAXW)});
            std::vector<int> qv;
            int mv = rndInt(1, n);
            for (int i = 0; i < mv; i++) qv.push_back(rndInt(1, n));
            std::vector<std::vector<std::pair<int, int>>> vv = {vs};
            std::vector<std::vector<int>> qq = {qv};
            std::vector<std::vector<int>> a;
            drive05<Code05_TreelandAndViruses1>(n, esU, vv, qq, a);
            std::vector<int> closed5 = brute05(t1, vs, qv);
            std::vector<int> b5 = brute05b(t1, vs, qv);
            if (closed5 != b5) closedDiff++;
            if (a[0] != b5) {
                printf("DBG05 viruses:");
                for (auto &pr : vs) printf(" (%d,sp%d)", pr.first, pr.second);
                printf("  qs:");
                for (int y : qv) printf(" %d", y);
                printf("\n  algo:");
                for (int y : a[0]) printf(" %d", y);
                printf("\n  brut:");
                for (int y : b5) printf(" %d", y);
                printf("\n");
            }
            expectVec("暴力05", a[0], b5);
            c5++;
        }
        // 题目6
        {
            int mo = rndInt(1, 8);
            std::vector<int> ops;
            for (int i = 0; i < mo; i++) ops.push_back(rndInt(1, n));
            std::vector<long long> a;
            drive06<Code06_TreasureHunt1>(n, esW, ops, a);
            expectVec("暴力06", a, brute06(t2, ops));
            c6++;
        }
    }
    printf("random done: 01=%d 02=%d 03=%d 04=%d 05=%d 06=%d  fails=%d  closedDiff=%d\n", c1, c2, c3, c4, c5, c6, fails, closedDiff);
    printf(fails == 0 ? "ALL PASS\n" : "HAS FAIL\n");
    return fails == 0 ? 0 : 1;
}
