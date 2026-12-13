// ============================================================
// 第 136 集 测试：线性基（上）
//   1) Code01 最大异或和：n<=12 子集暴力对拍 + n=50 / 2^50 边界（独立 RREF 实现交叉验证）
//   2) Code02_KthXor 第 k 小异或和：子集暴力对拍 + n=10^5 边界
//   3) Code02_XOR（HDU 3949）：同样对拍，BIT=60
//   4) Code03_Elements 元素：子集暴力对拍 + n=1000 边界（两种并列顺序交叉验证）
//   5) Code04_Lanterns 彩灯：2^m 开关子集暴力对拍 + n=m=50 边界
//   6) ShowDetails：课堂 4 个例子的 zero / rank / 张成空间检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
//   （本题递归只有暴力枚举，不深；仍按规范加 --stack 以防万一）
// ============================================================
#define NO_MAIN
#include "Code01_MaximumXor.cpp"
#include "Code02_KthXor.cpp"
#include "Code02_XOR.cpp"
#include "Code03_Elements.cpp"
#include "Code04_Lanterns.cpp"
#include "ShowDetails.cpp"

static std::mt19937_64 rng(20261211ULL);

static long long rndLL(long long lo, long long hi) {
    std::uniform_int_distribution<long long> d(lo, hi);
    return d(rng);
}

static int checks = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        std::cout << "FAIL: " << what << "\n";
        std::exit(1);
    }
}

// ---------------- 独立实现：行最简阶梯基（RREF） ----------------
// 返回的基按主元从低到高排列：b[0] 的主元最低，b[r-1] 的主元最高。
// 这个结构与课上「普通消元」的 basis[i]（主元为 i）不同，用来交叉验证。
static std::vector<long long> rrefBasis(std::vector<long long> v, int BIT) {
    int sz = (int) v.size();
    int rank = 0;
    for (int i = BIT; i >= 0 && rank < sz; i--) {
        int p = -1;
        for (int j = rank; j < sz; j++) {
            if ((v[j] >> i) & 1) {
                p = j;
                break;
            }
        }
        if (p < 0) continue;
        std::swap(v[rank], v[p]);
        for (int j = 0; j < sz; j++) {
            if (j != rank && ((v[j] >> i) & 1)) {
                v[j] ^= v[rank];
            }
        }
        rank++;
    }
    std::vector<long long> b(v.begin(), v.begin() + rank);
    std::reverse(b.begin(), b.end());
    return b;
}

static int rankOf(const std::vector<long long>& v, int BIT) {
    return (int) rrefBasis(v, BIT).size();
}

// 用 RREF 基求最大异或和
static long long maxXorRef(const std::vector<long long>& v, int BIT) {
    std::vector<long long> b = rrefBasis(v, BIT);
    long long ans = 0;
    for (long long x : b) {
        ans = std::max(ans, ans ^ x);
    }
    return ans;
}

// 用 RREF 基求第 k 小（非空子集去重，zero 表示能异或出 0）
static long long kthFromRref(const std::vector<long long>& b, bool zero, long long k) {
    int r = (int) b.size();
    if (zero) {
        if (k == 1) return 0;
        k--;
    }
    if (k >= (1LL << r)) return -1;
    long long ans = 0;
    for (int i = 0; i < r; i++) {
        if ((k >> i) & 1) ans ^= b[i];
    }
    return ans;
}

// 枚举所有非空子集的异或和，排序去重（n <= 20 用）
static std::vector<long long> bruteXors(const std::vector<long long>& v) {
    int n = (int) v.size();
    std::vector<long long> res;
    for (int mask = 1; mask < (1 << n); mask++) {
        long long x = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) x ^= v[i];
        }
        res.push_back(x);
    }
    std::sort(res.begin(), res.end());
    res.erase(std::unique(res.begin(), res.end()), res.end());
    return res;
}

// 判断 x 是否在 RREF 基 b 的张成空间里
static bool inSpan(long long x, const std::vector<long long>& b) {
    for (int i = (int) b.size() - 1; i >= 0; i--) {
        if ((x ^ b[i]) < x) x ^= b[i];
    }
    return x == 0;
}

// 按课上 query 的下标规则，从「主元从高到低」的基数组里取第 k 小
static long long kthFromDesc(const std::vector<long long>& desc, bool zero, long long k) {
    if (zero && k == 1) return 0;
    if (zero) k--;
    int r = (int) desc.size();
    if (k >= (1LL << r)) return -1;
    long long ans = 0;
    for (int i = r - 1, j = 0; i >= 0; i--, j++) {
        if ((k >> j) & 1) ans ^= desc[i];
    }
    return ans;
}

static long long pow2mod(int e, int mod) {
    long long r = 1 % mod;
    long long b = 2 % mod;
    while (e > 0) {
        if (e & 1) r = r * b % mod;
        b = b * b % mod;
        e >>= 1;
    }
    return r;
}

// ---------------- 1. Code01 最大异或和 ----------------
static void testMaximumXor() {
    using T = Code01_MaximumXor;
    for (int trial = 0; trial < 300; trial++) {
        int n = (int) rndLL(1, 12);
        std::vector<long long> v(n + 1);
        for (int i = 1; i <= n; i++) {
            if (trial % 3 == 0) {
                v[i] = rndLL(0, 15);                       // 小范围，制造大量重复/0
            } else if (trial % 3 == 1) {
                v[i] = rndLL(0, 1LL << 50);                // 满位宽
            } else {
                v[i] = (rndLL(0, 1) ? (1LL << 50) : 0);     // 只有最高位和 0
            }
        }
        std::fill(T::basis, T::basis + T::BIT + 1, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) T::arr[i] = v[i];
        long long got = T::compute();

        long long best = 0;
        for (int mask = 1; mask < (1 << n); mask++) {
            long long x = 0;
            for (int i = 1; i <= n; i++) {
                if ((mask >> (i - 1)) & 1) x ^= v[i];
            }
            best = std::max(best, x);
        }
        std::vector<long long> w(v.begin() + 1, v.end());
        check(got == best, "Code01 暴力对拍 trial=" + std::to_string(trial));
        check(got == maxXorRef(w, 50), "Code01 RREF 交叉 trial=" + std::to_string(trial));
    }

    // 最大边界：n = 50，arr[i] 取到 2^50
    for (int trial = 0; trial < 20; trial++) {
        std::vector<long long> w;
        for (int i = 0; i < 50; i++) w.push_back(rndLL(0, 1LL << 50));
        std::fill(T::basis, T::basis + T::BIT + 1, 0);
        T::n = 50;
        for (int i = 1; i <= 50; i++) T::arr[i] = w[i - 1];
        long long got = T::compute();
        check(got == maxXorRef(w, 50), "Code01 边界 RREF trial=" + std::to_string(trial));
        check(got <= (1LL << 51) - 1, "Code01 结果不超过 2^51");
    }
}

// ---------------- 2. Code02_KthXor 第 k 小 ----------------
static void testKthXor() {
    using T = Code02_KthXor;
    for (int trial = 0; trial < 300; trial++) {
        int n = (int) rndLL(1, 10);
        std::vector<long long> v(n);
        for (int i = 0; i < n; i++) {
            if (trial % 4 == 0) v[i] = rndLL(0, 7);
            else if (trial % 4 == 1) v[i] = rndLL(0, 3);
            else v[i] = rndLL(0, 1LL << 50);
        }
        std::fill(T::arr, T::arr + T::MAXN, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) T::arr[i] = v[i - 1];
        T::compute();

        std::vector<long long> xs = bruteXors(v);
        long long cnt = (long long) xs.size();
        int r = rankOf(v, 50);
        check(T::len == r, "KthXor rank trial=" + std::to_string(trial));
        check(T::zero == (r < n), "KthXor zero trial=" + std::to_string(trial));
        for (long long k = 1; k <= cnt + 2; k++) {
            long long expect = (k <= cnt) ? xs[k - 1] : -1;
            check(T::query(k) == expect,
                  "KthXor k=" + std::to_string(k) + " trial=" + std::to_string(trial));
        }
        check(T::query(1LL << 50) == -1, "KthXor 超大 k 返回 -1");
    }

    // 最大边界：n = 10^5
    for (int trial = 0; trial < 3; trial++) {
        int n = 100000;
        std::vector<long long> v(n);
        for (int i = 0; i < n; i++) v[i] = rndLL(0, 1LL << 50);
        std::fill(T::arr, T::arr + T::MAXN, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) T::arr[i] = v[i - 1];
        T::compute();
        std::vector<long long> b = rrefBasis(v, 50);
        bool zero = (int) b.size() < n;
        check(T::len == (int) b.size(), "KthXor 边界 rank");
        check(T::zero == zero, "KthXor 边界 zero");
        long long cand[7] = {1LL, 2LL, 3LL, (long long) (1LL << b.size()) - 1,
                             1LL << b.size(), (1LL << b.size()) + 1, 1LL << 50};
        for (long long k : cand) {
            if (k < 1) continue;
            check(T::query(k) == kthFromRref(b, zero, k),
                  "KthXor 边界 k=" + std::to_string(k));
        }
    }
}

// ---------------- 3. Code02_XOR（HDU 3949，BIT=60） ----------------
static void testXorHdu() {
    using T = Code02_XOR;
    for (int trial = 0; trial < 200; trial++) {
        int n = (int) rndLL(1, 10);
        std::vector<long long> v(n);
        for (int i = 0; i < n; i++) {
            if (trial % 4 == 0) v[i] = rndLL(0, 7);
            else v[i] = rndLL(0, 1000000000000000000LL);
        }
        std::fill(T::arr, T::arr + T::MAXN + 2, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) T::arr[i] = v[i - 1];
        T::arr[n + 1] = 0;
        T::compute();

        std::vector<long long> xs = bruteXors(v);
        long long cnt = (long long) xs.size();
        int r = rankOf(v, 60);
        check(T::len == r, "HDU rank trial=" + std::to_string(trial));
        check(T::zero == (r < n), "HDU zero trial=" + std::to_string(trial));
        for (long long k = 1; k <= cnt + 2; k++) {
            long long expect = (k <= cnt) ? xs[k - 1] : -1;
            check(T::query(k) == expect,
                  "HDU k=" + std::to_string(k) + " trial=" + std::to_string(trial));
        }
    }

    // 最大边界：n = 10^5，arr[i] <= 10^18
    for (int trial = 0; trial < 3; trial++) {
        int n = 100000;
        std::vector<long long> v(n);
        for (int i = 0; i < n; i++) v[i] = rndLL(0, 1000000000000000000LL);
        std::fill(T::arr, T::arr + T::MAXN + 2, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) T::arr[i] = v[i - 1];
        T::arr[n + 1] = 0;
        T::compute();
        std::vector<long long> b = rrefBasis(v, 60);
        bool zero = (int) b.size() < n;
        check(T::len == (int) b.size(), "HDU 边界 rank");
        check(T::zero == zero, "HDU 边界 zero");
        long long cand[6] = {1LL, 2LL, (long long) (1LL << b.size()) - 1,
                             1LL << b.size(), (1LL << b.size()) + 1,
                             1000000000000000000LL};
        for (long long k : cand) {
            if (k < 1) continue;
            check(T::query(k) == kthFromRref(b, zero, k),
                  "HDU 边界 k=" + std::to_string(k));
        }
    }
}

// ---------------- 4. Code03_Elements ----------------
static long long bruteElements(const std::vector<std::pair<long long, long long> >& items) {
    int n = (int) items.size();
    long long best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        std::vector<long long> st;
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                st.push_back(items[i].first);
                sum += items[i].second;
            }
        }
        if (rankOf(st, 60) == (int) st.size()) {
            best = std::max(best, sum);
        }
    }
    return best;
}

// 独立参考实现：按魔力降序做拟阵贪心，用「主元 + 约化」的 basis 判线性相关
static long long elementsRef(std::vector<std::pair<long long, long long> > items, bool ascTie) {
    std::sort(items.begin(), items.end(),
              [ascTie](const std::pair<long long, long long>& a,
                       const std::pair<long long, long long>& b) {
                  if (a.second != b.second) return a.second > b.second;
                  return ascTie ? a.first < b.first : a.first > b.first;
              });
    long long bs[64] = {0};
    long long ans = 0;
    for (size_t t = 0; t < items.size(); t++) {
        long long x = items[t].first;
        for (int i = 60; i >= 0; i--) {
            if (((x >> i) & 1) == 0) continue;
            if (bs[i] == 0) {
                bs[i] = x;
                ans += items[t].second;
                break;
            }
            x ^= bs[i];
        }
    }
    return ans;
}

static void testElements() {
    using T = Code03_Elements;
    for (int trial = 0; trial < 120; trial++) {
        int n = (int) rndLL(1, 10);
        std::vector<std::pair<long long, long long> > items;
        for (int i = 0; i < n; i++) {
            long long st = (trial % 3 == 0) ? rndLL(1, 15) : rndLL(1, 1000000000000000000LL);
            long long mg = rndLL(1, 8);   // 魔力范围小，专门制造并列
            items.push_back(std::make_pair(st, mg));
        }
        std::fill(T::basis, T::basis + T::BIT + 1, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) {
            T::arr[i][0] = items[i - 1].first;
            T::arr[i][1] = items[i - 1].second;
        }
        long long got = T::compute();
        check(got == bruteElements(items), "Elements 暴力 trial=" + std::to_string(trial));
        check(got == elementsRef(items, true), "Elements 参考(升序并列) trial=" + std::to_string(trial));
        check(got == elementsRef(items, false), "Elements 参考(降序并列) trial=" + std::to_string(trial));
    }

    // 最大边界：n = 1000，魔力 1..5（大量并列，专门压并列顺序）
    for (int trial = 0; trial < 5; trial++) {
        int n = 1000;
        std::vector<std::pair<long long, long long> > items;
        for (int i = 0; i < n; i++) {
            long long st = rndLL(1, 1000000000000000000LL);
            long long mg = rndLL(1, 5);
            items.push_back(std::make_pair(st, mg));
        }
        std::fill(T::basis, T::basis + T::BIT + 1, 0);
        T::n = n;
        for (int i = 1; i <= n; i++) {
            T::arr[i][0] = items[i - 1].first;
            T::arr[i][1] = items[i - 1].second;
        }
        long long got = T::compute();
        check(got == elementsRef(items, true), "Elements 边界(升序并列) trial=" + std::to_string(trial));
        check(got == elementsRef(items, false), "Elements 边界(降序并列) trial=" + std::to_string(trial));
    }
}

// ---------------- 5. Code04_Lanterns ----------------
static void testLanterns() {
    using T = Code04_Lanterns;
    for (int trial = 0; trial < 300; trial++) {
        int bulbs = (int) rndLL(1, 12);
        int m = (int) rndLL(1, 12);
        std::vector<long long> masks(m);
        for (int i = 0; i < m; i++) masks[i] = rndLL(0, (1LL << bulbs) - 1);

        // 暴力：所有开关子集（含空集）能到达的不同状态数
        std::vector<long long> reach;
        for (int sm = 0; sm < (1 << m); sm++) {
            long long st = 0;
            for (int i = 0; i < m; i++) {
                if ((sm >> i) & 1) st ^= masks[i];
            }
            reach.push_back(st);
        }
        std::sort(reach.begin(), reach.end());
        reach.erase(std::unique(reach.begin(), reach.end()), reach.end());

        std::fill(T::basis, T::basis + T::MAXN, 0);
        T::n = bulbs - 1;
        T::m = m;
        for (int i = 1; i <= m; i++) T::arr[i] = masks[i - 1];
        int size = T::compute();
        check((int) reach.size() == (1 << size), "Lanterns 暴力 trial=" + std::to_string(trial));
        check((long long) reach.size() % T::MOD == (1LL << size) % T::MOD,
              "Lanterns 取模 trial=" + std::to_string(trial));
        check(size == rankOf(masks, bulbs - 1), "Lanterns rank trial=" + std::to_string(trial));
    }

    // 最大边界：n = m = 50
    for (int trial = 0; trial < 5; trial++) {
        int bulbs = 50;
        int m = 50;
        std::vector<long long> masks(m);
        for (int i = 0; i < m; i++) masks[i] = rndLL(0, (1LL << 50) - 1);
        std::fill(T::basis, T::basis + T::MAXN, 0);
        T::n = bulbs - 1;
        T::m = m;
        for (int i = 1; i <= m; i++) T::arr[i] = masks[i - 1];
        int size = T::compute();
        check(size == rankOf(masks, 49), "Lanterns 边界 rank trial=" + std::to_string(trial));
        check(((1LL << size) % T::MOD) == pow2mod(size, T::MOD),
              "Lanterns 边界 2^size mod 2008 trial=" + std::to_string(trial));
    }
}

// ---------------- 6. ShowDetails ----------------
static void testShowDetails() {
    using S = ShowDetails;

    // 例1：12, 9, 14, 11
    std::fill(S::basis1, S::basis1 + S::BIT + 1, 0);
    S::arr[1] = 12;
    S::arr[2] = 9;
    S::arr[3] = 14;
    S::arr[4] = 11;
    S::n = 4;
    S::compute1();
    std::vector<long long> ex1;
    ex1.push_back(12);
    ex1.push_back(9);
    ex1.push_back(14);
    ex1.push_back(11);
    int r1 = 0;
    for (int i = 0; i <= S::BIT; i++) {
        if (S::basis1[i] != 0) r1++;
    }
    check(r1 == rankOf(ex1, 60), "ShowDetails 例1 rank");
    check(S::zero1 == (r1 < 4), "ShowDetails 例1 zero");
    // 普通消元的基张成原数组的空间
    std::vector<long long> b1;
    for (int i = S::BIT; i >= 0; i--) {
        if (S::basis1[i] != 0) b1.push_back(S::basis1[i]);
    }
    std::vector<long long> rb1 = rrefBasis(b1, 60);
    for (int i = 0; i < 4; i++) {
        check(inSpan(ex1[i], rb1), "ShowDetails 例1 原向量在基的张成里");
    }
    for (size_t i = 0; i < b1.size(); i++) {
        check(inSpan(b1[i], rrefBasis(ex1, 60)), "ShowDetails 例1 基向量在原张成里");
    }

    // 例2：2, 5, 11, 6
    std::fill(S::basis1, S::basis1 + S::BIT + 1, 0);
    S::arr[1] = 2;
    S::arr[2] = 5;
    S::arr[3] = 11;
    S::arr[4] = 6;
    S::n = 4;
    S::compute1();
    std::vector<long long> ex2;
    ex2.push_back(2);
    ex2.push_back(5);
    ex2.push_back(11);
    ex2.push_back(6);
    int r2 = 0;
    for (int i = 0; i <= S::BIT; i++) {
        if (S::basis1[i] != 0) r2++;
    }
    check(r2 == rankOf(ex2, 60), "ShowDetails 例2 rank");
    check(S::zero1 == (r2 < 4), "ShowDetails 例2 zero");

    // 例3：高斯消元 6, 37, 35, 33
    std::fill(S::basis2, S::basis2 + S::MAXN, 0);
    S::arr[1] = S::basis2[1] = 6;
    S::arr[2] = S::basis2[2] = 37;
    S::arr[3] = S::basis2[3] = 35;
    S::arr[4] = S::basis2[4] = 33;
    S::n = 4;
    S::compute2();
    std::vector<long long> ex3;
    ex3.push_back(6);
    ex3.push_back(37);
    ex3.push_back(35);
    ex3.push_back(33);
    check(S::len == rankOf(ex3, 60), "ShowDetails 例3 rank");
    check(S::zero2 == (S::len < 4), "ShowDetails 例3 zero");
    std::vector<long long> g3;
    for (int i = 1; i <= S::len; i++) g3.push_back(S::basis2[i]);
    check(rankOf(g3, 60) == S::len, "ShowDetails 例3 高斯基线性无关");
    std::vector<long long> rg3 = rrefBasis(g3, 60);
    for (size_t i = 0; i < ex3.size(); i++) {
        check(inSpan(ex3[i], rg3), "ShowDetails 例3 原向量在张成里");
    }
    for (size_t i = 0; i < g3.size(); i++) {
        check(inSpan(g3[i], rrefBasis(ex3, 60)), "ShowDetails 例3 高斯基在原张成里");
    }

    // 例4：7, 10, 4 —— 普通消元的基求第 k 小会错，高斯消元才对
    std::fill(S::basis1, S::basis1 + S::BIT + 1, 0);
    std::fill(S::basis2, S::basis2 + S::MAXN, 0);
    S::arr[1] = S::basis2[1] = 7;
    S::arr[2] = S::basis2[2] = 10;
    S::arr[3] = S::basis2[3] = 4;
    S::n = 3;
    S::compute1();
    std::vector<long long> ord;
    for (int i = S::BIT; i >= 0; i--) {
        if (S::basis1[i] != 0) ord.push_back(S::basis1[i]);
    }
    check(ord.size() == 3 && ord[0] == 10 && ord[1] == 7 && ord[2] == 3,
          "ShowDetails 例4 普通消元基为 10 7 3");

    S::compute2();
    std::vector<long long> gau;
    for (int i = 1; i <= S::len; i++) gau.push_back(S::basis2[i]);
    check(gau.size() == 3 && gau[0] == 9 && gau[1] == 4 && gau[2] == 3,
          "ShowDetails 例4 高斯消元基为 9 4 3");

    // 真实第 3、4 小非 0 异或和
    std::vector<long long> ex4;
    ex4.push_back(7);
    ex4.push_back(10);
    ex4.push_back(4);
    std::vector<long long> xs = bruteXors(ex4);   // 含 0（空集？不含，bruteXors 只枚举非空）
    std::vector<long long> nz;
    for (size_t i = 0; i < xs.size(); i++) {
        if (xs[i] != 0) nz.push_back(xs[i]);
    }
    check(nz.size() >= 4 && nz[2] == 7 && nz[3] == 9, "ShowDetails 例4 真实第3/4小为 7/9");
    // 普通消元的 10 7 3 按 query 规则：第 3 小算出 4（错）
    check(kthFromDesc(ord, false, 3) == 4, "ShowDetails 例4 普通消元第3小算成4(错误示范)");
    // 高斯消元的 9 4 3 按 query 规则：第 3 小 7、第 4 小 9（对）
    check(kthFromDesc(gau, false, 3) == 7, "ShowDetails 例4 高斯消元第3小为7");
    check(kthFromDesc(gau, false, 4) == 9, "ShowDetails 例4 高斯消元第4小为9");
}

int main() {
    testMaximumXor();
    testKthXor();
    testXorHdu();
    testElements();
    testLanterns();
    testShowDetails();
    std::cout << "all pass\n";
    std::cout << "checks = " << checks << "\n";
    return 0;
}