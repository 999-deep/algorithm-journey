// ============================================================
// 第 043 集【必备】根据数据量猜解法的技巧-天字第一号重要技巧  ·  tests.cpp
// 对拍 + 边界检查：
//   一、Code01（打怪）：独立暴力「枚举 n! 种释放顺序，取最早打死的刀数」
//       与 f() 对拍 n = 1..9；n = 10 用两份 10! 暴力对比；
//       另加最大数据 m = 10^6、技能伤害 10^6 的边界与无解（-1）情况。
//   二、Code02 系列（超级回文数）：
//       1. Code02.collect() 重新生成的表 与 手写 record 表逐项相等；
//       2. record 表逐项自检（是回文数、是回文根的平方、严格递增）；
//       3. 小范围 x <= 10^7 独立暴力枚举当标准答案，四份实现全方位对拍；
//       4. 每个 record 元素 v 作为区间端点（按步长抽样）：[v,v] 必须 1 个，
//          [1,v] 必须 index+1 个，[v, 9.22*10^18] 必须 size-index 个
//          （考 limit = sqrt(r) 的取整边界）；
//       5. 随机大区间 [1, 10^18] 四份实现互相对拍；[1, 10^18] 全区间答案由表独立数出。
//   三、Code03（回文数）：-10^5..10^5 全量与字符串版对拍，外加 int 边界。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_KillMonsterEverySkillUseOnce.cpp"
#include "Code02_SuperPalindromes.cpp"
#include "Code02_SuperPalindromesCPP1.cpp"
#include "Code02_SuperPalindromesCPP2.cpp"
#include "Code03_IsPalindrome.cpp"

static int fails = 0;

static void expectEq(const string& what, long long got, long long want) {
    if (got != want) {
        cout << "FAIL " << what << " : got " << got << " want " << want << "\n";
        fails++;
    }
}

// ============================================================
// 一、Code01：打怪，最少技能数
// ============================================================

// 独立暴力：枚举技能的 n! 种释放顺序，模拟每一刀，取最早打死的刀数
static int bruteKill(int n, const vector<int>& x, const vector<int>& y, int m) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    int best = INT_MAX;
    do {
        int r = m;
        for (int k = 0; k < n; k++) {
            int s = p[k];
            r -= (r > y[s] ? x[s] : x[s] * 2);
            if (r <= 0) {
                best = min(best, k + 1);
                break;
            }
        }
    } while (next_permutation(p.begin(), p.end()));
    return best;
}

static int runKill(const vector<int>& x, const vector<int>& y, int m) {
    int n = (int) x.size();
    for (int i = 0; i < n; i++) {
        Code01_KillMonsterEverySkillUseOnce::kill[i] = x[i];
        Code01_KillMonsterEverySkillUseOnce::blood[i] = y[i];
    }
    return Code01_KillMonsterEverySkillUseOnce::f(n, 0, m);
}

static void testKill() {
    mt19937 rng(20261211);

    // 1. 小数据对拍 n = 1..7
    for (int iter = 0; iter < 300; iter++) {
        int n = 1 + (int) (rng() % 7);
        int m = 1 + (int) (rng() % 40);
        vector<int> x(n), y(n);
        for (int i = 0; i < n; i++) {
            x[i] = 1 + (int) (rng() % 6);
            y[i] = 1 + (int) (rng() % 12);
        }
        int got = runKill(x, y, m);
        int want = bruteKill(n, x, y, m);
        if (got != want) {
            cout << "FAIL kill small n=" << n << " m=" << m << " got " << got
                 << " want " << want << "\n";
            fails++;
        }
    }
    cout << "kill : n=1..7 random 300 cases ok\n";

    // 2. n = 8..9 对拍（9! = 362880，能跑）
    for (int iter = 0; iter < 20; iter++) {
        int n = 8 + (int) (rng() % 2);
        int m = 1 + (int) (rng() % 200);
        vector<int> x(n), y(n);
        for (int i = 0; i < n; i++) {
            x[i] = 1 + (int) (rng() % 10);
            y[i] = 1 + (int) (rng() % 30);
        }
        int got = runKill(x, y, m);
        int want = bruteKill(n, x, y, m);
        if (got != want) {
            cout << "FAIL kill n=" << n << " m=" << m << " got " << got
                 << " want " << want << "\n";
            fails++;
        }
    }
    cout << "kill : n=8..9 random 20 cases ok\n";

    // 3. n = 10 满数据对拍（10! = 3628800）
    {
        int n = 10, m = 1000000;
        vector<int> x(n, 100000), y(n, 1000000);
        expectEq("kill n=10 all 1e5 vs brute", runKill(x, y, m), bruteKill(n, x, y, m));
    }
    {
        mt19937 r2(777);
        int n = 10, m = 1 + (int) (r2() % 100);
        vector<int> x(n), y(n);
        for (int i = 0; i < n; i++) {
            x[i] = 1 + (int) (r2() % 12);
            y[i] = 1 + (int) (r2() % 40);
        }
        expectEq("kill n=10 random vs brute", runKill(x, y, m), bruteKill(n, x, y, m));
    }
    cout << "kill : n=10 10! brute ok\n";

    // 4. 最大数据边界 + 无解
    {
        int n = 10, m = 1000000;
        // 一个技能就够：1e6 血 <= 1e6 触发线，双倍 2e6
        vector<int> x(n, 1000000), y(n, 1000000);
        expectEq("kill max hp, one shot", runKill(x, y, m), 1);
        // 全部 1 点伤害：最多 10 刀，每刀 1（最后一刀 2 也才 11 点），无解
        // 注意 f() 无解时返回 INT_MAX，main 才把它打印成 -1
        vector<int> x2(n, 1), y2(n, 1);
        expectEq("kill impossible -> INT_MAX", runKill(x2, y2, m), INT_MAX);
        // 1 血：第一刀必双倍
        expectEq("kill m=1", runKill(x2, y2, 1), 1);
        // 10 血 + 10 个 1 伤害技能：前 9 刀各 1 点，第 10 刀时剩 1 血 -> 双倍
        expectEq("kill m=10 uses all", runKill(x2, y2, 10), 10);
        // 11 血就杀不掉了
        expectEq("kill m=11 impossible", runKill(x2, y2, 11), INT_MAX);
        // 1e6 血、1e6 伤害但触发线是 1：第一刀不双倍，也是 1 刀
        vector<int> x3(n, 1000000), y3(n, 1);
        expectEq("kill max dmg no double", runKill(x3, y3, 1000000), 1);
    }
    cout << "kill : max boundary / -1 ok\n";
}

// ============================================================
// 二、Code02 系列：超级回文数
// ============================================================

// 独立回文判断（字符串版，和 offset 版不共享思路）
static bool isPalNum(long long x) {
    if (x < 0) {
        return false;
    }
    string s = to_string(x);
    for (int i = 0, j = (int) s.size() - 1; i < j; i++, j--) {
        if (s[i] != s[j]) {
            return false;
        }
    }
    return true;
}

static long long isqrtLL(long long x) {
    if (x < 0) {
        return -1;
    }
    long long r = (long long) sqrt((long double) x);
    while (r > 0 && (__int128) r * r > x) {
        r--;
    }
    while ((__int128) (r + 1) * (r + 1) <= x) {
        r++;
    }
    return r;
}

static const long long SMALL_LIM = 10000000LL;   // 暴力枚举上界 10^7
static vector<long long> bruteSuper;

static void buildBrute() {
    for (long long x = 1; x <= SMALL_LIM; x++) {
        if (!isPalNum(x)) {
            continue;
        }
        long long r = isqrtLL(x);
        if (r * r == x && isPalNum(r)) {
            bruteSuper.push_back(x);
        }
    }
}

static int bruteCount(long long l, long long r) {
    int c = 0;
    for (long long v : bruteSuper) {
        if (v >= l && v <= r) {
            c++;
        }
    }
    return c;
}

static int countV1(long long l, long long r) {
    return Code02_SuperPalindromes::superpalindromesInRange1(to_string(l), to_string(r));
}
static int countV2(long long l, long long r) {
    return Code02_SuperPalindromes::superpalindromesInRange2(to_string(l), to_string(r));
}
static int countV3(long long l, long long r) {
    return Code02_SuperPalindromesCPP1::superpalindromesInRange(to_string(l), to_string(r));
}
static int countV4(long long l, long long r) {
    return Code02_SuperPalindromesCPP2::superpalindromesInRange(to_string(l), to_string(r));
}

static void testSuperPalindromes() {
    int cap = Code02_SuperPalindromes::recordSize();
    cout << "super : record size = " << cap << "\n";

    // 1. collect() 重新生成的表必须和手写表逐项相等
    vector<long long> gen = Code02_SuperPalindromes::collect();
    expectEq("collect size == record size", (long long) gen.size(), cap);
    int m = min((int) gen.size(), cap);
    for (int i = 0; i < m; i++) {
        if (gen[i] != Code02_SuperPalindromes::record[i]) {
            cout << "FAIL collect[" << i << "] = " << gen[i] << " but record = "
                 << Code02_SuperPalindromes::record[i] << "\n";
            fails++;
            break;
        }
    }
    cout << "super : collect() reproduces record table ok\n";

    // 2. record 表自检 + 和 CPP2 的表对齐
    expectEq("CPP2 record size", (long long) Code02_SuperPalindromesCPP2::recordSize(),
             Code02_SuperPalindromes::recordSize());
    for (int i = 0; i < cap; i++) {
        long long v = Code02_SuperPalindromes::record[i];
        if (!isPalNum(v)) {
            cout << "FAIL record[" << i << "]=" << v << " not palindrome\n";
            fails++;
        }
        long long root = isqrtLL(v);
        if (root * root != v || !isPalNum(root)) {
            cout << "FAIL record[" << i << "]=" << v << " not palindromic square\n";
            fails++;
        }
        if (i > 0 && v <= Code02_SuperPalindromes::record[i - 1]) {
            cout << "FAIL record not increasing at " << i << "\n";
            fails++;
        }
        if (Code02_SuperPalindromesCPP2::recordAt(i) != v) {
            cout << "FAIL CPP2 record[" << i << "] mismatch\n";
            fails++;
            break;
        }
    }
    cout << "super : record table self-check ok\n";

    // 3. 小范围暴力对拍：x <= 10^7
    buildBrute();
    mt19937 rng(4321);
    for (int iter = 0; iter < 300; iter++) {
        long long l = 1 + (long long) (rng() % (unsigned) SMALL_LIM);
        long long r = l + (long long) (rng() % (unsigned) (SMALL_LIM - l + 1));
        int want = bruteCount(l, r);
        expectEq("v1 brute [" + to_string(l) + "," + to_string(r) + "]", countV1(l, r), want);
        expectEq("v2 brute [" + to_string(l) + "," + to_string(r) + "]", countV2(l, r), want);
        expectEq("v3 brute [" + to_string(l) + "," + to_string(r) + "]", countV3(l, r), want);
        expectEq("v4 brute [" + to_string(l) + "," + to_string(r) + "]", countV4(l, r), want);
    }
    cout << "super : small range (<=1e7) brute 300 cases ok\n";

    // 4. 每个 record 元素当区间端点，专打 limit = sqrt(r) 的取整边界
    //    （生成器版本每次要枚举到 sqrt(r) ~ 10^5 个种子，全量跑太慢，这里按步长抽样）
    for (int i = 0; i < cap; i += 3) {
        long long v = Code02_SuperPalindromes::record[i];
        expectEq("v1 [" + to_string(v) + "," + to_string(v) + "]", countV1(v, v), 1);
        expectEq("v3 [" + to_string(v) + "," + to_string(v) + "]", countV3(v, v), 1);
        expectEq("v4 [" + to_string(v) + "," + to_string(v) + "]", countV4(v, v), 1);
        expectEq("v1 [1," + to_string(v) + "]", countV1(1, v), i + 1);
        expectEq("v3 [1," + to_string(v) + "]", countV3(1, v), i + 1);
        expectEq("v2 [1," + to_string(v) + "]", countV2(1, v), i + 1);
        expectEq("v4 [1," + to_string(v) + "]", countV4(1, v), i + 1);
        if (i % 9 == 0) {
            expectEq("v1 [" + to_string(v) + ",MAX]", countV1(v, LLONG_MAX), cap - i);
            expectEq("v3 [" + to_string(v) + ",MAX]", countV3(v, LLONG_MAX), cap - i);
            expectEq("v4 [" + to_string(v) + ",MAX]", countV4(v, LLONG_MAX), cap - i);
        }
    }
    // 最后几个大值单独再钉一遍（[1,1e18] 附近最容易被 sqrt 取整坑到）
    for (int i = max(0, cap - 3); i < cap; i++) {
        long long v = Code02_SuperPalindromes::record[i];
        expectEq("tail v1 [1," + to_string(v) + "]", countV1(1, v), i + 1);
        expectEq("tail v3 [1," + to_string(v) + "]", countV3(1, v), i + 1);
    }
    cout << "super : record values as endpoints ok\n";

    // 5. 随机大区间四份实现互拍；[1,1e18] 全区间与表对齐
    uniform_int_distribution<long long> big(1, 1000000000000000000LL);
    mt19937_64 rng64(999);
    for (int iter = 0; iter < 60; iter++) {
        long long a = big(rng64), b = big(rng64);
        long long l = min(a, b), r = max(a, b);
        int v1 = countV1(l, r);
        expectEq("v2 vs v1 big [" + to_string(l) + "," + to_string(r) + "]", countV2(l, r), v1);
        expectEq("v3 vs v1 big [" + to_string(l) + "," + to_string(r) + "]", countV3(l, r), v1);
        expectEq("v4 vs v1 big [" + to_string(l) + "," + to_string(r) + "]", countV4(l, r), v1);
        // bruteSuper 覆盖不到大区间，用表本身独立数一遍（表已在上面的自检里验过）
        int cnt = 0;
        for (int i = 0; i < cap; i++) {
            if (Code02_SuperPalindromes::record[i] >= l && Code02_SuperPalindromes::record[i] <= r) {
                cnt++;
            }
        }
        expectEq("v1 vs table big [" + to_string(l) + "," + to_string(r) + "]", v1, cnt);
    }
    {
        long long l = 1, r = 1000000000000000000LL;
        int want = 0;
        for (int i = 0; i < cap; i++) {
            if (Code02_SuperPalindromes::record[i] <= r) {
                want++;
            }
        }
        expectEq("v1 [1,1e18]", countV1(l, r), want);
        expectEq("v2 [1,1e18]", countV2(l, r), want);
        expectEq("v3 [1,1e18]", countV3(l, r), want);
        expectEq("v4 [1,1e18]", countV4(l, r), want);
        cout << "super : [1,1e18] answer = " << want << "\n";
    }
    cout << "super : big random 60 cases + full range ok\n";
}

// ============================================================
// 三、Code03：回文数
// ============================================================
static void testIsPalindrome() {
    for (int x = -100000; x <= 100000; x++) {
        int got = Code03_IsPalindrome::isPalindrome(x) ? 1 : 0;
        int want = isPalNum(x) ? 1 : 0;
        if (got != want) {
            cout << "FAIL isPalindrome(" << x << ") got " << got << " want " << want << "\n";
            fails++;
            break;
        }
    }
    int edge[] = {0, 1, 9, 10, 11, 100, 101, 121, 1221, 12321, 2147483647,
                  -2147483647 - 1, 2147447412, 1000000001, 1000000000};
    for (int x : edge) {
        expectEq("isPalindrome(" + to_string(x) + ")",
                 Code03_IsPalindrome::isPalindrome(x) ? 1 : 0,
                 isPalNum(x) ? 1 : 0);
    }
    cout << "isPalindrome : -1e5..1e5 + int edge ok\n";
}

int main() {
    testKill();
    testSuperPalindromes();
    testIsPalindrome();
    if (fails == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed : " << fails << "\n";
    return 1;
}