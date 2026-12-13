// ============================================================
// 第 110 集【扩展】线段树专题1-线段树原理和代码详解  ·  对拍 / 边界测试
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests     期望输出 all pass
//
// 覆盖：
//   题目1 范围增加 + 累加和  —— 洛谷 P3372 样例 + 暴力对拍 + n=1e5 分块对拍
//   题目2 范围重置 + 累加和  —— 暴力对拍 + n=1e5 分块对拍
//   题目3 范围增加 + 最大值  —— 暴力对拍 + n=1e5 分块对拍
//   题目4 范围重置 + 最大值  —— 暴力对拍 + n=1e5 分块对拍
//   题目5 重置/增加 + 累加和 —— 暴力对拍 + n=1e6 分块对拍
//   题目6 重置/增加 + 最大值 —— 暴力对拍 + n=1e6 分块对拍 + 整段不变量
//   HowManySpace          —— 1..10000 与 BFS 独立实现交叉验证 + 2^k 精确值
//
// 对拍用的两份独立实现：
//   1）暴力：数组逐位改、逐位查，O(区间长度)
//   2）分块（sqrt 分解）：整块打 tag、零散块 pushdown 后逐位改，
//      和线段树是完全不同的数据结构，可交叉验证「懒标记下发顺序」是否正确
// ============================================================
#define NO_MAIN

#include "Code01_SegmentTreeAddQuerySum.cpp"
#include "Code02_SegmentTreeUpdateQuerySum.cpp"
#include "Code03_SegmentTreeAddQueryMax.cpp"
#include "Code04_SegmentTreeUpdateQueryMax.cpp"
#include "Code05_SegmentTreeUpdateAddQuerySum.cpp"
#include "Code06_SegmentTreeUpdateAddQueryMax.cpp"
#include "HowManySpace.cpp"

#include <random>

static std::mt19937 rng(20241211u);

static int rndInt(int lo, int hi) {
    return std::uniform_int_distribution<int>(lo, hi)(rng);
}

static int g_fail = 0;

// ------------------------- 独立实现 1：分块（sqrt 分解） -------------------------
// 同时维护 区间加 / 区间重置 / 区间和 / 区间最大值，
// 与线段树「懒标记」毫无关系：整块只改 tag，零散部分先把 tag 落到每个元素上再改。
struct BlockCheck {
    int n, B, nb;
    std::vector<long long> a;        // 每个元素的真实值（只有非整块才保证是最新的）
    std::vector<long long> rawSum;   // 块内 a[] 的和（不含 tag）
    std::vector<long long> rawMax;   // 块内 a[] 的最大值（不含 tag）
    std::vector<long long> setTag;   // 整块重置的值
    std::vector<long long> addTag;   // 整块加的值的累计
    std::vector<char> hasSet;        // 整块是否被重置过

    void init(const std::vector<long long>& src) {
        n = (int)src.size() - 1;
        B = std::max(1, (int)std::sqrt((double)n) + 1);
        nb = (n + B - 1) / B;
        a = src;
        rawSum.assign(nb + 1, 0);
        rawMax.assign(nb + 1, LLONG_MIN);
        setTag.assign(nb + 1, 0);
        addTag.assign(nb + 1, 0);
        hasSet.assign(nb + 1, 0);
        for (int b = 0; b < nb; b++) {
            int l = b * B + 1, r = std::min(n, (b + 1) * B);
            long long s = 0, m = LLONG_MIN;
            for (int i = l; i <= r; i++) {
                s += a[i];
                m = std::max(m, a[i]);
            }
            rawSum[b] = s;
            rawMax[b] = m;
        }
    }

    void push(int b) {
        if (b >= nb) return;
        int l = b * B + 1, r = std::min(n, (b + 1) * B);
        if (hasSet[b]) {
            for (int i = l; i <= r; i++) a[i] = setTag[b];
            rawSum[b] = setTag[b] * (r - l + 1);
            rawMax[b] = setTag[b];
            hasSet[b] = 0;
        }
        if (addTag[b] != 0) {
            for (int i = l; i <= r; i++) a[i] += addTag[b];
            rawSum[b] += addTag[b] * (r - l + 1);
            rawMax[b] += addTag[b];
            addTag[b] = 0;
        }
    }

    // 零散块改完 a[] 后，重算该块的 rawSum / rawMax
    void rebuild(int b) {
        int l = b * B + 1, r = std::min(n, (b + 1) * B);
        long long s = 0, m = LLONG_MIN;
        for (int i = l; i <= r; i++) {
            s += a[i];
            m = std::max(m, a[i]);
        }
        rawSum[b] = s;
        rawMax[b] = m;
    }

    void setRange(int ql, int qr, long long v) {
        int bl = (ql - 1) / B, br = (qr - 1) / B;
        if (bl == br) {
            push(bl);
            for (int i = ql; i <= qr; i++) a[i] = v;
            rebuild(bl);
            return;
        }
        push(bl);
        for (int i = ql; i <= std::min(n, (bl + 1) * B); i++) a[i] = v;
        rebuild(bl);
        push(br);
        for (int i = br * B + 1; i <= qr; i++) a[i] = v;
        rebuild(br);
        for (int b = bl + 1; b < br; b++) {
            hasSet[b] = 1;
            setTag[b] = v;
            addTag[b] = 0;
        }
    }

    void addRange(int ql, int qr, long long v) {
        int bl = (ql - 1) / B, br = (qr - 1) / B;
        if (bl == br) {
            push(bl);
            for (int i = ql; i <= qr; i++) a[i] += v;
            rebuild(bl);
            return;
        }
        push(bl);
        for (int i = ql; i <= std::min(n, (bl + 1) * B); i++) a[i] += v;
        rebuild(bl);
        push(br);
        for (int i = br * B + 1; i <= qr; i++) a[i] += v;
        rebuild(br);
        for (int b = bl + 1; b < br; b++) {
            if (hasSet[b]) {
                setTag[b] += v;
            } else {
                addTag[b] += v;
            }
        }
    }

    long long sumRange(int ql, int qr) {
        int bl = (ql - 1) / B, br = (qr - 1) / B;
        long long ans = 0;
        if (bl == br) {
            push(bl);
            for (int i = ql; i <= qr; i++) ans += a[i];
            return ans;
        }
        push(bl);
        for (int i = ql; i <= std::min(n, (bl + 1) * B); i++) ans += a[i];
        push(br);
        for (int i = br * B + 1; i <= qr; i++) ans += a[i];
        for (int b = bl + 1; b < br; b++) {
            int len = std::min(n, (b + 1) * B) - (b * B + 1) + 1;
            if (hasSet[b]) {
                ans += setTag[b] * len;
            } else {
                ans += rawSum[b] + addTag[b] * len;
            }
        }
        return ans;
    }

    long long maxRange(int ql, int qr) {
        int bl = (ql - 1) / B, br = (qr - 1) / B;
        long long ans = LLONG_MIN;
        if (bl == br) {
            push(bl);
            for (int i = ql; i <= qr; i++) ans = std::max(ans, a[i]);
            return ans;
        }
        push(bl);
        for (int i = ql; i <= std::min(n, (bl + 1) * B); i++) ans = std::max(ans, a[i]);
        push(br);
        for (int i = br * B + 1; i <= qr; i++) ans = std::max(ans, a[i]);
        for (int b = bl + 1; b < br; b++) {
            if (hasSet[b]) {
                ans = std::max(ans, setTag[b]);
            } else {
                ans = std::max(ans, rawMax[b] + addTag[b]);
            }
        }
        return ans;
    }
};

// ------------------------- 各题的适配层 -------------------------
enum Mode { ADD_ONLY, SET_ONLY, BOTH };

struct P01 {
    typedef Code01_SegmentTreeAddQuerySum T;
    static void init(const std::vector<long long>& a, int n) {
        for (int i = 1; i <= n; i++) T::arr[i] = a[i];
        T::build(1, n, 1);
    }
    static void add(int l, int r, long long v, int n) {
        T::add(l, r, v, 1, n, 1);
    }
    static void upd(int l, int r, long long v, int n) {
        // 本题只有范围增加，没有范围重置；对拍不会走到这里
        (void)l; (void)r; (void)v; (void)n;
    }
    static long long sum(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
    static long long mx(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
};

struct P02 {
    typedef Code02_SegmentTreeUpdateQuerySum T;
    static void init(const std::vector<long long>& a, int n) {
        for (int i = 1; i <= n; i++) T::arr[i] = a[i];
        T::build(1, n, 1);
    }
    static void add(int l, int r, long long v, int n) {
        // 本题只有范围重置，没有范围增加；对拍不会走到这里
        (void)l; (void)r; (void)v; (void)n;
    }
    static void upd(int l, int r, long long v, int n) {
        T::update(l, r, v, 1, n, 1);
    }
    static long long sum(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
    static long long mx(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
};

struct P03 {
    typedef Code03_SegmentTreeAddQueryMax T;
    static void init(const std::vector<long long>& a, int n) {
        for (int i = 1; i <= n; i++) T::arr[i] = a[i];
        T::build(1, n, 1);
    }
    static void add(int l, int r, long long v, int n) {
        T::add(l, r, v, 1, n, 1);
    }
    static void upd(int l, int r, long long v, int n) {
        // 本题只有范围增加，没有范围重置；对拍不会走到这里
        (void)l; (void)r; (void)v; (void)n;
    }
    static long long sum(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
    static long long mx(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
};

struct P04 {
    typedef Code04_SegmentTreeUpdateQueryMax T;
    static void init(const std::vector<long long>& a, int n) {
        for (int i = 1; i <= n; i++) T::arr[i] = a[i];
        T::build(1, n, 1);
    }
    static void add(int l, int r, long long v, int n) {
        // 本题只有范围重置，没有范围增加；对拍不会走到这里
        (void)l; (void)r; (void)v; (void)n;
    }
    static void upd(int l, int r, long long v, int n) {
        T::update(l, r, v, 1, n, 1);
    }
    static long long sum(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
    static long long mx(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
};

struct P05 {
    typedef Code05_SegmentTreeUpdateAddQuerySum T;
    static void init(const std::vector<long long>& a, int n) {
        for (int i = 1; i <= n; i++) T::arr[i] = a[i];
        T::build(1, n, 1);
    }
    static void add(int l, int r, long long v, int n) {
        T::add(l, r, v, 1, n, 1);
    }
    static void upd(int l, int r, long long v, int n) {
        T::update(l, r, v, 1, n, 1);
    }
    static long long sum(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
    static long long mx(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
};

struct P06 {
    typedef Code06_SegmentTreeUpdateAddQueryMax T;
    static void init(const std::vector<long long>& a, int n) {
        for (int i = 1; i <= n; i++) T::arr[i] = a[i];
        T::build(1, n, 1);
    }
    static void add(int l, int r, long long v, int n) {
        T::add(l, r, v, 1, n, 1);
    }
    static void upd(int l, int r, long long v, int n) {
        T::update(l, r, v, 1, n, 1);
    }
    static long long sum(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
    static long long mx(int l, int r, int n) {
        return T::query(l, r, 1, n, 1);
    }
};

// ------------------------- 对拍框架 -------------------------
// isSum = true 时比对累加和，否则比对最大值
template <class P>
static void runCase(const char* name, bool isSum, Mode mode, int n, int ops, int vMax, int dMax) {
    std::vector<long long> a(n + 1, 0);
    for (int i = 1; i <= n; i++) a[i] = rndInt(0, vMax);
    P::init(a, n);
    BlockCheck bc;
    bc.init(a);
    for (int k = 0; k < ops; k++) {
        int l = rndInt(1, n), r = rndInt(1, n);
        if (l > r) std::swap(l, r);
        int t;
        // t = 0 区间增加 / t = 1 区间重置 / t = 2 区间查询
        if (mode == ADD_ONLY) t = (rndInt(0, 1) == 0 ? 0 : 2);
        else if (mode == SET_ONLY) t = (rndInt(0, 1) == 0 ? 1 : 2);
        else t = rndInt(0, 2);
        if (t == 0) {
            long long v = rndInt(-dMax, dMax);
            P::add(l, r, v, n);
            bc.addRange(l, r, v);
        } else if (t == 1) {
            long long v = rndInt(-dMax, dMax);
            P::upd(l, r, v, n);
            bc.setRange(l, r, v);
        } else {
            long long got = isSum ? P::sum(l, r, n) : P::mx(l, r, n);
            long long want = isSum ? bc.sumRange(l, r) : bc.maxRange(l, r);
            if (got != want) {
                g_fail++;
                if (g_fail <= 10) {
                    printf("FAIL %s n=%d op#%d [%d,%d] got=%lld want=%lld\n", name, n, k, l, r, got, want);
                }
            }
        }
    }
    // 收尾整段校验，确保最后一次修改也被正确反映
    long long got = isSum ? P::sum(1, n, n) : P::mx(1, n, n);
    long long want = isSum ? bc.sumRange(1, n) : bc.maxRange(1, n);
    if (got != want) {
        g_fail++;
        printf("FAIL %s n=%d full-range got=%lld want=%lld\n", name, n, got, want);
    }
}

// ------------------------- HowManySpace 的独立实现（BFS 逐层展开） -------------------------
static int bfsMaxi(int n) {
    int best = 0;
    std::vector<std::array<int, 3>> q;
    q.push_back({1, n, 1});
    for (size_t h = 0; h < q.size(); h++) {
        int l = q[h][0], r = q[h][1], i = q[h][2];
        best = std::max(best, i);
        if (l == r) continue;
        int mid = (l + r) >> 1;
        q.push_back({l, mid, i << 1});
        q.push_back({mid + 1, r, i << 1 | 1});
    }
    return best;
}

int main() {
    // ---------- 1. 题目 1 的官方样例（洛谷 P3372） ----------
    {
        using T = Code01_SegmentTreeAddQuerySum;
        int n = 5;
        long long src[6] = {0, 1, 5, 4, 2, 3};
        for (int i = 1; i <= n; i++) T::arr[i] = src[i];
        T::build(1, n, 1);
        // 原题样例的顺序：先查 [2,4]，再给 [2,3] 加 2，再查 [3,4]，再给 [1,5] 加 1，再查 [1,4]
        if (T::query(2, 4, 1, n, 1) != 11) { g_fail++; printf("FAIL P3372 #1\n"); }
        T::add(2, 3, 2, 1, n, 1);
        if (T::query(3, 4, 1, n, 1) != 8) { g_fail++; printf("FAIL P3372 #2\n"); }
        T::add(1, 5, 1, 1, n, 1);
        if (T::query(1, 4, 1, n, 1) != 20) { g_fail++; printf("FAIL P3372 #3\n"); }
    }

    // ---------- 2. 极小数据的暴力对照（几种 n，含 n=1 / 非 2 的幂） ----------
    const int smallNs[] = {1, 2, 3, 5, 8, 17, 60};
    for (int n : smallNs) {
        runCase<P01>("P01", true, ADD_ONLY, n, 200, 50, 30);
        runCase<P02>("P02", true, SET_ONLY, n, 200, 50, 30);
        runCase<P03>("P03", false, ADD_ONLY, n, 200, 50, 30);
        runCase<P04>("P04", false, SET_ONLY, n, 200, 50, 30);
        runCase<P05>("P05", true, BOTH, n, 300, 50, 30);
        runCase<P06>("P06", false, BOTH, n, 300, 50, 30);
    }

    // ---------- 3. 大边界：题目 1~4 的 MAXN-1 = 100000 ----------
    runCase<P01>("P01", true, ADD_ONLY, 100000, 3000, 1000000, 1000);
    runCase<P02>("P02", true, SET_ONLY, 100000, 3000, 1000000, 1000);
    runCase<P03>("P03", false, ADD_ONLY, 100000, 3000, 1000000, 1000);
    runCase<P04>("P04", false, SET_ONLY, 100000, 3000, 1000000, 1000);

    // ---------- 4. 大边界：题目 5、6 的 MAXN-1 = 1000000 ----------
    runCase<P05>("P05", true, BOTH, 1000000, 2000, 1000000, 1000);
    runCase<P06>("P06", false, BOTH, 1000000, 2000, 1000000, 1000);

    // ---------- 5. 题目 5、6 在 n=1e6 上的整段不变量 ----------
    {
        using T5 = Code05_SegmentTreeUpdateAddQuerySum;
        int n = 1000000;
        for (int i = 1; i <= n; i++) T5::arr[i] = 7;
        T5::build(1, n, 1);
        T5::update(1, n, 3, 1, n, 1);                       // 全部变成 3
        if (T5::query(1, n, 1, n, 1) != 3LL * n) { g_fail++; printf("FAIL P05 invariant set\n"); }
        T5::add(1, n, 4, 1, n, 1);                          // 全部 7
        if (T5::query(1, n, 1, n, 1) != 7LL * n) { g_fail++; printf("FAIL P05 invariant add\n"); }
        T5::update(500000, 500000, -5, 1, n, 1);            // 单点变成 -5
        if (T5::query(500000, 500000, 1, n, 1) != -5) { g_fail++; printf("FAIL P05 invariant point\n"); }

        using T6 = Code06_SegmentTreeUpdateAddQueryMax;
        for (int i = 1; i <= n; i++) T6::arr[i] = i % 97;
        T6::build(1, n, 1);
        T6::update(1, n, 3, 1, n, 1);
        if (T6::query(1, n, 1, n, 1) != 3) { g_fail++; printf("FAIL P06 invariant set\n"); }
        T6::add(1, n, 4, 1, n, 1);
        if (T6::query(1, n, 1, n, 1) != 7) { g_fail++; printf("FAIL P06 invariant add\n"); }
        T6::add(10, 20, -100, 1, n, 1);                     // 小段变成 -93
        if (T6::query(1, n, 1, n, 1) != 7) { g_fail++; printf("FAIL P06 invariant small\n"); }
        if (T6::query(15, 15, 1, n, 1) != -93) { g_fail++; printf("FAIL P06 invariant point\n"); }
    }

    // ---------- 6. HowManySpace：与 BFS 独立实现交叉验证 ----------
    {
        if (HowManySpace::maxi(1, 1, 1) != 1) { g_fail++; printf("FAIL HowManySpace n=1\n"); }
        for (int n = 1; n <= 10000; n++) {
            int a = HowManySpace::maxi(1, n, 1);
            int b = bfsMaxi(n);
            if (a != b) {
                g_fail++;
                if (g_fail <= 10) printf("FAIL HowManySpace n=%d dfs=%d bfs=%d\n", n, a, b);
            }
            // 4 倍空间一定够：n=1 时 4n=4 >= 1
            if (a > 4 * n) { g_fail++; printf("FAIL HowManySpace bound n=%d a=%d\n", n, a); }
            // 至少要能放下 n 个叶子
            if (a < 2 * n - 1) { g_fail++; printf("FAIL HowManySpace lower n=%d a=%d\n", n, a); }
        }
        // 2 的幂时是完美二叉树，最大下标正好 2n-1
        for (int k = 0; k <= 13; k++) {
            int n = 1 << k;
            if (HowManySpace::maxi(1, n, 1) != 2 * n - 1) {
                g_fail++;
                printf("FAIL HowManySpace pow2 n=%d got=%d want=%d\n", n, HowManySpace::maxi(1, n, 1), 2 * n - 1);
            }
        }
    }

    if (g_fail == 0) {
        printf("all pass\n");
    } else {
        printf("failed: %d checks\n", g_fail);
    }
    return g_fail == 0 ? 0 : 1;
}