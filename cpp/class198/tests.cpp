// ============================================================
// 第 198 集【挺难】树状数组 / 主席树 / cdq 分治优化建图  ·  对数器
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 用法：在本目录（和各个 .exe 同级）运行
//       tests.exe        跑 Code05 / Code06 的三版对拍（暴力枚举）
//       tests.exe --all  另外跑 Code01..Code04 自带的对拍 main，检查没有 "出错了!"
// 说明：Code01..Code04 的 main 本身就是「随机操作 + 两版 dijkstra 对拍」，
//       这里只负责跑起来并检查输出；Code05 / Code06 是 ACM 题，用独立写的
//       暴力程序当标准答案对拍。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

static const char *TMP_IN = "unit_in.txt";
static const char *TMP_OUT = "unit_out.txt";

static string trim(const string &s) {
    size_t b = s.find_first_not_of(" \t\r\n");
    if (b == string::npos) return "";
    size_t e = s.find_last_not_of(" \t\r\n");
    return s.substr(b, e - b + 1);
}

static string runExe(const string &exe, const string &input, bool &ok) {
    {
        ofstream f(TMP_IN, ios::binary);
        f << input;
    }
    string cmd = exe + " < " + TMP_IN + " > " + TMP_OUT + " 2>&1";
    int rc = system(cmd.c_str());
    ifstream f(TMP_OUT, ios::binary);
    string out((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    ok = (rc == 0);
    return out;
}

// ------------------------------------------------------------
// P7477 标准答案：2^n 暴力枚举每个位置进 a(1) 还是进 b(0)
// ------------------------------------------------------------
static bool p7477Feasible(int n, const vector<int> &v,
                          const vector<pair<int, int>> &ps, int k) {
    for (int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            if ((mask >> i) & 1) { // i 进 a
                for (int j = 0; j < i; j++) {
                    if (((mask >> j) & 1) && v[j] <= v[i] - k) {
                        ok = false;
                        break;
                    }
                }
            } else { // i 进 b
                for (int j = 0; j < i; j++) {
                    if (!((mask >> j) & 1) && v[j] >= v[i] + k) {
                        ok = false;
                        break;
                    }
                }
            }
        }
        if (!ok) continue;
        for (auto &p : ps) {
            int x = p.first - 1, y = p.second - 1;
            if (((mask >> x) & 1) == ((mask >> y) & 1)) {
                ok = false;
                break;
            }
        }
        if (ok) return true;
    }
    return false;
}

static int p7477Brute(int n, const vector<int> &v, const vector<pair<int, int>> &ps) {
    int maxv = 0;
    for (int x : v) maxv = max(maxv, x);
    for (int k = 0; k <= maxv; k++) {
        if (p7477Feasible(n, v, ps, k)) return k;
    }
    return -1;
}

// ------------------------------------------------------------
// P9139 标准答案：2^(4v) 暴力枚举每个位置进序列 0 还是序列 1
// ------------------------------------------------------------
static bool p9139Feasible(int v, const vector<int> &a) {
    int n = 4 * v;
    for (int mask = 0; mask < (1 << n); mask++) {
        string s0, s1;
        s0.reserve(n);
        s1.reserve(n);
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) s0.push_back((char)('0' + a[i]));
            else s1.push_back((char)('0' + a[i]));
        }
        if (s0 == s1) return true;
    }
    return false;
}

// 检查程序给出的 Yes 方案是否合法
static bool p9139CheckAnswer(int v, const vector<int> &a, const string &ansStr) {
    int n = 4 * v;
    if ((int)ansStr.size() != n) return false;
    string s0, s1;
    for (int i = 0; i < n; i++) {
        if (ansStr[i] == '0') s0.push_back((char)('0' + a[i]));
        else if (ansStr[i] == '1') s1.push_back((char)('0' + a[i]));
        else return false;
    }
    return s0 == s1;
}

static int g_pass = 0, g_fail = 0;

static void report(bool ok, const string &what) {
    if (ok) {
        g_pass++;
    } else {
        g_fail++;
        cout << "FAIL: " << what << "\n";
    }
}

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    bool heavy = false;
    for (int i = 1; i < argc; i++) {
        if (string(argv[i]) == "--all") heavy = true;
    }
    bool ok = false;

    // ---------- Code01..Code04：跑自带的对拍 main ----------
    if (heavy) {
        const char *selfs[] = {"Code01_Fenwick_Tree_Optimization.exe",
                               "Code02_Persistent_Segment_Tree_Optimization.exe",
                               "Code03_Cdq_Optimization_2D.exe",
                               "Code04_Cdq_Optimization_3D.exe"};
        for (const char *e : selfs) {
            string out = runExe(e, "", ok);
            bool bad = out.find("出错了") != string::npos;
            bool empty = trim(out).empty();
            report(ok && !bad && !empty, string(e) + " 自带对拍");
        }
        cout << "Code01..04 自带对拍跑完\n";
    }

    // ---------- P7477 手写小数据 ----------
    struct Case7477 {
        int n;
        vector<int> v;
        vector<pair<int, int>> ps;
        int expect;
        string name;
    };
    vector<Case7477> cases7477 = {
        {1, {5}, {}, 0, "n=1 无关系"},
        {2, {3, 3}, {{1, 2}}, 0, "两个相等数被迫分家"},
        {3, {1, 1, 1}, {{1, 2}, {2, 3}, {1, 3}}, -1, "三角形关系无解"},
        {3, {1, 1, 1}, {{1, 2}, {2, 3}}, 1, "被关系卡住时 k 必须大于 0"},
    };
    for (auto &c : cases7477) {
        string in = to_string(c.n) + " " + to_string(c.ps.size()) + "\n";
        for (int i = 0; i < c.n; i++) in += to_string(c.v[i]) + (i + 1 == c.n ? "\n" : " ");
        for (auto &p : c.ps) in += to_string(p.first) + " " + to_string(p.second) + "\n";
        int bf = p7477Brute(c.n, c.v, c.ps);
        report(bf == c.expect, "暴力自身 " + c.name);
        for (const char *e : {"Code05_Partition_Multiset_1.exe",
                              "Code05_Partition_Multiset_2.exe",
                              "Code05_Partition_Multiset_3.exe"}) {
            string out = runExe(e, in, ok);
            report(ok && trim(out) == to_string(bf), string(e) + " " + c.name);
        }
    }

    // ---------- P7477 随机对拍 ----------
    mt19937 rng(20261212);
    for (int t = 0; t < 300; t++) {
        int n = (int)(rng() % 8) + 1;
        int valMax = (int)(rng() % 6) + 1;
        vector<int> v(n);
        for (int &x : v) x = (int)(rng() % valMax) + 1;
        vector<pair<int, int>> all;
        for (int i = 1; i <= n; i++)
            for (int j = i + 1; j <= n; j++) all.push_back({i, j});
        shuffle(all.begin(), all.end(), rng);
        int m = all.empty() ? 0 : (int)(rng() % (min<int>((int)all.size(), 4) + 1));
        vector<pair<int, int>> ps(all.begin(), all.begin() + m);
        sort(ps.begin(), ps.end());
        int bf = p7477Brute(n, v, ps);
        string in = to_string(n) + " " + to_string(m) + "\n";
        for (int i = 0; i < n; i++) in += to_string(v[i]) + (i + 1 == n ? "\n" : " ");
        for (auto &p : ps) in += to_string(p.first) + " " + to_string(p.second) + "\n";
        for (const char *e : {"Code05_Partition_Multiset_1.exe",
                              "Code05_Partition_Multiset_2.exe",
                              "Code05_Partition_Multiset_3.exe"}) {
            string out = runExe(e, in, ok);
            bool good = ok && trim(out) == to_string(bf);
            if (!good) {
                cout << "FAIL: " << e << " random#" << t << " expect=" << bf
                     << " got=" << trim(out) << "\ninput:\n" << in;
            }
            report(good, string(e) + " random#" + to_string(t));
        }
    }

    // ---------- P9139 手写小数据 ----------
    {
        vector<pair<vector<int>, int>> cs = {
            {{1, 1, 1, 1}, 1},
            {{1, 2, 1, 2, 2, 1, 2, 1}, 1},
        };
        for (auto &c : cs) {
            int v = (int)c.first.size() / 4;
            string in = to_string(v) + "\n";
            for (int i = 0; i < (int)c.first.size(); i++)
                in += to_string(c.first[i]) + (i + 1 == (int)c.first.size() ? "\n" : " ");
            bool bf = p9139Feasible(v, c.first);
            report((int)bf == c.second, "P9139 暴力自身");
            (void)bf;
            for (const char *e : {"Code06_Meow_II_1.exe", "Code06_Meow_II_2.exe",
                                  "Code06_Meow_II_3.exe"}) {
                string out = runExe(e, in, ok);
                istringstream is(out);
                string head, tail;
                is >> head >> tail;
                bool good = ok && head == (c.second ? "Yes" : "No");
                if (good && c.second) good = p9139CheckAnswer(v, c.first, tail);
                report(good, string(e) + " 手写小数据");
            }
        }
    }

    // ---------- P9139 随机对拍 ----------
    for (int t = 0; t < 200; t++) {
        int v = (int)(rng() % 4) + 1;
        vector<int> a;
        for (int x = 1; x <= v; x++)
            for (int k = 0; k < 4; k++) a.push_back(x);
        shuffle(a.begin(), a.end(), rng);
        bool bf = p9139Feasible(v, a);
        string in = to_string(v) + "\n";
        for (int i = 0; i < (int)a.size(); i++)
            in += to_string(a[i]) + (i + 1 == (int)a.size() ? "\n" : " ");
        for (const char *e : {"Code06_Meow_II_1.exe", "Code06_Meow_II_2.exe",
                              "Code06_Meow_II_3.exe"}) {
            string out = runExe(e, in, ok);
            istringstream is(out);
            string head, tail;
            is >> head >> tail;
            bool good = ok && head == (bf ? "Yes" : "No");
            if (good && bf) good = p9139CheckAnswer(v, a, tail);
            if (!good) {
                cout << "FAIL: " << e << " meow random#" << t << " expect=" << (bf ? "Yes" : "No")
                     << " got=" << trim(out) << "\ninput:\n" << in;
            }
            report(good, string(e) + " meow random#" + to_string(t));
        }
    }

    cout << "pass = " << g_pass << ", fail = " << g_fail << "\n";
    cout << (g_fail == 0 ? "all pass" : "some failed") << "\n";
    return g_fail == 0 ? 0 : 1;
}