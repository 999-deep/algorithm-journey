// class166 对拍辅助程序：每题一份暴力 + 一份随机数据生成器
//
// 用法：
//   tests.exe gen   <pid> <seed> <outfile>   生成一组随机数据
//   tests.exe brute <pid> <infile>           暴力求解，答案打到 stdout
// pid 1..7 分别对应 Code01..Code07
//
// 说明：
//   - Code02 的官方实现把边的存在区间 [l, r] 挂成 [l+1, r]，暴力严格按同一约定
//     计算，所以对拍验证的是「与官方实现同语义」的正确性。
//   - 生成器保证输入合法：Code01 删除的边一定存在，Code05 的 A 不加重复边也不成环。
#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <queue>
#include <random>
#include <set>
#include <string>
#include <vector>

using namespace std;

struct DSU {
    vector<int> f, sz;
    void init(int n) {
        f.resize(n + 1);
        sz.assign(n + 1, 1);
        for (int i = 0; i <= n; i++) {
            f[i] = i;
        }
    }
    int find(int x) {
        while (f[x] != x) {
            f[x] = f[f[x]];
            x = f[x];
        }
        return x;
    }
    bool merge(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return false;
        }
        f[b] = a;
        sz[a] += sz[b];
        return true;
    }
    int size(int x) {
        return sz[find(x)];
    }
};

static bool bipartite(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> adj(n + 1);
    for (auto& e : edges) {
        adj[e.first].push_back(e.second);
        adj[e.second].push_back(e.first);
    }
    vector<int> col(n + 1, -1);
    for (int s = 1; s <= n; s++) {
        if (col[s] != -1) {
            continue;
        }
        col[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int a = q.front();
            q.pop();
            for (int b : adj[a]) {
                if (col[b] == -1) {
                    col[b] = col[a] ^ 1;
                    q.push(b);
                } else if (col[b] == col[a]) {
                    return false;
                }
            }
        }
    }
    return true;
}

// ============ 暴力解法 ============

// Code01：操作 0 加边、1 删边、2 询问连通
static void brute1(istream& in) {
    int n, m;
    in >> n >> m;
    set<pair<int, int>> E;
    for (int i = 0; i < m; i++) {
        int t, x, y;
        in >> t >> x >> y;
        if (x > y) {
            swap(x, y);
        }
        if (t == 0) {
            E.insert({x, y});
        } else if (t == 1) {
            E.erase({x, y});
        } else {
            vector<char> vis(n + 1, 0);
            vector<int> st;
            st.push_back(x);
            vis[x] = 1;
            while (!st.empty()) {
                int a = st.back();
                st.pop_back();
                for (auto& e : E) {
                    if (e.first == a && !vis[e.second]) {
                        vis[e.second] = 1;
                        st.push_back(e.second);
                    }
                    if (e.second == a && !vis[e.first]) {
                        vis[e.first] = 1;
                        st.push_back(e.first);
                    }
                }
            }
            cout << (vis[y] ? "Y" : "N") << "\n";
        }
    }
}

// Code02：每个时刻 1..k，看该时刻存在的边是否构成二分图
static void brute2(istream& in) {
    int n, m, k;
    in >> n >> m >> k;
    vector<int> x(m), y(m), l(m), r(m);
    for (int i = 0; i < m; i++) {
        in >> x[i] >> y[i] >> l[i] >> r[i];
    }
    for (int t = 1; t <= k; t++) {
        vector<pair<int, int>> es;
        for (int i = 0; i < m; i++) {
            if (l[i] + 1 <= t && t <= r[i]) {
                es.push_back({x[i], y[i]});
            }
        }
        cout << (bipartite(n, es) ? "Yes" : "No") << "\n";
    }
}

// Code03：枚举答案 x，看去掉所有权值为 x 的边后图是否连通
static void brute3(istream& in) {
    int n, m;
    in >> n >> m;
    vector<int> x(m), y(m), w(m);
    for (int i = 0; i < m; i++) {
        in >> x[i] >> y[i] >> w[i];
    }
    for (int ans = 0; ans <= m + 2; ans++) {
        DSU d;
        d.init(n);
        for (int i = 0; i < m; i++) {
            if (w[i] != ans) {
                d.merge(x[i], y[i]);
            }
        }
        bool ok = true;
        for (int i = 2; i <= n && ok; i++) {
            if (d.find(i) != d.find(1)) {
                ok = false;
            }
        }
        if (ok) {
            cout << ans << "\n";
            return;
        }
    }
    cout << -1 << "\n";
}

// Code04：枚举所有点对，统计路径上出现恰好一次的颜色数
static void brute4(istream& in) {
    int n;
    in >> n;
    vector<vector<pair<int, int>>> adj(n + 1);
    for (int i = 1; i < n; i++) {
        int x, y, c;
        in >> x >> y >> c;
        adj[x].push_back({y, c});
        adj[y].push_back({x, c});
    }
    long long ans = 0;
    for (int s = 1; s <= n; s++) {
        // 从 s 出发的一次 BFS 同时拿到到所有点的路径颜色计数
        vector<int> par(n + 1, 0), pc(n + 1, 0), col(n + 1, -1);
        vector<char> vis(n + 1, 0);
        queue<int> q;
        q.push(s);
        vis[s] = 1;
        col[s] = 0;
        while (!q.empty()) {
            int a = q.front();
            q.pop();
            for (auto& e : adj[a]) {
                if (!vis[e.first]) {
                    vis[e.first] = 1;
                    par[e.first] = a;
                    pc[e.first] = e.second;
                    q.push(e.first);
                }
            }
        }
        for (int t = s + 1; t <= n; t++) {
            vector<int> cnt(n + 2, 0);
            int cur = t;
            while (cur != s) {
                cnt[pc[cur]]++;
                cur = par[cur];
            }
            for (int c = 1; c <= n; c++) {
                if (cnt[c] == 1) {
                    ans++;
                }
            }
        }
    }
    cout << ans << "\n";
}

// Code05：询问时临时删掉这条边，两侧连通块大小相乘
static void brute5(istream& in) {
    int n, q;
    in >> n >> q;
    set<pair<int, int>> E;
    for (int i = 0; i < q; i++) {
        char t;
        int x, y;
        in >> t >> x >> y;
        if (t == 'A') {
            if (x > y) {
                swap(x, y);
            }
            E.insert({x, y});
        } else {
            int a = min(x, y), b = max(x, y);
            E.erase({a, b});
            DSU d;
            d.init(n);
            for (auto& e : E) {
                d.merge(e.first, e.second);
            }
            long long res = 1LL * d.size(a) * d.size(b);
            E.insert({a, b});
            cout << res << "\n";
        }
    }
}

// Code06：每个时刻删掉给定边后判断图是否连通
static void brute6(istream& in) {
    int n, m;
    in >> n >> m;
    vector<int> u(m + 1), v(m + 1);
    for (int i = 1; i <= m; i++) {
        in >> u[i] >> v[i];
    }
    int k;
    in >> k;
    vector<vector<int>> del(k + 1);
    for (int i = 1; i <= k; i++) {
        int c;
        in >> c;
        for (int j = 0; j < c; j++) {
            int e;
            in >> e;
            del[i].push_back(e);
        }
    }
    for (int t = 1; t <= k; t++) {
        vector<char> dead(m + 1, 0);
        for (int e : del[t]) {
            dead[e] = 1;
        }
        DSU d;
        d.init(n);
        for (int i = 1; i <= m; i++) {
            if (!dead[i]) {
                d.merge(u[i], v[i]);
            }
        }
        bool ok = true;
        for (int i = 2; i <= n && ok; i++) {
            if (d.find(i) != d.find(1)) {
                ok = false;
            }
        }
        cout << (ok ? "Connected" : "Disconnected") << "\n";
    }
}

// Code07：逐操作试涂色，每种颜色类内部必须二分图
static void brute7(istream& in) {
    int n, m, k, q;
    in >> n >> m >> k >> q;
    vector<int> u(m + 1), v(m + 1);
    for (int i = 1; i <= m; i++) {
        in >> u[i] >> v[i];
    }
    vector<int> color(m + 1, 0);
    for (int i = 0; i < q; i++) {
        int e, c;
        in >> e >> c;
        int old = color[e];
        color[e] = c;
        bool ok = true;
        for (int cc = 1; cc <= k && ok; cc++) {
            vector<pair<int, int>> es;
            for (int j = 1; j <= m; j++) {
                if (color[j] == cc) {
                    es.push_back({u[j], v[j]});
                }
            }
            if (!bipartite(n, es)) {
                ok = false;
            }
        }
        if (!ok) {
            color[e] = old;
        }
        cout << (ok ? "YES" : "NO") << "\n";
    }
}

// ============ 随机数据生成 ============

static void gen1(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 5);
    int m = 1 + (int)(rng() % 12);
    set<pair<int, int>> E;
    vector<string> lines;
    for (int i = 0; i < m; i++) {
        int r = (int)(rng() % 10);
        int lim = n * (n - 1) / 2;
        if (r < 4 && (int)E.size() < lim) {
            int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
            if (x == y) {
                i--;
                continue;
            }
            if (x > y) {
                swap(x, y);
            }
            if (E.count({x, y})) {
                i--;
                continue;
            }
            E.insert({x, y});
            lines.push_back("0 " + to_string(x) + " " + to_string(y));
        } else if (r < 6 && !E.empty()) {
            int idx = (int)(rng() % E.size());
            auto it = E.begin();
            advance(it, idx);
            lines.push_back("1 " + to_string(it->first) + " " + to_string(it->second));
            E.erase(it);
        } else {
            int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
            lines.push_back("2 " + to_string(x) + " " + to_string(y));
        }
    }
    out << n << " " << m << "\n";
    for (auto& s : lines) {
        out << s << "\n";
    }
}

static void gen2(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 5);
    int k = 2 + (int)(rng() % 4);
    int m = (int)(rng() % 9);
    out << n << " " << m << " " << k << "\n";
    for (int i = 0; i < m; i++) {
        int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
        while (x == y) {
            y = 1 + (int)(rng() % n);
        }
        int l = (int)(rng() % k);
        int r = l + 1 + (int)(rng() % (k - l));
        out << x << " " << y << " " << l << " " << r << "\n";
    }
}

static void gen3(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 6);
    out << n << " " << n - 1 << "\n";
    for (int i = 2; i <= n; i++) {
        int p = 1 + (int)(rng() % (i - 1));
        int w = (int)(rng() % n);
        int a = p, b = i;
        if (rng() % 2) {
            swap(a, b);
        }
        out << a << " " << b << " " << w << "\n";
    }
}

static void gen4(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 7);
    out << n << "\n";
    for (int i = 2; i <= n; i++) {
        int p = 1 + (int)(rng() % (i - 1));
        int c = 1 + (int)(rng() % n);
        out << p << " " << i << " " << c << "\n";
    }
}

static void gen5(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 6);
    int q = 1 + (int)(rng() % 10);
    vector<string> lines;
    set<pair<int, int>> E;
    DSU d;
    d.init(n);
    for (int i = 0; i < q; i++) {
        // 找一条能加的边：两端不同且不在同一棵树里（保证始终是森林）
        bool canAdd = false;
        int ax = 0, ay = 0;
        for (int t = 0; t < 30 && !canAdd; t++) {
            int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
            if (x != y && d.find(x) != d.find(y)) {
                canAdd = true;
                ax = x;
                ay = y;
            }
        }
        // Q 必须针对一条真实存在的边（题目保证），所以只能从已有边里挑
        bool doAdd = canAdd && (i == 0 || E.empty() || rng() % 2 == 0);
        if (doAdd) {
            int a = min(ax, ay), b = max(ax, ay);
            E.insert({a, b});
            d.merge(a, b);
            lines.push_back("A " + to_string(ax) + " " + to_string(ay));
        } else {
            auto it = E.begin();
            advance(it, (int)(rng() % E.size()));
            lines.push_back("Q " + to_string(it->first) + " " + to_string(it->second));
        }
    }
    out << n << " " << q << "\n";
    for (auto& s : lines) {
        out << s << "\n";
    }
}

static void gen6(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 4);
    int maxm = n * (n - 1) / 2;
    int m = 1 + (int)(rng() % (maxm < 6 ? maxm : 6));
    set<pair<int, int>> E;
    vector<pair<int, int>> es;
    while ((int)es.size() < m) {
        int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
        if (x == y) {
            continue;
        }
        if (x > y) {
            swap(x, y);
        }
        if (E.count({x, y})) {
            continue;
        }
        E.insert({x, y});
        es.push_back({x, y});
    }
    out << n << " " << m << "\n";
    for (auto& e : es) {
        out << e.first << " " << e.second << "\n";
    }
    int k = 1 + (int)(rng() % 4);
    out << k << "\n";
    for (int i = 1; i <= k; i++) {
        int c = 1 + (int)(rng() % m);
        if (c > 4) {
            c = 4;
        }
        set<int> pick;
        while ((int)pick.size() < c) {
            pick.insert(1 + (int)(rng() % m));
        }
        out << c;
        for (int e : pick) {
            out << " " << e;
        }
        out << "\n";
    }
}

static void gen7(mt19937& rng, ostream& out) {
    int n = 2 + (int)(rng() % 3);
    int m = 1 + (int)(rng() % 3);
    set<pair<int, int>> E;
    vector<pair<int, int>> es;
    int guard = 0;
    while ((int)es.size() < m && guard++ < 1000) {
        int x = 1 + (int)(rng() % n), y = 1 + (int)(rng() % n);
        if (x == y) {
            continue;
        }
        if (x > y) {
            swap(x, y);
        }
        if (E.count({x, y})) {
            continue;
        }
        E.insert({x, y});
        es.push_back({x, y});
    }
    if (es.empty()) {
        es.push_back({1, 2});
    }
    int k = 2 + (int)(rng() % 2);
    int q = 1 + (int)(rng() % 6);
    out << n << " " << es.size() << " " << k << " " << q << "\n";
    for (auto& e : es) {
        out << e.first << " " << e.second << "\n";
    }
    for (int i = 0; i < q; i++) {
        out << 1 + (int)(rng() % es.size()) << " " << 1 + (int)(rng() % k) << "\n";
    }
}

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    if (argc < 4) {
        cerr << "usage: tests.exe gen <pid> <seed> <outfile> | tests.exe brute <pid> <infile>\n";
        return 1;
    }
    string mode = argv[1];
    int pid = atoi(argv[2]);
    if (pid < 1 || pid > 7) {
        cerr << "bad pid\n";
        return 1;
    }
    if (mode == "gen") {
        if (argc < 5) {
            return 1;
        }
        mt19937 rng((unsigned)atoi(argv[3]));
        ofstream out(argv[4]);
        switch (pid) {
        case 1: gen1(rng, out); break;
        case 2: gen2(rng, out); break;
        case 3: gen3(rng, out); break;
        case 4: gen4(rng, out); break;
        case 5: gen5(rng, out); break;
        case 6: gen6(rng, out); break;
        default: gen7(rng, out); break;
        }
    } else {
        ifstream in(argv[3]);
        switch (pid) {
        case 1: brute1(in); break;
        case 2: brute2(in); break;
        case 3: brute3(in); break;
        case 4: brute4(in); break;
        case 5: brute5(in); break;
        case 6: brute6(in); break;
        default: brute7(in); break;
        }
    }
    return 0;
}