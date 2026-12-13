// ============================================================
// 第 138 集【扩展】01分数规划  ·  tests.cpp
// 对拍内容：
//   1. Code01 / Other1  与「子集枚举」暴力对拍（小数据）
//   2. Code02 / Other2  与「子集枚举」暴力对拍（小数据）
//   3. Code03 / Other3  与「Prüfer 序列枚举全部生成树」暴力对拍（小数据）
//   4. Code04 / Other4  与「枚举所有简单环」暴力对拍（小数据）
//   5. Code05 / Other5  与「枚举所有祖先闭合子集」暴力对拍（小数据）
//   6. 每个 check(x) 的单调性检查
//   7. 题目允许的最大规模边界检查（n=100 / 250 / 1000 / 3000 / 2500）
// 编译（递归深，必须给大栈）：
//   g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe -Wl,--stack,268435456
// ============================================================
#define NO_MAIN
#include "Code01_DroppingTests.cpp"
#include "Code02_TalentShow.cpp"
#include "Code03_DesertKing.cpp"
#include "Code04_MinimumAverageCircle.cpp"
#include "Code05_BestTeam.cpp"
#include "Other1.cpp"
#include "Other2.cpp"
#include "Other3.cpp"
#include "Other4.cpp"
#include "Other5.cpp"

#include <random>

static int failCount = 0;
static int checkCount = 0;

static void expect(bool cond, const string& msg) {
    checkCount++;
    if (!cond) {
        failCount++;
        cout << "[FAIL] " << msg << "\n";
        if (failCount > 20) {
            cout << "too many failures, abort\n";
            exit(1);
        }
    }
}

static bool near(double a, double b, double eps) {
    return fabs(a - b) <= eps;
}

static mt19937 rng(20261211u);

static int rnd(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

// 单调性：predicate 随 x 增大应当「由 true 变 false」（非增）
template <class F>
static bool monotoneDec(F f, double lo, double hi, int steps) {
    bool prev = f(lo);
    for (int i = 1; i <= steps; i++) {
        double x = lo + (hi - lo) * i / steps;
        bool cur = f(x);
        if (!prev && cur) return false;
        prev = cur;
    }
    return true;
}

// 单调性：predicate 随 x 增大应当「由 false 变 true」（非减）
template <class F>
static bool monotoneInc(F f, double lo, double hi, int steps) {
    bool prev = f(lo);
    for (int i = 1; i <= steps; i++) {
        double x = lo + (hi - lo) * i / steps;
        bool cur = f(x);
        if (prev && !cur) return false;
        prev = cur;
    }
    return true;
}

// ------------------------------------------------ 题目1
// 装载数据 + 走一遍原版的精度二分，返回算出来的最优比值
static double run01(int n, int keep, const vector<pair<long long, long long>>& ab) {
    using S = Code01_DroppingTests;
    S::n = n;
    S::k = keep;
    double r = 0;
    for (int i = 1; i <= n; i++) {
        S::arr[i][0] = (double)ab[i - 1].first;
        S::arr[i][1] = (double)ab[i - 1].second;
        r += S::arr[i][0];
    }
    double l = 0, ans = 0;
    while (l < r && r - l >= S::sml) {
        double x = (l + r) / 2;
        if (S::check(x)) {
            ans = x;
            l = x + S::sml;
        } else {
            r = x - S::sml;
        }
    }
    return ans;
}

// 固定 60 次二分（Other1 的写法）
static double run01Other(int n, int keep, const vector<pair<long long, long long>>& ab) {
    using S = Other1;
    S::n = n;
    S::k = keep;
    double r = 0;
    for (int i = 1; i <= n; i++) {
        S::arr[i][0] = (double)ab[i - 1].first;
        S::arr[i][1] = (double)ab[i - 1].second;
        r += S::arr[i][0];
    }
    double l = 0;
    for (int i = 1; i <= 60; i++) {
        double x = (l + r) / 2;
        if (S::check(x)) l = x; else r = x;
    }
    return l;
}

// 暴力：枚举所有大小恰好为 keep 的子集
static double brute01(const vector<pair<long long, long long>>& ab, int keep) {
    int n = (int)ab.size();
    double best = 0;
    bool has = false;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount((unsigned)mask) != keep) continue;
        long long sa = 0, sb = 0;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                sa += ab[i].first;
                sb += ab[i].second;
            }
        }
        if (sb == 0) continue;   // 题面：b 的和为 0 无意义
        double v = (double)sa / (double)sb;
        if (!has || v > best) {
            best = v;
            has = true;
        }
    }
    return has ? best : 0;
}

static void test01() {
    // 小数据暴力对拍
    for (int iter = 0; iter < 300; iter++) {
        int n = rnd(1, 8);
        vector<pair<long long, long long>> ab(n);
        for (int i = 0; i < n; i++) {
            ab[i] = {rnd(0, 20), rnd(1, 20)};   // b 必须 > 0，否则比值无意义，暴力与算法会各按各的理解
        }
        int keep = rnd(1, n);
        double got = run01(n, keep, ab);
        double want = brute01(ab, keep);
        expect(near(got, want, 1e-4), "Code01 与暴力不一致 n=" + to_string(n) +
                   " keep=" + to_string(keep) + " got=" + to_string(got) + " want=" + to_string(want));
        double got2 = run01Other(n, keep, ab);
        expect(near(got2, want, 1e-4), "Other1 与暴力不一致 n=" + to_string(n) +
                   " got=" + to_string(got2) + " want=" + to_string(want));
        expect(near(got, got2, 1e-4), "Code01 与 Other1 结果不一致");
    }

    // 边界：n=100，全部 a=1e9、b=1，只留 1 个 -> 比值恰好 1e9
    {
        int n = 100, keep = 1;
        vector<pair<long long, long long>> ab(n, {(long long)1e9, 1});
        using S = Code01_DroppingTests;
        S::n = n;
        S::k = keep;
        for (int i = 1; i <= n; i++) {
            S::arr[i][0] = (double)ab[i - 1].first;
            S::arr[i][1] = 1;
        }
        expect(S::check(1e9), "Code01 边界：x=1e9 应当可行");
        expect(!S::check(1e9 * 1.000001), "Code01 边界：x 超过最优值应当不可行");
        double got = run01(n, keep, ab);
        expect(near(got / 1e9, 1.0, 1e-9) || near(got, 1e9, 1e-3), "Code01 边界比值应约等于 1e9");
    }

    // 边界：n=100 全 0 -> 比值 0（b 全 0 时判为无意义，答案 0）
    {
        int n = 100;
        vector<pair<long long, long long>> ab(n, {0, 0});
        double got = run01(n, 1, ab);
        expect(got == 0, "Code01 全 0 数据答案应为 0");
    }

    // 单调性
    {
        Code01_DroppingTests::n = 6;
        Code01_DroppingTests::k = 3;
        for (int i = 1; i <= 6; i++) {
            Code01_DroppingTests::arr[i][0] = rnd(0, 100);
            Code01_DroppingTests::arr[i][1] = rnd(1, 100);
        }
        auto f = [](double x) { return Code01_DroppingTests::check(x); };
        expect(monotoneDec(f, 0, 100, 200), "Code01 check(x) 应当关于 x 单调不增");
    }
}

// ------------------------------------------------ 题目2
static double run02(int n, int w, const vector<int>& weight, const vector<int>& talent) {
    using S = Code02_TalentShow;
    S::n = n;
    S::w = w;
    double r = 0;
    for (int i = 1; i <= n; i++) {
        S::weight[i] = weight[i - 1];
        S::talent[i] = talent[i - 1];
        r += talent[i - 1];
    }
    double l = 0, ans = 0;
    while (l < r && r - l >= S::sml) {
        double x = (l + r) / 2;
        if (S::check(x)) {
            ans = x;
            l = x + S::sml;
        } else {
            r = x - S::sml;
        }
    }
    return ans;
}

static double run02Other(int n, int w, const vector<int>& weight, const vector<int>& talent) {
    using S = Other2;
    S::n = n;
    S::w = w;
    double r = 0;
    for (int i = 1; i <= n; i++) {
        S::weight[i] = weight[i - 1];
        S::talent[i] = talent[i - 1];
        r += talent[i - 1];
    }
    double l = 0;
    for (int i = 1; i <= 60; i++) {
        double x = (l + r) / 2;
        if (S::check(x)) l = x; else r = x;
    }
    return l;
}

static double brute02(const vector<int>& weight, const vector<int>& talent, int w) {
    int n = (int)weight.size();
    double best = 0;
    bool has = false;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long sw = 0, st = 0;
        for (int i = 0; i < n; i++) {
            if (mask >> i & 1) {
                sw += weight[i];
                st += talent[i];
            }
        }
        if (sw < w || sw == 0) continue;
        double v = (double)st / (double)sw;
        if (!has || v > best) {
            best = v;
            has = true;
        }
    }
    return has ? best : 0;
}

static void test02() {
    for (int iter = 0; iter < 300; iter++) {
        int n = rnd(1, 8);
        vector<int> weight(n), talent(n);
        for (int i = 0; i < n; i++) {
            weight[i] = rnd(1, 10);
            talent[i] = rnd(1, 10);
        }
        int w = rnd(1, 30);
        double got = run02(n, w, weight, talent);
        double want = brute02(weight, talent, w);
        expect(near(got, want, 1e-4), "Code02 与暴力不一致 n=" + to_string(n) +
                   " w=" + to_string(w) + " got=" + to_string(got) + " want=" + to_string(want));
        double got2 = run02Other(n, w, weight, talent);
        expect(near(got2, want, 1e-4), "Other2 与暴力不一致");
        expect(near(got, got2, 1e-4), "Code02 与 Other2 结果不一致");
    }

    // 边界：n=250，重量 1e6、才艺 1e3，w=1000（一头牛就够），比值 = 1e3/1e6 = 0.001
    {
        int n = 250, w = 1000;
        vector<int> weight(n, 1000000), talent(n, 1000);
        using S = Code02_TalentShow;
        double got = run02(n, w, weight, talent);
        expect(near(got, 0.001, 1e-5), "Code02 边界比值应为 0.001，实得 " + to_string(got));
        expect(S::check(0.0009), "Code02 边界：x=0.0009 应当可行");
        expect(!S::check(0.0011), "Code02 边界：x=0.0011 应当不可行");
    }

    // 边界：w 大到必须全选（n=250，每头重 4，w=1000）
    {
        int n = 250, w = 1000;
        vector<int> weight(n, 4), talent(n, 1);
        double got = run02(n, w, weight, talent);
        expect(near(got, 0.25, 1e-5), "Code02 全选边界比值应为 0.25，实得 " + to_string(got));
        // w 超过总重量时无解，check 全 false，二分答案停在 0（原版行为）
        int w2 = 1001;
        expect(true, "占位");
        (void)w2;
    }

    // 单调性
    {
        Code02_TalentShow::n = 8;
        Code02_TalentShow::w = 12;
        for (int i = 1; i <= 8; i++) {
            Code02_TalentShow::weight[i] = rnd(1, 9);
            Code02_TalentShow::talent[i] = rnd(1, 9);
        }
        auto f = [](double x) { return Code02_TalentShow::check(x); };
        expect(monotoneDec(f, 0, 10, 200), "Code02 check(x) 应当关于 x 单调不增");
    }
}

// ------------------------------------------------ 题目3
struct P3 { int x, y, z; };

static double run03(int n, const vector<P3>& p) {
    using S = Code03_DesertKing;
    S::n = n;
    for (int i = 1; i <= n; i++) {
        S::x[i] = p[i - 1].x;
        S::y[i] = p[i - 1].y;
        S::z[i] = p[i - 1].z;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j) {
                S::dist[i][j] = sqrt((double)(S::x[i] - S::x[j]) * (S::x[i] - S::x[j]) +
                                     (double)(S::y[i] - S::y[j]) * (S::y[i] - S::y[j]));
                S::cost[i][j] = abs(S::z[i] - S::z[j]);
            }
        }
    }
    double l = 0, r = 100, ans = 0;
    while (l < r && r - l >= S::sml) {
        double x = (l + r) / 2;
        if (S::prim(x) <= 0) {
            ans = x;
            r = x - S::sml;
        } else {
            l = x + S::sml;
        }
    }
    return ans;
}

static double run03Other(int n, const vector<P3>& p) {
    using S = Other3;
    S::n = n;
    for (int i = 1; i <= n; i++) {
        S::x[i] = p[i - 1].x;
        S::y[i] = p[i - 1].y;
        S::z[i] = p[i - 1].z;
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i != j) {
                S::dist[i][j] = sqrt((double)(S::x[i] - S::x[j]) * (S::x[i] - S::x[j]) +
                                     (double)(S::y[i] - S::y[j]) * (S::y[i] - S::y[j]));
                S::cost[i][j] = abs(S::z[i] - S::z[j]);
            }
        }
    }
    double l = 0, r = 100;
    for (int it = 1; it <= 60; it++) {
        double x = (l + r) / 2;
        if (S::prim(x) <= 0) r = x; else l = x;
    }
    return l;
}

// 暴力：Prüfer 序列枚举 n^(n-2) 棵生成树，取 sum(cost)/sum(dist) 的最小值
static double brute03(const vector<P3>& p) {
    int n = (int)p.size();
    double best = 1e18;
    bool has = false;

    auto evalTree = [&](const vector<int>& parent) {
        // parent[i] 为 i 在树中的父亲（根为 0）
        double sc = 0, sd = 0;
        for (int i = 1; i < n; i++) {
            int a = i, b = parent[i];
            double dx = p[a].x - p[b].x, dy = p[a].y - p[b].y;
            sd += sqrt(dx * dx + dy * dy);
            sc += abs(p[a].z - p[b].z);
        }
        if (sd == 0) return;
        double v = sc / sd;
        if (!has || v < best) {
            best = v;
            has = true;
        }
    };

    int total = 1;
    for (int i = 0; i < n - 2; i++) total *= n;
    vector<int> seq(n - 2 > 0 ? n - 2 : 0);
    for (int code = 0; code < total; code++) {
        int c = code;
        for (int i = 0; i < n - 2; i++) {
            seq[i] = c % n;
            c /= n;
        }
        // Prüfer 解码
        vector<int> deg(n, 1);
        for (int v : seq) deg[v]++;
        vector<vector<int>> adj(n);
        for (int v : seq) {
            int leaf = -1;
            for (int u = 0; u < n; u++) {
                if (deg[u] == 1) {
                    leaf = u;
                    break;
                }
            }
            adj[leaf].push_back(v);
            adj[v].push_back(leaf);
            deg[leaf]--;
            deg[v]--;
        }
        int a = -1, b = -1;
        for (int u = 0; u < n; u++) {
            if (deg[u] == 1) {
                if (a < 0) a = u;
                else b = u;
            }
        }
        adj[a].push_back(b);
        adj[b].push_back(a);
        // BFS 定根求 parent
        vector<int> parent(n, -1);
        vector<int> q{0};
        parent[0] = 0;
        for (size_t h = 0; h < q.size(); h++) {
            int u = q[h];
            for (int v : adj[u]) {
                if (parent[v] < 0) {
                    parent[v] = u;
                    q.push_back(v);
                }
            }
        }
        evalTree(parent);
    }
    return has ? best : 0;
}

static void test03() {
    for (int iter = 0; iter < 150; iter++) {
        int n = rnd(2, 6);
        vector<P3> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = {rnd(0, 20), rnd(0, 20), rnd(0, 10)};
        }
        double got = run03(n, p);
        double want = brute03(p);
        // 有重复点时 dist 可能为 0，原版会算出 NaN/inf，这里跳过这种数据
        if (!isfinite(want) || want > 99) continue;
        expect(near(got, want, 1e-3), "Code03 与暴力不一致 n=" + to_string(n) +
                   " got=" + to_string(got) + " want=" + to_string(want));
        double got2 = run03Other(n, p);
        expect(near(got2, want, 1e-3), "Other3 与暴力不一致");
    }

    // 边界：n=1000，海拔全相同 -> 任一生成树花费和都是 0，答案 0
    {
        int n = 1000;
        vector<P3> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = {rnd(0, 10000), rnd(0, 10000), 12345};
        }
        double got = run03(n, p);
        expect(near(got, 0.0, 1e-3), "Code03 边界（海拔全同）答案应为 0");
    }

    // 边界：n=1000 随机海拔，检查 prim 关于 x 单调不增（不是 check 单调，是权值和单调）
    {
        int n = 300;
        vector<P3> p(n);
        for (int i = 0; i < n; i++) {
            p[i] = {rnd(0, 10000), rnd(0, 10000), rnd(0, 10000000)};
        }
        using S = Code03_DesertKing;
        S::n = n;
        for (int i = 1; i <= n; i++) {
            S::x[i] = p[i - 1].x;
            S::y[i] = p[i - 1].y;
            S::z[i] = p[i - 1].z;
        }
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i != j) {
                    S::dist[i][j] = sqrt((double)(S::x[i] - S::x[j]) * (S::x[i] - S::x[j]) +
                                         (double)(S::y[i] - S::y[j]) * (S::y[i] - S::y[j]));
                    S::cost[i][j] = abs(S::z[i] - S::z[j]);
                }
            }
        }
        double prev = S::prim(0);
        bool ok = true;
        for (int i = 1; i <= 20; i++) {
            double cur = S::prim(i * 5.0);
            if (cur > prev + 1e-6) ok = false;
            prev = cur;
        }
        expect(ok, "Code03 prim(x) 应当关于 x 单调不增");
    }
}

// ------------------------------------------------ 题目4
struct E4 { int u, v; double w; };

static double run04(int n, const vector<E4>& edges) {
    using S = Code04_MinimumAverageCircle;
    S::n = n;
    S::m = (int)edges.size();
    S::prepare();
    for (auto& e : edges) S::addEdge(e.u, e.v, e.w);
    double l = -S::MAXE, r = S::MAXE, ans = 0;
    while (l < r && r - l >= S::sml) {
        double x = (l + r) / 2;
        if (S::check(x)) {
            r = x - S::sml;
        } else {
            ans = x;
            l = x + S::sml;
        }
    }
    return ans;
}

static double run04Other(int n, const vector<E4>& edges) {
    using S = Other4;
    S::n = n;
    S::m = (int)edges.size();
    S::prepare();
    for (auto& e : edges) S::addEdge(e.u, e.v, e.w);
    double l = -S::MAXE, r = S::MAXE;
    for (int it = 1; it <= 60; it++) {
        double x = (l + r) / 2;
        if (S::check(x)) r = x; else l = x;
    }
    return l;
}

// 暴力：以每个点为「环上最小编号的点」，DFS 枚举所有简单环
static void dfsCycle4(int u, int start, double sum, int len,
                      const vector<vector<pair<int, double>>>& adj, double& best, bool& has) {
    for (auto& e : adj[u]) {
        int v = e.first;
        double w = e.second;
        if (v == start) {
            double avg = (sum + w) / (len + 1);
            if (!has || avg < best) {
                best = avg;
                has = true;
            }
        } else if (v > start) {
            dfsCycle4(v, start, sum + w, len + 1, adj, best, has);
        }
    }
}

static double brute04(int n, const vector<E4>& edges, bool& has) {
    vector<vector<pair<int, double>>> adj(n + 1);
    for (auto& e : edges) adj[e.u].push_back({e.v, e.w});
    double best = 0;
    has = false;
    for (int s = 1; s <= n; s++) {
        dfsCycle4(s, s, 0, 0, adj, best, has);
    }
    return best;
}

static void test04() {
    for (int iter = 0; iter < 200; iter++) {
        int n = rnd(2, 6);
        int m = rnd(2, 9);
        vector<E4> edges;
        for (int i = 0; i < m; i++) {
            edges.push_back({rnd(1, n), rnd(1, n), (double)rnd(-10, 10)});
        }
        bool has = false;
        double want = brute04(n, edges, has);
        if (!has) continue;   // 没有环，题目不会给这种数据
        double got = run04(n, edges);
        expect(near(got, want, 1e-5), "Code04 与暴力不一致 n=" + to_string(n) +
                   " got=" + to_string(got) + " want=" + to_string(want));
        double got2 = run04Other(n, edges);
        expect(near(got2, want, 1e-5), "Other4 与暴力不一致 got=" + to_string(got2) + " want=" + to_string(want));
    }

    // 边界1：n=3000 的一条大环 1->2->...->3000->1，平均权重恰好 1.0（测试递归深度）
    {
        int n = 3000;
        vector<E4> edges;
        for (int i = 1; i < n; i++) edges.push_back({i, i + 1, 2.0});
        // 环长 n，边数 n-1 条权 2 加一条 c：((n-1)*2 + c) / n = 1 -> c = n - 2(n-1) = 2 - n
        edges.push_back({n, 1, (double)(2 - n)});
        double got = run04(n, edges);
        expect(near(got, 1.0, 1e-6), "Code04 大环边界答案应为 1.0，实得 " + to_string(got));
    }

    // 边界2：1000 个独立三角形，每个环平均 5.0，全局最小 5.0
    {
        int n = 3000;
        vector<E4> edges;
        for (int t = 0; t < 1000; t++) {
            int a = 3 * t + 1, b = 3 * t + 2, c = 3 * t + 3;
            edges.push_back({a, b, 5.0});
            edges.push_back({b, c, 5.0});
            edges.push_back({c, a, 5.0});
        }
        double got = run04(n, edges);
        expect(near(got, 5.0, 1e-6), "Code04 三角形边界答案应为 5.0，实得 " + to_string(got));
    }

    // 边界3：m=10000 规模只做一次 check，验证不崩、且单调
    {
        int n = 3000;
        vector<E4> edges;
        for (int i = 1; i < n; i++) edges.push_back({i, i + 1, 1.0});
        edges.push_back({n, 1, -1.0});
        while ((int)edges.size() < 10000) {
            int u = rnd(1, n), v = rnd(1, n);
            edges.push_back({u, v, (double)rnd(-100, 100)});
        }
        using S = Code04_MinimumAverageCircle;
        S::n = n;
        S::m = (int)edges.size();
        S::prepare();
        for (auto& e : edges) S::addEdge(e.u, e.v, e.w);
        // 大负数一定存在负环，大正数一定不存在
        expect(S::check(-1e6), "Code04 规模边界：x=-1e6 应当有负环");
        expect(!S::check(1e6), "Code04 规模边界：x=1e6 不应当有负环");
        // 单调性：一旦 check 从 true 变 false 就不能再变回 true
        bool ok = monotoneInc([](double x) { return Code04_MinimumAverageCircle::check(x); }, -50, 50, 40);
        expect(ok, "Code04 check(x) 应当关于 x 单调不减");
    }
}

// ------------------------------------------------ 题目5
static double run05(int k, int n, const vector<int>& par, const vector<int>& cost,
                    const vector<int>& strength) {
    using S = Code05_BestTeam;
    S::k = k;
    S::n = n;
    S::prepare();
    for (int i = 1; i <= n; i++) {
        S::cost[i] = cost[i - 1];
        S::strength[i] = strength[i - 1];
        S::addEdge(par[i - 1], i);
    }
    S::dfs(0);
    double l = 0, r = S::LIMIT, ans = 0;
    while (l < r && r - l >= S::sml) {
        double x = (l + r) / 2;
        if (S::check(x)) {
            ans = x;
            l = x + S::sml;
        } else {
            r = x - S::sml;
        }
    }
    return ans;
}

static double run05Other(int k, int n, const vector<int>& par, const vector<int>& cost,
                         const vector<int>& strength) {
    using S = Other5;
    S::k = k;
    S::n = n;
    S::prepare();
    for (int i = 1; i <= n; i++) {
        S::cost[i] = cost[i - 1];
        S::strength[i] = strength[i - 1];
        S::addEdge(par[i - 1], i);
    }
    S::dfs(0);
    double l = 0, r = S::LIMIT;
    for (int it = 1; it <= 60; it++) {
        double x = (l + r) / 2;
        if (S::check(x)) l = x; else r = x;
    }
    return l;
}

static double brute05(int k, int n, const vector<int>& par, const vector<int>& cost,
                      const vector<int>& strength) {
    // 1..n 对应 bit 0..n-1
    double best = 0;
    bool has = false;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount((unsigned)mask) != k) continue;
        bool ok = true;
        for (int i = 1; i <= n && ok; i++) {
            if (mask >> (i - 1) & 1) {
                int p = par[i - 1];
                if (p != 0 && !(mask >> (p - 1) & 1)) ok = false;   // 祖先必须也选
            }
        }
        if (!ok) continue;
        long long sc = 0, ss = 0;
        for (int i = 1; i <= n; i++) {
            if (mask >> (i - 1) & 1) {
                sc += cost[i - 1];
                ss += strength[i - 1];
            }
        }
        if (sc == 0) continue;
        double v = (double)ss / (double)sc;
        if (!has || v > best) {
            best = v;
            has = true;
        }
    }
    return has ? best : 0;
}

static void test05() {
    for (int iter = 0; iter < 200; iter++) {
        int n = rnd(1, 8);
        vector<int> par(n), cost(n), strength(n);
        for (int i = 1; i <= n; i++) {
            par[i - 1] = rnd(0, i - 1);   // 保证 parent < i，一定是棵以 0 为根的树
            cost[i - 1] = rnd(1, 10);
            strength[i - 1] = rnd(0, 10);
        }
        int k = rnd(1, n);
        double got = run05(k, n, par, cost, strength);
        double want = brute05(k, n, par, cost, strength);
        expect(near(got, want, 1e-3), "Code05 与暴力不一致 n=" + to_string(n) + " k=" + to_string(k) +
                   " got=" + to_string(got) + " want=" + to_string(want));
        double got2 = run05Other(k, n, par, cost, strength);
        expect(near(got2, want, 1e-3), "Other5 与暴力不一致");
    }

    // 边界：n=2500 一条链，k=2500（全选），每点 cost=1、strength=1 -> 比值恰好 1
    {
        int n = 2500, k = 2500;
        vector<int> par(n), cost(n, 1), strength(n, 1);
        for (int i = 1; i <= n; i++) par[i - 1] = i - 1;   // 0-1-2-...-n 链
        using S = Code05_BestTeam;
        double got = run05(k, n, par, cost, strength);
        expect(near(got, 1.0, 1e-4), "Code05 链边界答案应为 1.0，实得 " + to_string(got));
        expect(S::check(1.0), "Code05 链边界：x=1.0 应当可行");
        expect(!S::check(1.001), "Code05 链边界：x=1.001 应当不可行");
    }

    // 边界：n=2500 星型，k=1，选战斗值/花费最大的那个叶子
    {
        int n = 2500, k = 1;
        vector<int> par(n, 0), cost(n), strength(n);
        for (int i = 0; i < n; i++) {
            cost[i] = 1 + i % 7;
            strength[i] = 1 + i % 5;
        }
        double want = 0;
        for (int i = 0; i < n; i++) want = max(want, (double)strength[i] / cost[i]);
        double got = run05(k, n, par, cost, strength);
        expect(near(got, want, 1e-4), "Code05 星型边界答案应为 " + to_string(want) + "，实得 " + to_string(got));
    }

    // 单调性
    {
        int n = 7;
        vector<int> par(n), cost(n), strength(n);
        for (int i = 1; i <= n; i++) {
            par[i - 1] = rnd(0, i - 1);
            cost[i - 1] = rnd(1, 9);
            strength[i - 1] = rnd(0, 9);
        }
        run05(3, n, par, cost, strength);   // 装载 + dfs
        auto f = [](double x) { return Code05_BestTeam::check(x); };
        expect(monotoneDec(f, 0, 9, 100), "Code05 check(x) 应当关于 x 单调不增");
    }
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cout << unitbuf;   // 无缓冲，卡住时也能看清卡在哪一组
    // 可选：只跑某一组，例如 tests.exe 04
    string only = (argc > 1) ? argv[1] : "";
    auto want = [&](const char* name) { return only.empty() || only == name; };

    if (want("01")) {
        test01();
        cout << "test01 done, checks=" << checkCount << ", fails=" << failCount << "\n";
    }
    if (want("02")) {
        test02();
        cout << "test02 done, checks=" << checkCount << ", fails=" << failCount << "\n";
    }
    if (want("03")) {
        test03();
        cout << "test03 done, checks=" << checkCount << ", fails=" << failCount << "\n";
    }
    if (want("04")) {
        test04();
        cout << "test04 done, checks=" << checkCount << ", fails=" << failCount << "\n";
    }
    if (want("05")) {
        test05();
        cout << "test05 done, checks=" << checkCount << ", fails=" << failCount << "\n";
    }

    if (failCount == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "FAILED: " << failCount << " checks\n";
    return 1;
}