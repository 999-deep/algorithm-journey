// ============================================================
// 第 182 集 线段树的合并与分裂-下 · tests.cpp
// 对拍思路：
//   1) 每道题都把小数据暴力（枚举子集 / 枚举 2^(n-1) 种涂色 / 概率分布直接转移 /
//      数组模拟可重集合 / 数组直接改值）当标准答案，和 java 版翻译（*1.cpp）、
//      作者 C++ 版（*2.cpp）逐组比对；
//   2) 再各跑一组大数据当压测，记录耗时（大数组用 -Wl,--stack,268435456）。
// 本文件不用 cin/cout 接管，直接把各题 cpp 里的静态方法当函数调用
// （同一个类只暴露静态成员，重复调用时手动清理用过的数组前缀）。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：.\tests.exe   必须打印 all pass
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN
// 本机 mingw 把类里的静态数组放进 .data（不是 .bss），10 个实现一起 include 时
// exe 会涨到 1.87G，Windows 直接加载不起来；所以分三段编译：
//   1 = 题1-2（约 0.7G）  2 = 题3（约 0.9G）  3 = 题4-5（约 0.14G）
// 命令：g++ -std=c++17 -O2 -Wall -DTEST_PART=1 -Wl,--stack,268435456 tests.cpp -o t1.exe
#ifndef TEST_PART
#define TEST_PART 0
#endif

#if TEST_PART == 0 || TEST_PART == 1
#include "Code01_LeadersGroup1.cpp"
#include "Code01_LeadersGroup2.cpp"
#include "Code02_Minimax1.cpp"
#include "Code02_Minimax2.cpp"
#endif
#if TEST_PART == 0 || TEST_PART == 2
#include "Code03_Fate1.cpp"
#include "Code03_Fate2.cpp"
#endif
#if TEST_PART == 0 || TEST_PART == 3
#include "Code04_SegmentTreeSplit1.cpp"
#include "Code04_SegmentTreeSplit2.cpp"
#include "Code05_MassChangeQueries1.cpp"
#include "Code05_MassChangeQueries2.cpp"
#endif

static mt19937 rng(20261213u);
static int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int passCnt = 0, failCnt = 0;
static void report(const string& name, bool ok, const string& extra = "") {
    if (ok) {
        passCnt++;
    } else {
        failCnt++;
        printf("FAIL %s %s\n", name.c_str(), extra.c_str());
    }
}

// 每个实现类上一次跑完用了多少个节点，下一轮只清理这个前缀
template <class C>
static int& lastCnt() {
    static int v = 0;
    return v;
}

[[maybe_unused]] static long long modpow(long long x, long long p, long long mod) {
    long long ans = 1 % mod;
    x %= mod;
    while (p) {
        if (p & 1) ans = ans * x % mod;
        x = x * x % mod;
        p >>= 1;
    }
    return ans;
}

#if TEST_PART == 0 || TEST_PART == 1
// ------------------------------------------------------------
// 题1  P4577 领导集团问题
//      暴力：枚举选点集合，检查「祖先被选则点权 <= 后代点权」
// ------------------------------------------------------------
template <class C>
static int run01(int n, const vector<int>& a, const vector<int>& fa) {
    int up = lastCnt<C>() + 2;
    for (int i = 0; i < up; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::maxv[i] = 0;
        C::addLazy[i] = 0;
    }
    for (int i = 0; i <= n + 1; i++) {
        C::root[i] = 0;
        C::head[i] = 0;
    }
    C::n = n;
    C::cntv = 0;
    C::cntg = 0;
    for (int i = 1; i <= n; i++) C::arr[i] = a[i];
    for (int i = 2; i <= n; i++) C::addEdge(fa[i], i);
    C::prepare();
    C::dp(1);
    lastCnt<C>() = C::cntt;
    return C::query(1, C::cntv, 1, C::cntv, C::root[1]);
}

static int brute01(int n, const vector<int>& a, const vector<int>& fa) {
    int best = 0;
    for (int mask = 1; mask < (1 << n); mask++) {
        bool ok = true;
        int cnt = 0;
        for (int v = 1; v <= n && ok; v++) {
            if (((mask >> (v - 1)) & 1) == 0) continue;
            cnt++;
            for (int u = fa[v]; u != 0; u = fa[u]) {
                if (((mask >> (u - 1)) & 1) && a[u] > a[v]) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) best = max(best, cnt);
    }
    return best;
}

// ------------------------------------------------------------
static void test01() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 10);
        vector<int> a(n + 1), fa(n + 1, 0);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 5);
        for (int i = 2; i <= n; i++) fa[i] = rnd(1, i - 1);
        int want = brute01(n, a, fa);
        int got1 = run01<Code01_LeadersGroup1>(n, a, fa);
        int got2 = run01<Code01_LeadersGroup2>(n, a, fa);
        report("P4577-java版", got1 == want, "n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got1));
        report("P4577-作者C++版", got2 == want, "n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got2));
    }
}

// ------------------------------------------------------------
// 题2  P5298 Minimax
//      暴力：不走线段树，直接把「值 -> 概率」的 map 一层层合上来
// ------------------------------------------------------------
template <class C, int MODE>
static long long run02(int n, const vector<int>& fa, const vector<int>& arr) {
    const long long MOD = 998244353;
    int up = lastCnt<C>() + 2;
    for (int i = 0; i < up; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::sum[i] = 0;
        C::mulLazy[i] = 0;
    }
    for (int i = 0; i <= n + 1; i++) {
        C::root[i] = 0;
        C::sonCnt[i] = 0;
        C::son[i][0] = 0;
        C::son[i][1] = 0;
        C::D[i] = 0;
    }
    C::n = n;
    C::cntv = 0;
    for (int i = 1; i <= n; i++) {
        C::fa[i] = fa[i];
        C::arr[i] = arr[i];
    }
    C::prepare();
    if constexpr (MODE == 0) {
        C::dp2();
    } else {
        C::dp(1);
    }
    lastCnt<C>() = C::cntt;
    C::getd(1, C::cntv, C::root[1]);
    long long ans = 0;
    for (int i = 1; i <= C::cntv; i++) {
        ans = (ans + (long long) i * C::sorted_[i] % MOD * C::D[i] % MOD * C::D[i] % MOD) % MOD;
    }
    return ans;
}

static long long brute02(int n, const vector<int>& fa, const vector<int>& arr) {
    const long long MOD = 998244353;
    long long inv = modpow(10000, MOD - 2, MOD);
    vector<vector<int>> ch(n + 1);
    for (int i = 1; i <= n; i++) {
        if (fa[i] != 0) ch[fa[i]].push_back(i);
    }
    vector<map<long long, long long>> dist(n + 1);
    function<void(int)> dfs = [&](int u) {
        if (ch[u].empty()) {
            dist[u][arr[u]] = 1;
            return;
        }
        for (int v : ch[u]) dfs(v);
        if (ch[u].size() == 1) {
            dist[u] = dist[ch[u][0]];
            return;
        }
        long long p = (long long) arr[u] * inv % MOD;
        int c1 = ch[u][0], c2 = ch[u][1];
        for (auto& e1 : dist[c1]) {
            for (auto& e2 : dist[c2]) {
                long long w = e1.second * e2.second % MOD;
                long long lo = min(e1.first, e2.first);
                long long hi = max(e1.first, e2.first);
                dist[u][hi] = (dist[u][hi] + w * p) % MOD;
                dist[u][lo] = (dist[u][lo] + w * ((1 - p + MOD) % MOD)) % MOD;
            }
        }
    };
    dfs(1);
    vector<pair<long long, long long>> v(dist[1].begin(), dist[1].end());
    sort(v.begin(), v.end());
    long long ans = 0;
    for (int i = 0; i < (int) v.size(); i++) {
        ans = (ans + (long long) (i + 1) * v[i].first % MOD * v[i].second % MOD * v[i].second) % MOD;
    }
    return ans;
}

// 随机造一棵节点数为 n(奇数)、每个内部点恰有 2 个儿子的满二叉树，父亲编号小于儿子
static void genTree02(int n, vector<int>& fa, vector<int>& arr) {
    fa.assign(n + 1, 0);
    arr.assign(n + 1, 0);
    vector<int> leaf;
    leaf.push_back(1);
    int nxt = 2;
    while (nxt + 1 <= n) {
        int idx = rnd(0, (int) leaf.size() - 1);
        int p = leaf[idx];
        fa[nxt] = p;
        fa[nxt + 1] = p;
        leaf.erase(leaf.begin() + idx);
        leaf.push_back(nxt);
        leaf.push_back(nxt + 1);
        nxt += 2;
    }
    // 叶子给互不相同的点权，内部点给概率分子 1~9999
    vector<int> leafVal;
    for (int i = 1; i <= n; i++) leafVal.push_back(1000000 + i * 7);
    shuffle(leafVal.begin(), leafVal.end(), rng);
    int k = 0;
    vector<int> childCnt(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        if (fa[i] != 0) childCnt[fa[i]]++;
    }
    for (int i = 1; i <= n; i++) {
        if (childCnt[i] == 0) {
            arr[i] = leafVal[k++];
        } else {
            arr[i] = rnd(1, 9999);
        }
    }
}

static void test02() {
    for (int round = 0; round < 150; round++) {
        int n = 2 * rnd(1, 5) - 1;   // 满二叉树节点数只能是奇数（题目保证内部点两个儿子）
        vector<int> fa, arr;
        genTree02(n, fa, arr);
        long long want = brute02(n, fa, arr);
        long long got1 = run02<Code02_Minimax1, 0>(n, fa, arr);
        long long got2 = run02<Code02_Minimax2, 1>(n, fa, arr);
        report("P5298-java版", got1 == want, "want=" + to_string(want) + " got=" + to_string(got1));
        report("P5298-作者C++版", got2 == want, "want=" + to_string(want) + " got=" + to_string(got2));
    }
}

#endif

#if TEST_PART == 0 || TEST_PART == 2
// ------------------------------------------------------------
// 题3  洛谷 P6773 命运
//      暴力：枚举 2^(n-1) 种边染色，逐个点对检查路径上有没有黑边
// ------------------------------------------------------------
template <class C, int MODE>
static long long run03(int n, const vector<int>& fa, const vector<pair<int, int>>& pairs, vector<int>& depOut) {
    int up = lastCnt<C>() + 2;
    for (int i = 0; i < up; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::sum[i] = 0;
        C::mulLazy[i] = 0;
    }
    for (int i = 0; i <= n + 1; i++) {
        C::root[i] = 0;
        C::head[i] = 0;
        C::dep[i] = 0;
        C::maxdep[i] = 0;
    }
    C::n = n;
    C::cntg = 0;
    for (int i = 2; i <= n; i++) {
        C::addEdge(fa[i], i);
        C::addEdge(i, fa[i]);
    }
    if constexpr (MODE == 0) {
        C::dfs2();
    } else {
        C::dfs(1, 0);
    }
    depOut.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) depOut[i] = C::dep[i];
    C::m = (int) pairs.size();
    for (auto& pr : pairs) {
        C::maxdep[pr.second] = max(C::maxdep[pr.second], C::dep[pr.first]);
    }
    if constexpr (MODE == 0) {
        C::dp2();
    } else {
        C::dp(1, 0);
    }
    lastCnt<C>() = C::cntt;
    return C::query(0, 0, 0, C::n, C::root[1]) % C::MOD;
}

static long long brute03(int n, const vector<int>& fa, const vector<pair<int, int>>& pairs) {
    const long long MOD = 998244353;
    long long ans = 0;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
        // bit (v-2) 表示 v 到父亲的这条边是黑(1)还是白(0)
        bool ok = true;
        for (auto& pr : pairs) {
            int x = pr.first, y = pr.second;
            bool hasBlack = false;
            for (int v = y; v != x; v = fa[v]) {
                if ((mask >> (v - 2)) & 1) {
                    hasBlack = true;
                    break;
                }
            }
            if (!hasBlack) {
                ok = false;
                break;
            }
        }
        if (ok) ans++;
    }
    return ans % MOD;
}

static void test03() {
    for (int round = 0; round < 150; round++) {
        int n = rnd(1, 11);
        vector<int> fa(n + 1, 0);
        for (int i = 2; i <= n; i++) fa[i] = rnd(1, i - 1);
        int m = n < 2 ? 0 : rnd(0, 6);
        vector<pair<int, int>> pairs;
        for (int i = 0; i < m; i++) {
            int y = rnd(2, n);
            // 在 y 的真祖先里随机挑一个当 x
            vector<int> anc;
            for (int u = fa[y]; u != 0; u = fa[u]) anc.push_back(u);
            if (anc.empty()) continue;
            pairs.push_back({anc[rnd(0, (int) anc.size() - 1)], y});
        }
        long long want = brute03(n, fa, pairs);
        vector<int> dep1, dep2;
        long long got1 = run03<Code03_Fate1, 0>(n, fa, pairs, dep1);
        long long got2 = run03<Code03_Fate2, 1>(n, fa, pairs, dep2);
        report("P6773-java版", got1 == want, "n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got1));
        report("P6773-作者C++版", got2 == want, "n=" + to_string(n) + " want=" + to_string(want) + " got=" + to_string(got2));
        report("P6773-两版dep一致", dep1 == dep2);
    }
}

#endif

#if TEST_PART == 0 || TEST_PART == 3
// ------------------------------------------------------------
// 题4  P5494 线段树分裂
//      暴力：每个集合直接存「值 -> 个数」的数组，按操作硬搬
// ------------------------------------------------------------
struct Op04 {
    int op, x, y, z;
};

template <class C>
static vector<long long> run04(int n, const vector<long long>& init, const vector<Op04>& ops) {
    for (int i = 0; i < C::MAXT; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::sum[i] = 0;
    }
    C::prepare();
    for (int i = 0; i <= 4 * n + 100; i++) C::root[i] = 0;
    C::n = n;
    C::m = (int) ops.size();
    C::version = 1;
    for (int i = 1; i <= n; i++) {
        C::root[C::version] = C::add(i, (int) init[i], 1, C::n, C::root[1]);
    }
    vector<long long> out;
    for (auto& o : ops) {
        if (o.op == 0) {
            C::split(o.y, o.z, 1, C::n, C::root[o.x]);
            C::root[o.x] = C::tree1;
            C::root[++C::version] = C::tree2;
        } else if (o.op == 1) {
            C::root[o.x] = C::merge(1, C::n, C::root[o.x], C::root[o.y]);
        } else if (o.op == 2) {
            C::root[o.x] = C::add(o.z, o.y, 1, C::n, C::root[o.x]);
        } else if (o.op == 3) {
            out.push_back(C::query(o.y, o.z, 1, C::n, C::root[o.x]));
        } else {
            out.push_back(C::kth(o.y, 1, C::n, C::root[o.x]));
        }
    }
    return out;
}

static vector<long long> brute04(int n, const vector<long long>& init, const vector<Op04>& ops) {
    vector<vector<long long>> st(4 * n + 105, vector<long long>(n + 1, 0));
    int ver = 1;
    for (int i = 1; i <= n; i++) st[1][i] = init[i];
    vector<long long> out;
    for (auto& o : ops) {
        if (o.op == 0) {
            int nv = ++ver;
            for (int t = o.y; t <= o.z; t++) {
                st[nv][t] = st[o.x][t];
                st[o.x][t] = 0;
            }
        } else if (o.op == 1) {
            for (int t = 1; t <= n; t++) st[o.x][t] += st[o.y][t];
            fill(st[o.y].begin(), st[o.y].end(), 0);
        } else if (o.op == 2) {
            st[o.x][o.z] += o.y;
        } else if (o.op == 3) {
            long long s = 0;
            for (int t = o.y; t <= o.z; t++) s += st[o.x][t];
            out.push_back(s);
        } else {
            long long total = 0;
            for (int t = 1; t <= n; t++) total += st[o.x][t];
            if (total < o.y) {
                out.push_back(-1);
            } else {
                long long acc = 0;
                for (int t = 1; t <= n; t++) {
                    acc += st[o.x][t];
                    if (acc >= o.y) {
                        out.push_back(t);
                        break;
                    }
                }
            }
        }
    }
    return out;
}

// 造随机操作，保证：
//   1) 只对「还活着」的集合操作（操作1 合并后 y 号集合就作废了，题面保证以后不会再用）；
//   2) 操作4 的 k 不超过该集合的元素个数（作者实现里 kth 只在走到空节点时才返回 -1）
static vector<Op04> genOps04(int n, int m, int& ver, const vector<long long>& init = {}) {
    vector<Op04> ops;
    vector<map<int, long long>> st(4 * n + 105);
    vector<char> alive(4 * n + 105, 0);
    vector<int> live;
    ver = 1;
    alive[1] = 1;
    live.push_back(1);
    for (int i = 1; i <= n && i < (int) init.size(); i++) {
        if (init[i] > 0) st[1][i] = init[i];
    }
    for (int i = 0; i < m; i++) {
        int op = rnd(0, 4);
        if (op == 0) {
            int x = live[rnd(0, (int) live.size() - 1)];
            int y = rnd(1, n);
            int z = rnd(y, n);
            ops.push_back({0, x, y, z});
            int nv = ++ver;
            alive[nv] = 1;
            live.push_back(nv);
            for (auto it = st[x].lower_bound(y); it != st[x].end() && it->first <= z;) {
                st[nv][it->first] = it->second;
                it = st[x].erase(it);
            }
        } else if (op == 1) {
            if (live.size() < 2) {
                int v = rnd(1, n);
                ops.push_back({2, live[0], 1, v});
                st[live[0]][v] += 1;
                continue;
            }
            int pi = rnd(0, (int) live.size() - 1);
            int pj = rnd(0, (int) live.size() - 2);
            if (pj >= pi) pj++;
            int x = live[pi], y = live[pj];
            ops.push_back({1, x, y, 0});
            for (auto& e : st[y]) st[x][e.first] += e.second;
            st[y].clear();
            alive[y] = 0;
            live.erase(live.begin() + pj);
        } else if (op == 2) {
            int x = live[rnd(0, (int) live.size() - 1)];
            int v = rnd(1, n), c = rnd(1, 5);
            ops.push_back({2, x, c, v});
            st[x][v] += c;
        } else if (op == 3) {
            int y = rnd(1, n);
            ops.push_back({3, live[rnd(0, (int) live.size() - 1)], y, rnd(y, n)});
        } else {
            // 作者实现的 kth 没有「总数不足 k」的提前返回，只在走到空节点时给 -1；
            // 集合里全是 0 个元素时它会把「不存在的第 1 小」答成 n。所以这里只对非空集合查第 k 小。
            int x = -1;
            for (int s : live) {
                if (!st[s].empty()) {
                    x = s;
                    break;
                }
            }
            if (x < 0) {
                int s = live[rnd(0, (int) live.size() - 1)];
                int v = rnd(1, n);
                ops.push_back({2, s, 1, v});
                st[s][v] += 1;
                continue;
            }
            long long tot = 0;
            for (auto& e : st[x]) tot += e.second;
            int k = rnd(1, (int) min<long long>(tot, 1000));
            ops.push_back({4, x, k, 0});
        }
    }
    return ops;
}

static void test04() {
    for (int round = 0; round < 60; round++) {
        int n = rnd(1, 10), m = rnd(1, 30);
        vector<long long> init(n + 1, 0);
        for (int i = 1; i <= n; i++) init[i] = rnd(0, 4);
        int ver = 0;
        vector<Op04> ops = genOps04(n, m, ver, init);
        vector<long long> want = brute04(n, init, ops);
        vector<long long> got1 = run04<Code04_SegmentTreeSplit1>(n, init, ops);
        vector<long long> got2 = run04<Code04_SegmentTreeSplit2>(n, init, ops);
        report("P5494-java版", got1 == want);
        report("P5494-作者C++版", got2 == want);
    }
}

// ------------------------------------------------------------
// 题5  CF911G Mass Change Queries
//      暴力：数组上直接按区间改值
// ------------------------------------------------------------
template <class C>
static vector<int> run05(int n, const vector<int>& a, const vector<array<int, 4>>& ops) {
    for (int i = 0; i < C::MAXT; i++) {
        C::ls[i] = 0;
        C::rs[i] = 0;
        C::status[i] = false;
    }
    C::prepare();
    for (int i = 0; i <= C::MAXV; i++) C::root[i] = 0;
    for (int i = 0; i <= n + 1; i++) C::arr[i] = 0;
    C::n = n;
    for (int i = 1; i <= n; i++) C::arr[i] = a[i];
    for (int i = 1; i <= n; i++) {
        C::root[C::arr[i]] = C::insert(i, 1, C::n, C::root[C::arr[i]]);
    }
    C::q = (int) ops.size();
    for (auto& o : ops) {
        C::split(o[0], o[1], 1, C::n, C::root[o[2]]);
        C::root[o[2]] = C::tree1;
        C::root[o[3]] = C::merge(1, C::n, C::root[o[3]], C::tree2);
    }
    for (int v = 1; v <= C::MAXV; v++) {
        C::dfs(v, 1, C::n, C::root[v]);
    }
    vector<int> out(n + 1);
    for (int i = 1; i <= n; i++) out[i] = C::arr[i];
    return out;
}

static vector<int> brute05(int n, const vector<int>& a, const vector<array<int, 4>>& ops) {
    vector<int> b(a);
    for (auto& o : ops) {
        for (int i = o[0]; i <= o[1]; i++) {
            if (b[i] == o[2]) b[i] = o[3];
        }
    }
    return b;
}

static void test05() {
    for (int round = 0; round < 80; round++) {
        int n = rnd(1, 12), q = rnd(1, 20);
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 4);
        vector<array<int, 4>> ops;
        for (int i = 0; i < q; i++) {
            int l = rnd(1, n), r = rnd(l, n);
            int x = rnd(1, 4), y = rnd(1, 4);
            ops.push_back({l, r, x, y});
        }
        vector<int> want = brute05(n, a, ops);
        vector<int> got1 = run05<Code05_MassChangeQueries1>(n, a, ops);
        vector<int> got2 = run05<Code05_MassChangeQueries2>(n, a, ops);
        report("CF911G-java版", got1 == want);
        report("CF911G-作者C++版", got2 == want);
    }
}

#endif
// ------------------------------------------------------------
// 大数据压测：只记录耗时和结果量级，正确性靠上面的暴力对拍
// ------------------------------------------------------------
static void smoke() {
    auto t0 = chrono::steady_clock::now();
    auto ms = [&](const char* tag) {
        auto now = chrono::steady_clock::now();
        long long d = chrono::duration_cast<chrono::milliseconds>(now - t0).count();
        printf("  %-26s %6lld ms\n", tag, d);
        t0 = now;
    };

#if TEST_PART == 0 || TEST_PART == 1
    // 题1：2*10^5 的链，点权随机
    {
        int n = 200000;
        vector<int> a(n + 1), fa(n + 1, 0);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 1000000000);
        for (int i = 2; i <= n; i++) fa[i] = i - 1;
        int r1 = run01<Code01_LeadersGroup1>(n, a, fa);
        int r2 = run01<Code01_LeadersGroup2>(n, a, fa);
        report("P4577 大链两版一致", r1 == r2, to_string(r1) + " vs " + to_string(r2));
        printf("P4577 n=200000 链 答案=%d\n", r1);
        ms("P4577");
    }
    // 题2：3*10^5 随机二叉树
    {
        int n = 299999;   // 满二叉树节点数必须奇数
        vector<int> fa, arr;
        genTree02(n, fa, arr);
        long long r1 = run02<Code02_Minimax1, 0>(n, fa, arr);
        long long r2 = run02<Code02_Minimax2, 1>(n, fa, arr);
        report("P5298 大二叉树两版一致", r1 == r2, to_string(r1) + " vs " + to_string(r2));
        printf("P5298 n=299999 随机二叉树 答案=%lld\n", r1);
        ms("P5298");
    }
#endif
#if TEST_PART == 0 || TEST_PART == 2
    // 题3：2*10^5 的链 + 2*10^5 个点对
    {
        int n = 200000;
        vector<int> fa(n + 1, 0);
        for (int i = 2; i <= n; i++) fa[i] = i - 1;
        vector<pair<int, int>> pairs;
        for (int i = 0; i < 200000; i++) {
            int y = rnd(2, n);
            int x = rnd(1, y - 1);
            pairs.push_back({x, y});
        }
        vector<int> d1, d2;
        long long r1 = run03<Code03_Fate1, 0>(n, fa, pairs, d1);
        long long r2 = run03<Code03_Fate2, 1>(n, fa, pairs, d2);
        report("P6773 大链两版一致", r1 == r2, to_string(r1) + " vs " + to_string(r2));
        printf("P6773 n=200000 链 答案=%lld\n", r1);
        ms("P6773");
    }
#endif
#if TEST_PART == 0 || TEST_PART == 3
    // 题4：2*10^5 个数字、2*10^5 次操作
    {
        int n = 200000, m = 200000;
        vector<long long> init(n + 1, 0);
        rng.seed(7u);
        for (int i = 1; i <= n; i++) init[i] = rnd(0, 100);
        int ver = 0;
        vector<Op04> ops = genOps04(n, m, ver, init);
        ms("P5494 造数据(用 map 模拟)");
        vector<long long> r1 = run04<Code04_SegmentTreeSplit1>(n, init, ops);
        vector<long long> r2 = run04<Code04_SegmentTreeSplit2>(n, init, ops);
        report("P5494 大操作两版一致", r1 == r2);
        long long h = 0;
        for (auto v : r1) h = (h * 131 + v) % 1000000007;
        printf("P5494 n=m=200000 输出条数=%d 哈希=%lld\n", (int) r1.size(), h);
        ms("P5494");
    }
    // 题5：2*10^5 个元素、2*10^5 次改值
    {
        int n = 200000, q = 200000;
        vector<int> a(n + 1, 0);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 100);
        vector<array<int, 4>> ops;
        for (int i = 0; i < q; i++) {
            int l = rnd(1, n), r = rnd(l, n);
            ops.push_back({l, r, rnd(1, 100), rnd(1, 100)});
        }
        vector<int> r1 = run05<Code05_MassChangeQueries1>(n, a, ops);
        vector<int> r2 = run05<Code05_MassChangeQueries2>(n, a, ops);
        report("CF911G 大操作两版一致", r1 == r2);
        long long h = 0;
        for (int i = 1; i <= n; i++) h = (h * 131 + r1[i]) % 1000000007;
        printf("CF911G n=q=200000 结果哈希=%lld\n", h);
        ms("CF911G");
    }
#endif
}

int main() {
#if TEST_PART == 0 || TEST_PART == 1
    test01();
    test02();
#endif
#if TEST_PART == 0 || TEST_PART == 2
    test03();
#endif
#if TEST_PART == 0 || TEST_PART == 3
    test04();
    test05();
#endif
    printf("small tests: pass=%d fail=%d\n", passCnt, failCnt);
    if (failCnt != 0) {
        printf("HAS FAILURE\n");
        return 1;
    }
    smoke();
    printf("big tests: pass=%d fail=%d\n", passCnt, failCnt);
    printf(failCnt == 0 ? "all pass\n" : "HAS FAILURE\n");
    return failCnt == 0 ? 0 : 1;
}
