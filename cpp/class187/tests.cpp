// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  tests
// 用法：把本文件夹里的 10 个 .exe 放在同一个目录下，
//       再编译本文件为 tests.exe 并运行，自动对拍 5 道题的两种写法。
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

// 把多行输出压成一行，方便打印
string flat(const string& s) {
    string r;
    for (char c : s) r += (c == '\n' ? '|' : c);
    return r;
}

const char* EXES[5][2] = {
    { "Code01_LongestPathTree1.exe", "Code01_LongestPathTree2.exe" },
    { "Code02_Cobweb1.exe", "Code02_Cobweb2.exe" },
    { "Code03_PersistentEdgeDecompositionTree1.exe", "Code03_PersistentEdgeDecompositionTree2.exe" },
    { "Code04_ViolentWriting1.exe", "Code04_ViolentWriting2.exe" },
    { "Code05_Passage1.exe", "Code05_Passage2.exe" }
};

// ---------------- 小工具：暴力用的树 ----------------
struct SmallTree {
    int n;
    vector<int> eu, ev;
    vector<ll> wt;
    vector<vector<pair<int, int>>> adj;
    vector<int> par, dep;
    vector<ll> dis;

    void init(int nn) {
        n = nn;
        eu.assign(n - 1, 0);
        ev.assign(n - 1, 0);
        wt.assign(n - 1, 0);
        adj.assign(n + 1, {});
        par.assign(n + 1, 0);
        dep.assign(n + 1, 0);
        dis.assign(n + 1, 0);
    }
    void addEdge(int idx, int a, int b, ll w) {
        eu[idx] = a;
        ev[idx] = b;
        wt[idx] = w;
        adj[a].push_back({ b, idx });
        adj[b].push_back({ a, idx });
    }
    int other(int idx, int x) const {
        return eu[idx] == x ? ev[idx] : eu[idx];
    }
    // u -> v 经过的边（按边号）
    vector<int> pathEdges(int u, int v) const {
        vector<int> pe(n + 1, -1);
        vector<int> q;
        q.push_back(u);
        pe[u] = -2;
        for (size_t h = 0; h < q.size(); h++) {
            int x = q[h];
            for (size_t k = 0; k < adj[x].size(); k++) {
                int y = adj[x][k].first;
                if (pe[y] == -1) {
                    pe[y] = adj[x][k].second;
                    q.push_back(y);
                }
            }
        }
        vector<int> res;
        int cur = v;
        while (cur != u) {
            int e = pe[cur];
            res.push_back(e);
            cur = other(e, cur);
        }
        return res;
    }
    void buildRooted(int root) {
        vector<char> vis(n + 1, 0);
        vector<int> st;
        st.push_back(root);
        vis[root] = 1;
        par[root] = 0;
        dep[root] = 0;
        dis[root] = 0;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (size_t k = 0; k < adj[u].size(); k++) {
                int y = adj[u][k].first;
                if (!vis[y]) {
                    vis[y] = 1;
                    par[y] = u;
                    dep[y] = dep[u] + 1;
                    dis[y] = dis[u] + wt[adj[u][k].second];
                    st.push_back(y);
                }
            }
        }
    }
    int lca(int x, int y) const {
        while (dep[x] > dep[y]) x = par[x];
        while (dep[y] > dep[x]) y = par[y];
        while (x != y) {
            x = par[x];
            y = par[y];
        }
        return x;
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
                    d[y] = d[u] + wt[adj[u][k].second];
                    st.push_back(y);
                }
            }
        }
        return d;
    }
};

// ---------------- 造数据 ----------------
vector<int> randPerm(int n) {
    vector<int> p(n + 1);
    for (int i = 1; i <= n; i++) p[i] = i;
    shuffle(p.begin() + 1, p.end(), rng);
    return p;
}

// 题 1：最长道路tree
string gen1() {
    int n = rnd(2, 9);
    vector<int> perm = randPerm(n);
    bool chain = (rnd(0, 2) == 0);
    stringstream ss;
    ss << n << "\n";
    for (int i = 1; i <= n; i++) {
        ss << rnd(1, 20) << (i == n ? '\n' : ' ');
    }
    for (int v = 2; v <= n; v++) {
        int p = chain ? v - 1 : rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << "\n";
    }
    return ss.str();
}

// 题 2：红黑蛛网
string gen2() {
    int n = rnd(2, 8);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << "\n";
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << " " << rnd(1, 1000) << " " << rnd(0, 1) << "\n";
    }
    return ss.str();
}

// 题 3：可持久化边分树（强制在线，要自己维护 lastAns 再编码）
string gen3() {
    int n = rnd(2, 8);
    int q = rnd(1, 6);
    SmallTree t;
    t.init(n);
    stringstream ss;
    ss << n << " " << q << "\n";
    vector<int> perm = randPerm(n);
    for (int i = 1; i <= n; i++) {
        ss << perm[i] << (i == n ? '\n' : ' ');
    }
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        int w = rnd(0, 10);
        t.addEdge(v - 2, perm[p], perm[v], w);
        ss << perm[p] << " " << perm[v] << " " << w << "\n";
    }
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) arr[i] = perm[i];
    ll lastAns = 0;
    ll mask = (1LL << 30) - 1;
    for (int i = 0; i < q; i++) {
        if (rnd(0, 2) != 0) {
            int x = rnd(1, n);
            int y = rnd(x, n);
            int z = rnd(1, n);
            vector<ll> d = t.distFrom(z);
            ll sum = 0;
            for (int j = x; j <= y; j++) {
                sum += d[arr[j]];
            }
            ss << 1 << " " << (1LL * x ^ lastAns) << " " << (1LL * y ^ lastAns)
               << " " << (1LL * z ^ lastAns) << "\n";
            lastAns = sum;
            lastAns &= mask;
        } else {
            int x = rnd(1, n - 1);
            ss << 2 << " " << (1LL * x ^ lastAns) << "\n";
            swap(arr[x], arr[x + 1]);
        }
    }
    return ss.str();
}

// 题 4：暴力写挂（两棵树，边权可负）
string gen4() {
    int n = rnd(2, 9);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << "\n";
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << " " << rnd(-5, 5) << "\n";
    }
    for (int v = 2; v <= n; v++) {
        int p = rnd(1, v - 1);
        ss << perm[p] << " " << perm[v] << " " << rnd(-5, 5) << "\n";
    }
    return ss.str();
}

// 题 5：通道（三棵树）
string gen5() {
    int n = rnd(2, 8);
    vector<int> perm = randPerm(n);
    stringstream ss;
    ss << n << "\n";
    for (int k = 0; k < 3; k++) {
        for (int v = 2; v <= n; v++) {
            int p = rnd(1, v - 1);
            ss << perm[p] << " " << perm[v] << " " << rnd(0, 10) << "\n";
        }
    }
    return ss.str();
}

string gen(int p) {
    if (p == 1) return gen1();
    if (p == 2) return gen2();
    if (p == 3) return gen3();
    if (p == 4) return gen4();
    return gen5();
}

// ---------------- 暴力 ----------------
ll brute1(const string& in) {
    istringstream is(in);
    int n;
    is >> n;
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) is >> arr[i];
    SmallTree t;
    t.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        is >> u >> v;
        t.addEdge(i, u, v, 1);
    }
    ll best = LLONG_MIN;
    for (int x = 1; x <= n; x++) {
        for (int y = x + 1; y <= n; y++) {
            vector<int> es = t.pathEdges(x, y);
            int cnt = (int) es.size() + 1;
            int mn = min(arr[x], arr[y]);
            // 路径上的点：从 x 沿边走，把沿途的点也纳入最小值
            int cur = x;
            for (size_t k = 0; k < es.size(); k++) {
                cur = t.other(es[k], cur);
                mn = min(mn, arr[cur]);
            }
            best = max(best, (ll) cnt * mn);
        }
    }
    return best;
}

ll brute2(const string& in) {
    const ll MOD = 1000000007LL;
    istringstream is(in);
    int n;
    is >> n;
    SmallTree t;
    t.init(n);
    vector<int> col(n - 1, 0);
    for (int i = 0; i < n - 1; i++) {
        int u, v, w, c;
        is >> u >> v >> w >> c;
        t.addEdge(i, u, v, w);
        col[i] = c;
    }
    ll ans = 1;
    for (int x = 1; x <= n; x++) {
        for (int y = x + 1; y <= n; y++) {
            vector<int> es = t.pathEdges(x, y);
            int red = 0, black = 0;
            ll prod = 1;
            for (size_t k = 0; k < es.size(); k++) {
                if (col[es[k]] == 0) red++;
                else black++;
                prod = prod * (t.wt[es[k]] % MOD) % MOD;
            }
            if (2 * min(red, black) >= max(red, black)) {
                ans = ans * prod % MOD;
            }
        }
    }
    return ans;
}

string brute3(const string& in) {
    istringstream is(in);
    int n, q;
    is >> n >> q;
    SmallTree t;
    t.init(n);
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) is >> arr[i];
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        is >> u >> v >> w;
        t.addEdge(i, u, v, w);
    }
    ll lastAns = 0;
    ll mask = (1LL << 30) - 1;
    string out;
    for (int i = 0; i < q; i++) {
        int op;
        is >> op;
        if (op == 1) {
            ll a, b, c;
            is >> a >> b >> c;
            int x = (int) (a ^ lastAns);
            int y = (int) (b ^ lastAns);
            int z = (int) (c ^ lastAns);
            vector<ll> d = t.distFrom(z);
            ll sum = 0;
            for (int j = x; j <= y; j++) {
                sum += d[arr[j]];
            }
            out += to_string(sum) + "\n";
            lastAns = sum;
            lastAns &= mask;
        } else {
            ll a;
            is >> a;
            int x = (int) (a ^ lastAns);
            swap(arr[x], arr[x + 1]);
        }
    }
    return out;
}

ll brute4(const string& in) {
    istringstream is(in);
    int n;
    is >> n;
    SmallTree t1, t2;
    t1.init(n);
    t2.init(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        is >> u >> v >> w;
        t1.addEdge(i, u, v, w);
    }
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        is >> u >> v >> w;
        t2.addEdge(i, u, v, w);
    }
    t1.buildRooted(1);
    t2.buildRooted(1);
    ll best = LLONG_MIN;
    for (int x = 1; x <= n; x++) {
        for (int y = x; y <= n; y++) {
            ll v = t1.dis[x] + t1.dis[y] - t1.dis[t1.lca(x, y)] - t2.dis[t2.lca(x, y)];
            best = max(best, v);
        }
    }
    return best;
}

ll brute5(const string& in) {
    istringstream is(in);
    int n;
    is >> n;
    SmallTree t[3];
    for (int k = 0; k < 3; k++) {
        t[k].init(n);
    }
    for (int k = 0; k < 3; k++) {
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll w;
            is >> u >> v >> w;
            t[k].addEdge(i, u, v, w);
        }
    }
    vector<vector<ll>> d[3];
    for (int k = 0; k < 3; k++) {
        d[k].resize(n + 1);
        for (int s = 1; s <= n; s++) {
            d[k][s] = t[k].distFrom(s);
        }
    }
    ll best = LLONG_MIN;
    for (int x = 1; x <= n; x++) {
        for (int y = x + 1; y <= n; y++) {
            best = max(best, d[0][x][y] + d[1][x][y] + d[2][x][y]);
        }
    }
    return best;
}

string brute(int p, const string& in) {
    if (p == 1) return to_string(brute1(in));
    if (p == 2) return to_string(brute2(in));
    if (p == 3) return brute3(in);
    if (p == 4) return to_string(brute4(in));
    return to_string(brute5(in));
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
    for (int p = 1; p <= 5; p++) {
        int T = (p >= 4) ? 16 : 24;
        int probBad = 0;
        for (int s = 1; s <= T; s++) {
            rng.seed((unsigned) (p * 100003 + s * 7919));
            string in = gen(p);
            string exp = brute(p, in);
            for (int k = 0; k < 2; k++) {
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
        printf("problem %d : %d cases x 2 files, fail=%d\n", p, T, probBad);
    }
    printf("total checks=%d fail=%d\n", total, bad);
    return bad == 0 ? 0 : 1;
}