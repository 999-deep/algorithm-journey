// ============================================================
// 第 131 集【扩展】动态规划优化专题5-树状数组和线段树优化  ·  tests.cpp
// 对拍 + 边界测试：
//   Code01 达标子数组的个数 : O(n^2) 暴力 vs 归并分治 vs 树状数组离散化
//   Code02 平衡子序列最大和 : O(n^2) 单调 dp vs 树状数组
//   Code03 方伯伯的玉米田   : 枚举区间操作 / 枚举修改次数向量 vs 二维树状数组
//   Code04 最长理想子序列   : O(n^2) 暴力 vs 线段树，大样本 26 数组 dp 交叉验证
//   Code05 划分k段最大得分  : O(n^3 k) 暴力 vs 线段树懒更新
//   Code06 基站选址         : 枚举基站子集 vs 线段树
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//       （递归都不深，不需要额外加大栈）
// ============================================================
#define NO_MAIN
#include "Code01_CountOfRangeSum1.cpp"
#include "Code01_CountOfRangeSum2.cpp"
#include "Code02_MaximumBalancedSubsequence.cpp"
#include "Code03_CornField.cpp"
#include "Code04_LongestIdealString.cpp"
#include "Code05_TheBakery.cpp"
#include "Code06_StationLocation.cpp"

using namespace std;

static mt19937 rng(20261211u);

static long long rnd(long long l, long long r) { // 闭区间 [l, r]
	return l + (long long)(rng() % (unsigned long long)(r - l + 1));
}

static void expect(bool ok, const string& msg) {
	if (!ok) {
		cout << "FAIL: " << msg << "\n";
		exit(1);
	}
}

// ============================================================
// Code01 达标子数组的个数
// ============================================================
static int brute01(const vector<int>& a, int lower, int upper) {
	int n = (int)a.size();
	int ans = 0;
	for (int i = 0; i < n; i++) {
		long long s = 0;
		for (int j = i; j < n; j++) {
			s += a[j];
			if (s >= lower && s <= upper) {
				ans++;
			}
		}
	}
	return ans;
}

static void test01() {
	// 小数据随机对拍：两个版本 vs 暴力
	for (int it = 0; it < 400; it++) {
		int n = (int)rnd(1, 40);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(-10, 10);
		}
		int lower = (int)rnd(-20, 10);
		int upper = (int)rnd(lower, 25);
		int e = brute01(a, lower, upper);
		int g1 = Code01_CountOfRangeSum1::countRangeSum(a, lower, upper);
		int g2 = Code01_CountOfRangeSum2::countRangeSum(a, lower, upper);
		expect(g1 == e, "Code01 v1 小数据 n=" + to_string(n) + " 期望 " + to_string(e) + " 实际 " + to_string(g1));
		expect(g2 == e, "Code01 v2 小数据 n=" + to_string(n) + " 期望 " + to_string(e) + " 实际 " + to_string(g2));
	}
	// 边界：n=1
	{
		vector<int> a1{5};
		expect(Code01_CountOfRangeSum1::countRangeSum(a1, 5, 5) == 1, "Code01 v1 n=1 命中");
		expect(Code01_CountOfRangeSum2::countRangeSum(a1, 5, 5) == 1, "Code01 v2 n=1 命中");
		vector<int> a2{-5};
		expect(Code01_CountOfRangeSum1::countRangeSum(a2, -5, -4) == 1, "Code01 v1 n=1 负数命中");
		expect(Code01_CountOfRangeSum2::countRangeSum(a2, -5, -4) == 1, "Code01 v2 n=1 负数命中");
	}
	// 边界：全 0，n=100，lower=upper=0 -> n(n+1)/2 = 5050
	{
		int n = 100;
		vector<int> a(n, 0);
		int e = n * (n + 1) / 2;
		expect(Code01_CountOfRangeSum1::countRangeSum(a, 0, 0) == e, "Code01 v1 全 0");
		expect(Code01_CountOfRangeSum2::countRangeSum(a, 0, 0) == e, "Code01 v2 全 0");
	}
	// 边界：全正数 / 全负数，lower=upper=0 -> 0 个
	{
		vector<int> a(50, 7);
		expect(Code01_CountOfRangeSum1::countRangeSum(a, 0, 0) == 0, "Code01 v1 全正数无解");
		expect(Code01_CountOfRangeSum2::countRangeSum(a, 0, 0) == 0, "Code01 v2 全正数无解");
		vector<int> b(50, -7);
		expect(Code01_CountOfRangeSum1::countRangeSum(b, 0, 0) == 0, "Code01 v1 全负数无解");
		expect(Code01_CountOfRangeSum2::countRangeSum(b, 0, 0) == 0, "Code01 v2 全负数无解");
	}
	// 中等数据：2000，暴力交叉验证
	{
		int n = 2000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(-1000, 1000);
		}
		int lower = -2000, upper = 2000;
		int e = brute01(a, lower, upper);
		expect(Code01_CountOfRangeSum1::countRangeSum(a, lower, upper) == e, "Code01 v1 n=2000 vs 暴力");
		expect(Code01_CountOfRangeSum2::countRangeSum(a, lower, upper) == e, "Code01 v2 n=2000 vs 暴力");
	}
	// 最大数据 n=10^5：±50000 的随机游走，和落在 [-10^5, 10^5] 内的子数组约 1e8 个，int 装得下
	{
		int n = 100000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (rng() & 1) ? 50000 : -50000;
		}
		int lower = -100000, upper = 100000;
		int g1 = Code01_CountOfRangeSum1::countRangeSum(a, lower, upper);
		int g2 = Code01_CountOfRangeSum2::countRangeSum(a, lower, upper);
		expect(g1 == g2, "Code01 最大数据 v1(" + to_string(g1) + ") != v2(" + to_string(g2) + ")");
		expect(g1 > 0, "Code01 最大数据答案应为正");
	}
	cout << "Code01 ok\n";
}

// ============================================================
// Code02 平衡子序列的最大和
// ============================================================
static long long slow02(const vector<int>& a) {
	int n = (int)a.size();
	vector<long long> dp(n);
	long long ans = LLONG_MIN;
	for (int i = 0; i < n; i++) {
		dp[i] = a[i];
		for (int j = 0; j < i; j++) {
			// 平衡条件 nums[j] - nums[i] >= j - i  <=>  nums[j] - j >= nums[i] - i
			if ((long long)a[i] - i >= (long long)a[j] - j) {
				dp[i] = max(dp[i], dp[j] + a[i]);
			}
		}
		ans = max(ans, dp[i]);
	}
	return ans;
}

static void test02() {
	for (int it = 0; it < 400; it++) {
		int n = (int)rnd(1, 60);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(-30, 30);
		}
		long long e = slow02(a);
		long long g = Code02_MaximumBalancedSubsequence::maxBalancedSubsequenceSum(a);
		expect(g == e, "Code02 小数据 n=" + to_string(n) + " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 边界：全负，答案是最大单个元素（多选只会更小）
	{
		int n = 1000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(-1000000000LL, -1);
		}
		long long mx = *max_element(a.begin(), a.end());
		expect(Code02_MaximumBalancedSubsequence::maxBalancedSubsequenceSum(a) == mx, "Code02 全负边界");
	}
	// 中等数据 n=3000 vs O(n^2)
	{
		int n = 3000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(-1000, 1000);
		}
		long long e = slow02(a);
		long long g = Code02_MaximumBalancedSubsequence::maxBalancedSubsequenceSum(a);
		expect(g == e, "Code02 n=3000 vs 暴力");
	}
	// 最大数据 n=10^5 且 nums[i] = i：nums[i]-i 恒为 0，整个数组都平衡，答案 = 0+1+...+(n-1)
	{
		int n = 100000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = i;
		}
		long long e = (long long)n * (n - 1) / 2;
		long long g = Code02_MaximumBalancedSubsequence::maxBalancedSubsequenceSum(a);
		expect(g == e, "Code02 最大数据递增 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 最大数据 n=10^5 全部相同：两两都不平衡，答案是单个元素
	{
		int n = 100000;
		vector<int> a(n, 1000000000);
		expect(Code02_MaximumBalancedSubsequence::maxBalancedSubsequenceSum(a) == 1000000000LL, "Code02 最大数据全同");
	}
	cout << "Code02 ok\n";
}

// ============================================================
// Code03 方伯伯的玉米田
// ============================================================
// 最长不下降子序列长度（0 下标）
static int lndsLen(const vector<int>& v) {
	int n = (int)v.size();
	vector<int> dp(n, 1);
	int ans = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < i; j++) {
			if (v[j] <= v[i]) {
				dp[i] = max(dp[i], dp[j] + 1);
			}
		}
		ans = max(ans, dp[i]);
	}
	return ans;
}

// 暴力 1：真·按题意枚举「最多 k 个区间 +1」的所有组合（只适合 n<=5, k<=2）
static int brute03ByInterval(const vector<int>& a, int k) {
	int n = (int)a.size();
	vector<pair<int, int>> segs;
	for (int l = 0; l < n; l++) {
		for (int r = l; r < n; r++) {
			segs.push_back({l, r});
		}
	}
	int m = (int)segs.size();
	vector<int> cur = a;
	int best = lndsLen(cur);
	function<void(int, int)> rec = [&](int start, int used) {
		best = max(best, lndsLen(cur));
		if (used == k) {
			return;
		}
		for (int s = start; s < m; s++) {
			for (int i = segs[s].first; i <= segs[s].second; i++) {
				cur[i]++;
			}
			rec(s, used + 1);
			for (int i = segs[s].first; i <= segs[s].second; i++) {
				cur[i]--;
			}
		}
	};
	rec(0, 0);
	return best;
}

// 暴力 2：枚举每个位置被 +1 的次数向量（课上证明可以取成不下降、且总次数 <= k）
static int brute03ByTimes(const vector<int>& a, int k) {
	int n = (int)a.size();
	vector<int> c(n);
	int best = 0;
	function<void(int)> rec = [&](int idx) {
		if (idx == n) {
			vector<int> v(n);
			for (int i = 0; i < n; i++) {
				v[i] = a[i] + c[i];
			}
			best = max(best, lndsLen(v));
			return;
		}
		for (int x = (idx == 0 ? 0 : c[idx - 1]); x <= k; x++) {
			c[idx] = x;
			rec(idx + 1);
		}
	};
	rec(0);
	return best;
}

// 调 Code03 的静态数组：只清理用到的 (行 1..MAXH) x (列 1..k+1)
static int solve03(const vector<int>& a, int k) {
	int n = (int)a.size();
	using S = Code03_CornField;
	for (int i = 1; i <= S::MAXH; i++) {
		memset(S::tree[i], 0, sizeof(int) * (k + 2));
	}
	S::n = n;
	S::k = k;
	for (int i = 1; i <= n; i++) {
		S::arr[i] = a[i - 1];
	}
	return S::compute();
}

static void test03() {
	// 暴力 1（真按题意枚举区间）vs 暴力 2（枚举次数向量），先确认两种暴力自洽
	for (int it = 0; it < 60; it++) {
		int n = (int)rnd(1, 5);
		int k = (int)rnd(0, 2);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, 5);
		}
		int e1 = brute03ByInterval(a, k);
		int e2 = brute03ByTimes(a, k);
		expect(e1 == e2, "Code03 两种暴力不一致 n=" + to_string(n) + " k=" + to_string(k)
			+ " 区间=" + to_string(e1) + " 次数=" + to_string(e2));
	}
	// 暴力 1 vs 正解
	for (int it = 0; it < 80; it++) {
		int n = (int)rnd(1, 5);
		int k = (int)rnd(0, 2);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, 5);
		}
		int e = brute03ByInterval(a, k);
		int g = solve03(a, k);
		expect(g == e, "Code03 小数据(区间枚举) n=" + to_string(n) + " k=" + to_string(k)
			+ " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 暴力 2 vs 正解（n<=8, k<=3）
	for (int it = 0; it < 80; it++) {
		int n = (int)rnd(1, 8);
		int k = (int)rnd(0, 3);
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, 6);
		}
		int e = brute03ByTimes(a, k);
		int g = solve03(a, k);
		expect(g == e, "Code03 小数据(次数枚举) n=" + to_string(n) + " k=" + to_string(k)
			+ " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 边界：n=1
	{
		vector<int> a{42};
		expect(solve03(a, 0) == 1 && solve03(a, 500) == 1, "Code03 n=1");
	}
	// 边界：全部 5000，k=500，最大值 5500 顶到 MAXH
	{
		int n = 1000;
		vector<int> a(n, 5000);
		expect(solve03(a, 500) == n, "Code03 全 5000 k=500");
	}
	// 边界：递减数组，k=500，答案至少 1、至多 n
	{
		int n = 1000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = 5000 - i % 100;
		}
		int g = solve03(a, 500);
		expect(g >= 1 && g <= n, "Code03 递减边界");
	}
	// 最大数据 n=10^4, k=500：跑得动 + 答案不低于「不做任何修改的最长不下降子序列」
	{
		int n = 10000, k = 500;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, 5000);
		}
		int plain = lndsLen(a); // O(n^2) = 1e8，稍慢但可接受
		int g = solve03(a, k);
		expect(g >= plain, "Code03 最大数据 答案(" + to_string(g) + ") 应 >= 不修改的 LNDS(" + to_string(plain) + ")");
		expect(g <= n, "Code03 最大数据 答案不应超过 n");
	}
	cout << "Code03 ok\n";
}

// ============================================================
// Code04 最长理想子序列
// ============================================================
static int brute04(const string& s, int k) {
	int n = (int)s.size();
	vector<int> dp(n, 1);
	int ans = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < i; j++) {
			if (abs(s[i] - s[j]) <= k) {
				dp[i] = max(dp[i], dp[j] + 1);
			}
		}
		ans = max(ans, dp[i]);
	}
	return ans;
}

// 只用 26 长度数组的另一份独立实现（就是线段树该做的事，但不建树）
static int slow26(const string& s, int k) {
	int best[26] = {0};
	int ans = 0;
	for (char ch : s) {
		int v = ch - 'a';
		int p = 0;
		for (int u = max(0, v - k); u <= min(25, v + k); u++) {
			p = max(p, best[u]);
		}
		best[v] = max(best[v], p + 1);
		ans = max(ans, p + 1);
	}
	return ans;
}

static void test04() {
	for (int it = 0; it < 500; it++) {
		int n = (int)rnd(1, 60);
		int k = (int)rnd(0, 25);
		string s;
		for (int i = 0; i < n; i++) {
			s += (char)('a' + rnd(0, 25));
		}
		int e = brute04(s, k);
		int g = Code04_LongestIdealString::longestIdealString(s, k);
		expect(g == e, "Code04 小数据 n=" + to_string(n) + " k=" + to_string(k)
			+ " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 边界：k=0 时答案 = 最长连续相同字符段
	{
		string s = "aaabbbbbcc";
		expect(Code04_LongestIdealString::longestIdealString(s, 0) == 5, "Code04 k=0 边界");
	}
	// 边界：k=25 时整个串都理想
	{
		string s = "zyxabc";
		expect(Code04_LongestIdealString::longestIdealString(s, 25) == (int)s.size(), "Code04 k=25 边界");
	}
	// 最大数据 n=10^5：线段树 vs 26 数组 dp
	for (int it = 0; it < 3; it++) {
		int n = 100000;
		int k = (int)rnd(0, 25);
		string s;
		s.reserve(n);
		for (int i = 0; i < n; i++) {
			s += (char)('a' + rnd(0, 25));
		}
		int e = slow26(s, k);
		int g = Code04_LongestIdealString::longestIdealString(s, k);
		expect(g == e, "Code04 最大数据 n=1e5 k=" + to_string(k) + " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	cout << "Code04 ok\n";
}

// ============================================================
// Code05 划分 k 段的最大得分
// ============================================================
static int brute05(const vector<int>& a, int k) {
	int n = (int)a.size();
	const int NEG = -1000000000;
	// dp[t][i] : 前 i 个数分成至多 t 段的最大得分
	vector<vector<int>> dp(k + 1, vector<int>(n + 1, NEG));
	for (int t = 0; t <= k; t++) {
		dp[t][0] = 0;
	}
	for (int t = 1; t <= k; t++) {
		for (int i = 1; i <= n; i++) {
			dp[t][i] = dp[t - 1][i];
			vector<int> cnt(n + 1, 0);
			int distinct = 0;
			for (int j = i - 1; j >= 0; j--) {
				// 段为 (j, i]，即下标 j+1..i（1 基）
				if (cnt[a[j]] == 0) {
					distinct++;
				}
				cnt[a[j]]++;
				if (dp[t - 1][j] > NEG) {
					dp[t][i] = max(dp[t][i], dp[t - 1][j] + distinct);
				}
			}
		}
	}
	return dp[k][n];
}

static int solve05(const vector<int>& a, int k) {
	int n = (int)a.size();
	using S = Code05_TheBakery;
	S::n = n;
	S::k = k;
	for (int i = 1; i <= n; i++) {
		S::arr[i] = a[i - 1];
	}
	fill(S::dp, S::dp + n + 1, 0);
	return S::compute();
}

static void test05() {
	for (int it = 0; it < 200; it++) {
		int n = (int)rnd(1, 30);
		int k = (int)rnd(1, min(n, 6));
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, max(1, n));
		}
		int e = brute05(a, k);
		int g = solve05(a, k);
		expect(g == e, "Code05 小数据 n=" + to_string(n) + " k=" + to_string(k)
			+ " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 边界：k >= n 时每个元素自成一段，答案 = n
	{
		int n = 20;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, n);
		}
		expect(solve05(a, n) == n, "Code05 k=n 边界");
	}
	// 边界：全部相同数字，答案 = 段数的最小值
	{
		int n = 50;
		vector<int> a(n, 7);
		expect(solve05(a, 1) == 1, "Code05 全同 k=1");
		expect(solve05(a, 3) == 3, "Code05 全同 k=3");
	}
	// 最大数据 n=35000, k=50
	{
		int n = 35000, k = 50;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, n);
		}
		vector<int> b = a;
		sort(b.begin(), b.end());
		int distinct = (int)(unique(b.begin(), b.end()) - b.begin());
		int g = solve05(a, k);
		expect(g >= distinct, "Code05 最大数据 答案(" + to_string(g) + ") 应 >= 不同数字个数(" + to_string(distinct) + ")");
		expect(g <= n, "Code05 最大数据 答案不应超过 n");
	}
	// 最大数据但 k=1：答案就是整个数组的不同数字个数
	{
		int n = 35000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (int)rnd(1, 100);
		}
		vector<int> b = a;
		sort(b.begin(), b.end());
		int distinct = (int)(unique(b.begin(), b.end()) - b.begin());
		expect(solve05(a, 1) == distinct, "Code05 k=1 边界");
	}
	cout << "Code05 ok\n";
}

// ============================================================
// Code06 基站选址
// ============================================================
// d/f/r/w 都是 1 基，d[1] == 0
static int brute06(const vector<int>& d, const vector<int>& f,
	const vector<int>& r, const vector<int>& w, int k) {
	int n = (int)d.size() - 1;
	long long best = LLONG_MAX;
	for (int mask = 0; mask < (1 << n); mask++) {
		if (__builtin_popcount((unsigned)mask) > k) {
			continue;
		}
		long long cost = 0;
		for (int i = 1; i <= n; i++) {
			if (mask >> (i - 1) & 1) {
				cost += f[i];
			}
		}
		for (int i = 1; i <= n; i++) {
			bool covered = false;
			for (int j = 1; j <= n && !covered; j++) {
				if ((mask >> (j - 1) & 1) && llabs((long long)d[j] - d[i]) <= r[i]) {
					covered = true;
				}
			}
			if (!covered) {
				cost += w[i];
			}
		}
		best = min(best, cost);
	}
	return (int)best;
}

static int solve06(vector<int> d, vector<int> f, vector<int> r, vector<int> w, int k) {
	using S = Code06_StationLocation;
	int n0 = (int)d.size() - 1;
	S::n = n0;
	S::k = k;
	for (int i = 1; i <= n0; i++) {
		S::dist[i] = d[i];
		S::fix[i] = f[i];
		S::range[i] = r[i];
		S::warranty[i] = w[i];
	}
	// 与 main 一致：补一个无穷远处的村庄
	S::dist[++S::n] = INT_MAX;
	S::fix[S::n] = 0;
	S::range[S::n] = 0;
	S::warranty[S::n] = 0;
	for (int i = 1; i <= S::n; i++) {
		S::head[i] = 0;
	}
	S::prepare();
	return S::compute();
}

static void test06() {
	for (int it = 0; it < 300; it++) {
		int n = (int)rnd(1, 9);
		int k = (int)rnd(1, n);
		vector<int> d(n + 1, 0), f(n + 1, 0), r(n + 1, 0), w(n + 1, 0);
		d[1] = 0;
		for (int i = 2; i <= n; i++) {
			d[i] = d[i - 1] + (int)rnd(1, 8);
		}
		for (int i = 1; i <= n; i++) {
			f[i] = (int)rnd(1, 10);
			r[i] = (int)rnd(1, 15);
			w[i] = (int)rnd(1, 10);
		}
		int e = brute06(d, f, r, w, k);
		int g = solve06(d, f, r, w, k);
		expect(g == e, "Code06 小数据 n=" + to_string(n) + " k=" + to_string(k)
			+ " 期望 " + to_string(e) + " 实际 " + to_string(g));
	}
	// 边界：n=1，答案是 min(安装费, 赔偿费)
	{
		vector<int> d{0, 0}, f{0, 3}, r{0, 100}, w{0, 7};
		expect(solve06(d, f, r, w, 1) == 3, "Code06 n=1 建站");
		vector<int> f2{0, 30};
		expect(solve06(d, f2, r, w, 1) == 7, "Code06 n=1 不建站");
	}
	// 边界：接收范围极大，一个基站覆盖所有村庄
	{
		int n = 9;
		vector<int> d(n + 1, 0), f(n + 1, 0), r(n + 1, 0), w(n + 1, 0);
		for (int i = 2; i <= n; i++) {
			d[i] = d[i - 1] + 10;
		}
		for (int i = 1; i <= n; i++) {
			f[i] = 5;
			r[i] = 1000000;
			w[i] = 100;
		}
		expect(solve06(d, f, r, w, 1) == 5, "Code06 全域覆盖");
	}
	// 中等数据 n=12 vs 子集枚举
	{
		int n = 12, k = 5;
		vector<int> d(n + 1, 0), f(n + 1, 0), r(n + 1, 0), w(n + 1, 0);
		for (int i = 2; i <= n; i++) {
			d[i] = d[i - 1] + (int)rnd(1, 20);
		}
		for (int i = 1; i <= n; i++) {
			f[i] = (int)rnd(1, 50);
			r[i] = (int)rnd(1, 40);
			w[i] = (int)rnd(1, 50);
		}
		int e = brute06(d, f, r, w, k);
		int g = solve06(d, f, r, w, k);
		expect(g == e, "Code06 n=12 vs 子集枚举");
	}
	// 最大数据 n=20000, k=100：距离接近 10^9，接收范围也能到 10^9（相加不溢出 int）
	{
		int n = 20000, k = 100;
		vector<int> d(n + 1, 0), f(n + 1, 0), r(n + 1, 0), w(n + 1, 0);
		int base = 1000000000 - n * 1000;
		for (int i = 2; i <= n; i++) {
			d[i] = base + (i - 1) * 1000;
		}
		for (int i = 1; i <= n; i++) {
			f[i] = (int)rnd(1, 10000);
			r[i] = (int)rnd(1, 1000000000);
			w[i] = (int)rnd(1, 10000);
		}
		long long sumFix = 0, sumWar = 0;
		for (int i = 1; i <= n; i++) {
			sumFix += f[i];
			sumWar += w[i];
		}
		int g = solve06(d, f, r, w, k);
		expect(g >= 0, "Code06 最大数据 答案非负");
		expect((long long)g <= sumFix, "Code06 最大数据 答案应 <= 全部建站费用");
		expect((long long)g <= sumWar, "Code06 最大数据 答案应 <= 全部赔偿费用");
	}
	cout << "Code06 ok\n";
}

int main() {
	test01();
	test02();
	test03();
	test04();
	test05();
	test06();
	cout << "all pass\n";
	return 0;
}