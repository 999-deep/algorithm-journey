// ============================================================
// 第 208 集【挺难】网络最大流系列算法详解  ·  自测与对拍
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 说明：用 #define NO_MAIN 引入四个 Java 版的 C++ 移植（_1 系列），
//       对拍用的「标准答案」有两个，都独立于被测代码：
//         1) 小图上暴力枚举 s-t 割，最大流 = 最小割；
//         2) vector 邻接表写的参考 Dinic，用来验大图。
// ============================================================
#define NO_MAIN
#include "Code01_EdmondsKarp1.cpp"
#include "Code02_Dinic1.cpp"
#include "Code03_ISAP1.cpp"
#include "Code04_HLPP1.cpp"

#include <random>

// ---------------- 参考实现：vector 版 Dinic（不设 n 上限） ----------------
struct RefDinic {
    struct Edge {
        int to, cap, rev;
    };

    vector<vector<Edge>> g;
    vector<int> level, iter;

    void init(int n) {
        g.assign(n + 1, {});
        level.assign(n + 1, 0);
        iter.assign(n + 1, 0);
    }

    void add(int u, int v, int c) {
        g[u].push_back({v, c, (int) g[v].size()});
        g[v].push_back({u, 0, (int) g[u].size() - 1});
    }

    void bfs(int s) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto &e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
    }

    long long dfs(int u, long long rest, int t) {
        if (u == t) return rest;
        for (int &i = iter[u]; i < (int) g[u].size(); i++) {
            Edge &e = g[u][i];
            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long k = dfs(e.to, min(rest, (long long) e.cap), t);
                if (k > 0) {
                    e.cap -= (int) k;
                    g[e.to][e.rev].cap += (int) k;
                    return k;
                }
            }
        }
        return 0;
    }

    long long maxflow(int s, int t) {
        long long ans = 0;
        while (true) {
            bfs(s);
            if (level[t] < 0) break;
            fill(iter.begin(), iter.end(), 0);
            while (true) {
                long long k = dfs(s, LLONG_MAX / 4, t);
                if (k == 0) break;
                ans += k;
            }
        }
        return ans;
    }
};

// ---------------- 暴力最小割：n <= 6 时当标准答案 ----------------
long long bruteMinCut(int n, const vector<array<int, 3>> &es, int s, int t) {
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (!((mask >> (s - 1)) & 1)) continue;
        if ((mask >> (t - 1)) & 1) continue;
        long long cut = 0;
        for (auto &e : es) {
            int u = e[0] - 1, v = e[1] - 1;
            if (((mask >> u) & 1) && !((mask >> v) & 1)) {
                cut += e[2];
            }
        }
        best = min(best, cut);
    }
    return best;
}

long long refFlow(int n, const vector<array<int, 3>> &es, int s, int t) {
    RefDinic r;
    r.init(n);
    for (auto &e : es) r.add(e[0], e[1], e[2]);
    return r.maxflow(s, t);
}

// ---------------- 四个算法的运行入口（每次先清干净） ----------------
long long runEK(int n, const vector<array<int, 3>> &es, int s, int t) {
    using T = Code01_EdmondsKarp1;
    T::n = n;
    T::m = (int) es.size();
    T::cntg = 1;
    fill(T::head, T::head + n + 1, 0);
    for (auto &e : es) {
        T::addEdge(e[0], e[1], e[2]);
        T::addEdge(e[1], e[0], 0);
    }
    return T::maxflow(s, t);
}

long long runDinic(int n, const vector<array<int, 3>> &es, int s, int t) {
    using T = Code02_Dinic1;
    T::n = n;
    T::m = (int) es.size();
    T::cntg = 1;
    fill(T::head, T::head + n + 1, 0);
    for (auto &e : es) {
        T::addEdge(e[0], e[1], e[2]);
        T::addEdge(e[1], e[0], 0);
    }
    return T::maxflow(s, t);
}

long long runISAP(int n, const vector<array<int, 3>> &es, int s, int t) {
    using T = Code03_ISAP1;
    T::n = n;
    T::m = (int) es.size();
    T::cntg = 1;
    fill(T::head, T::head + n + 1, 0);
    for (auto &e : es) {
        T::addEdge(e[0], e[1], e[2]);
        T::addEdge(e[1], e[0], 0);
    }
    return T::maxflow(s, t);
}

long long runHLPP(int n, const vector<array<int, 3>> &es, int s, int t) {
    using T = Code04_HLPP1;
    T::n = n;
    T::m = (int) es.size();
    T::cntg = 1;
    fill(T::head, T::head + n + 1, 0);
    // HLPP 的 excess / gap 是跨调用累积的，必须手动清
    fill(T::excess, T::excess + n + 1, 0LL);
    fill(T::gap, T::gap + (n << 1) + 2, 0);
    for (auto &e : es) {
        T::addEdge(e[0], e[1], e[2]);
        T::addEdge(e[1], e[0], 0);
    }
    return T::maxflow(s, t);
}

int failures = 0;

void expect(long long got, long long want, const string &what) {
    if (got != want) {
        cout << "FAIL " << what << " got=" << got << " want=" << want << '\n';
        failures++;
    }
}

int main() {
    // 1. 洛谷 P3376 官方样例，答案 50
    {
        vector<array<int, 3>> es = {{4, 2, 30}, {4, 3, 20}, {2, 3, 20}, {2, 1, 30}, {1, 3, 40}};
        expect(runEK(4, es, 4, 3), 50, "sample EK");
        expect(runDinic(4, es, 4, 3), 50, "sample Dinic");
        expect(runISAP(4, es, 4, 3), 50, "sample ISAP");
        expect(runHLPP(4, es, 4, 3), 50, "sample HLPP");
    }
    // 2. 单边 / 无边 / 不连通 / 零容量
    {
        vector<array<int, 3>> one = {{1, 2, 7}};
        expect(runEK(2, one, 1, 2), 7, "single EK");
        expect(runISAP(2, one, 1, 2), 7, "single ISAP");
        vector<array<int, 3>> zero = {{1, 2, 0}};
        expect(runDinic(2, zero, 1, 2), 0, "zero cap");
        expect(runHLPP(2, zero, 1, 2), 0, "zero cap HLPP");
        vector<array<int, 3>> none;
        expect(runHLPP(3, none, 1, 3), 0, "no edge");
    }
    // 3. 300 组随机小图，四种算法 vs 暴力最小割
    {
        mt19937 rng(208);
        for (int tc = 0; tc < 300; tc++) {
            int n = 2 + (int) (rng() % 5);       // 2..6
            int m = (int) (rng() % 13);          // 0..12
            int s = 1 + (int) (rng() % n);
            int t = 1 + (int) (rng() % n);
            while (t == s) t = 1 + (int) (rng() % n);
            vector<array<int, 3>> es;
            for (int i = 0; i < m; i++) {
                int u = 1 + (int) (rng() % n);
                int v = 1 + (int) (rng() % n);   // 允许自环
                int c = (int) (rng() % 9);       // 0..8
                es.push_back({u, v, c});
            }
            long long want = bruteMinCut(n, es, s, t);
            expect(runEK(n, es, s, t), want, "random EK #" + to_string(tc));
            expect(runDinic(n, es, s, t), want, "random Dinic #" + to_string(tc));
            expect(runISAP(n, es, s, t), want, "random ISAP #" + to_string(tc));
            expect(runHLPP(n, es, s, t), want, "random HLPP #" + to_string(tc));
        }
    }
    // 4. 中等规模 n=200 / m=5000，四种算法互拍
    {
        mt19937 rng(1208);
        int n = 200, m = 5000;
        vector<array<int, 3>> es;
        es.reserve(m);
        for (int i = 0; i < m; i++) {
            int u = 1 + (int) (rng() % n);
            int v = 1 + (int) (rng() % n);
            int c = (int) (rng() % 1000000001);
            es.push_back({u, v, c});
        }
        long long want = refFlow(n, es, 1, n);
        expect(runEK(n, es, 1, n), want, "medium EK");
        expect(runDinic(n, es, 1, n), want, "medium Dinic");
        expect(runISAP(n, es, 1, n), want, "medium ISAP");
        expect(runHLPP(n, es, 1, n), want, "medium HLPP");
        cout << "medium n=200 m=5000 -> " << want << '\n';
    }
    // 5. 大图 n=1200：长链（考递归深度 / 标号上限）和随机图，HLPP vs 参考 Dinic
    {
        int n = 1200;
        vector<array<int, 3>> chain;
        for (int i = 1; i < n; i++) chain.push_back({i, i + 1, 1 + (int) (i % 3)});
        long long want = refFlow(n, chain, 1, n);
        expect(runHLPP(n, chain, 1, n), want, "chain HLPP");
        cout << "chain n=1200 -> " << want << '\n';

        mt19937 rng(2081200);
        vector<array<int, 3>> es;
        for (int i = 0; i < 120000; i++) {
            int u = 1 + (int) (rng() % n);
            int v = 1 + (int) (rng() % n);
            int c = (int) (rng() % 1000000001);
            es.push_back({u, v, c});
        }
        want = refFlow(n, es, 1, n);
        expect(runHLPP(n, es, 1, n), want, "big HLPP");
        cout << "big n=1200 m=120000 -> " << want << '\n';
    }

    if (failures == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << failures << " failure(s)\n";
    return 1;
}