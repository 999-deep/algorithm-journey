// ============================================================
// 第 070 集【必备】子数组最大累加和问题与扩展-上  ·  对拍 + 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_MaximumSubarray.cpp"
#include "Code02_HouseRobber.cpp"
#include "Code03_MaximumSumCircularSubarray.cpp"
#include "Code04_HouseRobberII.cpp"
#include "Code05_HouseRobberIV.cpp"
#include "Code06_MaximumSubmatrix.cpp"

#include <random>

static mt19937 rng(20241211);
static long long g_checks = 0;

static int rnd(int lo, int hi) {
    return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

// ---------------- 暴力：O(n^2) 最大子数组 ----------------
static int bruteMaxSubarray(const vector<int>& a) {
    int best = INT_MIN;
    for (int i = 0; i < (int) a.size(); i++) {
        int s = 0;
        for (int j = i; j < (int) a.size(); j++) {
            s += a[j];
            best = max(best, s);
        }
    }
    return best;
}

// ---------------- 暴力：非空、不选相邻元素的最大累加和 ----------------
static int bruteRob(const vector<int>& a) {
    int n = a.size();
    int best = INT_MIN;
    for (int mask = 1; mask < (1 << n); mask++) {
        bool ok = true;
        for (int i = 0; i + 1 < n && ok; i++) {
            if (((mask >> i) & 1) && ((mask >> (i + 1)) & 1)) ok = false;
        }
        if (!ok) continue;
        int s = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) s += a[i];
        }
        best = max(best, s);
    }
    return best;
}

// ---------------- 暴力：环形数组所有子数组（长度 1..n） ----------------
static int bruteCircularSubarray(const vector<int>& a) {
    int n = a.size();
    int best = INT_MIN;
    for (int s = 0; s < n; s++) {
        int cur = 0;
        for (int len = 1; len <= n; len++) {
            cur += a[(s + len - 1) % n];
            best = max(best, cur);
        }
    }
    return best;
}

// ---------------- 暴力：环形、不选相邻元素（非空） ----------------
static int bruteCircularRob(const vector<int>& a) {
    int n = a.size();
    int best = INT_MIN;
    for (int mask = 1; mask < (1 << n); mask++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            if (((mask >> i) & 1) && ((mask >> ((i + 1) % n)) & 1)) ok = false;
        }
        if (!ok) continue;
        int s = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) s += a[i];
        }
        best = max(best, s);
    }
    return best;
}

// ---------------- 暴力：能力为 ability 时最多偷几间（模板枚举） ----------------
static int bruteMaxCount(const vector<int>& a, int ability) {
    int n = a.size();
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        for (int i = 0; i + 1 < n && ok; i++) {
            if (((mask >> i) & 1) && ((mask >> (i + 1)) & 1)) ok = false;
        }
        if (!ok) continue;
        int cnt = 0;
        bool valid = true;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                if (a[i] > ability) { valid = false; break; }
                cnt++;
            }
        }
        if (valid) best = max(best, cnt);
    }
    return best;
}

// ---------------- 暴力：最小能力值（枚举候选能力） ----------------
static int bruteMinCapability(const vector<int>& a, int k) {
    int best = INT_MAX;
    for (int c : a) {
        if (bruteMaxCount(a, c) >= k) best = min(best, c);
    }
    return best;
}

// ---------------- 二维前缀和工具 ----------------
struct Prefix2D {
    int n, m;
    vector<vector<long long>> s;
    Prefix2D(const vector<vector<int>>& g) {
        n = g.size();
        m = g[0].size();
        s.assign(n + 1, vector<long long>(m + 1, 0));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                s[i + 1][j + 1] = s[i][j + 1] + s[i + 1][j] - s[i][j] + g[i][j];
    }
    // [a..c] x [b..d]，闭区间
    long long rect(int a, int b, int c, int d) const {
        return s[c + 1][d + 1] - s[a][d + 1] - s[c + 1][b] + s[a][b];
    }
};

// ---------------- 暴力：枚举所有子矩阵 ----------------
static long long bruteMaxSubmatrix(const vector<vector<int>>& g, int& a, int& b, int& c, int& d) {
    Prefix2D p(g);
    int n = g.size(), m = g[0].size();
    long long best = LLONG_MIN;
    for (int up = 0; up < n; up++)
        for (int down = up; down < n; down++)
            for (int l = 0; l < m; l++)
                for (int r = l; r < m; r++) {
                    long long v = p.rect(up, l, down, r);
                    if (v > best) { best = v; a = up; b = l; c = down; d = r; }
                }
    return best;
}

// ---------------- 独立实现：列前缀 + Kadane，O(n^2 m) ----------------
static long long crossMaxSubmatrix(const vector<vector<int>>& g) {
    int n = g.size(), m = g[0].size();
    long long best = LLONG_MIN;
    for (int up = 0; up < n; up++) {
        vector<long long> colsum(m, 0);
        for (int down = up; down < n; down++) {
            for (int j = 0; j < m; j++) colsum[j] += g[down][j];
            long long cur = 0;
            for (int j = 0; j < m; j++) {
                cur = (cur < 0 ? 0 : cur) + colsum[j];
                best = max(best, cur);
            }
        }
    }
    return best;
}

// ---------------- 独立实现：前缀和求最小子数组和（非空） ----------------
static long long independentMinSubarray(const vector<int>& a) {
    long long q = 0, maxq = 0, minsub = LLONG_MAX;
    for (int x : a) {
        q += x;
        minsub = min(minsub, q - maxq);
        maxq = max(maxq, q);
    }
    return minsub;
}

int main() {
    // ================= 1. 最大子数组 =================
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 60);
        vector<int> a(n);
        for (int& x : a) x = rnd(-20, 20);
        int b = bruteMaxSubarray(a);
        int v1 = Code01_MaximumSubarray::maxSubArray1(a);
        int v2 = Code01_MaximumSubarray::maxSubArray2(a);
        if (b != v1 || b != v2) {
            printf("FAIL MaximumSubarray n=%d brute=%d v1=%d v2=%d\n", n, b, v1, v2);
            return 1;
        }
        // 附加问题：返回区间的和必须等于最大累加和，且区间端点合法
        Code01_MaximumSubarray::extra(a);
        int L = Code01_MaximumSubarray::left, R = Code01_MaximumSubarray::right;
        int S = Code01_MaximumSubarray::sum;
        if (!(0 <= L && L <= R && R < n)) {
            printf("FAIL extra range n=%d L=%d R=%d\n", n, L, R);
            return 1;
        }
        int real = 0;
        for (int i = L; i <= R; i++) real += a[i];
        if (real != S || S != b) {
            printf("FAIL extra sum n=%d sum=%d real=%d brute=%d\n", n, S, real, b);
            return 1;
        }
        g_checks += 3;
    }
    // 边界：1e5 规模
    {
        vector<int> a(100000);
        for (int i = 0; i < 100000; i++) a[i] = (i & 1) ? -10000 : 10000;
        int v1 = Code01_MaximumSubarray::maxSubArray1(a);
        int v2 = Code01_MaximumSubarray::maxSubArray2(a);
        if (v1 != v2 || v1 != 10000) { printf("FAIL MaximumSubarray 1e5 alt v1=%d v2=%d\n", v1, v2); return 1; }
        Code01_MaximumSubarray::extra(a);
        if (Code01_MaximumSubarray::sum != 10000) { printf("FAIL extra 1e5 alt\n"); return 1; }
        vector<int> neg(100000, -10000);
        if (Code01_MaximumSubarray::maxSubArray1(neg) != -10000) { printf("FAIL all negative\n"); return 1; }
        vector<int> pos(100000, 10000);
        if (Code01_MaximumSubarray::maxSubArray2(pos) != 1000000000) { printf("FAIL all positive overflow\n"); return 1; }
        Code01_MaximumSubarray::extra(pos);
        if (Code01_MaximumSubarray::sum != 1000000000 || Code01_MaximumSubarray::left != 0
            || Code01_MaximumSubarray::right != 99999) { printf("FAIL extra all positive\n"); return 1; }
        g_checks += 7;
    }

    // ================= 2. 打家劫舍 I =================
    for (int t = 0; t < 2000; t++) {
        int n = rnd(1, 12);
        vector<int> a(n);
        for (int& x : a) x = rnd(0, 50);
        int b = bruteRob(a);
        int v1 = Code02_HouseRobber::rob1(a);
        int v2 = Code02_HouseRobber::rob2(a);
        if (b != v1 || b != v2) {
            printf("FAIL HouseRobber n=%d brute=%d v1=%d v2=%d\n", n, b, v1, v2);
            return 1;
        }
        g_checks += 2;
    }
    {   // 边界：1e5 规模，两种实现互相对拍
        vector<int> a(100000);
        for (int i = 0; i < 100000; i++) a[i] = rnd(0, 10000);
        int v1 = Code02_HouseRobber::rob1(a);
        int v2 = Code02_HouseRobber::rob2(a);
        if (v1 != v2) { printf("FAIL HouseRobber 1e5 %d %d\n", v1, v2); return 1; }
        vector<int> one = { 7 };
        if (Code02_HouseRobber::rob1(one) != 7 || Code02_HouseRobber::rob2(one) != 7) { printf("FAIL rob n=1\n"); return 1; }
        vector<int> two = { 3, 9 };
        if (Code02_HouseRobber::rob1(two) != 9 || Code02_HouseRobber::rob2(two) != 9) { printf("FAIL rob n=2\n"); return 1; }
        g_checks += 4;
    }

    // ================= 3. 环形子数组最大和 =================
    for (int t = 0; t < 3000; t++) {
        int n = rnd(1, 10);
        vector<int> a(n);
        for (int& x : a) x = rnd(-20, 20);
        int b = bruteCircularSubarray(a);
        int v = Code03_MaximumSumCircularSubarray::maxSubarraySumCircular(a);
        if (b != v) {
            printf("FAIL CircularSubarray n=%d brute=%d got=%d\n", n, b, v);
            return 1;
        }
        g_checks++;
    }
    {   // 边界：1e5，与「total - 最小子数组和」独立实现交叉验证
        vector<int> a(100000);
        for (int& x : a) x = rnd(-10000, 10000);
        int got = Code03_MaximumSumCircularSubarray::maxSubarraySumCircular(a);
        long long total = 0, q = 0, minq = 0, minsub = LLONG_MAX, maxsub = LLONG_MIN;
        for (int x : a) {
            total += x;
            q += x;
            maxsub = max(maxsub, q - minq);
            minq = min(minq, q);
        }
        minsub = independentMinSubarray(a);
        long long expect = (total == minsub) ? maxsub : max(maxsub, total - minsub);
        if ((long long) got != expect) { printf("FAIL CircularSubarray 1e5 got=%d expect=%lld\n", got, expect); return 1; }
        vector<int> pos(100000, 5000);
        if (Code03_MaximumSumCircularSubarray::maxSubarraySumCircular(pos) != 500000000) { printf("FAIL circ all pos\n"); return 1; }
        vector<int> neg(100000, -5000);
        if (Code03_MaximumSumCircularSubarray::maxSubarraySumCircular(neg) != -5000) { printf("FAIL circ all neg\n"); return 1; }
        vector<int> single = { -3 };
        if (Code03_MaximumSumCircularSubarray::maxSubarraySumCircular(single) != -3) { printf("FAIL circ n=1\n"); return 1; }
        g_checks += 4;
    }

    // ================= 4. 打家劫舍 II =================
    for (int t = 0; t < 2000; t++) {
        int n = rnd(2, 12);
        vector<int> a(n);
        for (int& x : a) x = rnd(0, 50);
        int b = bruteCircularRob(a);
        int v = Code04_HouseRobberII::rob(a);
        if (b != v) {
            printf("FAIL HouseRobberII n=%d brute=%d got=%d\n", n, b, v);
            return 1;
        }
        g_checks++;
    }
    {
        vector<int> one = { 5 };
        if (Code04_HouseRobberII::rob(one) != 5) { printf("FAIL robberII n=1\n"); return 1; }
        vector<int> two = { 2, 3 };
        if (Code04_HouseRobberII::rob(two) != 3) { printf("FAIL robberII n=2\n"); return 1; }
        vector<int> three = { 2, 3, 2 };
        if (Code04_HouseRobberII::rob(three) != 3) { printf("FAIL robberII n=3\n"); return 1; }
        // 1e5 边界：全 1 时答案 = n/2 向上取整
        vector<int> ones(100000, 1);
        if (Code04_HouseRobberII::rob(ones) != 50000) { printf("FAIL robberII 1e5 ones\n"); return 1; }
        g_checks += 4;
    }

    // ================= 5. 打家劫舍 IV =================
    for (int t = 0; t < 1500; t++) {
        int n = rnd(1, 11);
        vector<int> a(n);
        for (int& x : a) x = rnd(0, 30);
        int kmax = (n + 1) / 2;
        int k = rnd(1, kmax);
        int b = bruteMinCapability(a, k);
        int v = Code05_HouseRobberIV::minCapability(a, k);
        if (b != v) {
            printf("FAIL HouseRobberIV n=%d k=%d brute=%d got=%d\n", n, k, b, v);
            return 1;
        }
        g_checks++;
    }
    {   // 边界：1e5，用贪心 mostRob3 验证二分答案的可行性 + 最小性
        vector<int> a(100000);
        for (int& x : a) x = rnd(0, 1000000000);
        for (int k : { 1, 40000, 50000 }) {
            int ans = Code05_HouseRobberIV::minCapability(a, k);
            int cnt = Code05_HouseRobberIV::mostRob3(a, (int) a.size(), ans);
            int cnt2 = Code05_HouseRobberIV::mostRob2(a, (int) a.size(), ans);
            if (cnt != cnt2 || cnt < k) { printf("FAIL robberIV 1e5 k=%d ans=%d cnt=%d cnt2=%d\n", k, ans, cnt, cnt2); return 1; }
            // 最小性：可行性随 ability 单调，只需验证「比 ans 小的最大候选值」不足 k 间
            int prev = -1;
            for (int c : a) {
                if (c < ans && c > prev) prev = c;
            }
            if (prev >= 0) {
                int cp = Code05_HouseRobberIV::mostRob3(a, (int) a.size(), prev);
                if (cp >= k) {
                    printf("FAIL robberIV 1e5 not minimal k=%d ans=%d prev=%d cnt=%d\n", k, ans, prev, cp);
                    return 1;
                }
            }
            g_checks += 3;
        }
        vector<int> one = { 9 };
        if (Code05_HouseRobberIV::minCapability(one, 1) != 9) { printf("FAIL robberIV n=1\n"); return 1; }
        g_checks++;
    }

    // ================= 6. 最大子矩阵 =================
    for (int t = 0; t < 800; t++) {
        int n = rnd(1, 7), m = rnd(1, 7);
        vector<vector<int>> g(n, vector<int>(m));
        for (auto& row : g) for (int& x : row) x = rnd(-9, 9);
        int ba = 0, bb = 0, bc = 0, bd = 0;
        long long b = bruteMaxSubmatrix(g, ba, bb, bc, bd);
        vector<int> ans = Code06_MaximumSubmatrix::getMaxMatrix(g);
        int a0 = ans[0], b0 = ans[1], c0 = ans[2], d0 = ans[3];
        if (!(0 <= a0 && a0 <= c0 && c0 < n && 0 <= b0 && b0 <= d0 && d0 < m)) {
            printf("FAIL MaxSubmatrix range n=%d m=%d ans=(%d,%d,%d,%d)\n", n, m, a0, b0, c0, d0);
            return 1;
        }
        Prefix2D p(g);
        long long got = p.rect(a0, b0, c0, d0);
        if (got != b) {
            printf("FAIL MaxSubmatrix n=%d m=%d brute=%lld gotSum=%lld\n", n, m, b, got);
            return 1;
        }
        g_checks++;
    }
    {   // 边界：200x200，与「列前缀 + Kadane」独立实现交叉验证
        int n = 200, m = 200;
        vector<vector<int>> g(n, vector<int>(m));
        for (auto& row : g) for (int& x : row) x = rnd(-100, 100);
        vector<int> ans = Code06_MaximumSubmatrix::getMaxMatrix(g);
        Prefix2D p(g);
        long long got = p.rect(ans[0], ans[1], ans[2], ans[3]);
        long long expect = crossMaxSubmatrix(g);
        if (got != expect) { printf("FAIL MaxSubmatrix 200x200 got=%lld expect=%lld\n", got, expect); return 1; }
        // 全负数：必须选区唯一的某个元素（最大那个）
        vector<vector<int>> neg(3, vector<int>(4, -5));
        neg[1][2] = -1;
        vector<int> an2 = Code06_MaximumSubmatrix::getMaxMatrix(neg);
        Prefix2D pn(neg);
        if (pn.rect(an2[0], an2[1], an2[2], an2[3]) != -1) { printf("FAIL MaxSubmatrix all negative\n"); return 1; }
        printf("checks = %lld\n", g_checks);
    }

    printf("all pass\n");
    return 0;
}