// class171 的测试工具：暴力对拍 + 随机数据生成
// 用法：
//   tests.exe gen <moo|robots|seq|mis|cute|treasure> <n> <seed>   > in.txt
//   tests.exe brute <moo|robots|seq|mis|cute|treasure>            < in.txt
// 暴力解全部是 O(n^2) / O(n^2 * 方案数) 的直白写法，用来验证 12 个 CDQ 实现。

#include <bits/stdc++.h>

using namespace std;

static mt19937 rng;

static int rnd(int lo, int hi) {
    return (int)(rng() % (unsigned)(hi - lo + 1)) + lo;
}

// ---------------- 随机数据生成 ----------------

static void genMoo(int n) {
    int R = n <= 12 ? max(2, n) : 50000;
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d %d\n", rnd(1, R), rnd(1, R));
}

static void genRobots(int n) {
    int small = n <= 12;
    int k = small ? rnd(0, 3) : rnd(0, 20);
    printf("%d %d\n", n, k);
    int R = small ? max(2, n) : 1000000000;
    int Rq = small ? max(2, 3 * k + 2) : 1000000000;
    for (int i = 0; i < n; i++) printf("%d %d %d\n", rnd(0, R), rnd(0, R), rnd(0, Rq));
}

static void genSeq(int n) {
    int small = n <= 12;
    int m = small ? rnd(0, 5) : n;
    printf("%d %d\n", n, m);
    int R = small ? max(2, n) : 100000;
    for (int i = 0; i < n; i++) printf("%d%c", rnd(1, R), i + 1 == n ? '\n' : ' ');
    for (int i = 0; i < m; i++) printf("%d %d\n", rnd(1, n), rnd(1, R));
}

static void genMis(int n) {
    int R = n <= 12 ? max(2, n) : 1000000000;
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%d %d\n", rnd(1, R), rnd(1, R));
}

static void genCute(int n) {
    int small = n <= 12;
    int R = small ? 3 : 100000;
    int RV = small ? 50 : 1000000000;
    printf("%d\n", n);
    for (int i = 0; i < n; i++)
        printf("%d %d %d %d %d\n", rnd(-R, R), rnd(-R, R), rnd(-R, R), rnd(-R, R), rnd(-RV, RV));
}

static void genTreasure(int n) {
    int small = n <= 12;
    int R = small ? max(2, n) : 1000000000;
    printf("%d %d\n", n, small ? 5 : n);
    for (int i = 0; i < n; i++)
        printf("%d %d %d %d %d\n", rnd(1, R), rnd(1, R), rnd(1, R), rnd(1, R), rnd(1, R));
}

// ---------------- 暴力解 ----------------

// 奶牛音量和
static void bruteMoo() {
    int n;
    if (scanf("%d", &n) != 1) return;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; i++) scanf("%d %d", &a[i].first, &a[i].second);
    long long ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            long long v = max(a[i].first, a[j].first);
            ans += v * (long long)llabs((long long)a[i].second - a[j].second);
        }
    printf("%lld\n", ans);
}

// 机器人聊天对
static void bruteRobots() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return;
    vector<long long> x(n), y(n), q(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld %lld", &x[i], &y[i], &q[i]);
    long long ans = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            long long d = llabs(x[i] - x[j]);
            if (d > min(y[i], y[j])) continue;
            if (llabs(q[i] - q[j]) > k) continue;
            ans++;
        }
    printf("%lld\n", ans);
}

// 序列：直接按「所有可能局面下都不下降」这一原始定义枚举所有局面判安全
static void bruteSeq() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return;
    vector<int> v(n);
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);
    vector<vector<int>> scen;
    scen.push_back(v);
    for (int i = 0; i < m; i++) {
        int idx, val;
        scanf("%d %d", &idx, &val);
        --idx;
        vector<int> t = v;
        t[idx] = val;
        scen.push_back(t);
    }
    int s = (int)scen.size();
    vector<vector<char>> safe(n, vector<char>(n, 0));
    for (int j = 0; j < n; j++)
        for (int i = j + 1; i < n; i++) {
            char ok = 1;
            for (int t = 0; t < s && ok; t++)
                if (scen[t][j] > scen[t][i]) ok = 0;
            safe[j][i] = ok;
        }
    vector<int> dp(n, 1);
    int ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (safe[j][i]) dp[i] = max(dp[i], dp[j] + 1);
        ans = max(ans, dp[i]);
    }
    printf("%d\n", ans);
}

// 拦截导弹：两趟 O(n^2) 求 f/g 与方案数
static void bruteMis() {
    int n;
    if (scanf("%d", &n) != 1) return;
    vector<long long> h(n), v(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &h[i], &v[i]);

    vector<int> f(n, 1), g(n, 1);
    vector<long double> cf(n, 1.0L), cg(n, 1.0L);
    for (int i = 0; i < n; i++) {
        int best = 0;
        long double sum = 0;
        for (int j = 0; j < i; j++)
            if (h[j] >= h[i] && v[j] >= v[i]) {
                if (f[j] > best) best = f[j], sum = cf[j];
                else if (f[j] == best) sum += cf[j];
            }
        if (best > 0) f[i] = best + 1, cf[i] = sum;
    }
    for (int i = n - 1; i >= 0; i--) {
        int best = 0;
        long double sum = 0;
        for (int j = i + 1; j < n; j++)
            if (h[j] <= h[i] && v[j] <= v[i]) {
                if (g[j] > best) best = g[j], sum = cg[j];
                else if (g[j] == best) sum += cg[j];
            }
        if (best > 0) g[i] = best + 1, cg[i] = sum;
    }
    int len = 0;
    for (int i = 0; i < n; i++) len = max(len, f[i]);
    long double total = 0;
    for (int i = 0; i < n; i++)
        if (f[i] == len) total += cf[i];

    printf("%d\n", len);
    for (int i = 0; i < n; i++) {
        if (f[i] + g[i] - 1 < len) {
            printf("0 ");
        } else {
            printf("%.5f ", (double)(cf[i] * cg[i] / total));
        }
    }
    printf("\n");
}

// 四维分组：返回 (a,b,c,d) 和收益
struct Quad {
    int a, b, c, d;
    long long v;
    bool operator<(const Quad& o) const {
        if (a != o.a) return a < o.a;
        if (b != o.b) return b < o.b;
        if (c != o.c) return c < o.c;
        return d < o.d;
    }
};

struct Agg {
    long long sumPos = 0; // 正收益之和
    long long sumAll = 0; // 全部收益之和
    long long mx = LLONG_MIN;
};

static void readQuads(int n, bool treasureLike, vector<Quad>& g) {
    map<tuple<int, int, int, int>, Agg> mp;
    for (int i = 0; i < n; i++) {
        int a, b, c, d;
        long long v;
        scanf("%d %d %d %d %lld", &a, &b, &c, &d, &v);
        auto& e = mp[make_tuple(a, b, c, d)];
        if (v > 0) e.sumPos += v;
        e.sumAll += v;
        e.mx = max(e.mx, v);
    }
    for (auto& kv : mp) {
        Quad q;
        tie(q.a, q.b, q.c, q.d) = kv.first;
        // 四维全同时：全正就全拿（sumPos 必 > 0）；全不正就拿最好的那个
        q.v = treasureLike ? kv.second.sumAll : (kv.second.sumPos > 0 ? kv.second.sumPos : kv.second.mx);
        g.push_back(q);
    }
    sort(g.begin(), g.end());
}

// 德丽莎：最大权链（至少打一只）
static void bruteCute() {
    int n;
    if (scanf("%d", &n) != 1) return;
    vector<Quad> g;
    readQuads(n, false, g);
    int m = (int)g.size();
    vector<long long> dp(m);
    long long ans = LLONG_MIN;
    for (int i = 0; i < m; i++) {
        long long best = 0;
        for (int j = 0; j < i; j++)
            if (g[j].a <= g[i].a && g[j].b <= g[i].b && g[j].c <= g[i].c && g[j].d <= g[i].d)
                best = max(best, dp[j]);
        dp[i] = g[i].v + best;
        ans = max(ans, dp[i]);
    }
    printf("%lld\n", ans);
}

// 寻找宝藏：最大权链 + 方案数
static void bruteTreasure() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return;
    (void)m;
    vector<Quad> g;
    readQuads(n, true, g);
    int cntNode = (int)g.size();
    const long long MOD = 998244353;
    vector<long long> dp(cntNode);
    vector<long long> ways(cntNode);
    for (int i = 0; i < cntNode; i++) {
        long long best = LLONG_MIN;
        for (int j = 0; j < i; j++)
            if (g[j].a <= g[i].a && g[j].b <= g[i].b && g[j].c <= g[i].c && g[j].d <= g[i].d)
                best = max(best, dp[j]);
        if (best == LLONG_MIN) {
            dp[i] = g[i].v;
            ways[i] = 1;
        } else {
            dp[i] = g[i].v + best;
            long long s = 0;
            for (int j = 0; j < i; j++)
                if (g[j].a <= g[i].a && g[j].b <= g[i].b && g[j].c <= g[i].c && g[j].d <= g[i].d &&
                    dp[j] == best) {
                    s = (s + ways[j]) % MOD;
                }
            ways[i] = s;
        }
    }
    long long best = 0, total = 0;
    for (int i = 0; i < cntNode; i++) best = max(best, dp[i]);
    for (int i = 0; i < cntNode; i++)
        if (dp[i] == best) total = (total + ways[i]) % MOD;
    printf("%lld\n%lld\n", best, total);
}

int main(int argc, char** argv) {
    string action = argc > 1 ? argv[1] : "";
    string mode = argc > 2 ? argv[2] : "";

    if (action == "gen") {
        int n = argc > 3 ? atoi(argv[3]) : 10;
        rng.seed(argc > 4 ? (unsigned)atoi(argv[4]) : 1u);
        if (mode == "moo") genMoo(n);
        else if (mode == "robots") genRobots(n);
        else if (mode == "seq") genSeq(n);
        else if (mode == "mis") genMis(n);
        else if (mode == "cute") genCute(n);
        else if (mode == "treasure") genTreasure(n);
        return 0;
    }
    if (action == "brute") {
        if (mode == "moo") bruteMoo();
        else if (mode == "robots") bruteRobots();
        else if (mode == "seq") bruteSeq();
        else if (mode == "mis") bruteMis();
        else if (mode == "cute") bruteCute();
        else if (mode == "treasure") bruteTreasure();
        return 0;
    }
    fprintf(stderr, "usage: tests.exe gen|brute <mode> [n] [seed]\n");
    return 1;
}