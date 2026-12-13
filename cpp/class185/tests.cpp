// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  tests
// 用法：把本文件夹里的 15 个 .exe 放在同一个目录下，
//       再编译本文件为 tests.exe 并运行，自动对拍 7 道题的全部写法。
//       每题随机造小数据（n <= 9），用暴力算法核答案，不写死样例。
// 编译：g++ -std=c++17 -Wall -O2 -o tests.exe tests.cpp
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static mt19937 rng;

int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

string readFile(const string& f) {
    ifstream in(f);
    stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

void writeFile(const string& f, const string& s) {
    ofstream o(f);
    o << s;
}

vector<string> tokens(const string& s) {
    istringstream is(s);
    vector<string> t;
    string x;
    while (is >> x) t.push_back(x);
    return t;
}

string flat(const string& s) {
    string r;
    for (char c : s) r += (c == '\n' ? '|' : c);
    return r;
}

// 每题最多 4 份写法
const char* EXES[7][4] = {
    { "Code01_Wave1.exe", nullptr, nullptr, nullptr },
    { "Code02_Game1.exe", "Code02_Game2.exe", nullptr, nullptr },
    { "Code03_AtmTree1.exe", "Code03_AtmTree2.exe", nullptr, nullptr },
    { "Code04_Fantasy1.exe", "Code04_Fantasy2.exe", nullptr, nullptr },
    { "Code05_OpenStore1.exe", "Code05_OpenStore2.exe", nullptr, nullptr },
    { "Code06_ChengDu1.exe", "Code06_ChengDu2.exe", nullptr, nullptr },
    { "Code07_HideSeek1.exe", "Code07_HideSeek2.exe", "Code07_HideSeek3.exe", "Code07_HideSeek4.exe" }
};

const int FILES[7] = { 1, 2, 2, 2, 2, 2, 4 };

// ---------------- 小工具：暴力用的树 ----------------
struct SmallTree {
    int n;
    vector<vector<pair<int, ll>>> adj;

    void init(int nn) {
        n = nn;
        adj.assign(n + 1, {});
    }
    void addEdge(int a, int b, ll w) {
        adj[a].push_back({ b, w });
        adj[b].push_back({ a, w });
    }
    vector<ll> distFrom(int s) const {
        vector<ll> d(n + 1, 0);
        vector<char> vis(n + 1, 0);
        vector<int> st;
        st.push_back(s);
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t k = 0; k < adj[u].size(); k++) {
                int y = adj[u][k].first;
                if (!vis[y]) {
                    vis[y] = 1;
                    d[y] = d[u] + adj[u][k].second;
                    st.push_back(y);
                }
            }
        }
        return d;
    }
};

vector<int> randPerm(int n) {
    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) p[i] = i;
    shuffle(p.begin() + 1, p.end(), rng);
    return p;
}

// 题 1：震波 P6329（XOR 强制在线）
string gen1() {
    int n = rnd(2, 9);
    int m = rnd(2, 6);
    vector<int> perm = randPerm(n);
    SmallTree t;
    t.init(n);
    vector<int> arr(n + 1);
    stringstream ss;
    ss << n << " " << m << "\n";
    for (int i = 1; i <= n; i++) {
        arr[i] = rnd(1, 20);
        ss << arr[i] << (i == n ? '\n' : ' ');
    }
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        t.addEdge(perm[p], perm[v], 1);
        ss << perm[p] << " " << perm[v] << "\n";
    }
    int lastAns = 0;
    for (int i = 1; i <= m; i++) {
        if (rnd(0, 1) == 0 || i == 1) {
            int x = rnd(1, n);
            int k = rnd(0, n);
            vector<ll> d = t.distFrom(x);
            int sum = 0;
            for (int y = 1; y <= n; y++) {
                if (d[y] <= k) sum += arr[y];
            }
            ss << 0 << " " << (x ^ lastAns) << " " << (k ^ lastAns) << "\n";
            lastAns = sum;
        } else {
            int x = rnd(1, n);
            int v = rnd(1, 20);
            ss << 1 << " " << (x ^ lastAns) << " " << (v ^ lastAns) << "\n";
            arr[x] = v;
        }
    }
    return ss.str();
}

// 题 2：烁烁的游戏 P10603
string gen2() {
    int n = rnd(2, 9);
    int m = rnd(2, 6);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << " " << m << "\n";
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << "\n";
    }
    for (int i = 1; i <= m; i++) {
        if (rnd(0, 1) == 0) {
            ss << "M " << rnd(1, n) << " " << rnd(0, n) << " " << rnd(-10, 10) << "\n";
        } else {
            ss << "Q " << rnd(1, n) << "\n";
        }
    }
    return ss.str();
}

// 题 3：Atm的树 P10604
string gen3() {
    int n = rnd(2, 8);
    int k = rnd(1, n - 1);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << " " << k << "\n";
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << " " << rnd(1, 10) << "\n";
    }
    return ss.str();
}

// 题 4：幻想乡战略游戏 P3345
string gen4() {
    int n = rnd(2, 8);
    int m = rnd(1, 5);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << " " << m << "\n";
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << " " << rnd(1, 10) << "\n";
    }
    // 题目保证任何时候点权不会出现负数，所以 v 的下界要跟着当前点权走
    vector<int> val(n + 1, 0);
    for (int i = 1; i <= m; i++) {
        int x = rnd(1, n);
        int lo = -min(val[x], 5);
        int v = rnd(lo, 5);
        val[x] += v;
        ss << x << " " << v << "\n";
    }
    return ss.str();
}

// 题 5：开店 P3241（(lastAns + x) % A 强制在线）
string gen5() {
    int n = rnd(2, 8);
    int m = rnd(2, 6);
    vector<int> perm = randPerm(n);
    SmallTree t;
    t.init(n);
    vector<int> age(n + 1);
    int A = rnd(6, 12);
    stringstream ss;
    ss << n << " " << m << " " << A << "\n";
    for (int i = 1; i <= n; i++) {
        age[i] = rnd(0, A - 1);
        ss << age[i] << (i == n ? '\n' : ' ');
    }
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        int w = rnd(1, 10);
        t.addEdge(perm[p], perm[v], w);
        ss << perm[p] << " " << perm[v] << " " << w << "\n";
    }
    ll lastAns = 0;
    for (int i = 1; i <= m; i++) {
        int u = rnd(1, n);
        int l = rnd(0, A - 1);
        int r = rnd(0, A - 1);
        if (l > r) swap(l, r);
        vector<ll> d = t.distFrom(u);
        ll sum = 0;
        for (int y = 1; y <= n; y++) {
            if (age[y] >= l && age[y] <= r) sum += d[y];
        }
        int el = (int) (((l - lastAns) % A + A) % A);
        int er = (int) (((r - lastAns) % A + A) % A);
        ss << u << " " << el << " " << er << "\n";
        lastAns = sum;
    }
    return ss.str();
}

// 题 6：成都七中 P5311
string gen6() {
    int n = rnd(2, 8);
    int q = rnd(1, 5);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << " " << q << "\n";
    for (int i = 1; i <= n; i++) {
        ss << rnd(1, 3) << (i == n ? '\n' : ' ');
    }
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << "\n";
    }
    for (int i = 1; i <= q; i++) {
        int l = rnd(1, n);
        int r = rnd(l, n);
        ss << l << " " << r << " " << rnd(1, n) << "\n";
    }
    return ss.str();
}

// 题 7：捉迷藏 P2056
string gen7() {
    int n = rnd(2, 9);
    int m = rnd(1, 8);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << "\n";
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << "\n";
    }
    ss << m << "\n";
    for (int i = 1; i <= m; i++) {
        if (rnd(0, 2) == 0 || i == m) {
            ss << "C " << rnd(1, n) << "\n";
        } else {
            ss << "G\n";
        }
    }
    return ss.str();
}

string gen(int p) {
    if (p == 1) return gen1();
    if (p == 2) return gen2();
    if (p == 3) return gen3();
    if (p == 4) return gen4();
    if (p == 5) return gen5();
    if (p == 6) return gen6();
    return gen7();
}

// ---------------- 暴力 ----------------
string brute1(const string& in) {
    istringstream is(in);
    int n, m;
    is >> n >> m;
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) is >> arr[i];
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        is >> u >> v;
        t.addEdge(u, v, 1);
    }
    int lastAns = 0;
    string out;
    for (int i = 0; i < m; i++) {
        int op, x, y;
        is >> op >> x >> y;
        x ^= lastAns;
        y ^= lastAns;
        if (op == 0) {
            vector<ll> d = t.distFrom(x);
            int sum = 0;
            for (int v = 1; v <= n; v++) {
                if (d[v] <= y) sum += arr[v];
            }
            out += to_string(sum) + "\n";
            lastAns = sum;
        } else {
            arr[x] = y;
        }
    }
    return out;
}

string brute2(const string& in) {
    istringstream is(in);
    int n, m;
    is >> n >> m;
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        is >> u >> v;
        t.addEdge(u, v, 1);
    }
    vector<ll> val(n + 1, 0);
    string out;
    for (int i = 0; i < m; i++) {
        string op;
        is >> op;
        if (op == "M") {
            int x, k, v;
            is >> x >> k >> v;
            vector<ll> d = t.distFrom(x);
            for (int y = 1; y <= n; y++) {
                if (d[y] <= k) val[y] += v;
            }
        } else {
            int x;
            is >> x;
            out += to_string(val[x]) + "\n";
        }
    }
    return out;
}

string brute3(const string& in) {
    istringstream is(in);
    int n, k;
    is >> n >> k;
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        is >> u >> v >> w;
        t.addEdge(u, v, w);
    }
    string out;
    for (int x = 1; x <= n; x++) {
        vector<ll> d = t.distFrom(x);
        vector<ll> v;
        for (int y = 1; y <= n; y++) {
            if (y != x) v.push_back(d[y]);
        }
        sort(v.begin(), v.end());
        long long ans = (k - 1 < (int) v.size()) ? v[k - 1] : -1;
        out += to_string(ans) + "\n";
    }
    return out;
}

string brute4(const string& in) {
    istringstream is(in);
    int n, m;
    is >> n >> m;
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        is >> u >> v >> w;
        t.addEdge(u, v, w);
    }
    vector<ll> val(n + 1, 0);
    vector<vector<ll>> d(n + 1);
    string out;
    for (int i = 0; i < m; i++) {
        int x, v;
        is >> x >> v;
        val[x] += v;
        ll best = LLONG_MAX;
        for (int p = 1; p <= n; p++) {
            vector<ll> dd = t.distFrom(p);
            ll cost = 0;
            for (int y = 1; y <= n; y++) cost += val[y] * dd[y];
            best = min(best, cost);
        }
        out += to_string(best) + "\n";
    }
    return out;
}

string brute5(const string& in) {
    istringstream is(in);
    int n, m, A;
    is >> n >> m >> A;
    vector<int> age(n + 1);
    for (int i = 1; i <= n; i++) is >> age[i];
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        is >> u >> v >> w;
        t.addEdge(u, v, w);
    }
    ll lastAns = 0;
    string out;
    for (int i = 0; i < m; i++) {
        int u, l, r;
        is >> u >> l >> r;
        l = (int) ((lastAns + l) % A);
        r = (int) ((lastAns + r) % A);
        if (l > r) swap(l, r);
        vector<ll> d = t.distFrom(u);
        ll sum = 0;
        for (int y = 1; y <= n; y++) {
            if (age[y] >= l && age[y] <= r) sum += d[y];
        }
        out += to_string(sum) + "\n";
        lastAns = sum;
    }
    return out;
}

string brute6(const string& in) {
    istringstream is(in);
    int n, q;
    is >> n >> q;
    vector<int> color(n + 1);
    for (int i = 1; i <= n; i++) is >> color[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        is >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    string out;
    for (int i = 0; i < q; i++) {
        int l, r, x;
        is >> l >> r >> x;
        // 只在 [l,r] 的点里 BFS
        vector<char> inRange(n + 1, 0), vis(n + 1, 0);
        for (int v = l; v <= r; v++) inRange[v] = 1;
        vector<char> have(32, 0);
        if (inRange[x]) {
            vector<int> st;
            st.push_back(x);
            vis[x] = 1;
            while (!st.empty()) {
                int u = st.back();
                st.pop_back();
                have[color[u]] = 1;
                for (int y : adj[u]) {
                    if (inRange[y] && !vis[y]) {
                        vis[y] = 1;
                        st.push_back(y);
                    }
                }
            }
        }
        int cnt = 0;
        for (int c = 0; c < 32; c++) cnt += have[c];
        out += to_string(cnt) + "\n";
    }
    return out;
}

string brute7(const string& in) {
    istringstream is(in);
    int n;
    is >> n;
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        is >> u >> v;
        t.addEdge(u, v, 1);
    }
    vector<char> black(n + 1, 1);
    int blackCnt = n;
    int m;
    is >> m;
    string out;
    for (int i = 0; i < m; i++) {
        string op;
        is >> op;
        if (op == "C") {
            int x;
            is >> x;
            black[x] = !black[x];
            blackCnt += black[x] ? 1 : -1;
        } else {
            if (blackCnt <= 1) {
                out += to_string(blackCnt - 1) + "\n";
            } else {
                ll best = 0;
                for (int x = 1; x <= n; x++) {
                    if (!black[x]) continue;
                    vector<ll> d = t.distFrom(x);
                    for (int y = x + 1; y <= n; y++) {
                        if (black[y]) best = max(best, d[y]);
                    }
                }
                out += to_string(best) + "\n";
            }
        }
    }
    return out;
}

string brute(int p, const string& in) {
    if (p == 1) return brute1(in);
    if (p == 2) return brute2(in);
    if (p == 3) return brute3(in);
    if (p == 4) return brute4(in);
    if (p == 5) return brute5(in);
    if (p == 6) return brute6(in);
    return brute7(in);
}

// ---------------- 跑一个 exe ----------------
string runExe(const string& exe, const string& inText) {
    writeFile("in.txt", inText);
    string cmd = exe + " < in.txt > out.txt 2>err.txt";
    int rc = system(cmd.c_str());
    if (rc != 0) {
        return string("EXE_FAIL_") + to_string(rc) + "_" + readFile("err.txt");
    }
    return readFile("out.txt");
}

int main() {
    int total = 0, bad = 0;
    for (int p = 1; p <= 7; p++) {
        int T = (p == 7) ? 12 : 20;
        int probBad = 0;
        for (int s = 1; s <= T; s++) {
            rng.seed((unsigned) (p * 100003 + s * 7919));
            string in = gen(p);
            string exp = brute(p, in);
            for (int k = 0; k < FILES[p - 1]; k++) {
                string got = runExe(EXES[p - 1][k], in);
                total++;
                if (tokens(got) != tokens(exp)) {
                    bad++;
                    probBad++;
                    printf("[FAIL] P%d seed=%d %s\n  in : %s\n  exp: %s\n  got: %s\n",
                           p, s, EXES[p - 1][k], flat(in).c_str(), flat(exp).c_str(), flat(got).c_str());
                }
            }
        }
        printf("problem %d : %d cases x %d files, fail=%d\n", p, T, FILES[p - 1], probBad);
    }
    printf("total checks=%d fail=%d\n", total, bad);
    return bad == 0 ? 0 : 1;
}
