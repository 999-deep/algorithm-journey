// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// tests.cpp —— 对拍 / 验证
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe -Wl,--stack,268435456
//       （PowerShell 里 -Wl,--stack,268435456 必须整体加引号）
// 做法：#define NO_MAIN 后 include 全部实现文件（平铺在同一目录），
//       每个结构体的静态状态用 prepare() 重置；
//       小规模随机对拍 vs 暴力，返回 int/long long 的算法不一致直接打印 FAIL 并 exit 1；
//       大数组的对拍规模放在静态区（MAXN），栈溢出用编译参数解决。
// ============================================================
#define NO_MAIN
#include "Code01_LeftistTree1.cpp"
#include "Code01_LeftistTree2.cpp"
#include "Code01_LeftistTree3.cpp"
#include "Code01_LeftistTree4.cpp"
#include "Code02_Convict1.cpp"
#include "Code02_Convict2.cpp"
#include "Code03_MonkeyKing1.cpp"
#include "Code03_MonkeyKing2.cpp"
#include "Code04_Dispatch1.cpp"
#include "Code04_Dispatch2.cpp"
#include "Code05_NumberSequence1.cpp"
#include "Code05_NumberSequence2.cpp"
#include "FollowUp1.cpp"
#include "FollowUp2.cpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <set>
#include <utility>
#include <vector>

static unsigned long long rngState = 88172645463325252ULL;

static unsigned long long nextRand() {
    rngState ^= rngState << 13;
    rngState ^= rngState >> 7;
    rngState ^= rngState << 17;
    return rngState;
}

static int rnd(int lo, int hi) {
    return lo + (int)(nextRand() % (unsigned long long)(hi - lo + 1));
}

static int failures = 0;

static void check(bool ok, const std::string &msg) {
    if (!ok) {
        std::printf("FAIL: %s\n", msg.c_str());
        std::exit(1);
    }
}

// ------------------------------------------------------------
// 暴力：并查集
// ------------------------------------------------------------
struct Dsu {
    int f[64];

    void init(int n) {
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

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            f[a] = b;
        }
    }
};

// ------------------------------------------------------------
// P3377 左偏树模版题1 / P2713 左偏树模版题2
// deleted 为 true 时，删除标记用 0（P2713），否则用 -1（P3377）
// ------------------------------------------------------------
template <class S>
static void bruteLeftist(int rounds, bool deletedIsZero, int maxVal) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 8);
        int m = rnd(1, 12);
        S::n = n;
        S::m = m;
        S::prepare();
        std::vector<int> val(n + 1);
        std::vector<bool> alive(n + 1, true);
        for (int i = 1; i <= n; i++) {
            val[i] = rnd(1, maxVal);
            S::num[i] = val[i];
        }
        Dsu dsu;
        dsu.init(n);
        std::vector<int> got, want;
        int deletedMark = deletedIsZero ? 0 : -1;
        for (int q = 0; q < m; q++) {
            bool isQuery = (rnd(0, 1) == 0);
            if (!isQuery) {
                int x = rnd(1, n);
                int y = rnd(1, n);
                // 移植代码的做法
                if (S::num[x] != deletedMark && S::num[y] != deletedMark) {
                    int l = S::find(x);
                    int rr = S::find(y);
                    if (l != rr) {
                        S::merge(l, rr);
                    }
                }
                // 暴力
                if (alive[x] && alive[y]) {
                    dsu.unite(x, y);
                }
            } else {
                int x = rnd(1, n);
                if (S::num[x] == deletedMark) {
                    got.push_back(deletedMark);
                } else {
                    int a = S::find(x);
                    got.push_back(S::num[a]);
                    S::pop(a);
                    S::num[a] = deletedMark;
                }
                if (!alive[x]) {
                    want.push_back(deletedMark);
                } else {
                    int rootOfX = dsu.find(x);
                    int best = -1;
                    for (int i = 1; i <= n; i++) {
                        if (alive[i] && dsu.find(i) == rootOfX) {
                            if (best == -1 || val[i] < val[best] || (val[i] == val[best] && i < best)) {
                                best = i;
                            }
                        }
                    }
                    want.push_back(val[best]);
                    alive[best] = false;
                }
            }
        }
        if (got != want) {
            check(false, "leftist template mismatch");
        }
    }
}

// 极端边界：n = 1 单元素，全等值，连续删除
template <class S>
static void edgeLeftist(bool deletedIsZero) {
    int deletedMark = deletedIsZero ? 0 : -1;
    S::n = 1;
    S::m = 1;
    S::prepare();
    S::num[1] = 7;
    S::merge(1, 1); // 合并同一个堆，不应出错
    int a = S::find(1);
    check(S::num[a] == 7, "leftist single element");
    S::pop(a);
    S::num[a] = deletedMark;
    check(S::num[1] == deletedMark, "leftist single delete");

    // 全部相等：按编号小的优先
    int n = 6;
    S::n = n;
    S::prepare();
    for (int i = 1; i <= n; i++) {
        S::num[i] = 5;
    }
    S::merge(S::find(3), S::find(5));
    S::merge(S::find(1), S::find(6));
    S::merge(S::find(2), S::find(4));
    S::merge(S::find(1), S::find(3));
    S::merge(S::find(1), S::find(2));
    int expect[6] = {5, 5, 5, 5, 5, 5};
    int lastRoot = 0;
    for (int k = 0; k < 6; k++) {
        int h = S::find(1);
        check(S::num[h] == expect[k], "leftist all equal value");
        lastRoot = h;
        S::pop(h);
        S::num[h] = deletedMark;
    }
    check(S::num[lastRoot] == deletedMark, "leftist all deleted");
}

// ------------------------------------------------------------
// P4971 断罪者
// ------------------------------------------------------------
template <class S>
static void bruteConvict(int rounds) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 8);
        int m = rnd(0, 10);
        S::n = n;
        S::prepare();
        std::vector<long long> num(n + 1);
        Dsu dsu;
        dsu.init(n);
        for (int i = 1; i <= n; i++) {
            num[i] = rnd(0, 1000);
            S::num[i] = num[i];
        }
        for (int q = 0; q < m; q++) {
            int i = rnd(1, n);
            long long v = rnd(0, 300);
            S::reduce(i, v);
            num[i] = std::max(num[i] - v, 0LL);
        }
        for (int w = 1; w <= 3; w++) {
            S::w = w;
            long long got = S::compute();
            // 暴力：每个集合的最大值求和
            std::vector<long long> groupMax(1, 0);
            groupMax.resize(n + 1, 0);
            std::vector<bool> has(n + 1, false);
            for (int i = 1; i <= n; i++) {
                groupMax[dsu.find(i)] = std::max(groupMax[dsu.find(i)], num[i]);
                has[dsu.find(i)] = true;
            }
            long long sum = 0;
            long long mx = 0;
            for (int i = 1; i <= n; i++) {
                if (has[i]) {
                    sum += groupMax[i];
                    mx = std::max(mx, groupMax[i]);
                }
            }
            long long want = sum;
            if (w == 2) {
                want -= mx;
            } else if (w == 3) {
                want += mx;
            }
            if (got != want) {
                check(false, "convict compute mismatch");
            }
        }
    }
    // 大规模数值边界：1e15 量级，检查 long long 不溢出退化
    S::n = 3;
    S::prepare();
    S::num[1] = 1000000000000000LL;
    S::num[2] = 999999999999999LL;
    S::num[3] = 1;
    S::w = 1;
    check(S::compute() == 1000000000000000LL + 999999999999999LL + 1, "convict big value");
    S::reduce(1, 123456789LL);
    S::n = 3;
    check(S::compute() == 1000000000000000LL - 123456789LL + 999999999999999LL + 1, "convict big reduce");
}

// 加强版：只按题目真正的三种操作随机（2 单点清零、3 集合最大值减 b、4 合并），
// 覆盖「删除任意编号节点」的 h != i 分支（旧版只测了单点 reduce，从没合并过）。
template <class S>
static void bruteConvictOps(int rounds) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 10);
        int m = rnd(1, 40);
        S::n = n;
        S::prepare();
        std::vector<long long> val(n + 1);
        Dsu dsu;
        dsu.init(n);
        for (int i = 1; i <= n; i++) {
            val[i] = rnd(0, 50);
            S::num[i] = val[i];
        }
        for (int q = 0; q < m; q++) {
            int op = rnd(2, 4);
            if (op == 2) {
                int a = rnd(1, n);
                S::reduce(a, S::num[a]);
                val[a] = 0;
            } else if (op == 3) {
                int a = rnd(1, n);
                long long b = rnd(0, 60);
                S::reduce(S::find(a), b);
                int g = dsu.find(a);
                int best = -1;
                for (int i = 1; i <= n; i++) {
                    if (dsu.find(i) == g &&
                        (best == -1 || val[i] > val[best] || (val[i] == val[best] && i < best))) {
                        best = i;
                    }
                }
                val[best] = std::max(val[best] - b, 0LL);
            } else {
                int a = rnd(1, n);
                int b = rnd(1, n);
                int l = S::find(a);
                int rr = S::find(b);
                if (l != rr) {
                    S::merge(l, rr);
                }
                dsu.unite(a, b);
            }
        }
        for (int w = 1; w <= 3; w++) {
            S::w = w;
            long long got = S::compute();
            std::vector<long long> groupMax(n + 1, 0);
            std::vector<bool> has(n + 1, false);
            for (int i = 1; i <= n; i++) {
                int g = dsu.find(i);
                groupMax[g] = std::max(groupMax[g], val[i]);
                has[g] = true;
            }
            long long sum = 0, mx = 0;
            for (int i = 1; i <= n; i++) {
                if (has[i]) {
                    sum += groupMax[i];
                    mx = std::max(mx, groupMax[i]);
                }
            }
            long long want = sum;
            if (w == 2) {
                want -= mx;
            } else if (w == 3) {
                want += mx;
            }
            if (got != want) {
                check(false, "convict ops compute mismatch");
            }
        }
    }
}

// ------------------------------------------------------------
// P1456 猴王
// ------------------------------------------------------------
template <class S>
static void bruteMonkey(int rounds) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 8);
        int m = rnd(1, 10);
        S::n = n;
        S::m = m;
        S::prepare();
        std::vector<int> num(n + 1);
        for (int i = 1; i <= n; i++) {
            num[i] = rnd(1, 20);
            S::num[i] = num[i];
        }
        std::vector<std::multiset<std::pair<int, int>>> comp(n + 1);
        std::vector<int> owner(n + 1);
        for (int i = 1; i <= n; i++) {
            comp[i].insert({num[i], i});
            owner[i] = i;
        }
        for (int q = 0; q < m; q++) {
            int x = rnd(1, n);
            int y = rnd(1, n);
            int got = S::fight(x, y);
            int want;
            if (owner[x] == owner[y]) {
                want = -1;
            } else {
                int cx = owner[x];
                int cy = owner[y];
                auto mxX = *comp[cx].rbegin();
                auto mxY = *comp[cy].rbegin();
                comp[cx].erase(std::prev(comp[cx].end()));
                comp[cy].erase(std::prev(comp[cy].end()));
                num[mxX.second] /= 2;
                num[mxY.second] /= 2;
                comp[cx].insert({num[mxX.second], mxX.second});
                comp[cy].insert({num[mxY.second], mxY.second});
                // 合并到 cx
                for (auto &p : comp[cy]) {
                    comp[cx].insert(p);
                    owner[p.second] = cx;
                }
                comp[cy].clear();
                want = comp[cx].rbegin()->first;
            }
            if (got != want) {
                check(false, "monkey fight mismatch");
            }
        }
    }
}

// ------------------------------------------------------------
// P1552 派遣
// ------------------------------------------------------------
template <class S>
static void bruteDispatch(int rounds) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 8);
        long long m = rnd(1, 15);
        S::n = n;
        S::m = m;
        for (int i = 1; i <= n; i++) {
            S::leader[i] = i == 1 ? 0 : rnd(1, i - 1);
            S::cost[i] = rnd(1, 5);
            S::ability[i] = rnd(1, 10);
        }
        S::prepare();
        long long got = S::compute();
        long long want = 0;
        for (int i = 1; i <= n; i++) {
            std::vector<long long> costs;
            for (int j = 1; j <= n; j++) {
                int cur = j;
                while (cur != 0 && cur != i) {
                    cur = S::leader[cur];
                }
                if (cur == i) {
                    costs.push_back(S::cost[j]);
                }
            }
            std::sort(costs.begin(), costs.end());
            long long sum = 0;
            long long cnt = 0;
            for (size_t k = 0; k < costs.size(); k++) {
                if (sum + costs[k] <= m) {
                    sum += costs[k];
                    cnt++;
                }
            }
            want = std::max(want, cnt * S::ability[i]);
        }
        if (got != want) {
            check(false, "dispatch compute mismatch");
        }
    }
}

// ------------------------------------------------------------
// P4331 数字序列
// ------------------------------------------------------------
template <class S>
static void bruteNumberSequence(int rounds) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 5);
        S::n = n;
        std::vector<long long> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(0, 6);
            S::arr[i] = a[i] - i;
        }
        S::prepare();
        long long got = S::compute();
        // 暴力：B 严格递增，取值 0..6 枚举组合
        long long best = LLONG_MAX;
        std::vector<int> b(n + 1);
        // 用递归枚举
        struct En {
            static void dfs(int idx, int n, std::vector<int> &b, const std::vector<long long> &a,
                            long long cost, long long &best) {
                if (idx > n) {
                    best = std::min(best, cost);
                    return;
                }
                int start = (idx == 1 ? -6 : b[idx - 1] + 1);
                for (int v = start; v <= 12; v++) {
                    b[idx] = v;
                    long long add = a[idx] - v;
                    if (add < 0) {
                        add = -add;
                    }
                    dfs(idx + 1, n, b, a, cost + add, best);
                }
            }
        };
        En::dfs(1, n, b, a, 0, best);
        if (got != best) {
            check(false, "number sequence cost mismatch");
        }
        // 打印出来的数组必须严格递增、且与返回的最小值一致
        long long recheck = 0;
        for (int i = 1; i <= n; i++) {
            if (i > 1) {
                check(S::ans[i] + i > S::ans[i - 1] + i - 1, "number sequence not strictly increasing");
            }
            long long diff = S::ans[i] + i - a[i];
            recheck += diff < 0 ? -diff : diff;
        }
        if (recheck != got) {
            check(false, "number sequence printed cost inconsistent");
        }
    }
}

template <class S>
static void edgeNumberSequence() {
    // 单元素
    S::n = 1;
    S::arr[1] = 5 - 1;
    S::prepare();
    check(S::compute() == 0, "number sequence single");
    check(S::ans[1] + 1 == 5, "number sequence single value");

    // 全等：严格递增的约束下，代价不是 0，最优是 4
    S::n = 4;
    for (int i = 1; i <= 4; i++) {
        S::arr[i] = 3 - i;
    }
    S::prepare();
    check(S::compute() == 4, "number sequence all equal");
    for (int i = 2; i <= 4; i++) {
        check(S::ans[i] + i > S::ans[i - 1] + i - 1, "number sequence all equal not strictly increasing");
    }

    // 大规模：1e6，验证严格递增 + 代价一致 + 不崩溃
    const int BIG = 1000000;
    S::n = BIG;
    std::vector<long long> a(BIG + 1);
    for (int i = 1; i <= BIG; i++) {
        a[i] = rnd(0, 2000000000);
        S::arr[i] = a[i] - i;
    }
    S::prepare();
    long long got = S::compute();
    long long recheck = 0;
    for (int i = 1; i <= BIG; i++) {
        long long bi = S::ans[i] + i;
        if (i > 1) {
            check(bi > S::ans[i - 1] + i - 1, "number sequence big not strictly increasing");
        }
        long long diff = bi - a[i];
        recheck += diff < 0 ? -diff : diff;
    }
    if (got != recheck) {
        check(false, "number sequence big cost inconsistent");
    }
}

// ------------------------------------------------------------
// 最大规模 / 边界冒烟（对应各题 n 的上限）
// ------------------------------------------------------------
template <class S>
static void bigLeftist(bool deletedIsZero, int N) {
    int mark = deletedIsZero ? 0 : -1;
    S::n = N;
    S::prepare();
    for (int i = 1; i <= N; i++) {
        S::num[i] = i;
    }
    for (int i = 2; i <= N; i++) {
        int l = S::find(1);
        int r = S::find(i);
        if (l != r) {
            S::merge(l, r);
        }
    }
    for (int k = 1; k <= 3; k++) {
        int h = S::find(1);
        check(S::num[h] == k, "big leftist min order");
        S::pop(h);
        S::num[h] = mark;
    }
}

template <class S>
static void bigConvict() {
    const int N = 2000000;
    S::n = N;
    S::prepare();
    for (int i = 1; i <= N; i++) {
        S::num[i] = 1;
    }
    S::w = 1;
    check(S::compute() == (long long)N, "big convict sum");
    // 1e9 级别，2e6 个相加约 2e15，仍在 long long 范围内
    for (int i = 1; i <= N; i++) {
        S::num[i] = 1000000000LL;
    }
    check(S::compute() == 2000000000000000LL, "big convict long long");
}

template <class S>
static void bigMonkey() {
    const int N = 100000;
    S::n = N;
    S::prepare();
    for (int i = 1; i <= N; i++) {
        S::num[i] = 100;
    }
    check(S::fight(1, 2) == 50, "big monkey first fight");
    for (int i = 1; i < 100000; i++) {
        check(S::fight(1, 2) == -1, "big monkey same group");
    }
}

template <class S>
static void bigDispatch() {
    const int N = 100000;
    S::n = N;
    S::m = N;
    for (int i = 1; i <= N; i++) {
        S::leader[i] = i == 1 ? 0 : i - 1;
        S::cost[i] = 1;
        S::ability[i] = 1;
    }
    S::prepare();
    check(S::compute() == N, "big dispatch chain");
}

template <class S>
static void bigFollowUp() {
    const int N = 100000;
    S::n = N;
    S::prepare();
    for (int i = 1; i <= N; i++) {
        S::num[i] = i;
    }
    for (int i = 2; i <= N; i++) {
        S::root[1] = S::merge(S::root[1], S::root[i]);
        S::father[S::root[1]] = S::root[1];
        S::up[S::root[1]] = 0;
    }
    check(S::num[S::root[1]] == 1, "big followup min");
    S::root[1] = S::remove(1);
    S::father[S::root[1]] = S::root[1];
    S::up[S::root[1]] = 0;
    check(S::num[S::root[1]] == 2, "big followup after remove");
    S::root[1] = S::remove(N);
    S::father[S::root[1]] = S::root[1];
    S::up[S::root[1]] = 0;
    check(S::num[S::root[1]] == 2, "big followup after leaf remove");
}

// ------------------------------------------------------------
// P11266 可并堆2
// ------------------------------------------------------------
template <class S>
static void bruteFollowUp(int rounds) {
    for (int r = 0; r < rounds; r++) {
        int n = rnd(1, 8);
        S::n = n;
        S::prepare();
        std::vector<int> val(n + 1);
        // 每个元素 i 初始属于集合 i
        std::vector<std::set<std::pair<int, int>>> sets(n + 1);
        std::vector<int> owner(n + 1);
        std::vector<bool> setAlive(n + 1, true);
        for (int i = 1; i <= n; i++) {
            val[i] = rnd(1, 50);
            S::num[i] = val[i];
            sets[i].insert({val[i], i});
            owner[i] = i;
        }
        int m = rnd(1, 12);
        for (int q = 0; q < m; q++) {
            // 收集非空集合
            std::vector<int> nonEmpty;
            for (int s = 1; s <= n; s++) {
                if (setAlive[s] && !sets[s].empty()) {
                    nonEmpty.push_back(s);
                }
            }
            int type = rnd(0, 3);
            if (nonEmpty.empty()) {
                break;
            }
            if (type == 1 || nonEmpty.size() == 1) {
                int x = nonEmpty[rnd(0, (int)nonEmpty.size() - 1)];
                int got = S::num[S::root[x]];
                int want = sets[x].begin()->first;
                if (got != want) {
                    check(false, "followup query mismatch");
                }
            } else if (type == 2) {
                // 需要两个不同的活跃集合 x、y
                if (nonEmpty.size() < 2) {
                    continue;
                }
                int x = nonEmpty[rnd(0, (int)nonEmpty.size() - 1)];
                int y;
                do {
                    y = nonEmpty[rnd(0, (int)nonEmpty.size() - 1)];
                } while (y == x);
                S::root[x] = S::merge(S::root[x], S::root[y]);
                if (S::root[x] != 0) {
                    S::father[S::root[x]] = S::root[x];
                    S::up[S::root[x]] = 0;
                }
                for (auto &p : sets[y]) {
                    sets[x].insert(p);
                    owner[p.second] = x;
                }
                sets[y].clear();
                setAlive[y] = false;
            } else if (type == 0) {
                int x = nonEmpty[rnd(0, (int)nonEmpty.size() - 1)];
                auto it = sets[x].begin();
                std::advance(it, rnd(0, (int)sets[x].size() - 1));
                int y = it->second;
                S::root[x] = S::remove(y);
                if (S::root[x] != 0) {
                    S::father[S::root[x]] = S::root[x];
                    S::up[S::root[x]] = 0;
                }
                sets[x].erase(it);
            } else {
                int x = nonEmpty[rnd(0, (int)nonEmpty.size() - 1)];
                auto it = sets[x].begin();
                std::advance(it, rnd(0, (int)sets[x].size() - 1));
                int y = it->second;
                int oldVal = val[y];
                // 题目保证改值只会变小；oldVal == 1 时没有更小的非负值可选，改查询
                if (oldVal <= 1) {
                    int got = S::num[S::root[x]];
                    int want = sets[x].begin()->first;
                    if (got != want) {
                        check(false, "followup query before modify mismatch");
                    }
                    continue;
                }
                int z = rnd(0, oldVal - 1);
                int h = S::remove(y);
                S::num[y] = z;
                S::father[y] = y;
                S::root[x] = S::merge(h, y);
                if (S::root[x] != 0) {
                    S::father[S::root[x]] = S::root[x];
                    S::up[S::root[x]] = 0;
                }
                sets[x].erase({oldVal, y});
                sets[x].insert({z, y});
                val[y] = z;
            }
        }
        // 最后一遍：每个集合的最小值都要对
        for (int s = 1; s <= n; s++) {
            if (setAlive[s] && !sets[s].empty()) {
                int got = S::num[S::root[s]];
                int want = sets[s].begin()->first;
                if (got != want) {
                    check(false, "followup final min mismatch");
                }
            }
        }
    }
}

// ------------------------------------------------------------
// 手算样例（小数据，人脑可复核）
// ------------------------------------------------------------
template <class S>
static void handLeftist(bool deletedIsZero) {
    int mark = deletedIsZero ? 0 : -1;
    S::n = 5;
    S::prepare();
    int v[6] = {0, 1, 5, 4, 2, 3};
    for (int i = 1; i <= 5; i++) {
        S::num[i] = v[i];
    }
    S::merge(S::find(1), S::find(5));
    S::merge(S::find(2), S::find(5));
    int h = S::find(2);
    check(S::num[h] == 1, "hand leftist first pop 1");
    S::pop(h);
    S::num[h] = mark;
    S::merge(S::find(4), S::find(5));
    h = S::find(2);
    check(S::num[h] == 2, "hand leftist second pop 2");
    S::pop(h);
    S::num[h] = mark;
    h = S::find(2);
    check(S::num[h] == 3, "hand leftist third pop 3");
}

static void handConvict() {
    Code02_Convict1::n = 3;
    Code02_Convict1::prepare();
    Code02_Convict1::num[1] = 10;
    Code02_Convict1::num[2] = 20;
    Code02_Convict1::num[3] = 30;
    Code02_Convict1::merge(Code02_Convict1::find(1), Code02_Convict1::find(2));
    Code02_Convict1::merge(Code02_Convict1::find(1), Code02_Convict1::find(3));
    Code02_Convict1::reduce(Code02_Convict1::find(1), 25);
    // 最大值 30 减 25 变 5，集合最大值 = max(10, 20, 5) = 20
    Code02_Convict1::w = 1;
    check(Code02_Convict1::compute() == 20, "hand convict sum");
    Code02_Convict1::w = 2;
    check(Code02_Convict1::compute() == 0, "hand convict w2");
    Code02_Convict1::w = 3;
    check(Code02_Convict1::compute() == 40, "hand convict w3");
}

static void handMonkey() {
    Code03_MonkeyKing1::n = 3;
    Code03_MonkeyKing1::prepare();
    Code03_MonkeyKing1::num[1] = 10;
    Code03_MonkeyKing1::num[2] = 20;
    Code03_MonkeyKing1::num[3] = 30;
    check(Code03_MonkeyKing1::fight(1, 2) == 10, "hand monkey first fight 10");
    check(Code03_MonkeyKing1::fight(1, 3) == 15, "hand monkey second fight 15");
    check(Code03_MonkeyKing1::fight(1, 2) == -1, "hand monkey same side -1");
}

static void handDispatch() {
    Code04_Dispatch1::n = 3;
    Code04_Dispatch1::m = 5;
    int lead[4] = {0, 0, 1, 1};
    int cst[4] = {0, 3, 4, 2};
    int abi[4] = {0, 5, 100, 1};
    for (int i = 1; i <= 3; i++) {
        Code04_Dispatch1::leader[i] = lead[i];
        Code04_Dispatch1::cost[i] = cst[i];
        Code04_Dispatch1::ability[i] = abi[i];
    }
    Code04_Dispatch1::prepare();
    // 子树2只有自己：4 <= 5，收益 1*100；根全选工资 3+4+2=9 超预算，最多 2 人，收益 10
    check(Code04_Dispatch1::compute() == 100, "hand dispatch answer 100");
}

static void handNumberSequence() {
    Code05_NumberSequence1::n = 3;
    Code05_NumberSequence1::arr[1] = 2 - 1;
    Code05_NumberSequence1::arr[2] = 2 - 2;
    Code05_NumberSequence1::arr[3] = 2 - 3;
    Code05_NumberSequence1::prepare();
    check(Code05_NumberSequence1::compute() == 2, "hand number cost 2");
    check(Code05_NumberSequence1::ans[1] + 1 == 1, "hand number b1");
    check(Code05_NumberSequence1::ans[2] + 2 == 2, "hand number b2");
    check(Code05_NumberSequence1::ans[3] + 3 == 3, "hand number b3");
}

static void handFollowUp() {
    FollowUp1::n = 3;
    FollowUp1::prepare();
    FollowUp1::num[1] = 5;
    FollowUp1::num[2] = 1;
    FollowUp1::num[3] = 4;
    check(FollowUp1::num[FollowUp1::root[1]] == 5, "hand followup first min 5");
    FollowUp1::root[1] = FollowUp1::remove(1);
    check(FollowUp1::root[1] == 0, "hand followup empty set");
    FollowUp1::root[1] = FollowUp1::merge(FollowUp1::root[1], FollowUp1::root[2]);
    check(FollowUp1::num[FollowUp1::root[1]] == 1, "hand followup merged min 1");
    int h = FollowUp1::remove(2);
    FollowUp1::num[2] = 0;
    FollowUp1::father[2] = 2;
    FollowUp1::root[1] = FollowUp1::merge(h, 2);
    check(FollowUp1::num[FollowUp1::root[1]] == 0, "hand followup modified min 0");
}

int main() {
    std::printf("class154 tests start\n");

    handLeftist<Code01_LeftistTree1>(false);
    handLeftist<Code01_LeftistTree2>(false);
    handLeftist<Code01_LeftistTree3>(true);
    handLeftist<Code01_LeftistTree4>(true);
    bruteLeftist<Code01_LeftistTree1>(400, false, 3);
    bruteLeftist<Code01_LeftistTree2>(400, false, 3);
    bruteLeftist<Code01_LeftistTree3>(400, true, 5);
    bruteLeftist<Code01_LeftistTree4>(400, true, 5);
    edgeLeftist<Code01_LeftistTree1>(false);
    edgeLeftist<Code01_LeftistTree2>(false);
    edgeLeftist<Code01_LeftistTree3>(true);
    edgeLeftist<Code01_LeftistTree4>(true);
    bigLeftist<Code01_LeftistTree1>(false, 100000);
    bigLeftist<Code01_LeftistTree2>(false, 100000);
    bigLeftist<Code01_LeftistTree3>(true, 1000000);
    bigLeftist<Code01_LeftistTree4>(true, 1000000);
    std::printf("P3377 / P2713 leftist templates ok\n");

    handConvict();
    bruteConvict<Code02_Convict1>(300);
    bruteConvict<Code02_Convict2>(300);
    bruteConvictOps<Code02_Convict1>(400);
    bruteConvictOps<Code02_Convict2>(400);
    bigConvict<Code02_Convict1>();
    bigConvict<Code02_Convict2>();
    std::printf("P4971 convict ok\n");

    handMonkey();
    bruteMonkey<Code03_MonkeyKing1>(400);
    bruteMonkey<Code03_MonkeyKing2>(400);
    bigMonkey<Code03_MonkeyKing1>();
    bigMonkey<Code03_MonkeyKing2>();
    std::printf("P1456 monkey king ok\n");

    handDispatch();
    bruteDispatch<Code04_Dispatch1>(400);
    bruteDispatch<Code04_Dispatch2>(400);
    bigDispatch<Code04_Dispatch1>();
    bigDispatch<Code04_Dispatch2>();
    std::printf("P1552 dispatch ok\n");

    handNumberSequence();
    bruteNumberSequence<Code05_NumberSequence1>(300);
    bruteNumberSequence<Code05_NumberSequence2>(300);
    edgeNumberSequence<Code05_NumberSequence1>();
    edgeNumberSequence<Code05_NumberSequence2>();
    std::printf("P4331 number sequence ok\n");

    handFollowUp();
    bruteFollowUp<FollowUp1>(400);
    bruteFollowUp<FollowUp2>(400);
    bigFollowUp<FollowUp1>();
    bigFollowUp<FollowUp2>();
    std::printf("P11266 followup ok\n");

    if (failures != 0) {
        std::printf("FAIL: %d failures\n", failures);
        return 1;
    }
    std::printf("all pass\n");
    return 0;
}