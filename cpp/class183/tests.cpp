// ============================================================
// 第 183 集 静态点分治-上 · tests.cpp
// 用途：7 道题 × 2 个版本 与 暴力 对拍；并生成 7 组 E2E 输入/期望文件
// 编译：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
// 运行：tests.exe            （对拍）
//       tests.exe e2e        （对拍后写 p2634.in/.ans ... p6626.in/.ans）
// 说明：tests.exe 的 E2E 输入用 cmd 重定向喂给各题 exe 即可验 main 与读入。
// ============================================================
#define NO_MAIN
#include "Code01_Ratio1.cpp"
#include "Code01_Ratio2.cpp"
#include "Code02_Exist1.cpp"
#include "Code02_Exist2.cpp"
#include "Code03_Race1.cpp"
#include "Code03_Race2.cpp"
#include "Code04_Tree1.cpp"
#include "Code04_Tree2.cpp"
#include "Code05_CloseVertices1.cpp"
#include "Code05_CloseVertices2.cpp"
#include "Code06_Maschera1.cpp"
#include "Code06_Maschera2.cpp"
#include "Code07_Message1.cpp"
#include "Code07_Message2.cpp"

#include <random>

// ---------------- 暴力 ----------------
static const int BN = 16;
struct E { int u, v, w; };
static vector<pair<int, int>> bg[BN];
static int bd[BN][BN], be[BN][BN], bm[BN][BN];

static void buildBrute(int n, const vector<E>& es) {
    for (int i = 0; i <= n; i++) bg[i].clear();
    for (const E& e : es) {
        bg[e.u].push_back({e.v, e.w});
        bg[e.v].push_back({e.u, e.w});
    }
    for (int s = 1; s <= n; s++) {
        for (int t = 1; t <= n; t++) {
            bd[s][t] = -1;
            be[s][t] = 0;
            bm[s][t] = 0;
        }
        // (v, fa, dis, edge, maxw)
        vector<array<int, 5>> st;
        st.push_back({s, 0, 0, 0, 0});
        while (!st.empty()) {
            auto cur = st.back();
            st.pop_back();
            int v = cur[0], fa = cur[1], d = cur[2], e = cur[3], mx = cur[4];
            bd[s][v] = d;
            be[s][v] = e;
            bm[s][v] = mx;
            for (auto& nx : bg[v]) {
                if (nx.first != fa) {
                    st.push_back({nx.first, v, d + nx.second, e + 1, max(mx, nx.second)});
                }
            }
        }
    }
}

static int failures = 0;
static int checks = 0;

static void check(const char* name, int seed, long long got, long long want) {
    checks++;
    if (got != want) {
        failures++;
        printf("FAIL %-24s seed=%d got=%lld want=%lld\n", name, seed, got, want);
    }
}

template <class C>
static void fresh(int n) {
    C::n = n;
    C::cntg = 0;
    for (int i = 0; i <= n + 1; i++) {
        C::head[i] = 0;
        C::vis[i] = false;
        C::siz[i] = 0;
    }
}

static vector<E> genTree(mt19937& rng, int n, int maxw) {
    vector<E> es;
    for (int i = 2; i <= n; i++) {
        int p = 1 + (int) (rng() % (i - 1));
        int w = (int) (rng() % (maxw + 1));
        es.push_back({p, i, w});
    }
    return es;
}

template <class C>
static void buildC(int n, const vector<E>& es) {
    fresh<C>(n);
    for (const E& e : es) {
        C::addEdge(e.u, e.v, e.w);
        C::addEdge(e.v, e.u, e.w);
    }
}

// ---------------- 各题对拍 ----------------
static void testRatio() {
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed);
        int n = 1 + (int) (rng() % 8);
        vector<E> es = genTree(rng, n, 4);
        buildBrute(n, es);
        long long num = 0;
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++)
                if (bd[u][v] % 3 == 0) num++;
        long long den = (long long) n * n;
        long long g = std::gcd(num, den);
        num /= g;
        den /= g;

        buildC<Code01_Ratio1>(n, es);
        int a1 = Code01_Ratio1::solve(Code01_Ratio1::getCentroid(1, 0));
        int b1 = n * n, c1 = std::gcd(a1, b1);
        a1 /= c1;
        b1 /= c1;
        check("P2634-v1", seed, a1 * 1000000 + b1, num * 1000000 + den);

        buildC<Code01_Ratio2>(n, es);
        int a2 = Code01_Ratio2::solve(Code01_Ratio2::getCentroid(1, 0));
        int b2 = n * n, c2 = std::gcd(a2, b2);
        a2 /= c2;
        b2 /= c2;
        check("P2634-v2", seed, a2 * 1000000 + b2, num * 1000000 + den);
    }
}

static void testExist() {
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed * 7 + 1);
        int n = 1 + (int) (rng() % 8);
        int m = 1 + (int) (rng() % 5);
        vector<E> es = genTree(rng, n, 4);
        buildBrute(n, es);
        int qs[8];
        // 题目保证 1 <= k，k=0 时 (u,u) 这种自身点对不在点分治统计范围内，故取 1..12
        for (int i = 0; i < m; i++) qs[i] = 1 + (int) (rng() % 12);

        for (int ver = 0; ver < 2; ver++) {
            int got[8] = {0};
            if (ver == 0) {
                buildC<Code02_Exist1>(n, es);
                Code02_Exist1::m = m;
                Code02_Exist1::maxk = 0;
                for (int i = 1; i <= m; i++) {
                    Code02_Exist1::query[i] = qs[i - 1];
                    Code02_Exist1::ans[i] = false;
                    Code02_Exist1::maxk = max(Code02_Exist1::maxk, qs[i - 1]);
                }
                Code02_Exist1::solve(Code02_Exist1::getCentroid(1, 0));
                for (int i = 1; i <= m; i++) got[i - 1] = Code02_Exist1::ans[i];
            } else {
                buildC<Code02_Exist2>(n, es);
                Code02_Exist2::m = m;
                Code02_Exist2::maxk = 0;
                for (int i = 1; i <= m; i++) {
                    Code02_Exist2::query[i] = qs[i - 1];
                    Code02_Exist2::ans[i] = false;
                    Code02_Exist2::maxk = max(Code02_Exist2::maxk, qs[i - 1]);
                }
                Code02_Exist2::solve(Code02_Exist2::getCentroid(1, 0));
                for (int i = 1; i <= m; i++) got[i - 1] = Code02_Exist2::ans[i];
            }
            for (int i = 0; i < m; i++) {
                int want = 0;
                for (int u = 1; u <= n && !want; u++)
                    for (int v = 1; v <= n && !want; v++)
                        if (bd[u][v] == qs[i]) want = 1;
                check(ver == 0 ? "P3806-v1" : "P3806-v2", seed, got[i], want);
            }
        }
    }
}

static void testRace() {
    std::fill(Code03_Race1::dp, Code03_Race1::dp + Code03_Race1::MAXK, Code03_Race1::INF);
    std::fill(Code03_Race2::dp, Code03_Race2::dp + Code03_Race2::MAXK, Code03_Race2::INF);
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed * 13 + 5);
        int n = 1 + (int) (rng() % 8);
        vector<E> es = genTree(rng, n, 4);
        buildBrute(n, es);
        int k = (int) (rng() % 10);
        int want = 1000000000;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (bd[u][v] == k) want = min(want, be[u][v]);
        if (want == 1000000000) want = -1;

        buildC<Code03_Race1>(n, es);
        Code03_Race1::k = k;
        int g1 = Code03_Race1::solve(Code03_Race1::getCentroid(1, 0));
        if (g1 >= Code03_Race1::INF) g1 = -1;
        check("P4149-v1", seed, g1, want);

        buildC<Code03_Race2>(n, es);
        Code03_Race2::k = k;
        int g2 = Code03_Race2::solve(Code03_Race2::getCentroid(1, 0));
        if (g2 >= Code03_Race2::INF) g2 = -1;
        check("P4149-v2", seed, g2, want);
    }
}

static void testTree() {
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed * 17 + 3);
        int n = 1 + (int) (rng() % 8);
        vector<E> es = genTree(rng, n, 4);
        buildBrute(n, es);
        int k = (int) (rng() % 12);
        long long want = 0;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (bd[u][v] <= k) want++;

        buildC<Code04_Tree1>(n, es);
        Code04_Tree1::k = k;
        check("P4178-v1", seed, Code04_Tree1::solve(Code04_Tree1::getCentroid(1, 0)), want);

        buildC<Code04_Tree2>(n, es);
        Code04_Tree2::k = k;
        check("P4178-v2", seed, Code04_Tree2::solve(Code04_Tree2::getCentroid(1, 0)), want);
    }
}

static void testClose() {
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed * 19 + 7);
        int n = 1 + (int) (rng() % 8);
        vector<E> es = genTree(rng, n, 4);
        buildBrute(n, es);
        int limitl = 1 + (int) (rng() % 4);
        int limitw = (int) (rng() % 12);
        long long want = 0;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (bd[u][v] <= limitw && be[u][v] <= limitl) want++;

        // 输入按父节点给，测试里仍然用无向边建
        buildC<Code05_CloseVertices1>(n, es);
        Code05_CloseVertices1::limitl = limitl;
        Code05_CloseVertices1::limitw = limitw;
        check("CF293E-v1", seed,
              Code05_CloseVertices1::solve(Code05_CloseVertices1::getCentroid(1, 0)), want);

        buildC<Code05_CloseVertices2>(n, es);
        Code05_CloseVertices2::limitl = limitl;
        Code05_CloseVertices2::limitw = limitw;
        check("CF293E-v2", seed,
              Code05_CloseVertices2::solve(Code05_CloseVertices2::getCentroid(1, 0)), want);
    }
}

static void testMaschera() {
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed * 23 + 11);
        int n = 1 + (int) (rng() % 8);
        vector<E> es = genTree(rng, n, 5);
        buildBrute(n, es);
        int l = 1 + (int) (rng() % 3);
        int r = l + (int) (rng() % 3);
        long long want = 0;
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++)
                if (u != v && be[u][v] >= l && be[u][v] <= r) want += bm[u][v];

        buildC<Code06_Maschera1>(n, es);
        Code06_Maschera1::l = l;
        Code06_Maschera1::r = r;
        long long g1 = Code06_Maschera1::solve(Code06_Maschera1::getCentroid(1, 0)) << 1;
        check("P5351-v1", seed, g1, want);

        buildC<Code06_Maschera2>(n, es);
        Code06_Maschera2::l = l;
        Code06_Maschera2::r = r;
        long long g2 = Code06_Maschera2::solve(Code06_Maschera2::getCentroid(1, 0)) << 1;
        check("P5351-v2", seed, g2, want);
    }
}

static void testMessage() {
    for (int seed = 1; seed <= 300; seed++) {
        mt19937 rng(seed * 29 + 13);
        int n = 1 + (int) (rng() % 8);
        int m = 1 + (int) (rng() % 5);
        vector<E> es = genTree(rng, n, 1);
        // 消息传递边权恒为 1，算法内部按「边数」加 1，所以把随机抽到的 0 权也归成 1
        for (E& e : es) e.w = 1;
        buildBrute(n, es);
        int qx[8], qk[8];
        for (int i = 0; i < m; i++) {
            qx[i] = 1 + (int) (rng() % n);
            qk[i] = (int) (rng() % n);
        }
        for (int ver = 0; ver < 2; ver++) {
            long long got[8];
            if (ver == 0) {
                Code07_Message1::n = n;
                Code07_Message1::m = m;
                Code07_Message1::prepare();
                for (const E& e : es) {
                    Code07_Message1::addEdge(e.u, e.v);
                    Code07_Message1::addEdge(e.v, e.u);
                }
                for (int i = 1; i <= m; i++) Code07_Message1::addQuery(qx[i - 1], qk[i - 1], i);
                Code07_Message1::solve(Code07_Message1::getCentroid(1, 0));
                for (int i = 1; i <= m; i++) got[i - 1] = Code07_Message1::ans[i];
            } else {
                Code07_Message2::n = n;
                Code07_Message2::m = m;
                Code07_Message2::prepare();
                for (const E& e : es) {
                    Code07_Message2::addEdge(e.u, e.v);
                    Code07_Message2::addEdge(e.v, e.u);
                }
                for (int i = 1; i <= m; i++) Code07_Message2::addQuery(qx[i - 1], qk[i - 1], i);
                Code07_Message2::solve(Code07_Message2::getCentroid(1, 0));
                for (int i = 1; i <= m; i++) got[i - 1] = Code07_Message2::ans[i];
            }
            for (int i = 0; i < m; i++) {
                long long want = 0;
                for (int v = 1; v <= n; v++)
                    if (bd[qx[i]][v] == qk[i]) want++;
                check(ver == 0 ? "P6626-v1" : "P6626-v2", seed, got[i], want);
            }
        }
    }
}

// ---------------- E2E 输入/期望 ----------------
static void genE2E() {
    // 固定一棵 8 点树，边权含 0，便于同时覆盖 0 权与多版本
    const int n = 8;
    vector<E> es = {{1, 2, 2}, {2, 3, 0}, {2, 4, 3}, {4, 5, 1}, {5, 6, 2}, {4, 7, 0}, {7, 8, 3}};
    buildBrute(n, es);

    auto writeIn = [](const char* path, const vector<int>& v) {
        FILE* f = fopen(path, "w");
        for (int x : v) fprintf(f, "%d ", x);
        fprintf(f, "\n");
        fclose(f);
    };
    auto writeText = [](const char* path, const string& s) {
        FILE* f = fopen(path, "w");
        fputs(s.c_str(), f);
        fclose(f);
    };

    // P2634
    {
        vector<int> in = {n};
        for (const E& e : es) { in.push_back(e.u); in.push_back(e.v); in.push_back(e.w); }
        writeIn("p2634.in", in);
        long long num = 0;
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++)
                if (bd[u][v] % 3 == 0) num++;
        long long den = (long long) n * n, g = std::gcd(num, den);
        writeText("p2634.ans", to_string(num / g) + "/" + to_string(den / g) + "\n");
    }
    // P3806
    {
        int qs[] = {0, 2, 5, 1234};
        int m = 4;
        vector<int> in = {n, m};
        for (const E& e : es) { in.push_back(e.u); in.push_back(e.v); in.push_back(e.w); }
        for (int q : qs) in.push_back(q);
        writeIn("p3806.in", in);
        string s;
        for (int q : qs) {
            int ok = 0;
            for (int u = 1; u <= n; u++)
                for (int v = 1; v <= n; v++)
                    if (bd[u][v] == q) ok = 1;
            s += ok ? "AYE\n" : "NAY\n";
        }
        writeText("p3806.ans", s);
    }
    // P4149（输入 0-based）
    {
        int k = 5;
        vector<int> in = {n, k};
        for (const E& e : es) { in.push_back(e.u - 1); in.push_back(e.v - 1); in.push_back(e.w); }
        writeIn("p4149.in", in);
        int best = 1000000000;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (bd[u][v] == k) best = min(best, be[u][v]);
        writeText("p4149.ans", to_string(best == 1000000000 ? -1 : best) + "\n");
    }
    // P4178
    {
        int k = 6;
        vector<int> in = {n};
        for (const E& e : es) { in.push_back(e.u); in.push_back(e.v); in.push_back(e.w); }
        in.push_back(k);
        writeIn("p4178.in", in);
        long long ans = 0;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (bd[u][v] <= k) ans++;
        writeText("p4178.ans", to_string(ans) + "\n");
    }
    // CF293E（父节点形式）
    {
        int limitl = 3, limitw = 6;
        vector<int> in = {n, limitl, limitw};
        for (const E& e : es) { in.push_back(e.u); in.push_back(e.w); } // i=2..n 顺序恰好是 1..7
        writeIn("p293e.in", in);
        long long ans = 0;
        for (int u = 1; u <= n; u++)
            for (int v = u + 1; v <= n; v++)
                if (bd[u][v] <= limitw && be[u][v] <= limitl) ans++;
        writeText("p293e.ans", to_string(ans) + "\n");
    }
    // P5351
    {
        int l = 1, r = 3;
        vector<int> in = {n, l, r};
        for (const E& e : es) { in.push_back(e.u); in.push_back(e.v); in.push_back(e.w); }
        writeIn("p5351.in", in);
        long long ans = 0;
        for (int u = 1; u <= n; u++)
            for (int v = 1; v <= n; v++)
                if (u != v && be[u][v] >= l && be[u][v] <= r) ans += bm[u][v];
        writeText("p5351.ans", to_string(ans) + "\n");
    }
    // P6626（两组数据）
    {
        vector<int> in = {2};
        // 第一组：同一棵树
        in.push_back(n);
        in.push_back(4);
        for (const E& e : es) { in.push_back(e.u); in.push_back(e.v); }
        int qx[] = {1, 2, 4, 7}, qk[] = {0, 2, 3, 1};
        for (int i = 0; i < 4; i++) { in.push_back(qx[i]); in.push_back(qk[i]); }
        // 第二组：一条 3 点链
        in.push_back(3);
        in.push_back(2);
        in.push_back(1); in.push_back(2);
        in.push_back(2); in.push_back(3);
        in.push_back(2); in.push_back(1);
        in.push_back(3); in.push_back(3);
        writeIn("p6626.in", in);

        string s;
        for (int i = 0; i < 4; i++) {
            // 消息传递按「边数」算距离，这里用 be（边数）而不是 bd（带权距离）
            int c = 0;
            for (int v = 1; v <= n; v++)
                if (be[qx[i]][v] == qk[i]) c++;
            s += to_string(c) + "\n";
        }
        // 第二组暴力：链 1-2-3
        int bd2[4][4] = {{0}};
        bd2[1][2] = bd2[2][1] = 1;
        bd2[2][3] = bd2[3][2] = 1;
        bd2[1][3] = bd2[3][1] = 2;
        s += to_string((bd2[2][1] == 1) + (bd2[2][2] == 1) + (bd2[2][3] == 1)) + "\n";
        s += to_string((bd2[3][1] == 3) + (bd2[3][2] == 3) + (bd2[3][3] == 3)) + "\n";
        writeText("p6626.ans", s);
    }
}

int main(int argc, char** argv) {
    testRatio();
    testExist();
    testRace();
    testTree();
    testClose();
    testMaschera();
    testMessage();
    printf("checks=%d failures=%d\n", checks, failures);
    if (argc > 1 && string(argv[1]) == "e2e") {
        genE2E();
        printf("e2e files written\n");
    }
    return failures ? 1 : 0;
}
