// ============================================================
// 第 177 集 自测程序：把 8 道题的 java 版翻译（*1.cpp）和作者 C++ 版（*2.cpp）
// 一起包进各自的 namespace，用随机小数据跟暴力对拍。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：tests.exe
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN

namespace p1 {
#include "Code01_MoAddUndo1.cpp"
}
namespace p1b {
#include "Code01_MoAddUndo2.cpp"
}
namespace p2 {
#include "Code02_ThresholdMajority1.cpp"
}
namespace p2b {
#include "Code02_ThresholdMajority2.cpp"
}
namespace p3 {
#include "Code03_SameNumberMaxDist1.cpp"
}
namespace p3b {
#include "Code03_SameNumberMaxDist2.cpp"
}
namespace p4 {
#include "Code04_ZeroQuery1.cpp"
}
namespace p4b {
#include "Code04_ZeroQuery2.cpp"
}
namespace p5 {
#include "Code05_MoDelUndo1.cpp"
}
namespace p5b {
#include "Code05_MoDelUndo2.cpp"
}
namespace p6 {
#include "Code06_BaldChief1.cpp"
}
namespace p6b {
#include "Code06_BaldChief2.cpp"
}
namespace p7 {
#include "Code07_MoOnTree1.cpp"
}
namespace p7b {
#include "Code07_MoOnTree2.cpp"
}
namespace p8 {
#include "Code08_CandyPark1.cpp"
}
namespace p8b {
#include "Code08_CandyPark2.cpp"
}

static mt19937 rng(20261213u);
static int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int passCnt = 0, failCnt = 0;
static void report(const char* name, bool ok, const string& extra = "") {
    if (ok) {
        passCnt++;
    } else {
        failCnt++;
        printf("FAIL %s %s\n", name, extra.c_str());
    }
}

// ------------------------------------------------------------
// 题1 只增回滚莫队：最大重要度
// ------------------------------------------------------------
static void test01() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 40), m = rnd(1, 40);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 8);
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1);
        for (int i = 1; i <= m; i++) {
            map<int, int> c;
            long long best = 0;
            for (int j = L[i]; j <= R[i]; j++) {
                c[a[j]]++;
                best = max(best, 1LL * a[j] * c[a[j]]);
            }
            want[i] = best;
        }
        for (int who = 0; who < 2; who++) {
            int got[45] = {0};
            bool ok = true;
            if (who == 0) {
                using C = p1::Code01_MoAddUndo1;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = (int) C::ans[i];
            } else {
                using C = p1b::Code01_MoAddUndo2;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = (int) C::ans[i];
            }
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T1-MoAddUndo", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题2 达到阈值的最小众数
// ------------------------------------------------------------
// 题意（LeetCode 3636）：出现次数 >= k 的元素里，取出现次数最多的；
// 次数相同取数值最小的；没有就 -1。等价于「整体众数（并列取小）次数是否 >= k」。
static int brute02(const vector<int>& a, int l, int r, int k) {
    map<int, int> c;
    for (int i = l; i <= r; i++) c[a[i]]++;
    int bestVal = -1, bestCnt = -1;
    for (auto& e : c) {
        if (e.second > bestCnt || (e.second == bestCnt && e.first < bestVal)) {
            bestCnt = e.second;
            bestVal = e.first;
        }
    }
    return bestCnt >= k ? bestVal : -1;
}

static void test02() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 30), m = rnd(1, 30);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 6);
        vector<int> L(m + 1), R(m + 1), K(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
            K[i] = rnd(1, n);
        }
        vector<int> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brute02(a, L[i], R[i], K[i]);
        for (int who = 0; who < 2; who++) {
            vector<int> nums(n);
            for (int i = 1; i <= n; i++) nums[i - 1] = a[i];
            vector<vector<int>> qs(m);
            for (int i = 1; i <= m; i++) qs[i - 1] = {L[i] - 1, R[i] - 1, K[i]};
            vector<int> got;
            if (who == 0) {
                got = p2::Code02_ThresholdMajority1::subarrayMajority(nums, qs);
            } else {
                got = p2b::Code02_ThresholdMajority2::subarrayMajority(nums, qs);
            }
            bool ok = (int) got.size() == m;
            for (int i = 1; i <= m && ok; i++) {
                if (got[i - 1] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T2-ThresholdMajority", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题3 相同数的最远距离
// ------------------------------------------------------------
static void test03() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 40), m = rnd(1, 40);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 6);
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<int> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            map<int, int> f;
            int best = 0;
            for (int j = L[i]; j <= R[i]; j++) {
                if (!f.count(a[j])) f[a[j]] = j;
                else best = max(best, j - f[a[j]]);
            }
            want[i] = best;
        }
        for (int who = 0; who < 2; who++) {
            int got[45] = {0};
            if (who == 0) {
                using C = p3::Code03_SameNumberMaxDist1;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p3b::Code03_SameNumberMaxDist2;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T3-SameNumberMaxDist", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题4 累加和为0的最长子数组
// ------------------------------------------------------------
static void test04() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 40), m = rnd(1, 40);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = (rng() & 1) ? 1 : -1;
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<int> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            map<int, int> f;
            int pre = 0;
            f[0] = L[i] - 1;
            int best = 0;
            for (int j = L[i]; j <= R[i]; j++) {
                pre += a[j];
                if (f.count(pre)) best = max(best, j - f[pre]);
                else f[pre] = j;
            }
            want[i] = best;
        }
        for (int who = 0; who < 2; who++) {
            int got[45] = {0};
            if (who == 0) {
                using C = p4::Code04_ZeroQuery1;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p4b::Code04_ZeroQuery2;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T4-ZeroQuery", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题5 区间 mex（只删回滚莫队）
// ------------------------------------------------------------
static void test05() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 40), m = rnd(1, 40);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(0, n);
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<int> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            set<int> s;
            for (int j = L[i]; j <= R[i]; j++) s.insert(a[j]);
            int mx = 0;
            while (s.count(mx)) mx++;
            want[i] = mx;
        }
        for (int who = 0; who < 2; who++) {
            int got[45] = {0};
            if (who == 0) {
                using C = p5::Code05_MoDelUndo1;
                C::n = n;
                C::m = m;
                for (int i = 0; i <= n; i++) C::cnt[i] = 0;
                C::mex = 0;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p5b::Code05_MoDelUndo2;
                C::n = n;
                C::m = m;
                for (int i = 0; i <= n; i++) C::cnt[i] = 0;
                C::mex = 0;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T5-MoDelUndo(mex)", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题6 秃子酋长
// ------------------------------------------------------------
static long long brute06(const vector<int>& a, const vector<int>& pos, int l, int r) {
    vector<int> vals;
    for (int i = l; i <= r; i++) vals.push_back(a[i]);
    sort(vals.begin(), vals.end());
    long long s = 0;
    for (int i = 1; i < (int) vals.size(); i++) {
        s += llabs((long long) pos[vals[i]] - pos[vals[i - 1]]);
    }
    return s;
}

static void test06() {
    for (int round = 0; round < 100; round++) {
        int n = rnd(1, 30), m = rnd(1, 20);
        vector<int> a(n + 1), pos(n + 1, 0);
        vector<int> perm(n);
        for (int i = 0; i < n; i++) perm[i] = i + 1;
        shuffle(perm.begin(), perm.end(), rng);
        for (int i = 1; i <= n; i++) {
            a[i] = perm[i - 1];
            pos[a[i]] = i;
        }
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brute06(a, pos, L[i], R[i]);
        for (int who = 0; who < 2; who++) {
            vector<long long> got(m + 1, 0);
            if (who == 0) {
                using C = p6::Code06_BaldChief1;
                C::n = n;
                C::m = m;
                C::sum = 0;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p6b::Code06_BaldChief2;
                C::n = n;
                C::m = m;
                C::sum = 0;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T6-BaldChief", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题7 树上莫队：路径不同颜色数
// ------------------------------------------------------------
static int brutePathKind(const vector<vector<int>>& g, const vector<int>& color, int u, int v) {
    int n = (int) color.size() - 1;
    vector<int> par(n + 1, -1);
    queue<int> q;
    q.push(u);
    par[u] = 0;
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        if (x == v) break;
        for (int y : g[x]) {
            if (par[y] == -1) {
                par[y] = x;
                q.push(y);
            }
        }
    }
    set<int> s;
    for (int x = v; x != 0; x = par[x]) {
        s.insert(color[x]);
        if (x == u) break;
    }
    return (int) s.size();
}

static void test07() {
    for (int round = 0; round < 100; round++) {
        int n = rnd(1, 25), m = rnd(1, 20);
        vector<int> color(n + 1);
        for (int i = 1; i <= n; i++) color[i] = rnd(1, 4);
        vector<vector<int>> g(n + 1);
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            edges.push_back({p, i});
            g[p].push_back(i);
            g[i].push_back(p);
        }
        vector<int> qu(m + 1), qv(m + 1);
        for (int i = 1; i <= m; i++) {
            qu[i] = rnd(1, n);
            qv[i] = rnd(1, n);
        }
        vector<int> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brutePathKind(g, color, qu[i], qv[i]);
        for (int who = 0; who < 2; who++) {
            vector<int> got(m + 1, 0);
            if (who == 0) {
                using C = p7::Code07_MoOnTree1;
                C::n = n;
                C::m = m;
                C::cntg = 0;
                for (int i = 0; i <= n; i++) C::head[i] = 0;
                C::cntd = 0;
                C::kind = 0;
                for (int i = 0; i <= n; i++) {
                    C::vis[i] = false;
                    C::cnt[i] = 0;
                }
                for (int i = 1; i <= n; i++) C::color[i] = color[i];
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                C::dfs(1, 0);
                for (int i = 1, u, v, uvlca; i <= m; i++) {
                    u = qu[i];
                    v = qv[i];
                    if (C::st[v] < C::st[u]) swap(u, v);
                    uvlca = C::lca(u, v);
                    if (u == uvlca) {
                        C::query[i].l = C::st[u];
                        C::query[i].r = C::st[v];
                        C::query[i].lca = 0;
                    } else {
                        C::query[i].l = C::ed[u];
                        C::query[i].r = C::st[v];
                        C::query[i].lca = uvlca;
                    }
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p7b::Code07_MoOnTree2;
                C::n = n;
                C::m = m;
                C::cntg = 0;
                for (int i = 0; i <= n; i++) C::head[i] = 0;
                C::cntd = 0;
                C::kind = 0;
                for (int i = 0; i <= n; i++) {
                    C::vis[i] = false;
                    C::cnt[i] = 0;
                }
                for (int i = 1; i <= n; i++) C::color[i] = color[i];
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                C::dfs(1, 0);
                for (int i = 1, u, v, uvlca; i <= m; i++) {
                    u = qu[i];
                    v = qv[i];
                    if (C::st[v] < C::st[u]) swap(u, v);
                    uvlca = C::lca(u, v);
                    if (u == uvlca) {
                        C::query[i].l = C::st[u];
                        C::query[i].r = C::st[v];
                        C::query[i].lca = 0;
                    } else {
                        C::query[i].l = C::ed[u];
                        C::query[i].r = C::st[v];
                        C::query[i].lca = uvlca;
                    }
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T7-MoOnTree", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题8 糖果公园：树上带修莫队
// ------------------------------------------------------------
static void test08() {
    for (int round = 0; round < 100; round++) {
        int n = rnd(1, 12), m = rnd(1, 4), q = rnd(1, 15);
        vector<int> v(m + 1), w(n + 1), c(n + 1);
        for (int i = 1; i <= m; i++) v[i] = rnd(1, 10);
        for (int i = 1; i <= n; i++) w[i] = rnd(1, 10);
        for (int i = 1; i <= n; i++) c[i] = rnd(1, m);
        vector<vector<int>> g(n + 1);
        vector<pair<int, int>> edges;
        for (int i = 2; i <= n; i++) {
            int p = rnd(1, i - 1);
            edges.push_back({p, i});
            g[p].push_back(i);
            g[i].push_back(p);
        }
        struct Op {
            int op, x, y;
        };
        vector<Op> ops(q + 1);
        int cntQuery = 0;
        for (int i = 1; i <= q; i++) {
            if (rnd(0, 1) == 0) {
                ops[i] = {0, rnd(1, n), rnd(1, m)};
            } else {
                ops[i] = {1, rnd(1, n), rnd(1, n)};
                cntQuery++;
            }
        }
        vector<long long> want;
        {
            vector<int> cc = c;
            for (int i = 1; i <= q; i++) {
                if (ops[i].op == 0) {
                    cc[ops[i].x] = ops[i].y;
                } else {
                    int u = ops[i].x, vv = ops[i].y;
                    vector<int> par(n + 1, -1);
                    queue<int> que;
                    que.push(u);
                    par[u] = 0;
                    while (!que.empty()) {
                        int x = que.front();
                        que.pop();
                        for (int y : g[x]) {
                            if (par[y] == -1) {
                                par[y] = x;
                                que.push(y);
                            }
                        }
                    }
                    vector<int> path;
                    for (int x = vv; x != 0; x = par[x]) {
                        path.push_back(x);
                        if (x == u) break;
                    }
                    vector<int> times(m + 1, 0);
                    long long happy = 0;
                    for (int x : path) {
                        times[cc[x]]++;
                        happy += 1LL * v[cc[x]] * w[times[cc[x]]];
                    }
                    want.push_back(happy);
                }
            }
        }
        for (int who = 0; who < 2; who++) {
            vector<long long> got;
            if (who == 0) {
                using C = p8::Code08_CandyPark1;
                C::n = n;
                C::m = m;
                C::q = q;
                C::cntg = 0;
                C::cntd = 0;
                C::cntq = 0;
                C::cntu = 0;
                C::happy = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (int i = 0; i <= max(n, m); i++) C::cnt[i] = 0;
                for (int i = 1; i <= m; i++) C::v[i] = v[i];
                for (int i = 1; i <= n; i++) C::w[i] = w[i];
                for (int i = 1; i <= n; i++) C::c[i] = c[i];
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                C::dfs2();
                for (int i = 1; i <= q; i++) {
                    int op = ops[i].op, x = ops[i].x, y = ops[i].y;
                    if (op == 0) {
                        C::cntu++;
                        C::update[C::cntu].pos = x;
                        C::update[C::cntu].val = y;
                    } else {
                        if (C::st[x] > C::st[y]) swap(x, y);
                        int xylca = C::lca(x, y);
                        if (x == xylca) {
                            C::query[++C::cntq].l = C::st[x];
                            C::query[C::cntq].r = C::st[y];
                            C::query[C::cntq].t = C::cntu;
                            C::query[C::cntq].lca = 0;
                            C::query[C::cntq].id = C::cntq;
                        } else {
                            C::query[++C::cntq].l = C::ed[x];
                            C::query[C::cntq].r = C::st[y];
                            C::query[C::cntq].t = C::cntu;
                            C::query[C::cntq].lca = xylca;
                            C::query[C::cntq].id = C::cntq;
                        }
                    }
                }
                C::prapare();
                C::compute();
                for (int i = 1; i <= C::cntq; i++) got.push_back(C::ans[i]);
            } else {
                using C = p8b::Code08_CandyPark2;
                C::n = n;
                C::m = m;
                C::q = q;
                C::cntg = 0;
                C::cntd = 0;
                C::cntq = 0;
                C::cntu = 0;
                C::happy = 0;
                for (int i = 0; i <= n; i++) {
                    C::head[i] = 0;
                    C::vis[i] = false;
                }
                for (int i = 0; i <= max(n, m); i++) C::cnt[i] = 0;
                for (int i = 1; i <= m; i++) C::v[i] = v[i];
                for (int i = 1; i <= n; i++) C::w[i] = w[i];
                for (int i = 1; i <= n; i++) C::c[i] = c[i];
                for (auto& e : edges) {
                    C::addEdge(e.first, e.second);
                    C::addEdge(e.second, e.first);
                }
                C::dfs(1, 0);
                for (int i = 1; i <= q; i++) {
                    int op = ops[i].op, x = ops[i].x, y = ops[i].y;
                    if (op == 0) {
                        C::cntu++;
                        C::update[C::cntu].pos = x;
                        C::update[C::cntu].val = y;
                    } else {
                        if (C::st[x] > C::st[y]) swap(x, y);
                        int xylca = C::lca(x, y);
                        if (x == xylca) {
                            C::query[++C::cntq].l = C::st[x];
                            C::query[C::cntq].r = C::st[y];
                            C::query[C::cntq].t = C::cntu;
                            C::query[C::cntq].lca = 0;
                            C::query[C::cntq].id = C::cntq;
                        } else {
                            C::query[++C::cntq].l = C::ed[x];
                            C::query[C::cntq].r = C::st[y];
                            C::query[C::cntq].t = C::cntu;
                            C::query[C::cntq].lca = xylca;
                            C::query[C::cntq].id = C::cntq;
                        }
                    }
                }
                C::prapare();
                C::compute();
                for (int i = 1; i <= C::cntq; i++) got.push_back(C::ans[i]);
            }
            bool ok = got.size() == want.size();
            for (size_t i = 0; ok && i < got.size(); i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[160];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d q=%d qn=%d", round, who + 1, n, m, q,
                     cntQuery);
            report("T8-CandyPark", ok, buf);
            if (!ok) return;
        }
    }
}

// LeetCode 3636 题面样例，固定期望
static void test02sample() {
    {
        vector<int> nums = {1, 1, 2, 2, 1, 1};
        vector<vector<int>> qs = {{0, 5, 4}, {0, 3, 3}, {2, 3, 2}};
        vector<int> want = {1, -1, 2};
        for (int who = 0; who < 2; who++) {
            vector<int> got;
            if (who == 0) {
                got = p2::Code02_ThresholdMajority1::subarrayMajority(nums, qs);
            } else {
                got = p2b::Code02_ThresholdMajority2::subarrayMajority(nums, qs);
            }
            report("T2-sample1", got == want, "");
        }
    }
    {
        vector<int> nums = {3, 2, 3, 2, 3, 2, 3};
        vector<vector<int>> qs = {{0, 6, 4}, {1, 5, 2}, {2, 4, 1}, {3, 3, 1}};
        vector<int> want = {3, 2, 3, 2};
        for (int who = 0; who < 2; who++) {
            vector<int> got;
            if (who == 0) {
                got = p2::Code02_ThresholdMajority1::subarrayMajority(nums, qs);
            } else {
                got = p2b::Code02_ThresholdMajority2::subarrayMajority(nums, qs);
            }
            report("T2-sample2", got == want, "");
        }
    }
}

int main() {
    test01();
    test02();
    test02sample();
    test03();
    test04();
    test05();
    test06();
    test07();
    test08();
    printf("=================================\n");
    printf("PASS=%d  FAIL=%d\n", passCnt, failCnt);
    if (failCnt == 0) {
        printf("all pass\n");
    }
    return failCnt == 0 ? 0 : 1;
}
