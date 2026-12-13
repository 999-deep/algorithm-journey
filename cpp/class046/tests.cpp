// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  tests.cpp
// 内容：本集 7 题全部对拍 + 边界检查
//   1. Code01 前缀和：随机数组，全区间查询 vs 朴素的逐项累加
//   2. Code02 最长子数组和 == aim：O(n^2) 暴力对拍 + n = 100000 边界
//   3. Code03 子数组和 == aim 的个数：O(n^2) 暴力对拍
//   4. Code04 正负数个数相等的最长子数组：在原值上数个数当标准答案
//      （顺便验证了「正→1 负→-1 零→0」这个转换本身）
//   5. Code05 表现良好最长时间段：O(n^2) 暴力对拍
//   6. Code06 移除最短子数组使和能被 p 整除：枚举删除区间当标准答案，
//      注意「不允许移除整个数组」这一条也要在暴力里体现
//   7. Code07 元音偶数次最长子串：O(n^2) 暴力对拍 + 长度 50000 边界
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_PrefixSumArray.cpp"
#include "Code02_LongestSubarraySumEqualsAim.cpp"
#include "Code03_NumberOfSubarraySumEqualsAim.cpp"
#include "Code04_PositivesEqualsNegtivesLongestSubarray.cpp"
#include "Code05_LongestWellPerformingInterval.cpp"
#include "Code06_MakeSumDivisibleByP.cpp"
#include "Code07_EvenCountsLongestSubarray.cpp"

#include <random>

static int fails = 0;

static void expectEq(const string& what, long long got, long long want) {
    if (got != want) {
        cout << "FAIL " << what << " : got " << got << " want " << want << "\n";
        fails++;
    }
}

static mt19937 rng(20261211u);

static int rnd(int lo, int hi) {
    return lo + (int)(rng() % (unsigned)(hi - lo + 1));
}

int main() {
    // ========================================================
    // 1. Code01_PrefixSumArray
    // ========================================================
    {
        for (int round = 0; round < 200; round++) {
            int n = rnd(0, 40);
            vector<int> nums(n);
            for (int i = 0; i < n; i++) nums[i] = rnd(-10000, 10000);
            Code01_PrefixSumArray::NumArray obj(nums);
            for (int l = 0; l < n; l++) {
                long long acc = 0;
                for (int r = l; r < n; r++) {
                    acc += nums[r];
                    expectEq("Code01 sumRange(" + to_string(l) + "," + to_string(r) + ")",
                             obj.sumRange(l, r), acc);
                }
            }
        }
        // 边界：LeetCode 303 的量级 n = 1e4，|nums[i]| <= 1e4
        {
            int n = 10000;
            vector<int> nums(n);
            long long total = 0;
            for (int i = 0; i < n; i++) {
                nums[i] = (i % 2 == 0) ? 10000 : -10000;
                total += nums[i];
            }
            Code01_PrefixSumArray::NumArray obj(nums);
            expectEq("Code01 边界 全区间", obj.sumRange(0, n - 1), total);
            expectEq("Code01 边界 单点", obj.sumRange(9999, 9999), nums[9999]);
        }
        cout << "Code01 ok\n";
    }

    // ========================================================
    // 2. Code02_LongestSubarraySumEqualsAim
    // ========================================================
    {
        // 暴力：枚举左右端点，累加和等于 aim 就更新长度
        auto brute = [](const vector<int>& a, int aim) {
            int n = (int)a.size(), best = 0;
            for (int l = 0; l < n; l++) {
                long long sum = 0;
                for (int r = l; r < n; r++) {
                    sum += a[r];
                    if (sum == aim) best = max(best, r - l + 1);
                }
            }
            return best;
        };
        for (int round = 0; round < 400; round++) {
            int n = rnd(0, 60);
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(-5, 5);
            int aim = rnd(-12, 12);
            memcpy(Code02_LongestSubarraySumEqualsAim::arr, a.data(), sizeof(int) * n);
            Code02_LongestSubarraySumEqualsAim::n = n;
            Code02_LongestSubarraySumEqualsAim::aim = aim;
            expectEq("Code02 对拍 n=" + to_string(n) + " aim=" + to_string(aim),
                     Code02_LongestSubarraySumEqualsAim::compute(), brute(a, aim));
        }
        // 边界：n = MAXN - 1 = 100000
        {
            int n = Code02_LongestSubarraySumEqualsAim::MAXN - 1;
            // 全是 1，aim = 50000 → 最长正好 50000
            for (int i = 0; i < n; i++) Code02_LongestSubarraySumEqualsAim::arr[i] = 1;
            Code02_LongestSubarraySumEqualsAim::n = n;
            Code02_LongestSubarraySumEqualsAim::aim = 50000;
            expectEq("Code02 边界 全1 aim=50000",
                     Code02_LongestSubarraySumEqualsAim::compute(), 50000);
            // 全是 0，aim = 0 → 整段 100000
            for (int i = 0; i < n; i++) Code02_LongestSubarraySumEqualsAim::arr[i] = 0;
            Code02_LongestSubarraySumEqualsAim::aim = 0;
            expectEq("Code02 边界 全0 aim=0",
                     Code02_LongestSubarraySumEqualsAim::compute(), 100000);
            // 全是 1，aim 超过总和 → 0
            for (int i = 0; i < n; i++) Code02_LongestSubarraySumEqualsAim::arr[i] = 1;
            Code02_LongestSubarraySumEqualsAim::aim = 100001;
            expectEq("Code02 边界 aim 超总和",
                     Code02_LongestSubarraySumEqualsAim::compute(), 0);
            // 全负，aim = -1 → 1
            for (int i = 0; i < n; i++) Code02_LongestSubarraySumEqualsAim::arr[i] = -1;
            Code02_LongestSubarraySumEqualsAim::aim = -1;
            expectEq("Code02 边界 全-1 aim=-1",
                     Code02_LongestSubarraySumEqualsAim::compute(), 1);
        }
        // 空数组
        {
            Code02_LongestSubarraySumEqualsAim::n = 0;
            Code02_LongestSubarraySumEqualsAim::aim = 0;
            expectEq("Code02 空数组", Code02_LongestSubarraySumEqualsAim::compute(), 0);
        }
        cout << "Code02 ok\n";
    }

    // ========================================================
    // 3. Code03_NumberOfSubarraySumEqualsAim
    // ========================================================
    {
        auto brute = [](const vector<int>& a, int aim) {
            long long cnt = 0;
            int n = (int)a.size();
            for (int l = 0; l < n; l++) {
                long long sum = 0;
                for (int r = l; r < n; r++) {
                    sum += a[r];
                    if (sum == aim) cnt++;
                }
            }
            return cnt;
        };
        for (int round = 0; round < 400; round++) {
            int n = rnd(0, 50);
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(-4, 4);
            int aim = rnd(-8, 8);
            vector<int> b = a;
            expectEq("Code03 对拍 n=" + to_string(n) + " aim=" + to_string(aim),
                     Code03_NumberOfSubarraySumEqualsAim::subarraySum(b, aim), brute(a, aim));
        }
        // 边界：全 0、aim = 0 → 子数组个数 = n*(n+1)/2
        {
            int n = 2000;
            vector<int> a(n, 0);
            vector<int> b = a;
            expectEq("Code03 边界 全0 aim=0",
                     Code03_NumberOfSubarraySumEqualsAim::subarraySum(b, 0),
                     (long long)n * (n + 1) / 2);
        }
        // 边界：单元素
        {
            vector<int> a = {5};
            vector<int> b = a;
            expectEq("Code03 单元素命中", Code03_NumberOfSubarraySumEqualsAim::subarraySum(b, 5), 1);
            b = a;
            expectEq("Code03 单元素不命中", Code03_NumberOfSubarraySumEqualsAim::subarraySum(b, 0), 0);
        }
        cout << "Code03 ok\n";
    }

    // ========================================================
    // 4. Code04_PositivesEqualsNegtivesLongestSubarray
    // ========================================================
    {
        // 暴力直接在「原值」上数正数和负数的个数，不经过 ±1 转换，
        // 所以它同时验证了 main 里那句三元表达式（正→1、负→-1、0→0）
        auto brute = [](const vector<int>& a) {
            int n = (int)a.size(), best = 0;
            for (int l = 0; l < n; l++) {
                int pos = 0, neg = 0;
                for (int r = l; r < n; r++) {
                    if (a[r] > 0) pos++;
                    else if (a[r] < 0) neg++;
                    if (pos == neg) best = max(best, r - l + 1);
                }
            }
            return best;
        };
        for (int round = 0; round < 400; round++) {
            int n = rnd(0, 50);
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(-3, 3);
            for (int i = 0; i < n; i++) {
                int num = a[i];
                Code04_PositivesEqualsNegtivesLongestSubarray::arr[i] =
                    num != 0 ? (num > 0 ? 1 : -1) : 0;
            }
            Code04_PositivesEqualsNegtivesLongestSubarray::n = n;
            expectEq("Code04 对拍 n=" + to_string(n),
                     Code04_PositivesEqualsNegtivesLongestSubarray::compute(), brute(a));
        }
        // 边界：n = 100000，1 -1 交替 → 全段 100000
        {
            int n = Code04_PositivesEqualsNegtivesLongestSubarray::MAXN - 1;
            for (int i = 0; i < n; i++) {
                Code04_PositivesEqualsNegtivesLongestSubarray::arr[i] = (i % 2 == 0) ? 1 : -1;
            }
            Code04_PositivesEqualsNegtivesLongestSubarray::n = n;
            expectEq("Code04 边界 交替 100000",
                     Code04_PositivesEqualsNegtivesLongestSubarray::compute(), 100000);
            // 全 0：0 既不是正数也不是负数，所以「正数个数 == 负数个数」就是 0 == 0，
            // 任意区间都成立，整段最长 → 100000
            for (int i = 0; i < n; i++) Code04_PositivesEqualsNegtivesLongestSubarray::arr[i] = 0;
            expectEq("Code04 边界 全0",
                     Code04_PositivesEqualsNegtivesLongestSubarray::compute(), 100000);
            // 前半全 1 后半全 -1：前缀和先升后降，只在最后回到 0 → 100000
            for (int i = 0; i < n / 2; i++) Code04_PositivesEqualsNegtivesLongestSubarray::arr[i] = 1;
            for (int i = n / 2; i < n; i++) Code04_PositivesEqualsNegtivesLongestSubarray::arr[i] = -1;
            expectEq("Code04 边界 前正后负",
                     Code04_PositivesEqualsNegtivesLongestSubarray::compute(), 100000);
        }
        cout << "Code04 ok\n";
    }

    // ========================================================
    // 5. Code05_LongestWellPerformingInterval
    // ========================================================
    {
        auto brute = [](const vector<int>& h) {
            int n = (int)h.size(), best = 0;
            for (int l = 0; l < n; l++) {
                int sum = 0;
                for (int r = l; r < n; r++) {
                    sum += h[r] > 8 ? 1 : -1;
                    if (sum > 0) best = max(best, r - l + 1);
                }
            }
            return best;
        };
        for (int round = 0; round < 400; round++) {
            int n = rnd(0, 60);
            vector<int> h(n);
            for (int i = 0; i < n; i++) h[i] = rnd(0, 17);
            expectEq("Code05 对拍 n=" + to_string(n),
                     Code05_LongestWellPerformingInterval::longestWPI(h), brute(h));
        }
        // 边界：LeetCode 1602 的 n <= 1e4，全是 9 → 全段
        {
            vector<int> h(10000, 9);
            expectEq("Code05 边界 全9", Code05_LongestWellPerformingInterval::longestWPI(h), 10000);
            vector<int> h2(10000, 8);
            expectEq("Code05 边界 全8", Code05_LongestWellPerformingInterval::longestWPI(h2), 0);
            // 8 小时不算劳累，所以「> 8」的边界要卡住：9 劳累、8 不劳累
            // {8,9}：整段 1 劳累 / 1 不劳累，不满足「严格大于」→ 只有长度 1 的 {9} 合法
            vector<int> h3 = {8, 9};
            expectEq("Code05 边界 8/9", Code05_LongestWellPerformingInterval::longestWPI(h3), 1);
            vector<int> h4 = {9, 9};
            expectEq("Code05 边界 9/9", Code05_LongestWellPerformingInterval::longestWPI(h4), 2);
        }
        cout << "Code05 ok\n";
    }

    // ========================================================
    // 6. Code06_MakeSumDivisibleByP
    // ========================================================
    {
        // 暴力：枚举要移除的区间 [l, r]（长度 < n），剩余和 % p == 0 就取最短。
        // 注意「移除的子数组可以为空」这一条：空区间就是 0 长度，
        // 所以总和对 p 取余为 0 时直接就是 0。
        auto brute = [](const vector<int>& a, int p) {
            int n = (int)a.size();
            vector<long long> pre(n + 1, 0);
            for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];
            if (pre[n] % p == 0) return 0;
            int best = INT_MAX;
            for (int l = 0; l < n; l++) {
                for (int r = l; r < n; r++) {
                    if (r - l + 1 == n) continue; // 不允许移除整个数组
                    long long rest = pre[n] - (pre[r + 1] - pre[l]);
                    if (rest % p == 0) best = min(best, r - l + 1);
                }
            }
            return best == INT_MAX ? -1 : best;
        };
        for (int round = 0; round < 500; round++) {
            int n = rnd(1, 12);
            vector<int> a(n);
            for (int i = 0; i < n; i++) a[i] = rnd(1, 9);
            int p = rnd(1, 12);
            vector<int> b = a;
            expectEq("Code06 对拍 n=" + to_string(n) + " p=" + to_string(p),
                     Code06_MakeSumDivisibleByP::minSubarray(b, p), brute(a, p));
        }
        // 边界：n = 100000，全 1、p = 3 → 总和 100000 % 3 = 1，删 1 个就够
        {
            int n = 100000;
            vector<int> a(n, 1);
            expectEq("Code06 边界 全1 p=3",
                     Code06_MakeSumDivisibleByP::minSubarray(a, 3), 1);
            // 全 1e9、p = 1e9 → 总和余 0
            vector<int> b(n, 1000000000);
            expectEq("Code06 边界 全1e9 p=1e9",
                     Code06_MakeSumDivisibleByP::minSubarray(b, 1000000000), 0);
            // 全 1e9、p = 1e9 - 1 → 余数 100000 % (1e9-1)，删掉 100000 个也不行，
            // 只能删长度为 n 的整段，所以返回 -1
            vector<int> c(n, 1000000000);
            expectEq("Code06 边界 无解",
                     Code06_MakeSumDivisibleByP::minSubarray(c, 999999999), -1);
        }
        // 边界：p = 1 一定整除
        {
            vector<int> a = {7, 3, 11};
            expectEq("Code06 p=1", Code06_MakeSumDivisibleByP::minSubarray(a, 1), 0);
        }
        cout << "Code06 ok\n";
    }

    // ========================================================
    // 7. Code07_EvenCountsLongestSubarray
    // ========================================================
    {
        auto idx = [](char c) {
            if (c == 'a') return 0;
            if (c == 'e') return 1;
            if (c == 'i') return 2;
            if (c == 'o') return 3;
            if (c == 'u') return 4;
            return -1;
        };
        auto brute = [&](const string& s) {
            int n = (int)s.size(), best = 0;
            for (int l = 0; l < n; l++) {
                int cnt[5] = {0, 0, 0, 0, 0};
                for (int r = l; r < n; r++) {
                    int k = idx(s[r]);
                    if (k != -1) cnt[k]++;
                    bool ok = true;
                    for (int t = 0; t < 5; t++) {
                        if (cnt[t] & 1) { ok = false; break; }
                    }
                    if (ok) best = max(best, r - l + 1);
                }
            }
            return best;
        };
        const string alphabet = "abcdeiouxyzAE";
        for (int round = 0; round < 500; round++) {
            int n = rnd(0, 40);
            string s;
            for (int i = 0; i < n; i++) s += alphabet[rnd(0, (int)alphabet.size() - 1)];
            expectEq("Code07 对拍 n=" + to_string(n) + " s=" + s,
                     Code07_EvenCountsLongestSubarray::findTheLongestSubstring(s), brute(s));
        }
        // 边界：LeetCode 1371 的 n <= 5e4
        {
            string s(50000, 'a'); // a 出现 50000 次（偶数）→ 整段
            expectEq("Code07 边界 5万a",
                     Code07_EvenCountsLongestSubarray::findTheLongestSubstring(s), 50000);
            string s2(50000, 'b'); // 没有元音 → 整段
            expectEq("Code07 边界 5万b",
                     Code07_EvenCountsLongestSubarray::findTheLongestSubstring(s2), 50000);
            string s3 = "aeiou";   // 每个元音各 1 次，最高只能取到 0 长度
            expectEq("Code07 边界 aeiou",
                     Code07_EvenCountsLongestSubarray::findTheLongestSubstring(s3), 0);
            // 大写元音不算元音（原题只认小写）
            string s4 = "AAEE";
            expectEq("Code07 大写不算元音",
                     Code07_EvenCountsLongestSubarray::findTheLongestSubstring(s4), 4);
        }
        cout << "Code07 ok\n";
    }

    if (fails == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed : " << fails << "\n";
    return 1;
}