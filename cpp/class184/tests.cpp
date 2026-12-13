// ============================================================
// 第 184 集 自测程序：7 道题，java 版翻译（*1.cpp）和作者 C++ 版（*2.cpp）
// 各自包进 namespace，用随机小数据跟暴力对拍。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：tests.exe
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN

namespace p1 {
#include "Code01_Capital1.cpp"
}
namespace p1b {
#include "Code01_Capital2.cpp"
}
namespace p2 {
#include "Code02_Difficult1.cpp"
}
namespace p2b {
#include "Code02_Difficult2.cpp"
}
namespace p3 {
#include "Code03_Courier1.cpp"
}
namespace p3b {
#include "Code03_Courier2.cpp"
}
namespace p4 {
#include "Code04_Shopping1.cpp"
}
namespace p4b {
#include "Code04_Shopping2.cpp"
}
namespace p5 {
#include "Code05_Freezing1.cpp"
}
namespace p5b {
#include "Code05_Freezing2.cpp"
}
namespace p6 {
#include "Code06_TreeDistance1.cpp"
}
namespace p6b {
#include "Code06_TreeDistance2.cpp"
}
namespace p7 {
#include "Code07_ModeString1.cpp"
}
namespace p7b {
#include "Code07_ModeString2.cpp"
}

static mt19937 rng(20261213u);
static int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int passCnt = 0, failCnt = 0;
static void report(const char* name, bool ok, const string& extra = "") {
    if (ok) {
        passCnt++;
    } else {
        failCnt++;
        printf("FAIL %s %s\n", name, extra.c_str());
    }
}

// 带权树：g[x] = {(y, w)}
typedef vector<vector<pair<int, int>>> WTree;

// 以 root 为根算所有点到 root 的距离
static vector<int> bfsDist(const WTree& g, int root, int n) {
    vector<int> d(n + 1, -1);
    queue<int> q;
    d[root] = 0;
    q.push(root);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (auto& e : g[x]) {
            if (d[e.first] == -1) {
                d[e.first] = d[x] + e.second;
                q.push(e.first);
            }
        }
    }
    return d;
}

// ------------------------------------------------------------
// 题1 首都：挑连通区 S，S 内每种颜色在 S 外不再出现，最小化 |颜色数|-1
// 暴力：枚举点集，判连通 + 判颜色闭包
// ------------------------------------------------------------
static void test01() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 7);
        int k = rnd(1, n);
        vector<int> color(n + 1);
        for (int i = 1; i <= k; i++) color[i] = i;
        for (int i = k + 1; i <= n; i++) color[i] = rnd(1, k);
        vector<vector<int>> g(n + 1);
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            edges.push_back({p, i});
            g[p].push_back(i);
            g[i].push_back(p);
        }
        int want = 1000;
        for (int mask = 1; mask < (1 << n); mask++) {
            // 连通性：从最低位出发在 mask 内 BFS
            int start = __builtin_ctz(mask) + 1;
            int seen = 0;
            queue<int> q;
            q.push(start);
            seen |= 1 << (start - 1);
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                for (int y : g[x]) {
                    if ((mask >> (y - 1) & 1) && !(seen >> (y - 1) & 1)) {
                        seen |= 1 << (y - 1);
                        q.push(y);
                    }
                }
            }
            if (seen != mask) continue;
            // 颜色闭包
            bool closed = true;
            set<int> cs;
            for (int i = 0; i < n && closed; i++) {
                if (mask >> i & 1) cs.insert(color[i + 1]);
            }
            for (int c : cs) {
                for (int i = 1; i <= n; i++) {
                    if (color[i] == c && !(mask >> (i - 1) & 1)) closed = false;
                }
            }
            if (closed) want = min(want, (int) cs.size() - 1);
        }
        for (int who = 0; who < 2; who++) {
            int got;
            if (who == 0) {
                using C = p1::Code01_Capital1;
                C::n = n;
                C::k = k;
                C::cntg = 0;
                C::cntc = 0;
                for (int i = 0; i <= n; i++) {
                    C::headg[i] = 0;
                    C::vis[i] = false;
                    C::nodeVis[i] = false;
                }
                for (int i = 0; i <= k; i++) {
                    C::headc[i] = 0;
                    C::colorVis[i] = false;
                }
                for (int i = 1; i <= n; i++) {
                    C::color[i] = color[i];
                    C::addNode(color[i], i);
                }
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                got = C::solve(C::getCentroid(1, 0)) - 1;
            } else {
                using C = p1b::Code01_Capital2;
                C::n = n;
                C::k = k;
                C::cntg = 0;
                C::cntc = 0;
                for (int i = 0; i <= n; i++) {
                    C::headg[i] = 0;
                    C::vis[i] = false;
                    C::nodeVis[i] = false;
                }
                for (int i = 0; i <= k; i++) {
                    C::headc[i] = 0;
                    C::colorVis[i] = false;
                }
                for (int i = 1; i <= n; i++) {
                    C::color[i] = color[i];
                    C::addNode(color[i], i);
                }
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                got = C::solve(C::getCentroid(1, 0)) - 1;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d k=%d", round, who + 1, n, k);
            report("T1-Capital", got == want, buf);
            if (got != want) return;
        }
    }
}

// ------------------------------------------------------------
// 题2 树的难题：路径按连续同色段计权，边数在 [limitl,limitr] 里取最大权
// 暴力：枚举点对，走路径收集边颜色，按同色段累加
// ------------------------------------------------------------
static void test02() {
    for (int round = 0; round < 150; round++) {
        int n = rnd(2, 8);
        int m = rnd(1, 3);
        int limitl = 1, limitr = n - 1;
        vector<int> val(m + 1);
        for (int i = 1; i <= m; i++) val[i] = rnd(-3, 3);
        WTree g(n + 1);
        vector<tuple<int, int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            int c = rnd(1, m);
            edges.push_back({p, i, c});
            g[p].push_back({i, c});
            g[i].push_back({p, c});
        }
        int want = INT_MIN;
        for (int u = 1; u <= n; u++) {
            vector<int> par(n + 1, -1), pc(n + 1, 0);
            queue<int> q;
            par[u] = 0;
            q.push(u);
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                for (auto& e : g[x]) {
                    if (par[e.first] == -1) {
                        par[e.first] = x;
                        pc[e.first] = e.second;
                        q.push(e.first);
                    }
                }
            }
            for (int v = u + 1; v <= n; v++) {
                vector<int> cols;
                for (int x = v; x != u; x = par[x]) cols.push_back(pc[x]);
                int k = (int) cols.size();
                if (k < limitl || k > limitr) continue;
                int s = 0, pre = 0;
                for (int c : cols) {
                    if (c != pre) s += val[c];
                    pre = c;
                }
                want = max(want, s);
            }
        }
        for (int who = 0; who < 2; who++) {
            int got;
            if (who == 0) {
                using C = p2::Code02_Difficult1;
                C::n = n;
                C::m = m;
                C::limitl = limitl;
                C::limitr = limitr;
                C::cntg = 0;
                for (int i = 0; i <= n; i++) C::vis[i] = false;
                for (int i = 0; i <= n; i++) C::head[i] = 0;
                for (int i = 1; i <= m; i++) C::val[i] = val[i];
                for (auto& e : edges) {
                    int a = get<0>(e), b = get<1>(e), c = get<2>(e);
                    C::addEdge(a, b, c);
                    C::addEdge(b, a, c);
                }
                C::build(C::preTree, 0, n, 1);
                C::build(C::curTree, 0, n, 1);
                got = (int) C::solve(C::getCentroid(1, 0));
            } else {
                using C = p2b::Code02_Difficult2;
                C::n = n;
                C::m = m;
                C::limitl = limitl;
                C::limitr = limitr;
                C::cntg = 0;
                for (int i = 0; i <= n; i++) C::vis[i] = false;
                for (int i = 0; i <= n; i++) C::head[i] = 0;
                for (int i = 1; i <= m; i++) C::val[i] = val[i];
                for (auto& e : edges) {
                    int a = get<0>(e), b = get<1>(e), c = get<2>(e);
                    C::addEdge(a, b, c);
                    C::addEdge(b, a, c);
                }
                C::build(C::preTree, 0, n, 1);
                C::build(C::curTree, 0, n, 1);
                got = (int) C::solve(C::getCentroid(1, 0));
            }
            char buf[144];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d want=%d got=%d", round, who + 1, n, m, want,
                     got);
            report("T2-Difficult", got == want, buf);
            if (got != want) return;
        }
    }
}

// ------------------------------------------------------------
// 题3 快递员：选 x 使 max(dist(a,x)+dist(b,x)) 最小
// 暴力：每个 x 都试一遍
// ------------------------------------------------------------
static void test03() {
    for (int round = 0; round < 150; round++) {
        int n = rnd(2, 8);
        int m = rnd(1, 6);
        WTree g(n + 1);
        vector<tuple<int, int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            int w = rnd(1, 5);
            edges.push_back({p, i, w});
            g[p].push_back({i, w});
            g[i].push_back({p, w});
        }
        vector<int> qa(m + 1), qb(m + 1);
        for (int i = 1; i <= m; i++) {
            qa[i] = rnd(1, n);
            qb[i] = rnd(1, n);
        }
        int want = 1000000000;
        for (int x = 1; x <= n; x++) {
            vector<int> d = bfsDist(g, x, n);
            int mx = 0;
            for (int i = 1; i <= m; i++) mx = max(mx, d[qa[i]] + d[qb[i]]);
            want = min(want, mx);
        }
        for (int who = 0; who < 2; who++) {
            int got;
            if (who == 0) {
                using C = p3::Code03_Courier1;
                C::n = n;
                C::m = m;
                C::cntg = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (auto& e : edges) {
                    int a = get<0>(e), b = get<1>(e), w = get<2>(e);
                    C::addEdge(a, b, w);
                    C::addEdge(b, a, w);
                }
                for (int i = 1; i <= m; i++) {
                    C::a[i] = qa[i];
                    C::b[i] = qb[i];
                }
                got = C::compute();
            } else {
                using C = p3b::Code03_Courier2;
                C::n = n;
                C::m = m;
                C::cntg = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (auto& e : edges) {
                    int a = get<0>(e), b = get<1>(e), w = get<2>(e);
                    C::addEdge(a, b, w);
                    C::addEdge(b, a, w);
                }
                for (int i = 1; i <= m; i++) {
                    C::a[i] = qa[i];
                    C::b[i] = qb[i];
                }
                got = C::compute();
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d want=%d got=%d", round, who + 1, n, m, want,
                     got);
            report("T3-Courier", got == want, buf);
            if (got != want) return;
        }
    }
}

// ------------------------------------------------------------
// 题4 树上购物：买过的商店必须连通（连通区里每家都至少买一件），m 元最大价值
// 暴力：枚举连通点集，对集内每家的商品做「至少一件」的多重背包
// ------------------------------------------------------------
static int knapOnSet(const vector<int>& nodes, const vector<int>& v, const vector<int>& c, const vector<int>& d,
                     int cap) {
    vector<int> dp(cap + 1, INT_MIN);
    dp[0] = 0;
    for (int x : nodes) {
        vector<int> nd(cap + 1, INT_MIN);
        for (int j = 0; j <= cap; j++) {
            if (dp[j] == INT_MIN) continue;
            for (int t = 1; t <= d[x] && j + t * c[x] <= cap; t++) {
                nd[j + t * c[x]] = max(nd[j + t * c[x]], dp[j] + t * v[x]);
            }
        }
        dp = nd;
    }
    int best = 0;
    for (int j = 0; j <= cap; j++) best = max(best, dp[j]);
    return best;
}

static void test04() {
    for (int round = 0; round < 120; round++) {
        int n = rnd(1, 6);
        int cap = rnd(1, 12);
        vector<int> v(n + 1), c(n + 1), d(n + 1);
        for (int i = 1; i <= n; i++) {
            v[i] = rnd(1, 10);
            c[i] = rnd(1, cap);
            d[i] = rnd(1, 3);
        }
        vector<vector<int>> g(n + 1);
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            edges.push_back({p, i});
            g[p].push_back(i);
            g[i].push_back(p);
        }
        int want = 0;
        for (int mask = 1; mask < (1 << n); mask++) {
            int start = __builtin_ctz(mask) + 1;
            int seen = 0;
            queue<int> q;
            q.push(start);
            seen |= 1 << (start - 1);
            vector<int> nodes;
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                nodes.push_back(x);
                for (int y : g[x]) {
                    if ((mask >> (y - 1) & 1) && !(seen >> (y - 1) & 1)) {
                        seen |= 1 << (y - 1);
                        q.push(y);
                    }
                }
            }
            if (seen != mask) continue;
            sort(nodes.begin(), nodes.end());
            want = max(want, knapOnSet(nodes, v, c, d, cap));
        }
        for (int who = 0; who < 2; who++) {
            int got;
            if (who == 0) {
                using C = p4::Code04_Shopping1;
                C::t = 1;
                C::n = n;
                C::m = cap;
                for (int i = 1; i <= n; i++) {
                    C::v[i] = v[i];
                    C::c[i] = c[i];
                    C::d[i] = d[i];
                }
                C::prepare();
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                got = C::solve(C::getCentroid(1, 0));
            } else {
                using C = p4b::Code04_Shopping2;
                C::t = 1;
                C::n = n;
                C::m = cap;
                for (int i = 1; i <= n; i++) {
                    C::v[i] = v[i];
                    C::c[i] = c[i];
                    C::d[i] = d[i];
                }
                C::prepare();
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                got = C::solve(C::getCentroid(1, 0));
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d cap=%d want=%d got=%d", round, who + 1, n, cap,
                     want, got);
            report("T4-Shopping", got == want, buf);
            if (got != want) return;
        }
    }
}

// ------------------------------------------------------------
// 题5 最大中位数路径：边数在 [limitl,limitr]，中位数尽量大（偶数长度取偏大值），输出两端点
// 只校验：给出的端点边数合法、中位数等于暴力最大值
// ------------------------------------------------------------
static void test05() {
    for (int round = 0; round < 120; round++) {
        int n = rnd(2, 8);
        int limitl = 1, limitr = rnd(1, min(n - 1, 3));
        WTree g(n + 1);
        vector<tuple<int, int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            int w = rnd(0, 10);
            edges.push_back({p, i, w});
            g[p].push_back({i, w});
            g[i].push_back({p, w});
        }
        // 暴力最大中位数
        int want = INT_MIN;
        for (int u = 1; u <= n; u++) {
            for (int v = u + 1; v <= n; v++) {
                vector<int> par(n + 1, -1), pw(n + 1, 0);
                queue<int> q;
                par[u] = 0;
                q.push(u);
                while (!q.empty()) {
                    int x = q.front();
                    q.pop();
                    for (auto& e : g[x]) {
                        if (par[e.first] == -1) {
                            par[e.first] = x;
                            pw[e.first] = e.second;
                            q.push(e.first);
                        }
                    }
                }
                vector<int> ws;
                for (int x = v; x != u; x = par[x]) ws.push_back(pw[x]);
                int k = (int) ws.size();
                if (k < limitl || k > limitr) continue;
                sort(ws.begin(), ws.end());
                want = max(want, ws[k / 2]);
            }
        }
        if (want == INT_MIN) continue;
        for (int who = 0; who < 2; who++) {
            int au, av;
            if (who == 0) {
                using C = p5::Code05_Freezing1;
                C::n = n;
                C::limitl = limitl;
                C::limitr = limitr;
                C::cntg = 0;
                C::cntw = 0;
                C::ans = 0;
                C::ansu = 0;
                C::ansv = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (int i = 0; i < (int) edges.size(); i++) {
                    C::arr[i + 1].u = get<0>(edges[i]);
                    C::arr[i + 1].v = get<1>(edges[i]);
                    C::arr[i + 1].w = get<2>(edges[i]);
                }
                sort(C::arr + 1, C::arr + n, C::InputCmp);
                for (int i = 1; i < n; i++) {
                    if (i == 1 || C::arr[i - 1].w != C::arr[i].w) C::cntw++;
                    C::addEdge(C::arr[i].u, C::arr[i].v, C::cntw);
                    C::addEdge(C::arr[i].v, C::arr[i].u, C::cntw);
                }
                C::solve(C::getCentroid(1, 0));
                au = C::ansu;
                av = C::ansv;
            } else {
                using C = p5b::Code05_Freezing2;
                C::n = n;
                C::limitl = limitl;
                C::limitr = limitr;
                C::cntg = 0;
                C::cntw = 0;
                C::ans = 0;
                C::ansu = 0;
                C::ansv = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (int i = 0; i < (int) edges.size(); i++) {
                    C::arr[i + 1].u = get<0>(edges[i]);
                    C::arr[i + 1].v = get<1>(edges[i]);
                    C::arr[i + 1].w = get<2>(edges[i]);
                }
                sort(C::arr + 1, C::arr + n, C::InputCmp);
                for (int i = 1; i < n; i++) {
                    if (i == 1 || C::arr[i - 1].w != C::arr[i].w) C::cntw++;
                    C::addEdge(C::arr[i].u, C::arr[i].v, C::cntw);
                    C::addEdge(C::arr[i].v, C::arr[i].u, C::cntw);
                }
                C::solve(C::getCentroid(1, 0));
                au = C::ansu;
                av = C::ansv;
            }
            // 校验给出的两端点
            bool ok = au >= 1 && au <= n && av >= 1 && av <= n && au != av;
            int med = 0;
            if (ok) {
                vector<int> par(n + 1, -1), pw(n + 1, 0);
                queue<int> q;
                par[au] = 0;
                q.push(au);
                while (!q.empty()) {
                    int x = q.front();
                    q.pop();
                    for (auto& e : g[x]) {
                        if (par[e.first] == -1) {
                            par[e.first] = x;
                            pw[e.first] = e.second;
                            q.push(e.first);
                        }
                    }
                }
                if (par[av] == -1) {
                    ok = false;
                } else {
                    vector<int> ws;
                    for (int x = av; x != au; x = par[x]) ws.push_back(pw[x]);
                    int k = (int) ws.size();
                    ok = k >= limitl && k <= limitr;
                    if (ok) {
                        sort(ws.begin(), ws.end());
                        med = ws[k / 2];
                        ok = med == want;
                    }
                }
            }
            char buf[160];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d [%d,%d] want=%d got=%d m=%d (%d,%d)", round, who + 1, n,
                     limitl, limitr, want, med, ok, au, av);
            report("T5-Freezing", ok, buf);
            if (!ok) {
                printf("  edges:");
                for (auto& e : edges) printf(" %d-%d(%d)", get<0>(e), get<1>(e), get<2>(e));
                printf("\n  anchors=%d %d\n", au, av);
                return;
            }
        }
    }
}

// ------------------------------------------------------------
// 题6 支配点对：区间 [x,y] 内点对距离最小值，x==y 输出 -1
// 暴力：区间内点对全算
// ------------------------------------------------------------
static void test06() {
    for (int round = 0; round < 120; round++) {
        int n = rnd(2, 9);
        int m = rnd(1, 10);
        WTree g(n + 1);
        vector<tuple<int, int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            int w = rnd(1, 9);
            edges.push_back({p, i, w});
            g[p].push_back({i, w});
            g[i].push_back({p, w});
        }
        vector<vector<int>> dist(n + 1);
        for (int i = 1; i <= n; i++) dist[i] = bfsDist(g, i, n);
        vector<int> qx(m + 1), qy(m + 1);
        for (int i = 1; i <= m; i++) {
            qx[i] = rnd(1, n);
            qy[i] = rnd(qx[i], n);
        }
        vector<int> want(m + 1);
        for (int i = 1; i <= m; i++) {
            if (qx[i] == qy[i]) {
                want[i] = -1;
                continue;
            }
            int best = INT_MAX;
            for (int a = qx[i]; a <= qy[i]; a++) {
                for (int b = a + 1; b <= qy[i]; b++) best = min(best, dist[a][b]);
            }
            want[i] = best;
        }
        for (int who = 0; who < 2; who++) {
            bool ok = true;
            if (who == 0) {
                using C = p6::Code06_TreeDistance1;
                C::n = n;
                C::m = m;
                C::cntg = 0;
                C::cntp = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (auto& e : edges) {
                    int a = get<0>(e), b = get<1>(e), w = get<2>(e);
                    C::addEdge(a, b, w);
                    C::addEdge(b, a, w);
                }
                for (int i = 1; i <= m; i++) {
                    C::qx[i] = qx[i];
                    C::qy[i] = qy[i];
                    C::qid[i] = i;
                }
                C::compute();
                for (int i = 1; i <= m; i++) {
                    if (C::ansArr[i] != want[i]) ok = false;
                }
            } else {
                using C = p6b::Code06_TreeDistance2;
                C::n = n;
                C::m = m;
                C::cntg = 0;
                C::cntp = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (auto& e : edges) {
                    int a = get<0>(e), b = get<1>(e), w = get<2>(e);
                    C::addEdge(a, b, w);
                    C::addEdge(b, a, w);
                }
                for (int i = 1; i <= m; i++) {
                    C::queryArr[i].x = qx[i];
                    C::queryArr[i].y = qy[i];
                    C::queryArr[i].id = i;
                }
                C::compute();
                for (int i = 1; i <= m; i++) {
                    if (C::ansArr[i] != want[i]) ok = false;
                }
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T6-TreeDistance", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题7 模式字符串：路径字母拼起来恰好是 s 重复正数次
// 暴力：枚举点对，拼路径字符串逐位比；分别统计「有序」和「无序」个数
// 代码实际口径以对拍结果为准（题面写的是有序，用两个数都试）
// ------------------------------------------------------------
static int orderedHit, unorderedHit, bothSame;

static void test07() {
    for (int round = 0; round < 120; round++) {
        int n = rnd(2, 8);
        int m = rnd(1, min(n, 3));
        vector<char> val(n + 1);
        for (int i = 1; i <= n; i++) val[i] = (char) ('A' + rnd(0, 1));
        vector<char> s(m + 1);
        for (int i = 1; i <= m; i++) s[i] = (char) ('A' + rnd(0, 1));
        vector<int> eu, ev;
        vector<vector<int>> g(n + 1);
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            eu.push_back(p);
            ev.push_back(i);
            g[p].push_back(i);
            g[i].push_back(p);
        }
        int cntOrdered = 0;
        for (int u = 1; u <= n; u++) {
            vector<int> par(n + 1, -1);
            queue<int> q;
            par[u] = 0;
            q.push(u);
            while (!q.empty()) {
                int x = q.front();
                q.pop();
                for (int y : g[x]) {
                    if (par[y] == -1) {
                        par[y] = x;
                        q.push(y);
                    }
                }
            }
            for (int v = 1; v <= n; v++) {
                if (v == u) continue;
                vector<int> nodes;
                for (int x = v; x != u; x = par[x]) nodes.push_back(x);
                nodes.push_back(u);
                reverse(nodes.begin(), nodes.end());
                int len = (int) nodes.size();
                if (len % m) continue;
                bool ok = true;
                for (int i = 0; i < len && ok; i++) {
                    if (val[nodes[i]] != s[i % m + 1]) ok = false;
                }
                if (ok) cntOrdered++;
            }
        }
        int cntUnordered = cntOrdered / 2;
        for (int who = 0; who < 2; who++) {
            long long got;
            if (who == 0) {
                using C = p7::Code07_ModeString1;
                C::t = 1;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::val[i] = val[i];
                for (int i = 1; i < n; i++) {
                    C::a[i] = eu[i - 1];
                    C::b[i] = ev[i - 1];
                }
                for (int i = 1; i <= m; i++) C::str[i] = s[i];
                C::prepare();
                C::solve(C::getCentroid(1, 0));
                got = C::ans;
            } else {
                using C = p7b::Code07_ModeString2;
                C::t = 1;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::val[i] = val[i];
                for (int i = 1; i < n; i++) {
                    C::a[i] = eu[i - 1];
                    C::b[i] = ev[i - 1];
                }
                for (int i = 1; i <= m; i++) C::str[i] = s[i];
                C::prepare();
                C::solve(C::getCentroid(1, 0));
                got = C::ans;
            }
            bool ok = (got == cntOrdered) || (got == cntUnordered);
            if (got == cntOrdered && cntOrdered != cntUnordered) orderedHit++;
            else if (got == cntUnordered && cntOrdered != cntUnordered) unorderedHit++;
            else bothSame++;
            char buf[176];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d got=%lld ordered=%d unordered=%d", round, who + 1,
                     n, m, got, cntOrdered, cntUnordered);
            report("T7-ModeString", ok, buf);
            if (!ok) return;
        }
    }
    printf("[T7] got==有序:%d  got==无序:%d  有序=无序(两边都对):%d\n", orderedHit, unorderedHit, bothSame);
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    test07();
    printf("=================================\n");
    printf("PASS=%d  FAIL=%d\n", passCnt, failCnt);
    if (failCnt == 0) {
        printf("all pass\n");
    }
    return failCnt == 0 ? 0 : 1;
}
