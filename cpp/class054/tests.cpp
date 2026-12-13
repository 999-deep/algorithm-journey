// ============================================================
// 第 054 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：3 个 cpp 的暴力对拍 + 独立实现交叉验证 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_SlidingWindowMaximum.cpp"
#include "Code02_LongestSubarrayAbsoluteLimit.cpp"
#include "Code03_FallingWaterSmallestFlowerPot.cpp"

#include <random>

static mt19937 rng(54);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// 区间 max / min 的稀疏表，给 Code01、Code03 的大数据做「另一份独立实现」
struct SparseTable {
    vector<vector<int>> mx, mn;
    vector<int> lg;
    void build(const vector<int>& a) {
        int n = (int)a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) {
            lg[i] = lg[i >> 1] + 1;
        }
        int K = lg[n] + 1;
        mx.assign(K, vector<int>(n));
        mn.assign(K, vector<int>(n));
        mx[0] = a;
        mn[0] = a;
        for (int j = 1; j < K; j++) {
            int len = 1 << (j - 1);
            for (int i = 0; i + (1 << j) <= n; i++) {
                mx[j][i] = max(mx[j - 1][i], mx[j - 1][i + len]);
                mn[j][i] = min(mn[j - 1][i], mn[j - 1][i + len]);
            }
        }
    }
    // 闭区间 [l, r]
    pair<int, int> query(int l, int r) const {
        int k = lg[r - l + 1];
        return {max(mx[k][l], mx[k][r - (1 << k) + 1]),
                min(mn[k][l], mn[k][r - (1 << k) + 1])};
    }
};

// ---------------- Code01 : 滑动窗口最大值 ----------------
static vector<int> brute01(const vector<int>& a, int k) {
    int n = (int)a.size();
    vector<int> ans;
    for (int l = 0; l + k <= n; l++) {
        int mx = INT_MIN;
        for (int i = l; i < l + k; i++) {
            mx = max(mx, a[i]);
        }
        ans.push_back(mx);
    }
    return ans;
}

static void test01() {
    // 小数据对拍
    for (int tc = 0; tc < 1000; tc++) {
        int n = rnd(1, 60);
        vector<int> a(n);
        // 一半随机、一半小范围（制造大量相等值，检验 <= 还是 <）
        int valRange = (tc % 2) ? 3 : 30;
        for (int i = 0; i < n; i++) a[i] = rnd(-valRange, valRange);
        int k = rnd(1, n);
        vector<int> want = brute01(a, k);
        vector<int> got = Code01_SlidingWindowMaximum::maxSlidingWindow(a, k);
        if (got != want) {
            cout << "Code01 FAIL n=" << n << " k=" << k << "\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000，k = 1 / 50000 / 100000，与稀疏表交叉验证
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-1000000, 1000000);
        SparseTable st;
        st.build(a);
        int ks[3] = {1, 50000, 100000};
        for (int ki = 0; ki < 3; ki++) {
            int k = ks[ki];
            vector<int> got = Code01_SlidingWindowMaximum::maxSlidingWindow(a, k);
            int m = n - k + 1;
            if ((int)got.size() != m) {
                cout << "Code01 FAIL size k=" << k << "\n";
                exit(1);
            }
            for (int l = 0; l < m; l++) {
                int want = st.query(l, l + k - 1).first;
                if (got[l] != want) {
                    cout << "Code01 FAIL big k=" << k << " l=" << l
                         << " got=" << got[l] << " want=" << want << "\n";
                    exit(1);
                }
            }
        }
    }
    // 边界 2：全等值 + 单调序列
    {
        int n = 100000;
        vector<int> eq(n, 7);
        vector<int> got = Code01_SlidingWindowMaximum::maxSlidingWindow(eq, 99999);
        if (got.size() != 2 || got[0] != 7 || got[1] != 7) {
            cout << "Code01 FAIL equal\n";
            exit(1);
        }
        vector<int> inc(n);
        for (int i = 0; i < n; i++) inc[i] = i;
        got = Code01_SlidingWindowMaximum::maxSlidingWindow(inc, 3);
        if (got.front() != 2 || got.back() != n - 1) {
            cout << "Code01 FAIL inc\n";
            exit(1);
        }
        vector<int> one{5};
        got = Code01_SlidingWindowMaximum::maxSlidingWindow(one, 1);
        if (got.size() != 1 || got[0] != 5) {
            cout << "Code01 FAIL n=1\n";
            exit(1);
        }
    }
    cout << "Code01 ok\n";
}

// ---------------- Code02 : 绝对差不超过限制的最长连续子数组 ----------------
static int brute02(const vector<int>& a, int limit) {
    int n = (int)a.size();
    int best = 0;
    for (int l = 0; l < n; l++) {
        int mx = INT_MIN, mn = INT_MAX;
        for (int r = l; r < n; r++) {
            mx = max(mx, a[r]);
            mn = min(mn, a[r]);
            if (mx - mn <= limit) {
                best = max(best, r - l + 1);
            } else {
                break;
            }
        }
    }
    return best;
}

// 另一份独立实现：双指针 + multiset 维护窗口内的最大值/最小值
static int ref02(const vector<int>& a, int limit) {
    int n = (int)a.size();
    multiset<int> s;
    int ans = 0, r = 0;
    for (int l = 0; l < n; l++) {
        while (r < n) {
            int nmx = s.empty() ? a[r] : max(*s.rbegin(), a[r]);
            int nmn = s.empty() ? a[r] : min(*s.begin(), a[r]);
            if (nmx - nmn <= limit) {
                s.insert(a[r]);
                r++;
            } else {
                break;
            }
        }
        ans = max(ans, r - l);
        s.erase(s.find(a[l]));
    }
    return ans;
}

static void test02() {
    // 小数据对拍
    for (int tc = 0; tc < 1000; tc++) {
        int n = rnd(1, 40);
        vector<int> a(n);
        int valRange = (tc % 3 == 0) ? 2 : 20;
        for (int i = 0; i < n; i++) a[i] = rnd(-valRange, valRange);
        int limit = rnd(0, 8);
        int want = brute02(a, limit);
        int got = Code02_LongestSubarrayAbsoluteLimit::longestSubarray(a, limit);
        if (got != want) {
            cout << "Code02 FAIL n=" << n << " limit=" << limit
                 << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
        // 同时和 multiset 版本对齐（顺便验证 ref02 自身）
        int ref = ref02(a, limit);
        if (ref != want) {
            cout << "Code02 REF FAIL n=" << n << " ref=" << ref << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000 全等值，limit = 0
    {
        int n = 100000;
        vector<int> a(n, 5);
        int got = Code02_LongestSubarrayAbsoluteLimit::longestSubarray(a, 0);
        if (got != n) {
            cout << "Code02 FAIL equal got=" << got << "\n";
            exit(1);
        }
    }
    // 边界 2：n = 100000 随机，和 multiset 版本交叉验证
    {
        int n = 100000;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(0, 1000000000);
        int limit = 100000000;
        int got = Code02_LongestSubarrayAbsoluteLimit::longestSubarray(a, limit);
        int want = ref02(a, limit);
        if (got != want) {
            cout << "Code02 FAIL big got=" << got << " want=" << want << "\n";
            exit(1);
        }
        // limit 足够大时答案必须是 n
        int huge = Code02_LongestSubarrayAbsoluteLimit::longestSubarray(a, 1000000000);
        if (huge != n) {
            cout << "Code02 FAIL huge got=" << huge << "\n";
            exit(1);
        }
    }
    // 边界 3：严格递增且相邻差 > limit，答案只能是 1
    {
        int n = 50;
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = i * 10;
        int got = Code02_LongestSubarrayAbsoluteLimit::longestSubarray(a, 3);
        if (got != 1) {
            cout << "Code02 FAIL single got=" << got << "\n";
            exit(1);
        }
        vector<int> one{42};
        if (Code02_LongestSubarrayAbsoluteLimit::longestSubarray(one, 0) != 1) {
            cout << "Code02 FAIL n=1\n";
            exit(1);
        }
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03 : 接取落水的最小花盆 ----------------
typedef pair<int, int> PII;

static int brute03(vector<PII> pts, int d) {
    sort(pts.begin(), pts.end());
    int n = (int)pts.size();
    int best = INT_MAX;
    for (int l = 0; l < n; l++) {
        int mx = INT_MIN, mn = INT_MAX;
        for (int r = l; r < n; r++) {
            mx = max(mx, pts[r].second);
            mn = min(mn, pts[r].second);
            if (mx - mn >= d) {
                best = min(best, pts[r].first - pts[l].first);
                break;
            }
        }
    }
    return best == INT_MAX ? -1 : best;
}

// 另一份独立实现：按 x 排序后，对每个 l 二分出「高度差首次 >= d」的最小 r
static int ref03(vector<PII> pts, int d) {
    sort(pts.begin(), pts.end());
    int n = (int)pts.size();
    vector<int> y(n);
    for (int i = 0; i < n; i++) y[i] = pts[i].second;
    SparseTable st;
    st.build(y);
    int best = INT_MAX;
    for (int l = 0; l < n; l++) {
        int lo = l, hi = n - 1, pos = -1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            pair<int, int> q = st.query(l, mid);
            if (q.first - q.second >= d) {
                pos = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        if (pos != -1) {
            best = min(best, pts[pos].first - pts[l].first);
        }
    }
    return best == INT_MAX ? -1 : best;
}

// 把点塞进 Code03 的静态数组后调用 compute()
// compute() 原样返回 INT_MAX 表示无解，这里和 main 里的输出口径一致，换成 -1
static int run03(const vector<PII>& pts, int d) {
    using C = Code03_FallingWaterSmallestFlowerPot;
    C::n = (int)pts.size();
    C::d = d;
    for (int i = 0; i < C::n; i++) {
        C::arr[i][0] = pts[i].first;
        C::arr[i][1] = pts[i].second;
    }
    int ans = C::compute();
    return ans == INT_MAX ? -1 : ans;
}

static void test03() {
    // 小数据对拍
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(1, 50);
        vector<PII> pts(n);
        int xr = (tc % 4 == 0) ? 5 : 100;   // 小范围 x 制造大量重复 x
        for (int i = 0; i < n; i++) {
            pts[i].first = rnd(0, xr);
            pts[i].second = rnd(0, 20);
        }
        int d = rnd(0, 25);
        int want = brute03(pts, d);
        int got = run03(pts, d);
        if (got != want) {
            cout << "Code03 FAIL n=" << n << " d=" << d
                 << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
        int ref = ref03(pts, d);
        if (ref != want) {
            cout << "Code03 REF FAIL n=" << n << " ref=" << ref << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界 1：n = 100000 随机，和二分 + 稀疏表版本交叉验证
    {
        int n = 100000;
        vector<PII> pts(n);
        for (int i = 0; i < n; i++) {
            pts[i].first = rnd(0, 1000000);
            pts[i].second = rnd(0, 1000000);
        }
        int ds[3] = {0, 500000, 1000000};
        for (int di = 0; di < 3; di++) {
            int d = ds[di];
            int got = run03(pts, d);
            int want = ref03(pts, d);
            if (got != want) {
                cout << "Code03 FAIL big d=" << d << " got=" << got
                     << " want=" << want << "\n";
                exit(1);
            }
        }
    }
    // 边界 2：高度全同，d > 0 必须 -1；d = 0 必须 0
    {
        int n = 100000;
        vector<PII> pts(n);
        for (int i = 0; i < n; i++) {
            pts[i].first = i;
            pts[i].second = 42;
        }
        if (run03(pts, 1) != -1) {
            cout << "Code03 FAIL flat d=1\n";
            exit(1);
        }
        if (run03(pts, 0) != 0) {
            cout << "Code03 FAIL flat d=0\n";
            exit(1);
        }
    }
    // 边界 3：d 大于任何高度差 → -1；单点
    {
        vector<PII> pts{{5, 10}, {9, 12}};
        if (run03(pts, 3) != -1) {
            cout << "Code03 FAIL small d\n";
            exit(1);
        }
        vector<PII> one{{7, 7}};
        if (run03(one, 0) != 0) {
            cout << "Code03 FAIL n=1 d=0\n";
            exit(1);
        }
        if (run03(one, 1) != -1) {
            cout << "Code03 FAIL n=1 d=1\n";
            exit(1);
        }
    }
    // 边界 4：x 跨度到 1e9，检验差值不溢出 int
    {
        vector<PII> pts{{0, 0}, {1000000000, 1000000}};
        if (run03(pts, 1000000) != 1000000000) {
            cout << "Code03 FAIL wide\n";
            exit(1);
        }
    }
    cout << "Code03 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    cout << "all pass\n";
    return 0;
}