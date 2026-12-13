// ============================================================
// class063【必备】双向广搜  对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe  必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_WordLadder.cpp"
#include "Code02_SnacksWaysBuyTickets.cpp"
#include "Code03_ClosestSubsequenceSum.cpp"
#include "Code04_PartitionMinimizeDifference.cpp"

#include <random>

static std::mt19937 rng(20261211u);

static int randInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}



// ============================================================
// Code01 独立实现：单向 BFS（最朴素的版本，用来对拍双向广搜）
// ============================================================
static int bruteLadder(const std::string& begin, const std::string& end,
                       const std::vector<std::string>& words) {
    std::unordered_set<std::string> dict(words.begin(), words.end());
    if (!dict.count(end)) {
        return 0;
    }
    std::unordered_map<std::string, int> dist;
    std::queue<std::string> q;
    dist[begin] = 1;
    q.push(begin);
    while (!q.empty()) {
        std::string w = q.front();
        q.pop();
        int d = dist[w];
        if (w == end) {
            return d;
        }
        for (size_t j = 0; j < w.size(); j++) {
            char old = w[j];
            for (char c = 'a'; c <= 'z'; c++) {
                if (c == old) {
                    continue;
                }
                w[j] = c;
                if (!dist.count(w) && dict.count(w)) {
                    dist[w] = d + 1;
                    q.push(w);
                }
            }
            w[j] = old;
        }
    }
    return 0;
}

static std::string randWord(int len, int alpha) {
    std::string s(len, 'a');
    for (int i = 0; i < len; i++) {
        s[i] = (char)('a' + randInt(0, alpha - 1));
    }
    return s;
}

static void testCode01() {
    // 1) LeetCode 官方样例
    {
        std::vector<std::string> w1 = {"hot", "dot", "dog", "lot", "log", "cog"};
        int a = Code01_WordLadder::ladderLength("hit", "cog", w1);
        int b = bruteLadder("hit", "cog", w1);
        if (a != 5 || b != 5) {
            std::cout << "Code01 case1 fail: " << a << " " << b << "\n";
            std::exit(1);
        }
        std::vector<std::string> w2 = {"hot", "dot", "dog", "lot", "log"};
        a = Code01_WordLadder::ladderLength("hit", "cog", w2);
        b = bruteLadder("hit", "cog", w2);
        if (a != 0 || b != 0) {
            std::cout << "Code01 case2 fail: " << a << " " << b << "\n";
            std::exit(1);
        }
        std::vector<std::string> w3 = {"a", "b", "c"};
        a = Code01_WordLadder::ladderLength("a", "c", w3);
        b = bruteLadder("a", "c", w3);
        if (a != 2 || b != 2) {
            std::cout << "Code01 case3 fail: " << a << " " << b << "\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍：短单词 + 小字母表，制造大量「只差一个字母」的边
    for (int t = 0; t < 300; t++) {
        int len = randInt(3, 4);
        int alpha = randInt(2, 3);
        // 先把整个字母表下所有可能的单词列出来，再随机抽 k 个，避免抽不满死循环
        int total = 1;
        for (int i = 0; i < len; i++) {
            total *= alpha;
        }
        std::vector<std::string> all;
        all.reserve(total);
        for (int code = 0; code < total; code++) {
            std::string s(len, 'a');
            int x = code;
            for (int i = 0; i < len; i++) {
                s[i] = (char)('a' + x % alpha);
                x /= alpha;
            }
            all.push_back(s);
        }
        std::shuffle(all.begin(), all.end(), rng);
        int k = randInt(1, std::min(25, total));
        std::vector<std::string> words(all.begin(), all.begin() + k);
        std::string begin = randWord(len, alpha);
        std::string end = words[randInt(0, k - 1)];
        if (begin == end) {
            continue;
        }
        int a = Code01_WordLadder::ladderLength(begin, end, words);
        int b = bruteLadder(begin, end, words);
        if (a != b) {
            std::cout << "Code01 random fail: begin=" << begin << " end=" << end
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：单词表里没有 end -> 0；begin 直接能变的两个字符
    {
        std::vector<std::string> w = {"abcd", "abce", "abcf", "zzzz"};
        if (Code01_WordLadder::ladderLength("aaaa", "zzzz", w) != 0) {
            std::cout << "Code01 boundary1 fail\n";
            std::exit(1);
        }
        if (Code01_WordLadder::ladderLength("aaaa", "abce", w) != 0) {
            std::cout << "Code01 boundary2 fail\n";
            std::exit(1);
        }
    }
}

// ============================================================
// Code02 独立实现：枚举 2^n 个子集（小 n 用）
// ============================================================
static long long bruteSnacks(const std::vector<long long>& v, long long w) {
    int n = (int)v.size();
    long long cnt = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long s = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                s += v[i];
            }
        }
        if (s <= w) {
            cnt++;
        }
    }
    return cnt;
}

static long long runSnacks(const std::vector<long long>& v, long long w) {
    int n = (int)v.size();
    Code02_SnacksWaysBuyTickets::n = n;
    Code02_SnacksWaysBuyTickets::w = w;
    for (int i = 0; i < n; i++) {
        Code02_SnacksWaysBuyTickets::arr[i] = v[i];
    }
    return Code02_SnacksWaysBuyTickets::compute();
}

static void testCode02() {
    // 1) 小数据随机对拍（含大量 0 体积和重复体积）
    for (int t = 0; t < 200; t++) {
        int n = randInt(1, 14);
        std::vector<long long> v(n);
        for (int i = 0; i < n; i++) {
            v[i] = randInt(0, 30);
        }
        long long w = randInt(0, 120);
        long long a = runSnacks(v, w);
        long long b = bruteSnacks(v, w);
        if (a != b) {
            std::cout << "Code02 random fail: n=" << n << " w=" << w
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
    // 2) 边界：n=40 全 0，容量拉满 -> 2^40 种
    {
        std::vector<long long> v(40, 0);
        long long a = runSnacks(v, 2000000000LL);
        if (a != (1LL << 40)) {
            std::cout << "Code02 boundary all-zero fail: " << a << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：n=40 全 1，容量拉满 -> 2^40 种（同上，验证两条 2^20 的表刚好装满）
    {
        std::vector<long long> v(40, 1);
        long long a = runSnacks(v, 2000000000LL);
        if (a != (1LL << 40)) {
            std::cout << "Code02 boundary all-one fail: " << a << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：n=40，每袋 10^9，容量 2*10^9 -> 只能装 0 个或 1 个或 2 个
    {
        std::vector<long long> v(40, 1000000000LL);
        long long a = runSnacks(v, 2000000000LL);
        long long want = 1 + 40 + 40LL * 39 / 2;  // 1 + C(40,1) + C(40,2) = 821
        if (a != want) {
            std::cout << "Code02 boundary 1e9x40 fail: " << a << " want " << want << "\n";
            std::exit(1);
        }
        long long b = runSnacks(v, 1000000000LL);
        if (b != 41) {
            std::cout << "Code02 boundary 1e9x40 (w=1e9) fail: " << b << "\n";
            std::exit(1);
        }
        long long c = runSnacks(v, 0);
        if (c != 1) {
            std::cout << "Code02 boundary w=0 fail: " << c << "\n";
            std::exit(1);
        }
    }
}

// ============================================================
// Code03 独立实现 A：枚举 2^n（小 n）
// ============================================================
static int bruteClosest(const std::vector<int>& nums, int goal) {
    int n = (int)nums.size();
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << n); mask++) {
        long long s = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                s += nums[i];
            }
        }
        best = std::min(best, (long long)llabs(s - goal));
    }
    return (int)best;
}

// ============================================================
// Code03 独立实现 B：左右各朴素展开 + 二分（大 n 用，不带「压缩相同数字」的剪枝）
// ============================================================
static int closestHalf(const std::vector<int>& nums, int goal) {
    int n = (int)nums.size();
    int h = n >> 1;
    std::vector<long long> L, R;
    L.reserve((size_t)1 << h);
    R.reserve((size_t)1 << (n - h));
    for (int mask = 0; mask < (1 << h); mask++) {
        long long s = 0;
        for (int i = 0; i < h; i++) {
            if ((mask >> i) & 1) {
                s += nums[i];
            }
        }
        L.push_back(s);
    }
    for (int mask = 0; mask < (1 << (n - h)); mask++) {
        long long s = 0;
        for (int i = 0; i < n - h; i++) {
            if ((mask >> i) & 1) {
                s += nums[h + i];
            }
        }
        R.push_back(s);
    }
    std::sort(R.begin(), R.end());
    long long best = LLONG_MAX;
    for (long long l : L) {
        long long need = (long long)goal - l;
        auto it = std::lower_bound(R.begin(), R.end(), need);
        if (it != R.end()) {
            best = std::min(best, (long long)llabs(l + *it - goal));
        }
        if (it != R.begin()) {
            --it;
            best = std::min(best, (long long)llabs(l + *it - goal));
        }
    }
    return (int)best;
}

static void testCode03() {
    // 1) LeetCode 官方样例
    {
        int a = Code03_ClosestSubsequenceSum::minAbsDifference({5, -7, 3, 5}, 6);
        if (a != 0) {
            std::cout << "Code03 case1 fail: " << a << "\n";
            std::exit(1);
        }
        int b = Code03_ClosestSubsequenceSum::minAbsDifference({7, -9, 15, -2}, -5);
        if (b != 1) {
            std::cout << "Code03 case2 fail: " << b << "\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍：取值域给得很小，故意制造大量重复数字，压 collect 的「相同数字压缩」分支
    for (int t = 0; t < 200; t++) {
        int n = randInt(1, 13);
        std::vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            nums[i] = randInt(-8, 8);
        }
        int goal = randInt(-25, 25);
        int a = Code03_ClosestSubsequenceSum::minAbsDifference(nums, goal);
        int b = bruteClosest(nums, goal);
        if (a != b) {
            std::cout << "Code03 random fail: n=" << n << " goal=" << goal
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
    // 3) 随机 + 大值域（不重复的数字，走满 2^(n/2) 展开）
    for (int t = 0; t < 100; t++) {
        int n = randInt(1, 14);
        std::vector<int> nums(n);
        for (int i = 0; i < n; i++) {
            nums[i] = randInt(-10000000, 10000000);
        }
        int goal = randInt(-100000000, 100000000);
        int a = Code03_ClosestSubsequenceSum::minAbsDifference(nums, goal);
        int b = bruteClosest(nums, goal);
        if (a != b) {
            std::cout << "Code03 random big fail: n=" << n << " goal=" << goal
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：n=40，20 个 -10^7 + 20 个 +10^7，goal=0 -> 答案 0
    {
        std::vector<int> nums;
        for (int i = 0; i < 20; i++) {
            nums.push_back(-10000000);
            nums.push_back(10000000);
        }
        int a = Code03_ClosestSubsequenceSum::minAbsDifference(nums, 0);
        if (a != 0) {
            std::cout << "Code03 boundary symmetric fail: " << a << "\n";
            std::exit(1);
        }
    }
    // 5) 边界：n=40 全正数 10^7，goal=10^9（大于总和的一半，走 max<goal 早退）
    {
        std::vector<int> nums(40, 10000000);
        int a = Code03_ClosestSubsequenceSum::minAbsDifference(nums, 1000000000);
        if (a != 1000000000 - 400000000) {
            std::cout << "Code03 boundary early1 fail: " << a << "\n";
            std::exit(1);
        }
        // min > goal（0 > -10^9），早退返回 abs(0 - (-10^9)) = 10^9
        int b = Code03_ClosestSubsequenceSum::minAbsDifference(nums, -1000000000);
        if (b != 1000000000) {
            std::cout << "Code03 boundary early2 fail: " << b << "\n";
            std::exit(1);
        }
    }
    // 6) 边界：n=40 互不相同的随机数，用独立实现 B（朴素折半 + 二分）交叉验证
    for (int t = 0; t < 5; t++) {
        std::vector<int> nums;
        std::set<int> used;
        while ((int)nums.size() < 40) {
            int x = randInt(-10000000, 10000000);
            if (used.insert(x).second) {
                nums.push_back(x);
            }
        }
        int goal = randInt(-1000000000, 1000000000);
        int a = Code03_ClosestSubsequenceSum::minAbsDifference(nums, goal);
        int b = closestHalf(nums, goal);
        if (a != b) {
            std::cout << "Code03 n=40 cross fail: goal=" << goal
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
}

// ============================================================
// Code04 独立实现 A：枚举所有「选 m/2 个数」的子集（小 m）
// ============================================================
static int brutePartition(const std::vector<int>& nums) {
    int m = (int)nums.size();
    int n = m >> 1;
    long long total = 0;
    for (int x : nums) {
        total += x;
    }
    long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount((unsigned)mask) != n) {
            continue;
        }
        long long s = 0;
        for (int i = 0; i < m; i++) {
            if ((mask >> i) & 1) {
                s += nums[i];
            }
        }
        best = std::min(best, (long long)llabs(total - 2LL * s));
    }
    return (int)best;
}

// ============================================================
// Code04 独立实现 B：bitset DP（dp[k][s] = 选 k 个数能否凑出和 s），m=30 用
// ============================================================
static int partitionByDP(const std::vector<int>& nums) {
    int m = (int)nums.size();
    int n = m >> 1;
    int total = 0;
    for (int x : nums) {
        total += x;
    }
    // 全部平移成正数：和的范围是 [0, sum(max(0,..))] 到 sum(...)，这里直接用偏置
    int base = 0;
    for (int x : nums) {
        if (x < 0) {
            base += -x;
        }
    }
    int width = base + total + base;  // 足够容纳任何子集和
    std::vector<std::vector<char>> dp(n + 1, std::vector<char>(width + 1, 0));
    dp[0][base] = 1;
    for (int x : nums) {
        for (int k = n - 1; k >= 0; k--) {
            for (int s = 0; s <= width; s++) {
                if (!dp[k][s]) {
                    continue;
                }
                int ns = s + x;
                if (ns >= 0 && ns <= width) {
                    dp[k + 1][ns] = 1;
                }
            }
        }
    }
    long long best = LLONG_MAX;
    for (int s = 0; s <= width; s++) {
        if (!dp[n][s]) {
            continue;
        }
        long long real = (long long)s - base;
        best = std::min(best, (long long)llabs((long long)total - 2LL * real));
    }
    return (int)best;
}

// ============================================================
// Code04 独立实现 C：折半枚举 + 二分整合（与 Code04 的「双指针单调扫」不同的整合逻辑）
// 值域大、DP 开不下时用它交叉验证。
// ============================================================
static int partitionHalfBS(const std::vector<int>& nums) {
    int m = (int)nums.size();
    int n = m >> 1;
    long long total = 0;
    for (int x : nums) {
        total += x;
    }
    std::vector<std::vector<long long>> L(n + 1), R(n + 1);
    for (int mask = 0; mask < (1 << n); mask++) {
        long long s = 0;
        for (int i = 0; i < n; i++) {
            if ((mask >> i) & 1) {
                s += nums[i];
            }
        }
        L[__builtin_popcount((unsigned)mask)].push_back(s);
    }
    for (int mask = 0; mask < (1 << (m - n)); mask++) {
        long long s = 0;
        for (int i = 0; i < m - n; i++) {
            if ((mask >> i) & 1) {
                s += nums[n + i];
            }
        }
        R[__builtin_popcount((unsigned)mask)].push_back(s);
    }
    for (int k = 0; k <= n; k++) {
        std::sort(R[k].begin(), R[k].end());
    }
    long long best = LLONG_MAX;
    for (int k = 0; k <= n; k++) {
        int need = n - k;
        const std::vector<long long>& rv = R[need];
        if (rv.empty()) {
            continue;
        }
        for (long long l : L[k]) {
            // 找最后一个满足 2*(l+r) <= total 的位置，再拿它和它的下一个比较
            int lo = 0, hi = (int)rv.size();
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (2LL * (l + rv[mid]) <= total) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            for (int cand = lo - 1; cand <= lo; cand++) {
                if (cand >= 0 && cand < (int)rv.size()) {
                    best = std::min(best, (long long)llabs(total - 2LL * (l + rv[cand])));
                }
            }
        }
    }
    return (int)best;
}

static void testCode04() {
    // 1) LeetCode 官方样例
    {
        int a = Code04_PartitionMinimizeDifference::minimumDifference({3, 9, 7, 3});
        if (a != 2) {
            std::cout << "Code04 case1 fail: " << a << "\n";
            std::exit(1);
        }
        int b = Code04_PartitionMinimizeDifference::minimumDifference({-36, 36});
        if (b != 72) {
            std::cout << "Code04 case2 fail: " << b << "\n";
            std::exit(1);
        }
        int c = Code04_PartitionMinimizeDifference::minimumDifference({2, -1, 0, 4, -2, -9});
        if (c != 0) {
            std::cout << "Code04 case3 fail: " << c << "\n";
            std::exit(1);
        }
    }
    // 2) 小数据随机对拍
    for (int t = 0; t < 300; t++) {
        int n = randInt(1, 6);
        std::vector<int> nums(2 * n);
        for (int i = 0; i < 2 * n; i++) {
            nums[i] = randInt(-20, 20);
        }
        int a = Code04_PartitionMinimizeDifference::minimumDifference(nums);
        int b = brutePartition(nums);
        if (a != b) {
            std::cout << "Code04 random fail: m=" << 2 * n
                      << " got=" << a << " want=" << b << "\n";
            std::exit(1);
        }
    }
    // 3) 边界：m=30（1..30），和 465 是奇数，最优差 1；用 DP 独立验证
    {
        std::vector<int> nums;
        for (int i = 1; i <= 30; i++) {
            nums.push_back(i);
        }
        int a = Code04_PartitionMinimizeDifference::minimumDifference(nums);
        int b = partitionByDP(nums);
        if (a != b || a != 1) {
            std::cout << "Code04 boundary 1..30 fail: " << a << " dp=" << b << "\n";
            std::exit(1);
        }
    }
    // 3.1) m=30 随机小值域：和不大，DP 能扛，独立验证「个数限制」这层逻辑
    for (int t = 0; t < 5; t++) {
        std::vector<int> nums(30);
        for (int i = 0; i < 30; i++) {
            nums[i] = randInt(-1000, 1000);
        }
        int a = Code04_PartitionMinimizeDifference::minimumDifference(nums);
        int b = partitionByDP(nums);
        if (a != b) {
            std::cout << "Code04 m=30 small-range fail: " << a << " dp=" << b << "\n";
            std::exit(1);
        }
    }
    // 4) 边界：m=30 全 10^7 -> 任意 15/15 分配差都是 0
    {
        std::vector<int> nums(30, 10000000);
        int a = Code04_PartitionMinimizeDifference::minimumDifference(nums);
        if (a != 0) {
            std::cout << "Code04 boundary 1e7x30 fail: " << a << "\n";
            std::exit(1);
        }
    }
    // 5) 边界：m=30 等差数列（-14..15 各乘 10^6），值域太大 DP 开不下，用「折半+二分」交叉验证
    {
        std::vector<int> nums;
        for (int i = -14; i <= 15; i++) {
            nums.push_back(i * 1000000);
        }
        int a = Code04_PartitionMinimizeDifference::minimumDifference(nums);
        int b = partitionHalfBS(nums);
        if (a != b) {
            std::cout << "Code04 boundary ap fail: " << a << " halfBS=" << b << "\n";
            std::exit(1);
        }
    }
    // 6) 边界：m=30 随机大值域，压满 2^15 表，交叉验证
    for (int t = 0; t < 5; t++) {
        std::vector<int> nums(30);
        for (int i = 0; i < 30; i++) {
            nums[i] = randInt(-10000000, 10000000);
        }
        int a = Code04_PartitionMinimizeDifference::minimumDifference(nums);
        int b = partitionHalfBS(nums);
        if (a != b) {
            std::cout << "Code04 m=30 cross fail: got=" << a << " halfBS=" << b << "\n";
            std::exit(1);
        }
    }
}

int main() {
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    std::cout << "all pass\n";
    return 0;
}