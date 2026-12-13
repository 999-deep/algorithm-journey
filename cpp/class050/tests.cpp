// ============================================================
// 第 050 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：7 个 cpp 的暴力对拍 + 题目最大数据边界检查
// 说明：Code01/02/05/07 会原地改数组，所以每次都用副本喂进去。
// ============================================================
#define NO_MAIN
#include "Code01_SortArrayByParityII.cpp"
#include "Code02_FindTheDuplicateNumber.cpp"
#include "Code03_TrappingRainWater.cpp"
#include "Code04_BoatsToSavePeople.cpp"
#include "Code05_ContainerWithMostWater.cpp"
#include "Code06_Heaters.cpp"
#include "Code07_FirstMissingPositive.cpp"

#include <random>

static mt19937 rng(50);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// ---------------- Code01 : 按奇偶排序数组II ----------------
static void test01() {
    // 小数据对拍：一半奇数一半偶数，检查位置条件 + 元素多重集不变
    for (int tc = 0; tc < 500; tc++) {
        int n = 2 * rnd(1, 30);
        vector<int> a(n);
        for (int i = 0; i < n; i += 2) {
            a[i] = 2 * rnd(0, 50);        // 偶数
            a[i + 1] = 2 * rnd(0, 50) + 1; // 奇数
        }
        shuffle(a.begin(), a.end(), rng);
        vector<int> want = a;
        sort(want.begin(), want.end());
        vector<int> got = Code01_SortArrayByParityII::sortArrayByParityII(a);
        for (int i = 0; i < n; i++) {
            if (i % 2 == 0 && (got[i] & 1) != 0) { cout << "Code01 FAIL even pos i=" << i << "\n"; exit(1); }
            if (i % 2 == 1 && (got[i] & 1) != 1) { cout << "Code01 FAIL odd pos i=" << i << "\n"; exit(1); }
        }
        vector<int> have = got;
        sort(have.begin(), have.end());
        if (have != want) { cout << "Code01 FAIL 元素丢失 n=" << n << "\n"; exit(1); }
    }
    // 穷举所有奇偶摆放形态（算法只依赖每个位置的奇偶性）：
    // n = 2,4,6,8,10,12 的全部 C(n, n/2) 种形态，一个不漏
    for (int n : {2, 4, 6, 8, 10, 12}) {
        int half = n / 2;
        // 用 bitmask 枚举哪 half 个位置放奇数
        for (int mask = 0; mask < (1 << n); mask++) {
            if (__builtin_popcount(mask) != half) continue;
            vector<int> a(n);
            int e = 0, o = 0;
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) a[i] = 2 * (o++) + 1; // 奇数 1,3,5...
                else a[i] = 2 * (e++);                   // 偶数 0,2,4...
            }
            vector<int> want = a;
            sort(want.begin(), want.end());
            vector<int> got = Code01_SortArrayByParityII::sortArrayByParityII(a);
            for (int i = 0; i < n; i++)
                if ((i & 1) != (got[i] & 1)) { cout << "Code01 FAIL 穷举 n=" << n << " mask=" << mask << "\n"; exit(1); }
            vector<int> have = got;
            sort(have.begin(), have.end());
            if (have != want) { cout << "Code01 FAIL 穷举元素丢失 n=" << n << "\n"; exit(1); }
        }
    }
    // 边界：n = 200000，一半奇数一半偶数，随机打乱
    {
        int n = 200000;
        vector<int> a(n);
        for (int i = 0; i < n; i += 2) {
            a[i] = 2 * rnd(0, 1000000);
            a[i + 1] = 2 * rnd(0, 1000000) + 1;
        }
        shuffle(a.begin(), a.end(), rng);
        vector<int> want = a;
        sort(want.begin(), want.end());
        vector<int> got = Code01_SortArrayByParityII::sortArrayByParityII(a);
        for (int i = 0; i < n; i++)
            if ((i & 1) != (got[i] & 1)) { cout << "Code01 FAIL 边界 i=" << i << "\n"; exit(1); }
        vector<int> have = got;
        sort(have.begin(), have.end());
        if (have != want) { cout << "Code01 FAIL 边界元素丢失\n"; exit(1); }
    }
    cout << "Code01 ok\n";
}

// ---------------- Code02 : 寻找重复数 ----------------
static void test02() {
    // n+1 个数，值域 1~n，恰好一个重复
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(1, 60);
        int dup = rnd(1, n);
        vector<int> a;
        for (int v = 1; v <= n; v++) a.push_back(v);
        a.insert(a.begin() + rnd(0, n), dup);
        int got = Code02_FindTheDuplicateNumber::findDuplicate(a);
        if (got != dup) { cout << "Code02 FAIL n=" << n << " got=" << got << " want=" << dup << "\n"; exit(1); }
    }
    // 边界：n = 100000
    {
        int n = 100000, dup = 77777;
        vector<int> a;
        a.reserve(n + 1);
        for (int v = 1; v <= n; v++) a.push_back(v);
        a.insert(a.begin() + 50000, dup);
        int got = Code02_FindTheDuplicateNumber::findDuplicate(a);
        if (got != dup) { cout << "Code02 FAIL 边界 got=" << got << "\n"; exit(1); }
    }
    // 边界：重复的是 1 和重复的是 n
    {
        vector<int> a = {1, 1};
        if (Code02_FindTheDuplicateNumber::findDuplicate(a) != 1) { cout << "Code02 FAIL n=1\n"; exit(1); }
        int n = 100000;
        vector<int> b;
        for (int v = 1; v <= n; v++) b.push_back(v);
        b.push_back(n);
        if (Code02_FindTheDuplicateNumber::findDuplicate(b) != n) { cout << "Code02 FAIL dup=n\n"; exit(1); }
        vector<int> c;
        for (int v = 1; v <= n; v++) c.push_back(v);
        c.push_back(1);
        if (Code02_FindTheDuplicateNumber::findDuplicate(c) != 1) { cout << "Code02 FAIL dup=1\n"; exit(1); }
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03 : 接雨水 ----------------
static int brute03(const vector<int>& h) {
    int n = (int)h.size(), ans = 0;
    for (int i = 1; i + 1 < n; i++) {
        int lm = 0, rm = 0;
        for (int j = 0; j <= i - 1; j++) lm = max(lm, h[j]);
        for (int j = i + 1; j < n; j++) rm = max(rm, h[j]);
        ans += max(0, min(lm, rm) - h[i]);
    }
    return ans;
}

static void test03() {
    // 小数据对拍：两个版本都必须等于 O(n^2) 暴力
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(1, 40);
        vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = rnd(0, 20);
        int want = brute03(h);
        int g1 = Code03_TrappingRainWater::trap1(h);
        int g2 = Code03_TrappingRainWater::trap2(h);
        if (g1 != want || g2 != want) {
            cout << "Code03 FAIL n=" << n << " trap1=" << g1 << " trap2=" << g2 << " want=" << want << "\n";
            exit(1);
        }
    }
    // 特殊形状：全 0、全等高、单调不降、单调不增、两端高中间低
    for (int n : {1, 2, 3, 4, 100}) {
        vector<int> flat(n, 5), up(n), down(n);
        for (int i = 0; i < n; i++) { up[i] = i; down[i] = n - i; }
        for (vector<int>* p : {&flat, &up, &down}) {
            int want = brute03(*p);
            int g1 = Code03_TrappingRainWater::trap1(*p);
            int g2 = Code03_TrappingRainWater::trap2(*p);
            if (g1 != want || g2 != want) { cout << "Code03 FAIL 特殊形状 n=" << n << "\n"; exit(1); }
        }
    }
    // 边界：n = 20000 随机高度，两个 O(n) 版本互相交叉验证
    {
        int n = 20000;
        vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = rnd(0, 100000);
        int g1 = Code03_TrappingRainWater::trap1(h);
        int g2 = Code03_TrappingRainWater::trap2(h);
        if (g1 != g2) { cout << "Code03 FAIL 边界 trap1=" << g1 << " trap2=" << g2 << "\n"; exit(1); }
    }
    // 边界：全等高，一滴都接不住，答案 = 0
    {
        int n = 20000, h0 = 100000;
        vector<int> h(n, h0);
        if (Code03_TrappingRainWater::trap2(h) != 0) { cout << "Code03 FAIL 全等高\n"; exit(1); }
        if (Code03_TrappingRainWater::trap1(h) != 0) { cout << "Code03 FAIL 全等高1\n"; exit(1); }
    }
    // 边界：两端 100000、中间全 0，答案 = (n-2)*100000 = 1999800000，
    //       这是本题理论最大值，正好检验 int 不溢出
    {
        int n = 20000, h0 = 100000;
        vector<int> h(n, 0);
        h[0] = h[n - 1] = h0;
        long long want = (long long)(n - 2) * h0;
        if (Code03_TrappingRainWater::trap2(h) != want) { cout << "Code03 FAIL 最大水量2\n"; exit(1); }
        if (Code03_TrappingRainWater::trap1(h) != want) { cout << "Code03 FAIL 最大水量1\n"; exit(1); }
    }
    cout << "Code03 ok\n";
}

// ---------------- Code04 : 救生艇 ----------------
static int rec04(vector<int> a, int limit) {
    // a 升序，取最重的人 a.back()
    if (a.empty()) return 0;
    int last = (int)a.size() - 1;
    vector<int> alone(a.begin(), a.end() - 1);
    int best = 1 + rec04(alone, limit);
    for (int i = 0; i < last; i++) {
        if (a[i] + a[last] <= limit) {
            vector<int> rest;
            for (int k = 0; k < last; k++)
                if (k != i) rest.push_back(a[k]);
            best = min(best, 1 + rec04(rest, limit));
        }
    }
    return best;
}

static void test04() {
    for (int tc = 0; tc < 400; tc++) {
        int n = rnd(1, 9);
        int limit = rnd(1, 25);
        vector<int> p(n);
        for (int i = 0; i < n; i++) p[i] = rnd(1, limit);
        int want = rec04(p, limit);
        vector<int> q = p;
        int got = Code04_BoatsToSavePeople::numRescueBoats(q, limit);
        if (got != want) { cout << "Code04 FAIL n=" << n << " limit=" << limit << " got=" << got << " want=" << want << "\n"; exit(1); }
    }
    // 边界：n = 50000
    {
        int n = 50000, limit = 30000;
        vector<int> a(n, limit);                       // 人人满载，必须一人一船
        if (Code04_BoatsToSavePeople::numRescueBoats(a, limit) != n) { cout << "Code04 FAIL 满载\n"; exit(1); }
        vector<int> b(n, limit / 2);                   // 两人一船，恰好配完
        if (Code04_BoatsToSavePeople::numRescueBoats(b, limit) != n / 2) { cout << "Code04 FAIL 半载\n"; exit(1); }
        vector<int> c(n), d(n);
        for (int i = 0; i < n; i++) { c[i] = 1; d[i] = limit; }   // 轻的没法跟满的挤
        if (Code04_BoatsToSavePeople::numRescueBoats(c, 2) != (n + 1) / 2) { cout << "Code04 FAIL 轻\n"; exit(1); }
        if (Code04_BoatsToSavePeople::numRescueBoats(d, limit) != n) { cout << "Code04 FAIL 重\n"; exit(1); }
    }
    cout << "Code04 ok\n";
}

// ---------------- Code05 : 盛最多水的容器 ----------------
static int brute05(const vector<int>& h) {
    int n = (int)h.size(), best = 0;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            best = max(best, min(h[i], h[j]) * (j - i));
    return best;
}

// 独立实现：对每个 i，h[i] 作为「较矮那一端」时，
// 最远的合法搭档就是「下标最大/最小的、高度 >= h[i] 的位置」。
// 按高度降序分组插入 set，set 里正好是高度 >= 当前高度的所有下标。
static int ref05(const vector<int>& h) {
    int n = (int)h.size();
    vector<int> idx(n);
    for (int i = 0; i < n; i++) idx[i] = i;
    sort(idx.begin(), idx.end(), [&](int a, int b) { return h[a] > h[b]; });
    set<int> pos;
    int best = 0;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && h[idx[j]] == h[idx[i]]) pos.insert(idx[j++]);  // 同高度的整组先插入
        for (int k = i; k < j; k++) {
            int p = idx[k], hi = h[p];
            int R = *pos.rbegin(), L = *pos.begin();
            if (R > p) best = max(best, hi * (R - p));
            if (L < p) best = max(best, hi * (p - L));
        }
        i = j;
    }
    return best;
}

static void test05() {
    for (int tc = 0; tc < 600; tc++) {
        int n = rnd(2, 50);
        vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = rnd(0, 30);
        int want = brute05(h);
        int got = Code05_ContainerWithMostWater::maxArea(h);
        if (got != want) { cout << "Code05 FAIL n=" << n << " got=" << got << " want=" << want << "\n"; exit(1); }
    }
    // 边界：n = 100000 随机高度，和独立实现交叉验证
    {
        int n = 100000;
        vector<int> h(n);
        for (int i = 0; i < n; i++) h[i] = rnd(0, 10000);
        int g = Code05_ContainerWithMostWater::maxArea(h);
        int r = ref05(h);
        if (g != r) { cout << "Code05 FAIL 边界 got=" << g << " ref=" << r << "\n"; exit(1); }
    }
    // 边界：全等高 -> h*(n-1)；单峰大数
    {
        int n = 100000, h0 = 10000;
        vector<int> flat(n, h0);
        if (Code05_ContainerWithMostWater::maxArea(flat) != (long long)h0 * (n - 1)) { cout << "Code05 FAIL 全等高\n"; exit(1); }
        vector<int> two(n, 1);
        two[0] = 10000; two[n - 1] = 10000;
        if (Code05_ContainerWithMostWater::maxArea(two) != (long long)10000 * (n - 1)) { cout << "Code05 FAIL 两端高\n"; exit(1); }
        vector<int> inc(n);
        for (int i = 0; i < n; i++) inc[i] = i + 1;
        if (Code05_ContainerWithMostWater::maxArea(inc) != ref05(inc)) { cout << "Code05 FAIL 递增\n"; exit(1); }
    }
    cout << "Code05 ok\n";
}

// ---------------- Code06 : 供暖器 ----------------
static int brute06(const vector<int>& houses, const vector<int>& heaters) {
    int ans = 0;
    for (int x : houses) {
        int d = INT_MAX;
        for (int y : heaters) d = min(d, abs(x - y));
        ans = max(ans, d);
    }
    return ans;
}

// 独立实现：每栋房屋二分找最近的供暖器
static int ref06(const vector<int>& houses, const vector<int>& heaters) {
    vector<int> hs = heaters;
    sort(hs.begin(), hs.end());
    int ans = 0;
    for (int x : houses) {
        auto it = lower_bound(hs.begin(), hs.end(), x);
        int d = INT_MAX;
        if (it != hs.end()) d = min(d, *it - x);
        if (it != hs.begin()) { --it; d = min(d, x - *it); }
        ans = max(ans, d);
    }
    return ans;
}

static void test06() {
    for (int tc = 0; tc < 500; tc++) {
        int n = rnd(1, 30), m = rnd(1, 30);
        vector<int> houses(n), heaters(m);
        for (int i = 0; i < n; i++) houses[i] = rnd(0, 100);
        for (int i = 0; i < m; i++) heaters[i] = rnd(0, 100);
        int want = brute06(houses, heaters);
        int got = Code06_Heaters::findRadius(houses, heaters);
        if (got != want) { cout << "Code06 FAIL n=" << n << " m=" << m << " got=" << got << " want=" << want << "\n"; exit(1); }
    }
    // 边界：3e4 房屋 + 3e4 供暖器，和二分实现交叉验证
    {
        int n = 30000, m = 30000;
        vector<int> houses(n), heaters(m);
        for (int i = 0; i < n; i++) houses[i] = rnd(0, 100000000);
        for (int i = 0; i < m; i++) heaters[i] = rnd(0, 100000000);
        int g = Code06_Heaters::findRadius(houses, heaters);
        int r = ref06(houses, heaters);
        if (g != r) { cout << "Code06 FAIL 边界 got=" << g << " ref=" << r << "\n"; exit(1); }
    }
    // 边界：只有 1 个供暖器 / 供暖器都在右侧远处
    {
        vector<int> houses = {1, 2, 3, 4};
        vector<int> heaters = {1};
        if (Code06_Heaters::findRadius(houses, heaters) != 3) { cout << "Code06 FAIL 单供暖器\n"; exit(1); }
        vector<int> h2 = {100000000};
        vector<int> hs = {0, 100000000};
        if (Code06_Heaters::findRadius(hs, h2) != 100000000) { cout << "Code06 FAIL 远距离\n"; exit(1); }
    }
    cout << "Code06 ok\n";
}

// ---------------- Code07 : 缺失的第一个正数 ----------------
static int brute07(vector<int> arr) {
    set<int> s(arr.begin(), arr.end());
    int v = 1;
    while (s.count(v)) v++;
    return v;
}

// 独立实现：开一个 O(n) 的桶（只用来当标准答案，不是提交版本）
static int ref07(const vector<int>& arr) {
    int n = (int)arr.size();
    vector<char> has(n + 2, 0);
    for (int x : arr)
        if (x >= 1 && x <= n) has[x] = 1;
    for (int v = 1; v <= n + 1; v++)
        if (!has[v]) return v;
    return n + 1;
}

static void test07() {
    for (int tc = 0; tc < 800; tc++) {
        int n = rnd(0, 12);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-5, 15);
        int want = brute07(a);
        vector<int> b = a;
        int got = Code07_FirstMissingPositive::firstMissingPositive(b);
        if (got != want) { cout << "Code07 FAIL n=" << n << " got=" << got << " want=" << want << "\n"; exit(1); }
    }
    // 1..n 全在，答案 n+1；缺 k，答案 k
    for (int n : {1, 2, 3, 100, 5000}) {
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = i + 1;
        if (Code07_FirstMissingPositive::firstMissingPositive(a) != n + 1) { cout << "Code07 FAIL 全在 n=" << n << "\n"; exit(1); }
        int k = rnd(1, n);
        vector<int> b;
        for (int v = 1; v <= n; v++)
            if (v != k) b.push_back(v);
        if (Code07_FirstMissingPositive::firstMissingPositive(b) != k) { cout << "Code07 FAIL 缺 k=" << k << "\n"; exit(1); }
        vector<int> c;
        for (int v = 1; v <= n; v++) c.push_back(v + 1);   // 全是垃圾，答案 1
        if (Code07_FirstMissingPositive::firstMissingPositive(c) != 1) { cout << "Code07 FAIL 全垃圾\n"; exit(1); }
    }
    // 边界：n = 100000 随机打乱 + 混负数，和桶实现交叉验证
    {
        int n = 100000;
        vector<int> a;
        a.reserve(n);
        for (int i = 0; i < n; i++) a.push_back(rnd(-100000, 100000));
        int want = ref07(a);
        vector<int> b = a;
        int got = Code07_FirstMissingPositive::firstMissingPositive(b);
        if (got != want) { cout << "Code07 FAIL 边界 got=" << got << " want=" << want << "\n"; exit(1); }
        // 边界：正好是 1..n 的随机排列，答案必须是 n+1
        vector<int> p(n);
        for (int i = 0; i < n; i++) p[i] = i + 1;
        shuffle(p.begin(), p.end(), rng);
        if (Code07_FirstMissingPositive::firstMissingPositive(p) != n + 1) { cout << "Code07 FAIL 排列\n"; exit(1); }
    }
    cout << "Code07 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    test07();
    cout << "all pass\n";
    return 0;
}