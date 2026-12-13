// ============================================================
// class116 对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp
// 运行：.\tests.exe   期望最后一行输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_WaterKing.cpp"
#include "Code04_SplitSameWaterKing.cpp"
#include "Code05_MoreThanNK.cpp"
#include "Code06_FindSeaKing.cpp"

#include <random>

static mt19937 rng(12345);

static int rnd(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL : " << what << "\n";
        exit(1);
    }
}

// ---------------- Code01 暴力：统计词频找 > n/2 ----------------
static int brute01(const vector<int>& a) {
    int n = (int)a.size();
    unordered_map<int, int> m;
    for (int x : a) m[x]++;
    for (auto& kv : m) {
        if (kv.second * 2 > n) return kv.first;
    }
    return -1;
}

// ---------------- Code04 暴力：枚举每个划分点，两边各自找支配元素 ----------------
static int dominantOf(const vector<int>& a, int l, int r) {
    if (r < l) return -1;
    unordered_map<int, int> m;
    for (int i = l; i <= r; i++) m[a[i]]++;
    int len = r - l + 1;
    for (auto& kv : m) {
        if (kv.second * 2 > len) return kv.first;
    }
    return -1;
}

static int brute04(const vector<int>& a) {
    int n = (int)a.size();
    for (int i = 0; i + 1 < n; i++) {
        int lk = dominantOf(a, 0, i);
        int rk = dominantOf(a, i + 1, n - 1);
        if (lk != -1 && lk == rk) return i;
    }
    return -1;
}

// 大 n 用的线性暴力：先定全局支配元素，再前缀计数逐个划分点判定
static int brute04fast(const vector<int>& a) {
    int n = (int)a.size();
    unordered_map<int, int> m;
    for (int x : a) m[x]++;
    int v = -1, total = 0;
    for (auto& kv : m) {
        if (kv.second * 2 > n) {
            v = kv.first;
            total = kv.second;
        }
    }
    if (v == -1) return -1;
    vector<int> pre(n + 1, 0);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + (a[i] == v ? 1 : 0);
    for (int i = 0; i + 1 < n; i++) {
        int lc = pre[i + 1], rc = total - lc;
        if (lc * 2 > i + 1 && rc * 2 > n - i - 1) return i;
    }
    return -1;
}

// ---------------- Code05 暴力：词频 > n/k ----------------
static vector<int> brute05(const vector<int>& a, int k) {
    int n = (int)a.size();
    unordered_map<int, int> m;
    for (int x : a) m[x]++;
    vector<int> ans;
    for (auto& kv : m) {
        if (kv.second > n / k) ans.push_back(kv.first);
    }
    sort(ans.begin(), ans.end());
    return ans;
}

// ---------------- Code06 暴力：子数组里唯一多数元素就是答案 ----------------
// 题面保证 2*threshold > 区间长度，所以出现 >= threshold 次必为严格多数（唯一）
static int brute06(const vector<int>& a, int l, int r, int t) {
    unordered_map<int, int> m;
    for (int i = l; i <= r; i++) m[a[i]]++;
    int len = r - l + 1;
    for (auto& kv : m) {
        if (kv.second * 2 > len) {
            return kv.second >= t ? kv.first : -1;
        }
    }
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ===== Code01：小数据全对拍 =====
    {
        long long cases = 0;
        for (int it = 0; it < 3000; it++) {
            int n = rnd(1, 60);
            int range = (it % 3 == 0) ? 1 : (it % 3 == 1 ? 3 : 9);
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(0, range);
            // 一半的用例强行造出多数元素
            if (it % 2 == 0) {
                int v = rnd(0, range);
                int c = n / 2 + 1;
                for (int i = 0; i < c; i++) a[i] = v;
                shuffle(a.begin(), a.end(), rng);
            }
            int got = Code01_WaterKing::majorityElement(a);
            int exp = brute01(a);
            check(got == exp, "Code01 it=" + to_string(it) + " got=" + to_string(got) + " exp=" + to_string(exp));
            cases++;
        }
        // 边界：单元素
        vector<int> one = {7};
        check(Code01_WaterKing::majorityElement(one) == 7, "Code01 n=1");
        vector<int> two = {1, 2};
        check(Code01_WaterKing::majorityElement(two) == -1, "Code01 n=2 no king");
        vector<int> three = {3, 3, 4};
        check(Code01_WaterKing::majorityElement(three) == 3, "Code01 n=3 king");
        // 最大规模：n = 5*10^4，值取 int 范围
        int n = 50000;
        vector<int> big(n);
        for (int i = 0; i < n; i++) big[i] = (i % 2 == 0) ? 1000000000 : -1000000000;
        for (int i = 0; i < n / 2 + 1; i++) big[i] = 123456789;
        shuffle(big.begin(), big.end(), rng);
        check(Code01_WaterKing::majorityElement(big) == 123456789, "Code01 big n=50000");
        cout << "Code01 ok  (random " << cases << " + edges + n=50000)\n";
    }

    // ===== Code04：小数据对拍（保证整个数组有支配元素）=====
    {
        long long cases = 0;
        for (int it = 0; it < 3000; it++) {
            int n = rnd(1, 40);
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(0, 4);
            int v = rnd(0, 4);
            int c = n / 2 + 1;   // 严格超过一半，保证 v 是唯一支配元素
            for (int i = 0; i < c; i++) a[i] = v;
            shuffle(a.begin(), a.end(), rng);
            int got = Code04_SplitSameWaterKing::minimumIndex(a);
            int exp = brute04(a);
            check(got == exp, "Code04 it=" + to_string(it) + " got=" + to_string(got) + " exp=" + to_string(exp));
            cases++;
        }
        // 题面样例
        vector<int> e1 = {1, 2, 2, 2};
        check(Code04_SplitSameWaterKing::minimumIndex(e1) == 2, "Code04 sample1");
        vector<int> e2 = {2, 1, 3, 1, 1, 1, 7, 1, 2, 1};
        check(Code04_SplitSameWaterKing::minimumIndex(e2) == 4, "Code04 sample2");
        vector<int> e3 = {3, 3, 3, 3, 7, 2, 2};
        check(Code04_SplitSameWaterKing::minimumIndex(e3) == -1, "Code04 sample3");
        // 最大规模：n = 10^5
        int n = 100000;
        vector<int> big(n);
        for (int i = 0; i < n / 2 + 1; i++) big[i] = 7;
        for (int i = n / 2 + 1; i < n; i++) big[i] = rnd(1, 1000000000);
        shuffle(big.begin(), big.end(), rng);
        check(Code04_SplitSameWaterKing::minimumIndex(big) == brute04fast(big), "Code04 big n=100000");
        cout << "Code04 ok (random " << cases << " + samples + n=100000)\n";
    }

    // ===== Code05：k = 2..6 全对拍 =====
    {
        long long cases = 0;
        for (int k = 2; k <= 6; k++) {
            for (int it = 0; it < 800; it++) {
                int n = rnd(1, 60);
                int range = (it % 2 == 0) ? 2 : 5;
                vector<int> a(n);
                for (int i = 0; i < n; i++) a[i] = rnd(0, range);
                if (it % 3 == 0) {
                    // 造一个超过 n/k 的多数
                    int v = rnd(0, range);
                    int c = n / k + 1;
                    for (int i = 0; i < c; i++) a[i] = v;
                    shuffle(a.begin(), a.end(), rng);
                }
                vector<int> got = Code05_MoreThanNK::majority(a, k);
                sort(got.begin(), got.end());
                vector<int> exp = brute05(a, k);
                check(got == exp, "Code05 k=" + to_string(k) + " it=" + to_string(it));
                cases++;
            }
        }
        // LeetCode 229 的入口（固定 k=3）
        vector<int> s1 = {3, 2, 3};
        vector<int> g1 = Code05_MoreThanNK::majorityElement(s1);
        sort(g1.begin(), g1.end());
        check((g1 == vector<int>{3}), "Code05 sample1");
        vector<int> s2 = {1};
        vector<int> g2 = Code05_MoreThanNK::majorityElement(s2);
        sort(g2.begin(), g2.end());
        check((g2 == vector<int>{1}), "Code05 sample2");
        vector<int> s3 = {1, 2};
        vector<int> g3 = Code05_MoreThanNK::majorityElement(s3);
        sort(g3.begin(), g3.end());
        check((g3 == vector<int>({1, 2})), "Code05 sample3");
        // 边界：无解
        vector<int> s4 = {1, 2, 3, 4, 5, 6, 7};
        check(Code05_MoreThanNK::majorityElement(s4).empty(), "Code05 no answer");
        // 最大规模 n = 5*10^4，k = 3：42 和 -42 都超过 n/3 = 16666
        int n = 50000;
        vector<int> big(n);
        for (int i = 0; i < n; i++) big[i] = rnd(-1000000000, 1000000000);
        int c1 = n / 3 + 1;            // 16667 个 42
        int c2 = n / 3 + 1;            // 16667 个 -42
        for (int i = 0; i < c1; i++) big[i] = 42;
        for (int i = c1; i < c1 + c2; i++) big[i] = -42;
        shuffle(big.begin(), big.end(), rng);
        vector<int> gb = Code05_MoreThanNK::majorityElement(big);
        sort(gb.begin(), gb.end());
        check((gb == vector<int>({-42, 42})), "Code05 big n=50000 two kings");
        // 再验一次「只有 42 够格」：-42 只放 n/3 个
        vector<int> big2(n);
        for (int i = 0; i < n; i++) big2[i] = rnd(-1000000000, 1000000000);
        for (int i = 0; i < c1; i++) big2[i] = 42;
        for (int i = c1; i < c1 + n / 3; i++) big2[i] = -42;
        shuffle(big2.begin(), big2.end(), rng);
        vector<int> gb2 = Code05_MoreThanNK::majorityElement(big2);
        sort(gb2.begin(), gb2.end());
        check((gb2 == vector<int>({42})), "Code05 big n=50000 one king");
        cout << "Code05 ok (random " << cases << " + samples + n=50000)\n";
    }

    // ===== Code06：小数据全查询对拍 =====
    {
        long long cases = 0;
        for (int it = 0; it < 400; it++) {
            int n = rnd(1, 14);
            int range = (it % 2 == 0) ? 1 : 3;
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(0, range) + 1;   // 题面 arr[i] >= 1
            Code06_FindSeaKing::MajorityChecker mc(a);
            for (int q = 0; q < 30; q++) {
                int l = rnd(0, n - 1);
                int r = rnd(l, n - 1);
                int len = r - l + 1;
                // 题面保证 2*threshold > 区间长度
                int t = rnd(len / 2 + 1, len);
                int got = mc.query(l, r, t);
                int exp = brute06(a, l, r, t);
                check(got == exp, "Code06 it=" + to_string(it) + " q=" + to_string(q) +
                                       " l=" + to_string(l) + " r=" + to_string(r) +
                                       " t=" + to_string(t) + " got=" + to_string(got) +
                                       " exp=" + to_string(exp));
                cases++;
            }
        }
        // 题面样例 [1,1,2,2,1,1]
        {
            vector<int> a = {1, 1, 2, 2, 1, 1};
            Code06_FindSeaKing::MajorityChecker mc(a);
            check(mc.query(0, 5, 4) == 1, "Code06 sample1");
            check(mc.query(0, 3, 3) == -1, "Code06 sample2");
            check(mc.query(2, 3, 2) == 2, "Code06 sample3");
        }
        // 单元素边界
        {
            vector<int> a = {9};
            Code06_FindSeaKing::MajorityChecker mc(a);
            check(mc.query(0, 0, 1) == 9, "Code06 n=1");
        }
        // 最大规模：n = 20000（题面上限），query 最多 10^4 次，这里跑 300 次
        {
            int n = 20000;
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(1, 20000);
            for (int i = 0; i < n / 2 + 200; i++) a[i] = 7777;
            shuffle(a.begin(), a.end(), rng);
            Code06_FindSeaKing::MajorityChecker mc(a);
            for (int q = 0; q < 300; q++) {
                int l = rnd(0, n - 1);
                int r = rnd(l, n - 1);
                int len = r - l + 1;
                int t = rnd(len / 2 + 1, len);
                int got = mc.query(l, r, t);
                int exp = brute06(a, l, r, t);
                check(got == exp, "Code06 big q=" + to_string(q) + " l=" + to_string(l) +
                                       " r=" + to_string(r) + " t=" + to_string(t));
            }
            // 全数组查询：7777 出现次数最多
            check(mc.query(0, n - 1, n / 2 + 1) == 7777, "Code06 big whole range");
        }
        cout << "Code06 ok (random " << cases << " + samples + n=20000)\n";
    }

    cout << "all pass\n";
    return 0;
}