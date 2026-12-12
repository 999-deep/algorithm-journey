// class164 全量测试：
//   1) 7 题官方样例 × 2 个版本（读 tmp 下的 .in 文件由外部脚本比对，这里只做内置用例）
//   2) 每题 300 组小规模随机对拍：两个版本 vs 暴力
//   3) 边界用例
//   4) 每题一组最大规模数据：两版本互拍 + 计时
// 编译：
//   g++ -std=c++17 -O1 -Wall -Wextra '-Wl,--stack,268435456' -o tests.exe tests.cpp
// 运行：tests.exe（工作目录任意，全部数据在内存里生成）

#define NO_MAIN

#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <functional>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "Code01_KruskalRebuild1.cpp"
#include "Code01_KruskalRebuild2.cpp"
#include "Code02_Training1.cpp"
#include "Code02_Training2.cpp"
#include "Code03_StampRally1.cpp"
#include "Code03_StampRally2.cpp"
#include "Code04_Journey1.cpp"
#include "Code04_Journey2.cpp"
#include "Code05_UntilConnect1.cpp"
#include "Code05_UntilConnect2.cpp"
#include "Code06_GraphQueries1.cpp"
#include "Code06_GraphQueries2.cpp"
#include "Code07_Peaks1.cpp"
#include "Code07_Peaks2.cpp"

namespace t164 {

// 把 cin/cout 换成字符串流，调用某个版本的 solve()
template <class F>
std::string run(F f, const std::string &in) {
    std::istringstream iss(in);
    std::ostringstream oss;
    std::cin.clear();
    std::streambuf *oldIn = std::cin.rdbuf(iss.rdbuf());
    std::streambuf *oldOut = std::cout.rdbuf(oss.rdbuf());
    f();
    std::cout.flush();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    std::cin.clear();
    return oss.str();
}

std::vector<std::string> toks(const std::string &s) {
    std::vector<std::string> res;
    std::string cur;
    for (char c : s) {
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            if (!cur.empty()) {
                res.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) {
        res.push_back(cur);
    }
    return res;
}

struct DSU {
    std::vector<int> p, sz;
    void init(int n) {
        p.assign(n + 1, 0);
        sz.assign(n + 1, 1);
        for (int i = 1; i <= n; i++) p[i] = i;
    }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    int unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return 0;
        if (sz[a] < sz[b]) std::swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return 1;
    }
};

struct Case {
    std::string in;
    std::string exp;
};

const long long INFLL = (long long)4e18;

// ===================== 01 星际导航 =====================
std::string brute01(int n, const std::vector<std::array<long long, 3>> &es,
                    const std::vector<std::pair<int, int>> &qs) {
    std::vector<std::vector<long long>> d(n + 1, std::vector<long long>(n + 1, INFLL));
    for (int i = 1; i <= n; i++) d[i][i] = 0;
    for (auto &e : es) {
        int u = (int)e[0], v = (int)e[1];
        long long w = e[2];
        if (w < d[u][v]) d[u][v] = d[v][u] = w;
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++) {
            if (d[i][k] == INFLL) continue;
            for (int j = 1; j <= n; j++) {
                if (d[k][j] == INFLL) continue;
                long long cand = std::max(d[i][k], d[k][j]);
                if (cand < d[i][j]) d[i][j] = cand;
            }
        }
    std::string out;
    for (auto &q : qs) {
        if (d[q.first][q.second] == INFLL) {
            out += "impossible\n";
        } else {
            out += std::to_string(d[q.first][q.second]) + "\n";
        }
    }
    return out;
}

Case gen01(std::mt19937 &rng, int nmax, int mmax, bool forceConnected) {
    int n = std::uniform_int_distribution<int>(1, nmax)(rng);
    int m = n > 1 ? std::uniform_int_distribution<int>(n - 1, mmax)(rng) : 0;
    std::vector<std::array<long long, 3>> es;
    std::vector<std::pair<int, int>> qs;
    std::string in;
    in += std::to_string(n) + " " + std::to_string(m) + "\n";
    DSU dsu;
    dsu.init(n);
    if (forceConnected) {
        // 先拉一条随机生成树，保证连通
        std::vector<int> perm(n);
        for (int i = 0; i < n; i++) perm[i] = i + 1;
        std::shuffle(perm.begin(), perm.end(), rng);
        for (int i = 1; i < n; i++) {
            int u = perm[i], v = perm[std::uniform_int_distribution<int>(0, i - 1)(rng)];
            long long w = std::uniform_int_distribution<int>(1, 50)(rng);
            es.push_back({u, v, w});
            dsu.unite(u, v);
        }
        while ((int)es.size() < m) {
            int u = std::uniform_int_distribution<int>(1, n)(rng);
            int v = std::uniform_int_distribution<int>(1, n)(rng);
            long long w = std::uniform_int_distribution<int>(1, 50)(rng);
            es.push_back({u, v, w});
        }
    } else {
        for (int i = 0; i < m; i++) {
            int u = std::uniform_int_distribution<int>(1, n)(rng);
            int v = std::uniform_int_distribution<int>(1, n)(rng);
            long long w = std::uniform_int_distribution<int>(1, 50)(rng);
            es.push_back({u, v, w});
        }
    }
    for (auto &e : es) in += std::to_string(e[0]) + " " + std::to_string(e[1]) + " " + std::to_string(e[2]) + "\n";
    int q = std::uniform_int_distribution<int>(1, 8)(rng);
    in += std::to_string(q) + "\n";
    for (int i = 0; i < q; i++) {
        int x = std::uniform_int_distribution<int>(1, n)(rng);
        int y = std::uniform_int_distribution<int>(1, n)(rng);
        qs.push_back({x, y});
        in += std::to_string(x) + " " + std::to_string(y) + "\n";
    }
    return {in, brute01(n, es, qs)};
}

// ===================== 02 军训 =====================
// 操作：1 x 设 limit=x 并应用挂起的改边；2 x 查询 x 所在（边权 >= limit）连通块大小；3 x y 改第 x 条边权为 y
std::string brute02(int n, std::vector<std::array<int, 3>> es, const std::vector<std::array<int, 3>> &ops) {
    std::vector<int> curw(es.size() + 1, 0);
    for (size_t i = 1; i <= es.size(); i++) curw[i] = es[i - 1][2];
    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
    auto build = [&]() {
        for (int i = 1; i <= n; i++) adj[i].clear();
        for (size_t i = 1; i <= es.size(); i++) {
            adj[es[i - 1][0]].push_back({es[i - 1][1], curw[i]});
            adj[es[i - 1][1]].push_back({es[i - 1][0], curw[i]});
        }
    };
    int limit = 0;
    std::string out;
    // 与 Java 一致：操作 3 只是挂起，直到下一次操作 1 才真正生效
    std::vector<int> pendE, pendV;
    for (auto &op : ops) {
        if (op[0] == 1) {
            for (size_t k = 0; k < pendE.size(); k++) {
                curw[pendE[k]] = pendV[k];
            }
            pendE.clear();
            pendV.clear();
            limit = op[1];
        } else if (op[0] == 3) {
            pendE.push_back(op[1]);
            pendV.push_back(op[2]);
        } else {
            build();
            int x = op[1];
            std::vector<char> vis(n + 1, 0);
            std::vector<int> st;
            st.push_back(x);
            vis[x] = 1;
            int cnt = 0;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                cnt++;
                for (auto &pr : adj[u]) {
                    if (!vis[pr.first] && pr.second >= limit) {
                        vis[pr.first] = 1;
                        st.push_back(pr.first);
                    }
                }
            }
            out += std::to_string(cnt) + "\n";
        }
    }
    return out;
}

Case gen02(std::mt19937 &rng, int nmax, int qmax) {
    int n = std::uniform_int_distribution<int>(1, nmax)(rng);
    int m = n > 1 ? std::uniform_int_distribution<int>(n - 1, nmax * 2)(rng) : 1;
    std::vector<std::array<int, 3>> es;
    std::string in = std::to_string(n) + " " + std::to_string(m) + " ";
    // 生成树保证连通 + 随机补边
    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    std::shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i < n && (int)es.size() < m; i++) {
        int v = perm[std::uniform_int_distribution<int>(0, i - 1)(rng)];
        es.push_back({perm[i], v, 0});
    }
    while ((int)es.size() < m) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int v = std::uniform_int_distribution<int>(1, n)(rng);
        es.push_back({u, v, 0});
    }
    // 边权用 (排名 * 1000)，排名是 1..m 的一个随机排列：
    // 这样后面改边权只要留在同一个千位区间里，就能保证「边权排名不发生变化」，
    // 这正是 P9638 题目给的保证，算法（重构树上只改 nodeKey）依赖它
    std::vector<int> vals(m);
    for (int i = 0; i < m; i++) vals[i] = (i + 1) * 1000;
    std::shuffle(vals.begin(), vals.end(), rng);
    for (int i = 0; i < m; i++) es[i][2] = vals[i];
    int maxw = (m + 1) * 1000;
    int q = std::uniform_int_distribution<int>(1, qmax)(rng);
    in += std::to_string(q) + "\n";
    for (auto &e : es) in += std::to_string(e[0]) + " " + std::to_string(e[1]) + " " + std::to_string(e[2]) + "\n";
    std::vector<std::array<int, 3>> ops;
    for (int i = 0; i < q; i++) {
        int r = std::uniform_int_distribution<int>(1, 10)(rng);
        if (r <= 6) {
            int x = std::uniform_int_distribution<int>(1, n)(rng);
            ops.push_back({2, x, 0});
            in += "2 " + std::to_string(x) + "\n";
        } else if (r <= 8) {
            int x = std::uniform_int_distribution<int>(0, maxw)(rng);
            ops.push_back({1, x, 0});
            in += "1 " + std::to_string(x) + "\n";
        } else {
            int x = std::uniform_int_distribution<int>(1, m)(rng);
            int slot = (es[x - 1][2] / 1000) * 1000;
            int delta = std::uniform_int_distribution<int>(1, 999)(rng);
            int y = slot + delta;
            ops.push_back({3, x, y});
            in += "3 " + std::to_string(x) + " " + std::to_string(y) + "\n";
        }
    }
    return {in, brute02(n, es, ops)};
}

// ===================== 03 图论考试 =====================
// 查询 x y z：至少前多少条边使 x（或 y）出发一步内能到达的点数 >= z
std::string brute03(int n, const std::vector<std::pair<int, int>> &es,
                    const std::vector<std::array<int, 3>> &qs) {
    int m = (int)es.size();
    std::string out;
    for (auto &q : qs) {
        int x = q[0], y = q[1], z = q[2];
        int ans = -1;
        for (int lim = 1; lim <= m && ans < 0; lim++) {
            DSU dsu;
            dsu.init(n);
            for (int i = 0; i < lim; i++) dsu.unite(es[i].first, es[i].second);
            int rx = dsu.find(x), ry = dsu.find(y);
            int cnt = (rx == ry) ? dsu.sz[rx] : dsu.sz[rx] + dsu.sz[ry];
            if (cnt >= z) ans = lim;
        }
        out += std::to_string(ans) + "\n";
    }
    return out;
}

Case gen03(std::mt19937 &rng, int nmax) {
    int n = std::uniform_int_distribution<int>(3, nmax)(rng);
    int m = std::uniform_int_distribution<int>(n - 1, nmax * 2)(rng);
    std::vector<std::pair<int, int>> es;
    std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    std::shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i < n; i++) es.push_back({perm[i], perm[std::uniform_int_distribution<int>(0, i - 1)(rng)]});
    while ((int)es.size() < m) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int v = std::uniform_int_distribution<int>(1, n)(rng);
        es.push_back({u, v});
    }
    std::shuffle(es.begin(), es.end(), rng);
    for (auto &e : es) in += std::to_string(e.first) + " " + std::to_string(e.second) + "\n";
    int q = std::uniform_int_distribution<int>(1, 8)(rng);
    in += std::to_string(q) + "\n";
    std::vector<std::array<int, 3>> qs;
    for (int i = 0; i < q; i++) {
        int x = std::uniform_int_distribution<int>(1, n)(rng);
        int y = std::uniform_int_distribution<int>(1, n)(rng);
        int z = std::uniform_int_distribution<int>(3, n)(rng);
        qs.push_back({x, y, z});
        in += std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(z) + "\n";
    }
    return {in, brute03(n, es, qs)};
}

// ===================== 04 归程 =====================
std::string brute04(int n, const std::vector<std::array<int, 4>> &es, int k, int s,
                    const std::vector<std::pair<int, int>> &rawq) {
    std::vector<long long> dist(n + 1, INFLL);
    // 小规模直接用 Bellman-Ford
    dist[1] = 0;
    for (int it = 0; it < n; it++)
        for (auto &e : es) {
            int u = e[0], v = e[1], l = e[2];
            if (dist[u] + l < dist[v]) dist[v] = dist[u] + l;
            if (dist[v] + l < dist[u]) dist[u] = dist[v] + l;
        }
    std::string out;
    long long lastAns = 0;
    for (auto &pq : rawq) {
        int x = (int)((pq.first + (long long)k * lastAns - 1) % n + 1);
        int y = (int)((pq.second + (long long)k * lastAns) % (s + 1));
        std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
        for (auto &e : es) {
            if (e[3] > y) {
                adj[e[0]].push_back({e[1], e[2]});
                adj[e[1]].push_back({e[0], e[2]});
            }
        }
        std::vector<char> vis(n + 1, 0);
        std::vector<int> st{x};
        vis[x] = 1;
        long long best = dist[x];
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (dist[u] < best) best = dist[u];
            for (auto &pr : adj[u]) {
                if (!vis[pr.first]) {
                    vis[pr.first] = 1;
                    st.push_back(pr.first);
                }
            }
        }
        lastAns = best;
        out += std::to_string(best) + "\n";
    }
    return out;
}

Case gen04(std::mt19937 &rng, int nmax) {
    int n = std::uniform_int_distribution<int>(1, nmax)(rng);
    int m = n > 1 ? std::uniform_int_distribution<int>(n - 1, nmax * 2)(rng) : 0;
    std::string in = "1\n";
    in += std::to_string(n) + " " + std::to_string(m) + "\n";
    std::vector<std::array<int, 4>> es;
    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    std::shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i < n; i++) {
        int v = perm[std::uniform_int_distribution<int>(0, i - 1)(rng)];
        es.push_back({perm[i], v, std::uniform_int_distribution<int>(1, 20)(rng),
                      std::uniform_int_distribution<int>(1, 10)(rng)});
    }
    while ((int)es.size() < m) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int v = std::uniform_int_distribution<int>(1, n)(rng);
        es.push_back({u, v, std::uniform_int_distribution<int>(1, 20)(rng),
                      std::uniform_int_distribution<int>(1, 10)(rng)});
    }
    for (auto &e : es)
        in += std::to_string(e[0]) + " " + std::to_string(e[1]) + " " + std::to_string(e[2]) + " " +
              std::to_string(e[3]) + "\n";
    int q = std::uniform_int_distribution<int>(1, 8)(rng);
    int k = std::uniform_int_distribution<int>(0, 1)(rng);
    int s = std::uniform_int_distribution<int>(0, 10)(rng);
    in += std::to_string(q) + " " + std::to_string(k) + " " + std::to_string(s) + "\n";
    std::vector<std::pair<int, int>> rawq;
    for (int i = 0; i < q; i++) {
        int x = std::uniform_int_distribution<int>(1, n)(rng);
        int y = std::uniform_int_distribution<int>(0, s)(rng);
        rawq.push_back({x, y});
        in += std::to_string(x) + " " + std::to_string(y) + "\n";
    }
    return {in, brute04(n, es, k, s, rawq)};
}

// ===================== 05 连接 =====================
std::string brute05(int n, const std::vector<std::pair<int, int>> &es,
                    const std::vector<std::pair<int, int>> &qs) {
    int m = (int)es.size();
    std::string out;
    for (auto &q : qs) {
        int l = q.first, r = q.second;
        if (l == r) {
            out += "0\n";
            continue;
        }
        int ans = -1;
        for (int lim = 1; lim <= m && ans < 0; lim++) {
            DSU dsu;
            dsu.init(n);
            for (int i = 0; i < lim; i++) dsu.unite(es[i].first, es[i].second);
            int root = dsu.find(l);
            bool ok = true;
            for (int v = l + 1; v <= r && ok; v++)
                if (dsu.find(v) != root) ok = false;
            if (ok) ans = lim;
        }
        out += std::to_string(ans) + "\n";
    }
    return out;
}

Case gen05(std::mt19937 &rng, int nmax) {
    int n = std::uniform_int_distribution<int>(1, nmax)(rng);
    int m = n > 1 ? std::uniform_int_distribution<int>(n - 1, nmax * 2)(rng) : 0;
    std::string in = "1\n";
    std::vector<std::pair<int, int>> es;
    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    std::shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i < n; i++) es.push_back({perm[i], perm[std::uniform_int_distribution<int>(0, i - 1)(rng)]});
    while ((int)es.size() < m) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int v = std::uniform_int_distribution<int>(1, n)(rng);
        es.push_back({u, v});
    }
    std::shuffle(es.begin(), es.end(), rng);
    int q = std::uniform_int_distribution<int>(1, 8)(rng);
    in += std::to_string(n) + " " + std::to_string(m) + " " + std::to_string(q) + "\n";
    for (auto &e : es) in += std::to_string(e.first) + " " + std::to_string(e.second) + "\n";
    std::vector<std::pair<int, int>> qs;
    for (int i = 0; i < q; i++) {
        int l = std::uniform_int_distribution<int>(1, n)(rng);
        int r = std::uniform_int_distribution<int>(1, n)(rng);
        if (l > r) std::swap(l, r);
        qs.push_back({l, r});
        in += std::to_string(l) + " " + std::to_string(r) + "\n";
    }
    return {in, brute05(n, es, qs)};
}

// ===================== 06 删边与查询 =====================
std::string brute06(int n, std::vector<int> val, const std::vector<std::pair<int, int>> &es,
                    const std::vector<std::array<int, 3>> &ops) {
    std::vector<char> alive(es.size() + 1, 1);
    std::string out;
    for (auto &op : ops) {
        if (op[0] == 2) {
            alive[op[1]] = 0;
            continue;
        }
        int x = op[1];
        std::vector<char> vis(n + 1, 0);
        std::vector<int> st{x};
        vis[x] = 1;
        int best = -1, bestv = -1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            if (val[u] > bestv) {
                bestv = val[u];
                best = u;
            }
            for (size_t i = 1; i <= es.size(); i++) {
                if (!alive[i]) continue;
                int a = es[i - 1].first, b = es[i - 1].second;
                int nx = (a == u) ? b : ((b == u) ? a : 0);
                if (nx && !vis[nx]) {
                    vis[nx] = 1;
                    st.push_back(nx);
                }
            }
        }
        out += std::to_string(bestv) + "\n";
        val[best] = 0;
    }
    return out;
}

Case gen06(std::mt19937 &rng, int nmax) {
    int n = std::uniform_int_distribution<int>(1, nmax)(rng);
    int m = std::uniform_int_distribution<int>(0, nmax * 2)(rng);
    std::string in = std::to_string(n) + " " + std::to_string(m) + " ";
    std::vector<int> val(n + 1);
    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    std::shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i <= n; i++) val[i] = perm[i - 1];
    std::vector<std::pair<int, int>> es;
    for (int i = 0; i < m; i++) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int v = std::uniform_int_distribution<int>(1, n)(rng);
        es.push_back({u, v});
    }
    int q = std::uniform_int_distribution<int>(1, 10)(rng);
    in += std::to_string(q) + "\n";
    for (int i = 1; i <= n; i++) in += std::to_string(val[i]) + (i == n ? "\n" : " ");
    for (auto &e : es) in += std::to_string(e.first) + " " + std::to_string(e.second) + "\n";
    std::vector<std::array<int, 3>> ops;
    std::vector<int> alive;
    for (int i = 1; i <= m; i++) alive.push_back(i);
    for (int i = 0; i < q; i++) {
        bool canDel = !alive.empty();
        bool del = canDel && std::uniform_int_distribution<int>(1, 10)(rng) <= 3;
        if (del) {
            int idx = std::uniform_int_distribution<int>(0, (int)alive.size() - 1)(rng);
            int e = alive[idx];
            alive[idx] = alive.back();
            alive.pop_back();
            ops.push_back({2, e, 0});
            in += "2 " + std::to_string(e) + "\n";
        } else {
            int x = std::uniform_int_distribution<int>(1, n)(rng);
            ops.push_back({1, x, 0});
            in += "1 " + std::to_string(x) + "\n";
        }
    }
    return {in, brute06(n, val, es, ops)};
}

// ===================== 07 山峰 =====================
std::string brute07(int n, const std::vector<int> &val, const std::vector<std::array<int, 3>> &es,
                    const std::vector<std::array<int, 3>> &rawq) {
    std::string out;
    long long lastAns = 0;
    for (auto &rq : rawq) {
        int u = (int)((rq[0] ^ lastAns) % n + 1);
        long long x = rq[1] ^ lastAns;
        int k = (int)((rq[2] ^ lastAns) % n + 1);
        std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
        (void)adj;
        std::vector<char> vis(n + 1, 0);
        std::vector<int> st{u};
        vis[u] = 1;
        std::vector<int> got;
        while (!st.empty()) {
            int a = st.back();
            st.pop_back();
            got.push_back(val[a]);
            for (auto &e : es) {
                if (e[2] > x) continue;
                int b = 0;
                if (e[0] == a) b = e[1];
                else if (e[1] == a) b = e[0];
                if (b && !vis[b]) {
                    vis[b] = 1;
                    st.push_back(b);
                }
            }
        }
        // 与 Java 一致：查不到时 kthMax 返回 0，lastAns 记 0（不是 -1），只把 -1 打给用户
        int ans = 0;
        if ((int)got.size() >= k) {
            std::sort(got.rbegin(), got.rend());
            ans = got[k - 1];
        }
        lastAns = ans;
        out += std::to_string(ans == 0 ? -1 : ans) + "\n";
    }
    return out;
}

Case gen07(std::mt19937 &rng, int nmax) {
    int n = std::uniform_int_distribution<int>(1, nmax)(rng);
    int m = std::uniform_int_distribution<int>(0, nmax * 2)(rng);
    std::string in = std::to_string(n) + " " + std::to_string(m) + " ";
    std::vector<int> val(n + 1);
    for (int i = 1; i <= n; i++) val[i] = std::uniform_int_distribution<int>(1, 30)(rng);
    std::vector<std::array<int, 3>> es;
    for (int i = 0; i < m; i++) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int v = std::uniform_int_distribution<int>(1, n)(rng);
        int w = std::uniform_int_distribution<int>(1, 20)(rng);
        es.push_back({u, v, w});
    }
    int q = std::uniform_int_distribution<int>(1, 8)(rng);
    in += std::to_string(q) + "\n";
    for (int i = 1; i <= n; i++) in += std::to_string(val[i]) + (i == n ? "\n" : " ");
    for (auto &e : es)
        in += std::to_string(e[0]) + " " + std::to_string(e[1]) + " " + std::to_string(e[2]) + "\n";
    std::vector<std::array<int, 3>> rawq;
    for (int i = 0; i < q; i++) {
        int u = std::uniform_int_distribution<int>(1, n)(rng);
        int x = std::uniform_int_distribution<int>(0, 25)(rng);
        int k = std::uniform_int_distribution<int>(1, n)(rng);
        rawq.push_back({u, x, k});
        in += std::to_string(u) + " " + std::to_string(x) + " " + std::to_string(k) + "\n";
    }
    return {in, brute07(n, val, es, rawq)};
}

// ===================== 大样例生成 =====================
std::string genBig01() {
    std::mt19937 rng(2026);
    int n = 100000, m = 300000, q = 100000;
    std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 2; i <= n; i++) in += std::to_string(i) + " " + std::to_string(std::uniform_int_distribution<int>(1, i - 1)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + "\n";
    for (int i = n; i <= m; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + "\n";
    in += std::to_string(q) + "\n";
    for (int i = 0; i < q; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
    return in;
}

std::string genBig02() {
    std::mt19937 rng(2027);
    int n = 400000, m = 400000, q = 400000;
    std::string in = std::to_string(n) + " " + std::to_string(m) + " ";
    std::vector<std::array<int, 3>> es;
    for (int i = 2; i <= n; i++) es.push_back({i, std::uniform_int_distribution<int>(1, i - 1)(rng), 0});
    while ((int)es.size() < m) es.push_back({std::uniform_int_distribution<int>(1, n)(rng), std::uniform_int_distribution<int>(1, n)(rng), 0});
    std::vector<int> vals(m);
    for (int i = 0; i < m; i++) vals[i] = (i + 1) * 1000;
    std::shuffle(vals.begin(), vals.end(), rng);
    for (int i = 0; i < m; i++) es[i][2] = vals[i];
    in += std::to_string(q) + "\n";
    for (auto &e : es) in += std::to_string(e[0]) + " " + std::to_string(e[1]) + " " + std::to_string(e[2]) + "\n";
    for (int i = 0; i < q; i++) {
        int r = std::uniform_int_distribution<int>(1, 10)(rng);
        if (r <= 7) in += "2 " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
        else if (r <= 9) in += "1 " + std::to_string(std::uniform_int_distribution<int>(0, 100000000)(rng)) + "\n";
        else in += "3 " + std::to_string(std::uniform_int_distribution<int>(1, m)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(0, 100000000)(rng)) + "\n";
    }
    return in;
}

std::string genBig03() {
    std::mt19937 rng(2028);
    int n = 100000, m = 150000, q = 100000;
    std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 2; i <= n; i++) in += std::to_string(i) + " " + std::to_string(std::uniform_int_distribution<int>(1, i - 1)(rng)) + "\n";
    for (int i = n; i <= m; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
    in += std::to_string(q) + "\n";
    for (int i = 0; i < q; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(3, n)(rng)) + "\n";
    return in;
}

std::string genBig04() {
    std::mt19937 rng(2029);
    int n = 200000, m = 400000, q = 400000;
    std::string in = "1\n" + std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 2; i <= n; i++) in += std::to_string(i) + " " + std::to_string(std::uniform_int_distribution<int>(1, i - 1)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 10000)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + "\n";
    for (int i = n; i <= m; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 10000)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + "\n";
    in += std::to_string(q) + " 1 1000000000\n";
    for (int i = 0; i < q; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(0, 1000000000)(rng)) + "\n";
    return in;
}

std::string genBig05() {
    std::mt19937 rng(2030);
    int n = 100000, m = 200000, q = 200000;
    std::string in = "1\n" + std::to_string(n) + " " + std::to_string(m) + " " + std::to_string(q) + "\n";
    for (int i = 2; i <= n; i++) in += std::to_string(i) + " " + std::to_string(std::uniform_int_distribution<int>(1, i - 1)(rng)) + "\n";
    for (int i = n; i <= m; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
    for (int i = 0; i < q; i++) {
        int l = std::uniform_int_distribution<int>(1, n)(rng), r = std::uniform_int_distribution<int>(1, n)(rng);
        if (l > r) std::swap(l, r);
        in += std::to_string(l) + " " + std::to_string(r) + "\n";
    }
    return in;
}

std::string genBig06() {
    std::mt19937 rng(2031);
    int n = 200000, m = 300000, q = 500000;
    std::string in = std::to_string(n) + " " + std::to_string(m) + " " + std::to_string(q) + "\n";
    std::vector<int> perm(n);
    for (int i = 0; i < n; i++) perm[i] = i + 1;
    std::shuffle(perm.begin(), perm.end(), rng);
    for (int i = 1; i <= n; i++) in += std::to_string(perm[i - 1]) + (i == n ? "\n" : " ");
    for (int i = 2; i <= n; i++) in += std::to_string(i) + " " + std::to_string(std::uniform_int_distribution<int>(1, i - 1)(rng)) + "\n";
    for (int i = n; i <= m; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
    std::vector<int> alive;
    for (int i = 1; i <= m; i++) alive.push_back(i);
    std::shuffle(alive.begin(), alive.end(), rng);
    int ptr = 0;
    for (int i = 0; i < q; i++) {
        bool canDel = ptr < (int)alive.size();
        if (canDel && std::uniform_int_distribution<int>(1, 10)(rng) <= 3) {
            in += "2 " + std::to_string(alive[ptr++]) + "\n";
        } else {
            in += "1 " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
        }
    }
    return in;
}

std::string genBig07() {
    std::mt19937 rng(2032);
    int n = 100000, m = 400000, q = 400000;
    std::string in = std::to_string(n) + " " + std::to_string(m) + " " + std::to_string(q) + "\n";
    for (int i = 1; i <= n; i++) in += std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + (i == n ? "\n" : " ");
    for (int i = 2; i <= n; i++) in += std::to_string(i) + " " + std::to_string(std::uniform_int_distribution<int>(1, i - 1)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + "\n";
    for (int i = n; i <= m; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, 1000000000)(rng)) + "\n";
    for (int i = 0; i < q; i++) in += std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(0, 1000000000)(rng)) + " " + std::to_string(std::uniform_int_distribution<int>(1, n)(rng)) + "\n";
    return in;
}

int failCnt = 0;

void report(const char *tag, bool ok, const std::string &detail) {
    if (!ok) {
        failCnt++;
        std::printf("[FAIL] %s\n%s\n", tag, detail.c_str());
    }
}

template <class F1, class F2>
void check(const char *tag, F1 f1, F2 f2, const Case &c) {
    std::string o1 = run(f1, c.in);
    std::string o2 = run(f2, c.in);
    std::vector<std::string> t1 = toks(o1), t2 = toks(o2), te = toks(c.exp);
    if (t1 != te) {
        report(tag, false, "v1 mismatch\nin:\n" + c.in + "\nexp:\n" + c.exp + "\ngot:\n" + o1);
        return;
    }
    if (t2 != te) {
        report(tag, false, "v2 mismatch\nin:\n" + c.in + "\nexp:\n" + c.exp + "\ngot:\n" + o2);
        return;
    }
}

template <class F1, class F2>
void checkBig(const char *tag, F1 f1, F2 f2, const std::string &in) {
    auto t0 = std::chrono::steady_clock::now();
    std::string o1 = run(f1, in);
    auto t1 = std::chrono::steady_clock::now();
    std::string o2 = run(f2, in);
    auto t2 = std::chrono::steady_clock::now();
    double d1 = std::chrono::duration<double>(t1 - t0).count();
    double d2 = std::chrono::duration<double>(t2 - t1).count();
    bool ok = toks(o1) == toks(o2);
    std::printf("[BIG ] %-22s v1 %.2fs  v2 %.2fs  %s (%zu tokens)\n", tag, d1, d2, ok ? "same" : "DIFF", toks(o1).size());
    if (!ok) failCnt++;
}

}  // namespace t164

int main() {
    using namespace t164;
    std::ios::sync_with_stdio(false);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::mt19937 rng(20241212);

    std::printf("== 官方样例（内置） ==\n");
    {
        std::string in =
            "4 5\n1 2 5\n1 3 2\n2 3 11\n2 4 6\n3 4 4\n3\n2 3\n1 4\n1 2\n";
        std::string exp = "5\n4\n5\n";
        Case c{in, exp};
        check("sample01", c164_01a::solve, c164_01b::solve, c);
        std::printf("sample01 p2245 : %s\n", toks(run(c164_01a::solve, in)) == toks(exp) ? "PASS" : "FAIL");
    }
    {
        std::string in = "1\n4 3\n1 2 50 1\n2 3 100 2\n3 4 50 1\n5 0 2\n3 0\n2 1\n4 1\n3 1\n3 2\n";
        std::string exp = "0\n50\n200\n50\n150\n";
        std::printf("sample04 p4768#1: %s\n", toks(run(c164_04a::solve, in)) == toks(exp) ? "PASS" : "FAIL");
        if (toks(run(c164_04a::solve, in)) != toks(exp) || toks(run(c164_04b::solve, in)) != toks(exp)) failCnt++;
    }
    {
        // 自造小用例：3 点 4 边，1 组数据，Q K S = 3 1 30（K=1 强制在线解码）
        std::string in = "1\n3 4\n1 2 5 10\n2 3 5 20\n1 3 5 30\n2 2 4 25\n3 1 30\n1 0\n2 21\n3 25\n";
        std::printf("custom04-1     : %s\n", toks(run(c164_04a::solve, in)) == toks(run(c164_04b::solve, in)) ? "PASS(v1==v2)" : "FAIL");
        if (toks(run(c164_04a::solve, in)) != toks(run(c164_04b::solve, in))) failCnt++;
    }
    {
        std::string in = "3\n2 1 2\n1 2\n1 1\n1 2\n5 5 5\n1 2\n1 3\n2 4\n3 4\n3 5\n1 4\n3 4\n2 2\n2 5\n3 5\n3 2 1\n1 3\n2 3\n1 3\n";
        std::string exp = "0 1\n3 3 0 5 5\n2";
        std::printf("sample05 cf1706e: %s\n", toks(run(c164_05a::solve, in)) == toks(exp) ? "PASS" : "FAIL");
        if (toks(run(c164_05a::solve, in)) != toks(exp) || toks(run(c164_05b::solve, in)) != toks(exp)) failCnt++;
    }
    {
        std::string in = "5 4 6\n1 2 3 4 5\n1 2\n2 3\n3 4\n4 5\n1 1\n2 2\n1 1\n2 1\n1 3\n2 3\n";
        // 自造：5 个点权值为自身编号，路径 1-2-3-4-5
        std::printf("custom06-1     : %s\n", toks(run(c164_06a::solve, in)) == toks(run(c164_06b::solve, in)) ? "PASS(v1==v2)" : "FAIL");
        if (toks(run(c164_06a::solve, in)) != toks(run(c164_06b::solve, in))) failCnt++;
    }
    {
        std::string in = "4 4 4\n1 2 3 4\n1 2 3\n2 3 5\n3 4 1\n1 4 4\n1 2 1\n2 0 1\n3 3 2\n4 10 1\n";
        // 自造：4 点 4 边，4 次询问（含异或解码，首个 lastAns=0）
        std::printf("custom07-1     : %s\n", toks(run(c164_07a::solve, in)) == toks(run(c164_07b::solve, in)) ? "PASS(v1==v2)" : "FAIL");
        if (toks(run(c164_07a::solve, in)) != toks(run(c164_07b::solve, in))) failCnt++;
    }

    std::printf("\n== 正式样例逐题（v1/v2 与暴力一致） ==\n");
    {
        // 01 样例
        std::vector<std::array<long long, 3>> es = {{1, 2, 5}, {1, 3, 2}, {2, 3, 11}, {2, 4, 6}, {3, 4, 4}};
        std::vector<std::pair<int, int>> qs = {{2, 3}, {1, 4}, {1, 2}};
        Case c{"4 5\n1 2 5\n1 3 2\n2 3 11\n2 4 6\n3 4 4\n3\n2 3\n1 4\n1 2\n", brute01(4, es, qs)};
        check("01-sample", c164_01a::solve, c164_01b::solve, c);
        std::printf("01-sample: %s\n", toks(run(c164_01a::solve, c.in)) == toks(c.exp) ? "PASS" : "FAIL");
    }
    {
        // 02 样例1、2
        std::string in1 = "4 3 3\n1 2 2\n2 3 3\n1 3 1\n1 0\n2 1\n2 2\n";
        std::string in2 = "6 5 6\n1 2 6\n2 3 4\n2 4 9\n3 5 7\n4 5 2\n1 8\n2 1\n2 2\n1 5\n2 3\n2 4\n";
        auto b = [](std::string s) {
            std::istringstream iss(s);
            int n, m, q;
            iss >> n >> m >> q;
            std::vector<std::array<int, 3>> es;
            for (int i = 1; i <= m; i++) {
                int u, v, w;
                iss >> u >> v >> w;
                es.push_back({u, v, w});
            }
            std::vector<std::array<int, 3>> ops;
            for (int i = 0; i < q; i++) {
                int op;
                iss >> op;
                if (op == 1) {
                    int x;
                    iss >> x;
                    ops.push_back({1, x, 0});
                } else if (op == 2) {
                    int x;
                    iss >> x;
                    ops.push_back({2, x, 0});
                } else {
                    int x, y;
                    iss >> x >> y;
                    ops.push_back({3, x, y});
                }
            }
            return brute02(n, es, ops);
        };
        Case c1{in1, b(in1)}, c2{in2, b(in2)};
        check("02-sample1", c164_02a::solve, c164_02b::solve, c1);
        check("02-sample2", c164_02a::solve, c164_02b::solve, c2);
        std::printf("02-sample: %s\n", toks(c1.exp) == toks(run(c164_02a::solve, in1)) ? "PASS" : "FAIL");
    }
    {
        // 03 样例
        std::string in = "5 6\n2 3\n1 4\n1 3\n2 4\n1 2\n3 4\n4\n1 4 4\n2 3 3\n2 2 2\n2 3 2\n";
        std::vector<std::pair<int, int>> es = {{2, 3}, {1, 4}, {1, 3}, {2, 4}, {1, 2}, {3, 4}};
        std::vector<std::array<int, 3>> qs = {{1, 4, 4}, {2, 3, 3}, {2, 2, 2}, {2, 3, 2}};
        Case c{in, brute03(5, es, qs)};
        check("03-sample", c164_03a::solve, c164_03b::solve, c);
        std::printf("03-sample: %s\n", toks(c.exp) == toks(run(c164_03a::solve, in)) ? "PASS" : "FAIL");
    }
    {
        // 06 样例
        std::string in = "3 2 5\n1 2 3\n1 2\n2 3\n1 1\n2 1\n1 1\n2 2\n1 1\n";
        std::vector<int> val = {0, 1, 2, 3};
        std::vector<std::pair<int, int>> es = {{1, 2}, {2, 3}};
        std::vector<std::array<int, 3>> ops = {{1, 1, 0}, {2, 1, 0}, {1, 1, 0}, {2, 2, 0}, {1, 1, 0}};
        Case c{in, brute06(3, val, es, ops)};
        check("06-sample", c164_06a::solve, c164_06b::solve, c);
        std::printf("06-sample: %s\n", toks(c.exp) == toks(run(c164_06a::solve, in)) ? "PASS" : "FAIL");
    }

    std::printf("\n== 边界用例 ==\n");
    {
        // 01: n=1, m=0；以及不连通
        Case c1{"1 0\n2\n1 1\n1 1\n", "0\n0\n"};
        check("01-n1", c164_01a::solve, c164_01b::solve, c1);
        Case c2{"3 1\n1 2 7\n3\n1 2\n2 3\n1 1\n", "7\nimpossible\n0\n"};
        check("01-disc", c164_01a::solve, c164_01b::solve, c2);
        std::printf("01-edge: %s\n", (toks(run(c164_01a::solve, c1.in)) == toks(c1.exp) &&
                                      toks(run(c164_01a::solve, c2.in)) == toks(c2.exp)) ? "PASS" : "FAIL");
    }
    {
        // 02: limit=0 时所有边都可用；limit=5 时两条边（5、9）仍然都可用
        std::string in = "3 2 4\n1 2 5\n2 3 9\n1 0\n2 1\n1 5\n2 2\n";
        Case c{in, "3\n3\n"};
        check("02-limit", c164_02a::solve, c164_02b::solve, c);
        std::printf("02-edge: %s\n", toks(run(c164_02a::solve, in)) == toks(c.exp) ? "PASS" : "FAIL");
    }
    {
        // 05: l==r 时为 0；[1,2] 需要前 1 条边；[2,3] 需要前 2 条边
        std::string in = "1\n3 2 3\n1 2\n2 3\n1 1\n1 2\n2 3\n";
        Case c{in, "0\n1\n2\n"};
        check("05-lr", c164_05a::solve, c164_05b::solve, c);
        std::printf("05-edge: %s\n", toks(run(c164_05a::solve, in)) == toks(c.exp) ? "PASS" : "FAIL");
    }
    {
        // 06: 没有 op1
        std::string in = "2 1 2\n5 9\n1 2\n2 1\n2 1\n";
        Case c{in, ""};
        check("06-nodel", c164_06a::solve, c164_06b::solve, c);
        std::printf("06-edge: %s\n", toks(run(c164_06a::solve, in)).empty() ? "PASS" : "FAIL");
    }
    {
        // 07: k 超过连通块点数（强制在线，原始询问要按 lastAns 加密，期望值交给暴力算）
        std::string in = "3 1 3\n7 8 9\n1 2 5\n0 0 2\n0 0 2\n0 0 2\n";
        std::vector<int> val = {0, 7, 8, 9};
        std::vector<std::array<int, 3>> es = {{1, 2, 5}};
        std::vector<std::array<int, 3>> rawq = {{0, 0, 2}, {0, 0, 2}, {0, 0, 2}};
        Case c{in, brute07(3, val, es, rawq)};
        check("07-kbig", c164_07a::solve, c164_07b::solve, c);
        std::printf("07-edge: %s\n", toks(run(c164_07a::solve, in)) == toks(c.exp) ? "PASS" : "FAIL");
    }

    std::printf("\n== 随机对拍（每题 300 组） ==\n");
    std::fflush(stdout);
    for (int it = 0; it < 300; it++) {
        if (it % 50 == 0) {
            std::printf("  ... round %d (failures so far %d)\n", it, failCnt);
        }
        Case c1 = gen01(rng, 8, 12, false);
        check("rand01", c164_01a::solve, c164_01b::solve, c1);
        Case c2 = gen02(rng, 8, 12);
        check("rand02", c164_02a::solve, c164_02b::solve, c2);
        Case c3 = gen03(rng, 8);
        check("rand03", c164_03a::solve, c164_03b::solve, c3);
        Case c4 = gen04(rng, 8);
        check("rand04", c164_04a::solve, c164_04b::solve, c4);
        Case c5 = gen05(rng, 8);
        check("rand05", c164_05a::solve, c164_05b::solve, c5);
        Case c6 = gen06(rng, 8);
        check("rand06", c164_06a::solve, c164_06b::solve, c6);
        Case c7 = gen07(rng, 8);
        check("rand07", c164_07a::solve, c164_07b::solve, c7);
    }
    std::printf("随机对拍 300 轮完成，失败 %d 个\n", failCnt);

    std::printf("\n== 最大规模两版本互拍 ==\n");
    checkBig("01 P2245 1e5/3e5", c164_01a::solve, c164_01b::solve, genBig01());
    checkBig("02 P9638 4e5", c164_02a::solve, c164_02b::solve, genBig02());
    checkBig("03 CF1416? AGC002", c164_03a::solve, c164_03b::solve, genBig03());
    checkBig("04 P4768 2e5/4e5", c164_04a::solve, c164_04b::solve, genBig04());
    checkBig("05 CF1706E 1e5", c164_05a::solve, c164_05b::solve, genBig05());
    checkBig("06 CF1416D 2e5/3e5", c164_06a::solve, c164_06b::solve, genBig06());
    checkBig("07 P7834 1e5/4e5", c164_07a::solve, c164_07b::solve, genBig07());

    std::printf("\n%s, total failures = %d\n", failCnt == 0 ? "ALL PASS" : "SOME FAILED", failCnt);
    return failCnt == 0 ? 0 : 1;
}
