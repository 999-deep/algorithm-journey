// tests.cpp —— class170（CDQ分治-上）的测试与对拍
//
// 用法：在 class170 目录下先编出 12 个实现（bin\*.exe），再编本文件并运行：
//   g++ -std=c++17 -O2 -Wall -Wextra -o bin\tests.exe tests.cpp
//   .\bin\tests.exe
//
// 做法：每道题分三层
//   1. 小规模随机 + 暴力对拍（暴力是朴素算法，和算法完全独立）
//   2. 中规模随机（n 几千）+ 暴力对拍
//   3. 最大规模随机：两版实现互拍（保证移植一致）+ 计时
// 被测程序按原始输入格式喂文件，输出逐 token 比对。
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

static long long gCases = 0;
static long long gFail = 0;
static std::mt19937 rng(20261212u);

static int rnd(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

static bool writeFile(const std::string& path, const std::string& s) {
    std::ofstream f(path, std::ios::binary);
    if (!f) {
        return false;
    }
    f.write(s.data(), (std::streamsize)s.size());
    return (bool)f;
}

static bool readFile(const std::string& path, std::string& out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        return false;
    }
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

static std::vector<std::string> tokens(const std::string& s) {
    std::vector<std::string> v;
    std::string cur;
    for (char c : s) {
        if (c == ' ' || c == '\n' || c == '\r' || c == '\t') {
            if (!cur.empty()) {
                v.push_back(cur);
                cur.clear();
            }
        } else {
            cur.push_back(c);
        }
    }
    if (!cur.empty()) {
        v.push_back(cur);
    }
    return v;
}

static bool sameTokens(const std::string& a, const std::string& b) {
    return tokens(a) == tokens(b);
}

static std::string runExe(const std::string& exe, const std::string& input, double* ms) {
    writeFile("tmp_test\\in.txt", input);
    std::string cmd = exe + " < tmp_test\\in.txt > tmp_test\\out.txt";
    auto t0 = std::chrono::steady_clock::now();
    int code = std::system(cmd.c_str());
    auto t1 = std::chrono::steady_clock::now();
    if (ms) {
        *ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    }
    if (code != 0) {
        std::cout << "  [exit " << code << "] " << exe << "\n";
    }
    std::string out;
    readFile("tmp_test\\out.txt", out);
    return out;
}

static void check(const std::string& tag, const std::string& exe, const std::string& input,
                  const std::string& expected) {
    gCases++;
    std::string got = runExe(exe, input, nullptr);
    if (!sameTokens(got, expected)) {
        gFail++;
        std::cout << "MISMATCH " << tag << " @ " << exe << "\n";
        std::cout << "--- input ---\n" << input;
        std::cout << "--- expected ---\n" << expected;
        std::cout << "--- got ---\n" << got;
        if (gFail > 3) {
            std::cout << "failures too many, abort\n";
            std::exit(1);
        }
    }
}

// 两版互拍，只比输出是否一致
static void crossCheck(const std::string& tag, const std::string& exe1, const std::string& exe2,
                       const std::string& input) {
    gCases++;
    double t1 = 0, t2 = 0;
    std::string a = runExe(exe1, input, &t1);
    std::string b = runExe(exe2, input, &t2);
    if (!sameTokens(a, b)) {
        gFail++;
        std::cout << "CROSS MISMATCH " << tag << "\n";
        std::cout << "--- input head ---\n" << input.substr(0, 200) << "\n";
        std::cout << "--- v1 ---\n" << a.substr(0, 300) << "\n--- v2 ---\n" << b.substr(0, 300) << "\n";
    } else {
        std::printf("  %-28s max case ok  v1 %7.1f ms, v2 %7.1f ms\n", tag.c_str(), t1, t2);
    }
}

// ============================== 题目1 P3810 三维偏序 ==============================
struct P1 {
    int a, b, c;
};

static std::string brute01(const std::vector<P1>& p) {
    int n = (int)p.size();
    std::vector<int> f(n, 0), ans(n, 0);
    for (int i = 0; i < n; i++) {
        int c = 0;
        for (int j = 0; j < n; j++) {
            if (j != i && p[j].a <= p[i].a && p[j].b <= p[i].b && p[j].c <= p[i].c) {
                c++;
            }
        }
        f[i] = c;
    }
    for (int i = 0; i < n; i++) {
        ans[f[i]]++;
    }
    std::string o;
    for (int i = 0; i < n; i++) {
        o += std::to_string(ans[i]);
        o += '\n';
    }
    return o;
}

static std::string gen01(int n, int k, std::vector<P1>& p) {
    p.assign(n, P1{0, 0, 0});
    std::string s = std::to_string(n) + " " + std::to_string(k) + "\n";
    for (int i = 0; i < n; i++) {
        p[i].a = rnd(1, k);
        p[i].b = rnd(1, k);
        p[i].c = rnd(1, k);
        s += std::to_string(p[i].a) + " " + std::to_string(p[i].b) + " " + std::to_string(p[i].c) + "\n";
    }
    return s;
}

static void test01() {
    std::cout << "P3810 三维偏序\n";
    const std::string e1 = "bin\\Code01_3DPartialOrder1.exe";
    const std::string e2 = "bin\\Code01_3DPartialOrder2.exe";
    std::vector<P1> p;
    // 小规模随机，k 故意取小，制造大量重复三元组
    for (int t = 0; t < 30; t++) {
        int n = rnd(1, 60);
        int k = rnd(1, 6);
        std::string in = gen01(n, k, p);
        std::string exp = brute01(p);
        check("P3810-small", e1, in, exp);
        check("P3810-small", e2, in, exp);
    }
    // 边界：n = 1
    {
        std::string in = "1 200000\n200000 1 200000\n";
        std::vector<P1> q(1, P1{200000, 1, 200000});
        check("P3810-n1", e1, in, brute01(q));
        check("P3810-n1", e2, in, brute01(q));
    }
    // 边界：全部相同
    {
        std::vector<P1> q(50, P1{7, 7, 7});
        std::string in = "50 7\n";
        for (int i = 0; i < 50; i++) in += "7 7 7\n";
        check("P3810-equal", e1, in, brute01(q));
        check("P3810-equal", e2, in, brute01(q));
    }
    // 中规模 + 暴力
    for (int t = 0; t < 2; t++) {
        std::string in = gen01(2500, 300, p);
        std::string exp = brute01(p);
        check("P3810-mid", e1, in, exp);
        check("P3810-mid", e2, in, exp);
    }
    // 最大规模：两版互拍
    {
        std::string in = gen01(100000, 200000, p);
        crossCheck("P3810 n=1e5 k=2e5", e1, e2, in);
    }
    std::printf("  P3810 done, cases=%lld fail=%lld\n", gCases, gFail);
}

// ============================== 题目2 P3157 动态逆序对 ==============================
static std::string brute02(int n, const std::vector<int>& a, const std::vector<int>& del) {
    // a 是 1..n 的排列（下标 1..n）
    std::vector<char> alive(n + 1, 1);
    std::string o;
    for (size_t s = 0; s < del.size(); s++) {
        long long inv = 0;
        for (int i = 1; i <= n; i++) {
            if (!alive[i]) continue;
            for (int j = i + 1; j <= n; j++) {
                if (alive[j] && a[i] > a[j]) inv++;
            }
        }
        o += std::to_string(inv);
        o += '\n';
        int v = del[s];
        for (int i = 1; i <= n; i++) {
            if (a[i] == v) alive[i] = 0;
        }
    }
    return o;
}

static std::string gen02(int n, int m, std::vector<int>& a, std::vector<int>& del) {
    a.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) a[i] = i;
    std::shuffle(a.begin() + 1, a.end(), rng);
    std::vector<int> pool(a.begin() + 1, a.end());
    std::shuffle(pool.begin(), pool.end(), rng);
    del.assign(pool.begin(), pool.begin() + m);
    std::string s = std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 1; i <= n; i++) s += std::to_string(a[i]) + "\n";
    for (int i = 0; i < m; i++) s += std::to_string(del[i]) + "\n";
    return s;
}

static void test02() {
    std::cout << "P3157 动态逆序对\n";
    const std::string e1 = "bin\\Code02_DynamicInversion1.exe";
    const std::string e2 = "bin\\Code02_DynamicInversion2.exe";
    std::vector<int> a, del;
    for (int t = 0; t < 30; t++) {
        int n = rnd(1, 40);
        int m = rnd(1, n);
        std::string in = gen02(n, m, a, del);
        std::string exp = brute02(n, a, del);
        check("P3157-small", e1, in, exp);
        check("P3157-small", e2, in, exp);
    }
    // 边界：递增排列、只删 1 个、删全部
    {
        std::vector<int> aa = {0, 1, 2, 3, 4, 5};
        std::vector<int> d = {1};
        std::string in = "5 1\n1\n2\n3\n4\n5\n1\n";
        std::string exp = brute02(5, aa, d);
        check("P3157-inc", e1, in, exp);
        check("P3157-inc", e2, in, exp);
    }
    {
        std::vector<int> aa = {0, 5, 4, 3, 2, 1};
        std::vector<int> d = {5, 4, 3, 2, 1};
        std::string in = "5 5\n5\n4\n3\n2\n1\n5\n4\n3\n2\n1\n";
        std::string exp = brute02(5, aa, d);
        check("P3157-dec", e1, in, exp);
        check("P3157-dec", e2, in, exp);
    }
    for (int t = 0; t < 2; t++) {
        std::string in = gen02(2500, 1200, a, del);
        std::string exp = brute02(2500, a, del);
        check("P3157-mid", e1, in, exp);
        check("P3157-mid", e2, in, exp);
    }
    {
        std::string in = gen02(100000, 50000, a, del);
        crossCheck("P3157 n=1e5 m=5e4", e1, e2, in);
    }
    std::printf("  P3157 done, cases=%lld fail=%lld\n", gCases, gFail);
}

// ============================== 题目3 P2163 园丁的烦恼 ==============================
static std::string brute03(const std::vector<std::pair<int, int>>& pts,
                           const std::vector<std::array<int, 4>>& qs) {
    std::string o;
    for (const auto& q : qs) {
        int a = q[0], b = q[1], c = q[2], d = q[3];
        long long cnt = 0;
        for (const auto& p : pts) {
            if (p.first >= a && p.first <= c && p.second >= b && p.second <= d) cnt++;
        }
        o += std::to_string(cnt);
        o += '\n';
    }
    return o;
}

static std::string gen03(int n, int m, int lim, std::vector<std::pair<int, int>>& pts,
                         std::vector<std::array<int, 4>>& qs) {
    pts.clear();
    qs.clear();
    std::string s = std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 0; i < n; i++) {
        int x = rnd(0, lim), y = rnd(0, lim);
        pts.push_back({x, y});
        s += std::to_string(x) + " " + std::to_string(y) + "\n";
    }
    for (int i = 0; i < m; i++) {
        int a = rnd(0, lim), c = rnd(a, lim);
        int b = rnd(0, lim), d = rnd(b, lim);
        qs.push_back({a, b, c, d});
        s += std::to_string(a) + " " + std::to_string(b) + " " + std::to_string(c) + " " + std::to_string(d) + "\n";
    }
    return s;
}

static void test03() {
    std::cout << "P2163 园丁的烦恼\n";
    const std::string e1 = "bin\\Code03_GardenerTrouble1.exe";
    const std::string e2 = "bin\\Code03_GardenerTrouble2.exe";
    std::vector<std::pair<int, int>> pts;
    std::vector<std::array<int, 4>> qs;
    for (int t = 0; t < 30; t++) {
        int n = rnd(0, 30);
        int m = rnd(1, 15);
        std::string in = gen03(n, m, 6, pts, qs);
        std::string exp = brute03(pts, qs);
        check("P2163-small", e1, in, exp);
        check("P2163-small", e2, in, exp);
    }
    // 边界：n = 0；坐标全是 0；单点单查
    {
        std::vector<std::pair<int, int>> p0;
        std::vector<std::array<int, 4>> q0 = {{{0, 0, 0, 0}}, {{0, 0, 10, 10}}};
        std::string in = "0 2\n0 0 0 0\n0 0 10 10\n";
        std::string exp = brute03(p0, q0);
        check("P2163-n0", e1, in, exp);
        check("P2163-n0", e2, in, exp);
    }
    {
        std::vector<std::pair<int, int>> p1 = {{{0, 0}}};
        std::vector<std::array<int, 4>> q1 = {{{0, 0, 0, 0}}, {{0, 0, 10000000, 10000000}}};
        std::string in = "1 2\n0 0\n0 0 0 0\n0 0 10000000 10000000\n";
        std::string exp = brute03(p1, q1);
        check("P2163-zero", e1, in, exp);
        check("P2163-zero", e2, in, exp);
    }
    for (int t = 0; t < 2; t++) {
        std::string in = gen03(2500, 1200, 500, pts, qs);
        std::string exp = brute03(pts, qs);
        check("P2163-mid", e1, in, exp);
        check("P2163-mid", e2, in, exp);
    }
    // 最大规模：n = m = 5e5，坐标 1e7（事件数 2.5e6）
    {
        std::string in = gen03(500000, 500000, 10000000, pts, qs);
        crossCheck("P2163 n=m=5e5", e1, e2, in);
    }
    std::printf("  P2163 done, cases=%lld fail=%lld\n", gCases, gFail);
}

// ============================== 题目4 P3755 老C的任务 ==============================
static std::string brute04(const std::vector<std::array<int, 3>>& pts,
                           const std::vector<std::array<int, 4>>& qs) {
    std::string o;
    for (const auto& q : qs) {
        int a = q[0], b = q[1], c = q[2], d = q[3];
        long long sum = 0;
        for (const auto& p : pts) {
            if (p[0] >= a && p[0] <= c && p[1] >= b && p[1] <= d) sum += p[2];
        }
        o += std::to_string(sum);
        o += '\n';
    }
    return o;
}

static std::string gen04(int n, int m, int lim, int vlim,
                         std::vector<std::array<int, 3>>& pts, std::vector<std::array<int, 4>>& qs) {
    pts.clear();
    qs.clear();
    std::string s = std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 0; i < n; i++) {
        int x = rnd(0, lim), y = rnd(0, lim), v = rnd(-vlim, vlim);
        pts.push_back({x, y, v});
        s += std::to_string(x) + " " + std::to_string(y) + " " + std::to_string(v) + "\n";
    }
    for (int i = 0; i < m; i++) {
        int a = rnd(0, lim), c = rnd(a, lim);
        int b = rnd(0, lim), d = rnd(b, lim);
        qs.push_back({a, b, c, d});
        s += std::to_string(a) + " " + std::to_string(b) + " " + std::to_string(c) + " " + std::to_string(d) + "\n";
    }
    return s;
}

static void test04() {
    std::cout << "P3755 老C的任务\n";
    const std::string e1 = "bin\\Code04_TaskOfC1.exe";
    const std::string e2 = "bin\\Code04_TaskOfC2.exe";
    std::vector<std::array<int, 3>> pts;
    std::vector<std::array<int, 4>> qs;
    for (int t = 0; t < 30; t++) {
        int n = rnd(1, 30);
        int m = rnd(1, 15);
        std::string in = gen04(n, m, 6, 100, pts, qs);
        std::string exp = brute04(pts, qs);
        check("P3755-small", e1, in, exp);
        check("P3755-small", e2, in, exp);
    }
    // 边界：功率取 int 极值，考验 long long 累加
    {
        std::vector<std::array<int, 3>> p2;
        std::vector<std::array<int, 4>> q2 = {{{0, 0, 10, 10}}};
        std::string in = "3 1\n0 0 2000000000\n0 0 2000000000\n10 10 -2000000000\n0 0 10 10\n";
        p2 = {{{0, 0, 2000000000}, {0, 0, 2000000000}, {10, 10, -2000000000}}};
        std::string exp = brute04(p2, q2);
        check("P3755-bigv", e1, in, exp);
        check("P3755-bigv", e2, in, exp);
    }
    for (int t = 0; t < 2; t++) {
        std::string in = gen04(2500, 1200, 500, 1000, pts, qs);
        std::string exp = brute04(pts, qs);
        check("P3755-mid", e1, in, exp);
        check("P3755-mid", e2, in, exp);
    }
    {
        std::string in = gen04(100000, 100000, 1000000000, 1000000, pts, qs);
        crossCheck("P3755 n=m=1e5", e1, e2, in);
    }
    std::printf("  P3755 done, cases=%lld fail=%lld\n", gCases, gFail);
}

// ============================== 题目5 P4390 摩基亚 ==============================
struct Op5 {
    int op;
    int x, y, v;
    int a, b, c, d;
};

static std::string gen05(int cnt, int w, std::vector<Op5>& ops) {
    ops.clear();
    std::string s = "0 " + std::to_string(w) + "\n";
    for (int i = 0; i < cnt; i++) {
        int kind = rnd(0, 1);
        if (kind == 0) {
            Op5 o;
            o.op = 1;
            o.x = rnd(0, w - 1);
            o.y = rnd(0, w - 1);
            o.v = rnd(0, 10);
            ops.push_back(o);
            s += "1 " + std::to_string(o.x) + " " + std::to_string(o.y) + " " + std::to_string(o.v) + "\n";
        } else {
            Op5 o;
            o.op = 2;
            o.a = rnd(0, w - 1);
            o.c = rnd(o.a, w - 1);
            o.b = rnd(0, w - 1);
            o.d = rnd(o.b, w - 1);
            ops.push_back(o);
            s += "2 " + std::to_string(o.a) + " " + std::to_string(o.b) + " " + std::to_string(o.c) + " " +
                 std::to_string(o.d) + "\n";
        }
    }
    s += "3\n";
    return s;
}

static std::string brute05(const std::vector<Op5>& ops) {
    std::vector<std::array<int, 3>> adds;
    std::string o;
    for (const auto& e : ops) {
        if (e.op == 1) {
            adds.push_back({e.x, e.y, e.v});
        } else {
            long long sum = 0;
            for (const auto& p : adds) {
                if (p[0] >= e.a && p[0] <= e.c && p[1] >= e.b && p[1] <= e.d) sum += p[2];
            }
            o += std::to_string(sum);
            o += '\n';
        }
    }
    return o;
}

static void test05() {
    std::cout << "P4390 摩基亚\n";
    const std::string e1 = "bin\\Code05_Mokia1.exe";
    const std::string e2 = "bin\\Code05_Mokia2.exe";
    std::vector<Op5> ops;
    for (int t = 0; t < 30; t++) {
        int w = rnd(1, 5);
        int cnt = rnd(1, 30);
        std::string in = gen05(cnt, w, ops);
        std::string exp = brute05(ops);
        check("P4390-small", e1, in, exp);
        check("P4390-small", e2, in, exp);
    }
    // 边界：w = 1，只有一个格子
    {
        std::string in = "0 1\n1 0 0 5\n2 0 0 0 0\n1 0 0 7\n2 0 0 0 0\n3\n";
        std::vector<Op5> os;
        os.push_back(Op5{1, 0, 0, 5, 0, 0, 0, 0});
        os.push_back(Op5{2, 0, 0, 0, 0, 0, 0, 0});
        os.push_back(Op5{1, 0, 0, 7, 0, 0, 0, 0});
        os.push_back(Op5{2, 0, 0, 0, 0, 0, 0, 0});
        std::string exp = brute05(os);
        check("P4390-w1", e1, in, exp);
        check("P4390-w1", e2, in, exp);
    }
    // 边界：只有查询没有增加
    {
        std::string in = "0 3\n2 0 0 2 2\n2 1 1 1 1\n3\n";
        std::vector<Op5> os;
        os.push_back(Op5{2, 0, 0, 0, 0, 0, 2, 2});
        os.push_back(Op5{2, 0, 0, 0, 1, 1, 1, 1});
        std::string exp = brute05(os);
        check("P4390-noAdd", e1, in, exp);
        check("P4390-noAdd", e2, in, exp);
    }
    for (int t = 0; t < 2; t++) {
        std::string in = gen05(2400, 400, ops);
        std::string exp = brute05(ops);
        check("P4390-mid", e1, in, exp);
        check("P4390-mid", e2, in, exp);
    }
    // 最大规模：2e5 条操作全是查询 → 8e5 个事件（原版数组会越界的那种输入）
    {
        std::string s = "0 2000000\n";
        for (int i = 0; i < 200000; i++) {
            int a = rnd(0, 1999999), c = rnd(a, 1999999);
            int b = rnd(0, 1999999), d = rnd(b, 1999999);
            s += "2 " + std::to_string(a) + " " + std::to_string(b) + " " + std::to_string(c) + " " +
                 std::to_string(d) + "\n";
        }
        s += "3\n";
        crossCheck("P4390 all-query 2e5", e1, e2, s);
    }
    // 最大规模：增加/查询混杂，坐标打满
    {
        std::string s = "0 2000000\n";
        for (int i = 0; i < 200000; i++) {
            if (i % 2 == 0) {
                s += "1 " + std::to_string(rnd(0, 1999999)) + " " + std::to_string(rnd(0, 1999999)) + " " +
                     std::to_string(rnd(0, 10000)) + "\n";
            } else {
                int a = rnd(0, 1999999), c = rnd(a, 1999999);
                int b = rnd(0, 1999999), d = rnd(b, 1999999);
                s += "2 " + std::to_string(a) + " " + std::to_string(b) + " " + std::to_string(c) + " " +
                     std::to_string(d) + "\n";
            }
        }
        s += "3\n";
        crossCheck("P4390 mixed 2e5", e1, e2, s);
    }
    std::printf("  P4390 done, cases=%lld fail=%lld\n", gCases, gFail);
}

// ============================== 题目6 P4169 天使玩偶 ==============================
struct Op6 {
    int op, x, y;
};

static std::string gen06(int n, int m, int lim, std::vector<std::array<int, 2>>& pts,
                         std::vector<Op6>& ops) {
    pts.clear();
    ops.clear();
    std::string s = std::to_string(n) + " " + std::to_string(m) + "\n";
    for (int i = 0; i < n; i++) {
        int x = rnd(0, lim), y = rnd(0, lim);
        pts.push_back({x, y});
        s += std::to_string(x) + " " + std::to_string(y) + "\n";
    }
    for (int i = 0; i < m; i++) {
        Op6 o;
        o.op = rnd(1, 2);
        o.x = rnd(0, lim);
        o.y = rnd(0, lim);
        ops.push_back(o);
        s += std::to_string(o.op) + " " + std::to_string(o.x) + " " + std::to_string(o.y) + "\n";
    }
    return s;
}

static std::string brute06(const std::vector<std::array<int, 2>>& pts, const std::vector<Op6>& ops) {
    std::vector<std::array<int, 2>> all = pts;
    std::string o;
    for (const auto& e : ops) {
        if (e.op == 1) {
            all.push_back({e.x, e.y});
        } else {
            long long best = -1;
            for (const auto& p : all) {
                long long d = std::llabs((long long)p[0] - e.x) + std::llabs((long long)p[1] - e.y);
                if (best < 0 || d < best) best = d;
            }
            o += std::to_string(best);
            o += '\n';
        }
    }
    return o;
}

static void test06() {
    std::cout << "P4169 天使玩偶\n";
    const std::string e1 = "bin\\Code06_AngelDoll1.exe";
    const std::string e2 = "bin\\Code06_AngelDoll2.exe";
    std::vector<std::array<int, 2>> pts;
    std::vector<Op6> ops;
    for (int t = 0; t < 30; t++) {
        int n = rnd(1, 10);
        int m = rnd(1, 20);
        std::string in = gen06(n, m, 10, pts, ops);
        std::string exp = brute06(pts, ops);
        check("P4169-small", e1, in, exp);
        check("P4169-small", e2, in, exp);
    }
    // 边界：坐标打满 1e6（原版 MAXV = 1000002 会在这里越界）
    {
        std::string in = "2 3\n1000000 1000000\n0 0\n2 1000000 0\n1 999999 999999\n2 500000 500000\n";
        std::vector<std::array<int, 2>> p = {{{1000000, 1000000}}, {{0, 0}}};
        std::vector<Op6> os = {{2, 1000000, 0}, {1, 999999, 999999}, {2, 500000, 500000}};
        std::string exp = brute06(p, os);
        check("P4169-maxcoord", e1, in, exp);
        check("P4169-maxcoord", e2, in, exp);
    }
    // 边界：n = 1 且没有添加操作
    {
        std::string in = "1 1\n0 0\n2 1000000 1000000\n";
        std::vector<std::array<int, 2>> p = {{{0, 0}}};
        std::vector<Op6> os = {{2, 1000000, 1000000}};
        std::string exp = brute06(p, os);
        check("P4169-far", e1, in, exp);
        check("P4169-far", e2, in, exp);
    }
    for (int t = 0; t < 2; t++) {
        std::string in = gen06(1200, 1200, 2000, pts, ops);
        std::string exp = brute06(pts, ops);
        check("P4169-mid", e1, in, exp);
        check("P4169-mid", e2, in, exp);
    }
    {
        std::string in = gen06(300000, 300000, 1000000, pts, ops);
        crossCheck("P4169 n=m=3e5", e1, e2, in);
    }
    std::printf("  P4169 done, cases=%lld fail=%lld\n", gCases, gFail);
}

int main() {
    std::system("if not exist tmp_test mkdir tmp_test");
    std::printf("class170 tests start\n");
    auto t0 = std::chrono::steady_clock::now();
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    auto t1 = std::chrono::steady_clock::now();
    double sec = std::chrono::duration<double>(t1 - t0).count();
    std::printf("\ncases=%lld fail=%lld time=%.2fs\n", gCases, gFail, sec);
    if (gFail == 0) {
        std::printf("ALL PASS\n");
        return 0;
    }
    std::printf("HAS FAILURE\n");
    return 1;
}