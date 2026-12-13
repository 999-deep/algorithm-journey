// ============================================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  —— 测试与随机对拍
//
// 编译（PowerShell 里栈参数整体加引号）：
//   g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
//
// 说明：
//   * 所有实现文件都以 #define NO_MAIN 的方式整体 include 进来，
//     每个程序包一层 init()+solve() 的壳子，用 _dup2 把 fd 0/1 重定向到
//     临时文件来「真跑」原来的 main（01_1/02_1/03_1/04_1/05_1 用的是
//     fread/getchar 走 stdin，靠 std::cin.rdbuf 重定向是无效的，
//     所以这里走文件描述符）。
//   * 对拍器：每道题都写了一个「全量版本数组」的暴力参考实现
//     （小规模几百组），另加边界用例与最大规模用例。
//   * 任何不一致都打印 "FAIL: ..." 并 exit(1)。
//   * 命令行参数可以只跑某一项：1/2/3/4/5 小规模，m1/m2/m3/m4/m5 最大规模，
//     不带参数就全跑。
// ============================================================================

#define NO_MAIN

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <iterator>
#include <algorithm>
#include <random>
#include <io.h>
#include <fcntl.h>

#include "Code01_PointPersistent1.cpp"
#include "Code01_PointPersistent2.cpp"
#include "Code02_PointPersistent1.cpp"
#include "Code02_PointPersistent2.cpp"
#include "Code03_RangePersistentClassic1.cpp"
#include "Code03_RangePersistentClassic2.cpp"
#include "Code04_TagPermanentization1.cpp"
#include "Code04_TagPermanentization2.cpp"
#include "Code05_RangePersistentLessSpace1.cpp"
#include "Code05_RangePersistentLessSpace2.cpp"

// ---------------------------------------------------------------------------
// 程序壳子：先 init() 再 solve()
// ---------------------------------------------------------------------------
static void prog01a() { Code01_PointPersistent1::init(); Code01_PointPersistent1::solve(); }
static void prog01b() { Code01_PointPersistent2::init(); Code01_PointPersistent2::solve(); }
static void prog02a() { Code02_PointPersistent1::init(); Code02_PointPersistent1::solve(); }
static void prog02b() { Code02_PointPersistent2::init(); Code02_PointPersistent2::solve(); }
static void prog03a() { Code03_RangePersistentClassic1::init(); Code03_RangePersistentClassic1::solve(); }
static void prog03b() { Code03_RangePersistentClassic2::init(); Code03_RangePersistentClassic2::solve(); }
static void prog04a() { Code04_TagPermanentization1::init(); Code04_TagPermanentization1::solve(); }
static void prog04b() { Code04_TagPermanentization2::init(); Code04_TagPermanentization2::solve(); }
static void prog05a() { Code05_RangePersistentLessSpace1::init(); Code05_RangePersistentLessSpace1::solve(); }
static void prog05b() { Code05_RangePersistentLessSpace2::init(); Code05_RangePersistentLessSpace2::solve(); }

// ---------------------------------------------------------------------------
// 工具
// ---------------------------------------------------------------------------
static long long g_checks = 0;

// 崩溃排查开关：第二个命令行参数传 trace 时，每次跑之前把输入落盘
static bool g_trace = false;

static void fail(const std::string &msg) {
    std::cout.flush();
    std::fflush(stdout);
    std::printf("FAIL: %s\n", msg.c_str());
    std::fflush(stdout);
    std::exit(1);
}

static void appendInt(std::string &s, long long x) {
    if (x < 0) { s.push_back('-'); x = -x; }
    char buf[24];
    int p = 0;
    if (x == 0) buf[p++] = '0';
    while (x > 0) { buf[p++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (p > 0) s.push_back(buf[--p]);
}

// 按行切分并去掉行尾空白 / 末尾空行
static std::vector<std::string> toLines(const std::string &s) {
    std::vector<std::string> v;
    std::string cur;
    for (char c : s) {
        if (c == '\n') { v.push_back(cur); cur.clear(); }
        else if (c != '\r') cur.push_back(c);
    }
    if (!cur.empty()) v.push_back(cur);
    for (auto &line : v) {
        while (!line.empty() && (line.back() == ' ' || line.back() == '\t')) line.pop_back();
    }
    while (!v.empty() && v.back().empty()) v.pop_back();
    return v;
}

// 端到端跑一次：把 input 喂给 prog 的 stdin，抓回 stdout
static std::string runE2E(void (*prog)(), const std::string &input) {
    const char *inPath = "class157_e2e_in.tmp";
    const char *outPath = "class157_e2e_out.tmp";
    {
        std::ofstream f(inPath, std::ios::binary);
        f.write(input.data(), (std::streamsize)input.size());
    }
    std::cout.flush();
    std::fflush(stdout);
    int oldIn = _dup(0);
    int oldOut = _dup(1);
    if (oldIn < 0 || oldOut < 0) fail("_dup 失败");
    int fi = _open(inPath, _O_RDONLY | _O_BINARY);
    int fo = _open(outPath, _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY, 0666);
    if (fi < 0 || fo < 0) fail("临时文件打开失败");
    if (_dup2(fi, 0) < 0 || _dup2(fo, 1) < 0) fail("_dup2 失败");
    _close(fi);
    _close(fo);
    std::cin.clear();
    prog();
    std::cout.flush();
    std::fflush(stdout);
    // 关键：程序可能没把输入读干净，stdin / cin 的缓冲区会残留上一轮的字节，
    // 下一轮换了 fd 之后 getchar() 会先吐出这些旧字节。所以趁 fd 0 还指着
    // 当前输入文件，把缓冲抽干到 EOF，再还原 fd。
    std::cin.clear();
    while (std::cin.get() != EOF) {
    }
    std::cin.clear();
    while (std::getchar() != EOF) {
    }
    _dup2(oldIn, 0);
    _dup2(oldOut, 1);
    _close(oldIn);
    _close(oldOut);
    std::cin.clear();
    std::string got;
    {
        std::ifstream f(outPath, std::ios::binary);
        got.assign((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    }
    return got;
}

// 逐行比对；want 里单独一行 "?" 表示该行不校验
static bool sameLines(const std::string &got, const std::string &want, std::string &why) {
    std::vector<std::string> g = toLines(got);
    std::vector<std::string> w = toLines(want);
    if (g.size() != w.size()) {
        why = "输出行数不对 got=" + std::to_string(g.size()) + " want=" + std::to_string(w.size()) +
              "  got首行=[" + (g.empty() ? std::string() : g[0]) + "]";
        return false;
    }
    for (size_t i = 0; i < w.size(); i++) {
        if (w[i] == "?") continue;
        if (g[i] != w[i]) {
            why = "第 " + std::to_string(i + 1) + " 行不对 got=[" + g[i] + "] want=[" + w[i] + "]";
            return false;
        }
    }
    return true;
}

// 失败时把 input/want/got 落到文件里，方便复盘
static void dumpFail(const std::string &in, const std::string &want, const std::string &got) {
    {
        std::ofstream f("class157_fail_in.txt", std::ios::binary);
        f << in;
    }
    {
        std::ofstream f("class157_fail_want.txt", std::ios::binary);
        f << want;
    }
    {
        std::ofstream f("class157_fail_got.txt", std::ios::binary);
        f << got;
    }
}

static void expectRun(void (*prog)(), const std::string &tag, const std::string &in,
                      const std::string &want) {
    if (g_trace) {
        // 崩溃排查用：跑之前先把这份输入落盘，进程崩了也知道是哪份
        std::ofstream f("class157_last_in.txt", std::ios::binary);
        f << in;
        f << "\n### TAG " << tag;
    }
    std::string got = runE2E(prog, in);
    std::string why;
    if (!sameLines(got, want, why)) {
        dumpFail(in, want, got);
        fail(tag + "：" + why);
    }
    g_checks++;
}

static void checkRun(void (*a)(), void (*b)(), const std::string &tag, const std::string &in,
                     const std::string &want) {
    expectRun(a, tag + " [版本1]", in, want);
    expectRun(b, tag + " [版本2]", in, want);
}

// ---------------------------------------------------------------------------
// 随机数
// ---------------------------------------------------------------------------
struct Rng {
    std::mt19937_64 g;
    explicit Rng(unsigned long long seed) : g(seed) {}
    int nextInt(int lo, int hi) {
        if (lo >= hi) return lo;
        return (int)(lo + (long long)(g() % (unsigned long long)(hi - lo + 1)));
    }
    bool chance(int pct) { return nextInt(1, 100) <= pct; }
};

// ===========================================================================
// 题目一：P3919 可持久化数组（单点改 + 单点查）
// ===========================================================================
static void genCase01(Rng &rng, int n, int m, int lo, int hi, std::string &in, std::string &want) {
    in.clear();
    want.clear();
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(lo, hi);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    std::vector<std::vector<int>> ver;
    ver.push_back(a);
    for (int i = 1; i <= m; i++) {
        int v = rng.nextInt(0, i - 1);
        int op = rng.chance(50) ? 1 : 2;
        std::vector<int> cur = ver[v];
        appendInt(in, v);
        in.push_back(' ');
        appendInt(in, op);
        if (op == 1) {
            int x = rng.nextInt(1, n);
            int y = rng.nextInt(lo, hi);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back(' ');
            appendInt(in, y);
            cur[x - 1] = y;
        } else {
            int x = rng.nextInt(1, n);
            in.push_back(' ');
            appendInt(in, x);
            appendInt(want, cur[x - 1]);
            want.push_back('\n');
        }
        in.push_back('\n');
        ver.push_back(cur);
    }
}

static void test01() {
    std::printf("[1] P3919 可持久化数组 ... ");
    std::fflush(stdout);
    // 手算样例：v0=[59,46,14,87,41]，op==2 的是第 1/5/6/7/9 条
    std::string sample =
        "5 10\n"
        "59 46 14 87 41\n"
        "0 2 1\n"
        "0 1 1 14\n"
        "0 1 1 57\n"
        "0 1 1 88\n"
        "0 2 4\n"
        "0 2 5\n"
        "0 2 4\n"
        "0 1 4 100\n"
        "1 2 4\n"
        "1 1 4\n";
    std::string sampleWant = "59\n87\n41\n87\n87\n";
    checkRun(prog01a, prog01b, "P3919 样例", sample, sampleWant);

    Rng rng(15701);
    std::string in, want;
    for (int c = 0; c < 400; c++) {
        int n = rng.nextInt(1, 6);
        int m = rng.nextInt(1, 8);
        int lo = rng.chance(50) ? -1000000000 : rng.nextInt(-10, 10);
        int hi = rng.chance(50) ? 1000000000 : rng.nextInt(lo, 10);
        genCase01(rng, n, m, lo, hi, in, want);
        checkRun(prog01a, prog01b, "P3919 随机第 " + std::to_string(c + 1) + " 组", in, want);
    }
    genCase01(rng, 1, 1, -1000000000, -1000000000, in, want);
    checkRun(prog01a, prog01b, "P3919 边界 n=1,m=1", in, want);
    genCase01(rng, 1, 5, 0, 0, in, want);
    checkRun(prog01a, prog01b, "P3919 边界 n=1 全 0", in, want);
    genCase01(rng, 2, 6, 1000000000, 1000000000, in, want);
    checkRun(prog01a, prog01b, "P3919 边界 全 1e9", in, want);
    std::printf("ok\n");
    std::fflush(stdout);
}

// ===========================================================================
// 题目二：P3834 静态区间第 k 小（主席树）
// ===========================================================================
static void genCase02(Rng &rng, int n, int m, int lo, int hi, std::string &in, std::string &want) {
    in.clear();
    want.clear();
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(lo, hi);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    std::vector<int> buf;
    for (int q = 0; q < m; q++) {
        int l = rng.nextInt(1, n);
        int r = rng.nextInt(l, n);
        int k = rng.nextInt(1, r - l + 1);
        appendInt(in, l);
        in.push_back(' ');
        appendInt(in, r);
        in.push_back(' ');
        appendInt(in, k);
        in.push_back('\n');
        buf.assign(a.begin() + (l - 1), a.begin() + r);
        std::nth_element(buf.begin(), buf.begin() + (k - 1), buf.end());
        appendInt(want, buf[k - 1]);
        want.push_back('\n');
    }
}

static void test02() {
    std::printf("[2] P3834 静态区间第 k 小 ... ");
    std::fflush(stdout);
    std::string sample =
        "5 5\n"
        "25957 6405 15770 26287 26465\n"
        "2 2 1\n"
        "3 4 1\n"
        "4 5 1\n"
        "1 2 2\n"
        "4 4 1\n";
    std::string sampleWant = "6405\n15770\n26287\n25957\n26287\n";
    checkRun(prog02a, prog02b, "P3834 样例", sample, sampleWant);

    Rng rng(15702);
    std::string in, want;
    for (int c = 0; c < 400; c++) {
        int n = rng.nextInt(1, 8);
        int m = rng.nextInt(1, 8);
        int lo = rng.chance(30) ? -1000000000 : rng.nextInt(-5, 5);
        int hi = rng.chance(30) ? 1000000000 : rng.nextInt(lo, 5);
        genCase02(rng, n, m, lo, hi, in, want);
        checkRun(prog02a, prog02b, "P3834 随机第 " + std::to_string(c + 1) + " 组", in, want);
    }
    for (int t = 0; t < 3; t++) {
        int v = (t == 0 ? 0 : (t == 1 ? 7 : -1000000000));
        genCase02(rng, 5, 6, v, v, in, want);
        checkRun(prog02a, prog02b, "P3834 边界 全相等 " + std::to_string(v), in, want);
    }
    genCase02(rng, 1, 3, -1000000000, -1000000000, in, want);
    checkRun(prog02a, prog02b, "P3834 边界 n=1", in, want);
    std::printf("ok\n");
    std::fflush(stdout);
}

// ===========================================================================
// 题目三：SP11470 TTM（区间加 + 区间和 + 历史版本查询 + 回退）
// 题目五（HDU4348）的输入格式一模一样，所以共用这个生成器
// ===========================================================================
static void genCase03(Rng &rng, int n, int m, int lo, int hi, std::string &in, std::string &want) {
    in.clear();
    want.clear();
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(lo, hi);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    std::vector<std::vector<int>> ver;
    ver.push_back(a);
    int t = 0;
    for (int i = 0; i < m; i++) {
        int kind = rng.nextInt(1, 100);
        if (kind > 95 && t == 0) kind = 50;      // 还没有历史版本时，回退指令退化成一次查询
        if (kind <= 40) {                        // C：区间加，产生新版本
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            int x = rng.nextInt(lo, hi);
            in += "C ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back('\n');
            ver.resize(t + 1);                   // 回退点之后的版本作废
            std::vector<int> cur = ver[t];
            for (int p = l - 1; p < r; p++) cur[p] += x;
            ver.push_back(cur);
            t++;
        } else if (kind <= 80) {                 // Q：当前版本区间和
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            in += "Q ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back('\n');
            long long s = 0;
            for (int p = l - 1; p < r; p++) s += ver[t][p];
            appendInt(want, s);
            want.push_back('\n');
        } else if (kind <= 95) {                 // H：历史版本区间和
            int v = rng.nextInt(0, t);
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            in += "H ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, v);
            in.push_back('\n');
            long long s = 0;
            for (int p = l - 1; p < r; p++) s += ver[v][p];
            appendInt(want, s);
            want.push_back('\n');
        } else {                                 // B：回退
            int v = rng.nextInt(0, t);
            in += "B ";
            appendInt(in, v);
            in.push_back('\n');
            t = v;
            ver.resize(t + 1);
        }
    }
}

static void test03() {
    std::printf("[3] SP11470 TTM 区间加/历史版本 ... ");
    std::fflush(stdout);
    // 手算样例：v0=[1,2,3,4,5] 和 15；C 2 4 10 -> v1=[1,12,13,14,5] 和 45
    std::string sample =
        "5 8\n"
        "1 2 3 4 5\n"
        "Q 1 5\n"
        "C 2 4 10\n"
        "Q 1 5\n"
        "H 1 5 0\n"
        "B 0\n"
        "Q 1 5\n"
        "B 1\n"
        "Q 2 3\n";
    std::string sampleWant = "15\n45\n15\n15\n25\n";
    checkRun(prog03a, prog03b, "SP11470 样例", sample, sampleWant);

    Rng rng(15703);
    std::string in, want;
    for (int c = 0; c < 300; c++) {
        int n = rng.nextInt(1, 6);
        int m = rng.nextInt(1, 12);
        int lo = rng.chance(40) ? -100 : 0;
        int hi = rng.chance(40) ? 100 : 9;
        genCase03(rng, n, m, lo, hi, in, want);
        checkRun(prog03a, prog03b, "SP11470 随机第 " + std::to_string(c + 1) + " 组", in, want);
    }
    genCase03(rng, 1, 6, -3, 3, in, want);
    checkRun(prog03a, prog03b, "SP11470 边界 n=1", in, want);
    genCase03(rng, 4, 10, -1000000000, 1000000000, in, want);
    checkRun(prog03a, prog03b, "SP11470 边界 极值", in, want);
    {
        // 人为构造「回退到 0 再开新分支」的用例
        std::string in2 = "3 8\n1 2 3\nC 1 3 5\nC 1 3 5\nB 0\nQ 1 3\nC 2 3 -7\nQ 1 3\nB 1\nQ 1 3\n";
        std::string want2;
        appendInt(want2, 6);
        want2.push_back('\n');
        appendInt(want2, (long long)(1 - 5 - 4));
        want2.push_back('\n');
        appendInt(want2, (long long)(1 - 5 - 4));
        want2.push_back('\n');
        checkRun(prog03a, prog03b, "SP11470 回退后开新分支", in2, want2);
    }
    std::printf("ok\n");
    std::fflush(stdout);
}

// ===========================================================================
// 题目四：P3372 区间加 + 区间和（永久化标记），操作码 1 / 2
// ===========================================================================
static void genCase04(Rng &rng, int n, int m, int lo, int hi, std::string &in, std::string &want) {
    in.clear();
    want.clear();
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(lo, hi);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    for (int q = 0; q < m; q++) {
        int l = rng.nextInt(1, n);
        int r = rng.nextInt(l, n);
        if (rng.chance(50)) {
            long long x = rng.nextInt(lo, hi);
            appendInt(in, 1);                    // 1 x y k：区间加
            in.push_back(' ');
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back('\n');
            for (int p = l - 1; p < r; p++) a[p] += x;
        } else {
            appendInt(in, 2);                    // 2 x y：区间和
            in.push_back(' ');
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back('\n');
            long long s = 0;
            for (int p = l - 1; p < r; p++) s += a[p];
            appendInt(want, s);
            want.push_back('\n');
        }
    }
}

static void test04() {
    std::printf("[4] P3372 线段树区间加/区间和 ... ");
    std::fflush(stdout);
    std::string sample =
        "5 5\n"
        "1 5 4 2 3\n"
        "2 2 4\n"
        "1 2 3 2\n"
        "2 3 4\n"
        "1 1 5 1\n"
        "2 1 4\n";
    std::string sampleWant = "11\n8\n20\n";
    checkRun(prog04a, prog04b, "P3372 样例", sample, sampleWant);

    Rng rng(15704);
    std::string in, want;
    for (int c = 0; c < 400; c++) {
        int n = rng.nextInt(1, 8);
        int m = rng.nextInt(1, 10);
        int lo = rng.chance(50) ? -100 : 0;
        int hi = rng.chance(50) ? 100 : 10;
        genCase04(rng, n, m, lo, hi, in, want);
        checkRun(prog04a, prog04b, "P3372 随机第 " + std::to_string(c + 1) + " 组", in, want);
    }
    genCase04(rng, 1, 4, -1000000000, 1000000000, in, want);
    checkRun(prog04a, prog04b, "P3372 边界 n=1", in, want);
    genCase04(rng, 6, 8, 1000000000, 1000000000, in, want);
    checkRun(prog04a, prog04b, "P3372 边界 全 1e9", in, want);
    genCase04(rng, 5, 6, 7, 7, in, want);
    checkRun(prog04a, prog04b, "P3372 边界 全相等", in, want);
    {
        // 溢出边界：3 个 1e9，整体加 1e9 后区间和 6e9（int 会炸，long long 不会）
        std::string in2 = "3 3\n1000000000 1000000000 1000000000\n1 1 3 1000000000\n2 1 3\n2 2 2\n";
        std::string want2;
        appendInt(want2, 6000000000LL);
        want2.push_back('\n');
        appendInt(want2, 2000000000LL);
        want2.push_back('\n');
        checkRun(prog04a, prog04b, "P3372 边界 溢出", in2, want2);
    }
    std::printf("ok\n");
    std::fflush(stdout);
}

// ===========================================================================
// 题目五：HDU 4348 To the moon（区间加 + 历史查询 + 时间戳，多组数据）
// ===========================================================================
static void test05() {
    std::printf("[5] HDU4348 To the moon ... ");
    std::fflush(stdout);
    std::string sample =
        "10 5\n"
        "1 2 3 4 5 6 7 8 9 10\n"
        "Q 4 4\n"
        "Q 1 10\n"
        "Q 2 4\n"
        "C 3 6 3\n"
        "Q 2 4\n";
    std::string sampleWant = "4\n55\n9\n15\n";
    checkRun(prog05a, prog05b, "HDU4348 样例", sample, sampleWant);

    Rng rng(15705);
    std::string in, want;
    for (int c = 0; c < 300; c++) {
        int n = rng.nextInt(1, 6);
        int m = rng.nextInt(1, 12);
        int lo = rng.chance(40) ? -100 : 0;
        int hi = rng.chance(40) ? 100 : 9;
        genCase03(rng, n, m, lo, hi, in, want);
        checkRun(prog05a, prog05b, "HDU4348 随机第 " + std::to_string(c + 1) + " 组", in, want);
    }
    {
        // 多组数据（HDU4348 原题就是多组读到 EOF）：两组拼起来
        std::string g1 = "5 4\n"
                         "1 2 3 4 5\n"
                         "Q 1 5\n"
                         "C 1 5 10\n"
                         "Q 1 5\n"
                         "H 1 2 0\n";
        std::string g2 = "1 3\n"
                         "-1000000000\n"
                         "Q 1 1\n"
                         "C 1 1 1000000000\n"
                         "Q 1 1\n";
        std::string want2;
        appendInt(want2, 15);
        want2.push_back('\n');
        appendInt(want2, 65);
        want2.push_back('\n');
        appendInt(want2, 3);
        want2.push_back('\n');
        appendInt(want2, -1000000000LL);
        want2.push_back('\n');
        appendInt(want2, 0);
        want2.push_back('\n');
        checkRun(prog05a, prog05b, "HDU4348 多组数据", g1 + g2, want2);
    }
    {
        std::string in2 = "2 7\n5 7\nC 1 2 1\nQ 1 2\nB 0\nC 1 1 -3\nQ 1 1\nH 1 2 1\nQ 1 2\n";
        std::string want2;
        appendInt(want2, 14);
        want2.push_back('\n');
        appendInt(want2, 2);
        want2.push_back('\n');
        appendInt(want2, 9);
        want2.push_back('\n');
        appendInt(want2, 9);
        want2.push_back('\n');
        checkRun(prog05a, prog05b, "HDU4348 回退后开新分支", in2, want2);
    }
    std::printf("ok\n");
    std::fflush(stdout);
}

// ===========================================================================
// 最大规模
// ===========================================================================
static void test01Max() {
    std::printf("[1] P3919 最大规模 n=m=1e6 ... ");
    std::fflush(stdout);
    const int n = 1000000;
    const int m = 1000000;
    Rng rng(991);
    std::string in, want;
    in.reserve(24u << 20);
    std::vector<int> mirror(n);
    for (int i = 0; i < n; i++) mirror[i] = rng.nextInt(-1000000000, 1000000000);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, mirror[i]);
    }
    in.push_back('\n');
    for (int i = 1; i <= m; i++) {
        int v = i - 1;                           // 链式版本，方便用镜像数组校验
        int op = rng.chance(50) ? 1 : 2;
        appendInt(in, v);
        in.push_back(' ');
        appendInt(in, op);
        if (op == 1) {
            int x = rng.nextInt(1, n);
            int y = rng.nextInt(-1000000000, 1000000000);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back(' ');
            appendInt(in, y);
            mirror[x - 1] = y;
        } else {
            int x = rng.nextInt(1, n);
            in.push_back(' ');
            appendInt(in, x);
            appendInt(want, mirror[x - 1]);
            want.push_back('\n');
        }
        in.push_back('\n');
    }
    checkRun(prog01a, prog01b, "P3919 最大规模", in, want);
    if (Code01_PointPersistent1::cnt > Code01_PointPersistent1::MAXT) fail("P3919 节点数超 MAXT（版本1）");
    if (Code01_PointPersistent2::cnt > Code01_PointPersistent2::MAXT) fail("P3919 节点数超 MAXT（版本2）");
    std::printf("ok (cnt1=%d cnt2=%d)\n", Code01_PointPersistent1::cnt, Code01_PointPersistent2::cnt);
    std::fflush(stdout);
}

static void test02Max() {
    std::printf("[2] P3834 最大规模 n=m=2e5 ... ");
    std::fflush(stdout);
    const int n = 200000;
    const int m = 200000;
    Rng rng(992);
    std::string in, want;
    in.reserve(16u << 20);
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(1, 100000);   // 值域小，制造大量重复
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    std::vector<int> buf;
    for (int q = 0; q < m; q++) {
        int l, r;
        if (q % 2000 == 0) {                     // 少量长区间
            l = rng.nextInt(1, n);
            r = rng.nextInt(l, n);
        } else {                                 // 其余短区间，方便暴力验算
            l = rng.nextInt(1, n - 300);
            r = l + rng.nextInt(0, 300);
            if (r > n) r = n;
        }
        int k = rng.nextInt(1, r - l + 1);
        appendInt(in, l);
        in.push_back(' ');
        appendInt(in, r);
        in.push_back(' ');
        appendInt(in, k);
        in.push_back('\n');
        buf.assign(a.begin() + (l - 1), a.begin() + r);
        std::nth_element(buf.begin(), buf.begin() + (k - 1), buf.end());
        appendInt(want, buf[k - 1]);
        want.push_back('\n');
    }
    checkRun(prog02a, prog02b, "P3834 最大规模", in, want);
    if (Code02_PointPersistent1::cnt > Code02_PointPersistent1::MAXT) fail("P3834 节点数超 MAXT（版本1）");
    if (Code02_PointPersistent2::cnt > Code02_PointPersistent2::MAXT) fail("P3834 节点数超 MAXT（版本2）");
    std::printf("ok (cnt1=%d cnt2=%d)\n", Code02_PointPersistent1::cnt, Code02_PointPersistent2::cnt);
    std::fflush(stdout);
}

static void test03Max() {
    std::printf("[3] SP11470 最大规模 n=m=1e5 ... ");
    std::fflush(stdout);
    const int n = 100000;
    const int m = 100000;
    const int snapMax = 30;                      // 只对前 30 个版本做全量校验
    Rng rng(993);
    std::string in, want;
    in.reserve(8u << 20);
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(-1000, 1000);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    std::vector<std::vector<int>> snap;
    snap.push_back(a);
    int t = 0;
    int nC = 20000, nQ = 50000, nH = 30000;
    for (int i = 0; i < m; i++) {
        int pick = rng.nextInt(1, nC + nQ + nH);
        if (pick <= nC && i + 1 < m) {
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            int x = rng.nextInt(-1000, 1000);
            in += "C ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back('\n');
            t++;
            if ((int)snap.size() <= snapMax) {
                std::vector<int> cur = snap.back();
                if ((int)snap.size() == t) {
                    for (int p = l - 1; p < r; p++) cur[p] += x;
                    snap.push_back(cur);
                } else {
                    snap.clear();                // 发生过回退，后面的版本不再全量校验
                    snap.push_back(cur);
                }
            }
        } else if (pick <= nC + nQ) {
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            in += "Q ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back('\n');
            if (t < (int)snap.size()) {
                long long s = 0;
                for (int p = l - 1; p < r; p++) s += snap[t][p];
                appendInt(want, s);
            } else {
                want += "?";
            }
            want.push_back('\n');
        } else {
            int v = rng.nextInt(0, t);
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            in += "H ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, v);
            in.push_back('\n');
            if (v < (int)snap.size()) {
                long long s = 0;
                for (int p = l - 1; p < r; p++) s += snap[v][p];
                appendInt(want, s);
            } else {
                want += "?";
            }
            want.push_back('\n');
        }
    }
    checkRun(prog03a, prog03b, "SP11470 最大规模", in, want);
    if (Code03_RangePersistentClassic1::cnt > Code03_RangePersistentClassic1::MAXT) fail("SP11470 节点数超 MAXT（版本1）");
    if (Code03_RangePersistentClassic2::cnt > Code03_RangePersistentClassic2::MAXT) fail("SP11470 节点数超 MAXT（版本2）");
    std::printf("ok (cnt1=%d cnt2=%d)\n", Code03_RangePersistentClassic1::cnt, Code03_RangePersistentClassic2::cnt);
    std::fflush(stdout);
}

// 树状数组参考实现：区间加 + 区间和
struct BitRangeAdd {
    int n;
    std::vector<long long> b1, b2;
    void init(int n_) {
        n = n_;
        b1.assign(n + 2, 0);
        b2.assign(n + 2, 0);
    }
    void addOne(std::vector<long long> &b, int i, long long v) {
        for (; i <= n; i += i & (-i)) b[i] += v;
    }
    void add(int l, int r, long long v) {
        addOne(b1, l, v);
        addOne(b1, r + 1, -v);
        addOne(b2, l, v * (l - 1));
        addOne(b2, r + 1, -v * r);
    }
    long long pref(std::vector<long long> &b, int i) {
        long long s = 0;
        for (; i > 0; i -= i & (-i)) s += b[i];
        return s;
    }
    long long prefix(int i) { return pref(b1, i) * i - pref(b2, i); }
    long long rangeSum(int l, int r) { return prefix(r) - prefix(l - 1); }
};

static void test04Max() {
    std::printf("[4] P3372 最大规模 n=m=1e5 ... ");
    std::fflush(stdout);
    const int n = 100000;
    const int m = 100000;
    Rng rng(994);
    std::string in, want;
    in.reserve(8u << 20);
    std::vector<long long> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(-1000, 1000);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    BitRangeAdd bit;
    bit.init(n);
    for (int i = 0; i < n; i++) bit.add(i + 1, i + 1, a[i]);
    for (int q = 0; q < m; q++) {
        int l = rng.nextInt(1, n);
        int r = rng.nextInt(l, n);
        if (rng.chance(50)) {
            long long x = rng.nextInt(-1000, 1000);
            appendInt(in, 1);
            in.push_back(' ');
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back('\n');
            bit.add(l, r, x);
        } else {
            appendInt(in, 2);
            in.push_back(' ');
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back('\n');
            appendInt(want, bit.rangeSum(l, r));
            want.push_back('\n');
        }
    }
    checkRun(prog04a, prog04b, "P3372 最大规模", in, want);
    std::printf("ok\n");
    std::fflush(stdout);
}

static void test05Max() {
    std::printf("[5] HDU4348 最大规模 n=m=1e5 ... ");
    std::fflush(stdout);
    const int n = 100000;
    const int m = 100000;
    const int snapMax = 30;
    Rng rng(995);
    std::string in, want;
    in.reserve(8u << 20);
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = rng.nextInt(-1000, 1000);
    appendInt(in, n);
    in.push_back(' ');
    appendInt(in, m);
    in.push_back('\n');
    for (int i = 0; i < n; i++) {
        if (i) in.push_back(' ');
        appendInt(in, a[i]);
    }
    in.push_back('\n');
    std::vector<std::vector<int>> snap;
    snap.push_back(a);
    int t = 0;
    int nC = 2000, nQ = 30000, nH = 68000;
    for (int i = 0; i < m; i++) {
        int pick = rng.nextInt(1, nC + nQ + nH);
        if (pick <= nC && i + 1 < m) {
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            int x = rng.nextInt(-1000, 1000);
            in += "C ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, x);
            in.push_back('\n');
            t++;
            if ((int)snap.size() <= snapMax) {
                std::vector<int> cur = snap.back();
                if ((int)snap.size() == t) {
                    for (int p = l - 1; p < r; p++) cur[p] += x;
                    snap.push_back(cur);
                } else {
                    snap.clear();
                    snap.push_back(cur);
                }
            }
        } else if (pick <= nC + nQ) {
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            in += "Q ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back('\n');
            if (t < (int)snap.size()) {
                long long s = 0;
                for (int p = l - 1; p < r; p++) s += snap[t][p];
                appendInt(want, s);
            } else {
                want += "?";
            }
            want.push_back('\n');
        } else {
            int v = rng.nextInt(0, t);
            int l = rng.nextInt(1, n);
            int r = rng.nextInt(l, n);
            in += "H ";
            appendInt(in, l);
            in.push_back(' ');
            appendInt(in, r);
            in.push_back(' ');
            appendInt(in, v);
            in.push_back('\n');
            if (v < (int)snap.size()) {
                long long s = 0;
                for (int p = l - 1; p < r; p++) s += snap[v][p];
                appendInt(want, s);
            } else {
                want += "?";
            }
            want.push_back('\n');
        }
    }
    checkRun(prog05a, prog05b, "HDU4348 最大规模", in, want);
    if (Code05_RangePersistentLessSpace1::cnt > Code05_RangePersistentLessSpace1::MAXT) fail("HDU4348 节点数超 MAXT（版本1）");
    if (Code05_RangePersistentLessSpace2::cnt > Code05_RangePersistentLessSpace2::MAXT) fail("HDU4348 节点数超 MAXT（版本2）");
    std::printf("ok (cnt1=%d cnt2=%d)\n", Code05_RangePersistentLessSpace1::cnt, Code05_RangePersistentLessSpace2::cnt);
    std::fflush(stdout);
}

int main(int argc, char **argv) {
    std::string only = argc > 1 ? argv[1] : "";
    if (argc > 2 && std::string(argv[2]) == "trace") g_trace = true;
    auto want = [&](const char *k) { return only.empty() || only == k; };
    std::printf("class157 可持久化线段树 —— 测试开始\n");
    std::fflush(stdout);
    if (want("1")) test01();
    if (want("2")) test02();
    if (want("3")) test03();
    if (want("4")) test04();
    if (want("5")) test05();
    if (want("m1")) test01Max();
    if (want("m2")) test02Max();
    if (want("m3")) test03Max();
    if (want("m4")) test04Max();
    if (want("m5")) test05Max();
    std::remove("class157_e2e_in.tmp");
    std::remove("class157_e2e_out.tmp");
    std::remove("class157_last_in.txt");
    std::printf("all pass（共 %lld 次端到端比对）\n", g_checks);
    std::fflush(stdout);
    return 0;
}