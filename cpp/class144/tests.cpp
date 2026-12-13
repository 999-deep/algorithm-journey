// ============================================================
// 第 144 集【扩展】二项式定理证明和相关题目 —— tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_PascalTriangle.cpp"
#include "Code02_CalculateCoefficients.cpp"
#include "Code03_CombinationNumber.cpp"
#include "Code04_SplitWays1.cpp"
#include "Code04_SplitWays2.cpp"

#include <random>

static int g_case = 0;

#define CHECK(cond, what)                                                      \
	do {                                                                       \
		if (!(cond)) {                                                         \
			cerr << "FAIL [" << what << "] case " << g_case << "\n";           \
			exit(1);                                                           \
		}                                                                      \
	} while (0)

static mt19937 rng(20261211u);

static int rnd(int l, int r) { // [l, r]
	return (int) (rng() % (unsigned) (r - l + 1)) + l;
}

// ============================================================
// 1. 杨辉三角 P5732
// ============================================================

// 独立实现：用乘除递推 C(n,k) = C(n,k-1) * (n-k+1) / k，全程整除
static unsigned long long chooseExact(int n, int k) {
	if (k < 0 || k > n) {
		return 0;
	}
	unsigned long long res = 1;
	for (int i = 1; i <= k; i++) {
		res = res * (unsigned long long) (n - k + i) / (unsigned long long) i;
	}
	return res;
}

static void testPascal() {
	for (int n = 1; n <= Code01_PascalTriangle::MAXN; n++) {
		Code01_PascalTriangle::build(n);
		for (int i = 0; i < n; i++) {
			CHECK(Code01_PascalTriangle::tri[i][0] == 1, "pascal left edge");
			CHECK(Code01_PascalTriangle::tri[i][i] == 1, "pascal right edge");
			for (int j = 0; j <= i; j++) {
				unsigned long long want = chooseExact(i, j);
				CHECK(Code01_PascalTriangle::tri[i][j] == (long long) want, "pascal value");
			}
		}
	}
	// 最大行 n = 20，中间项核对：C(19,9) = 92378
	Code01_PascalTriangle::build(20);
	CHECK(Code01_PascalTriangle::tri[19][9] == 92378, "pascal C(19,9)");
	CHECK(Code01_PascalTriangle::tri[19][0] == 1 && Code01_PascalTriangle::tri[19][19] == 1,
			"pascal n=20 edges");
}

// ============================================================
// 2. 计算系数 P1313
// ============================================================

static const int CMOD = 10007;

// 独立实现：杨辉三角打表（只做加法）求 C(k,n) % MOD，再乘 a^n * b^m
static int pascalMod[1002][1002];

static void buildPascalMod() {
	for (int i = 0; i <= 1001; i++) {
		pascalMod[i][0] = 1;
		for (int j = 1; j <= i; j++) {
			pascalMod[i][j] = (pascalMod[i - 1][j] + pascalMod[i - 1][j - 1]) % CMOD;
		}
	}
}

static long long powMod(long long x, int p) {
	long long ans = 1;
	x %= CMOD;
	while (p > 0) {
		if (p & 1) {
			ans = ans * x % CMOD;
		}
		x = x * x % CMOD;
		p >>= 1;
	}
	return ans;
}

static long long refCoefficient(int a, int b, int k, int n, int m) {
	long long ans = pascalMod[k][n];
	ans = ans * powMod(a, n) % CMOD;
	ans = ans * powMod(b, m) % CMOD;
	return ans;
}

static long long runCoefficient(int a, int b, int k, int n, int m) {
	using C = Code02_CalculateCoefficients;
	C::a = a;
	C::b = b;
	C::k = k;
	C::n = n;
	C::m = m;
	return C::compute();
}

static void testCoefficient() {
	buildPascalMod();
	// 小规模全枚举：k = 0..30，n = 0..k，a、b 取小值
	for (int k = 0; k <= 30; k++) {
		for (int n = 0; n <= k; n++) {
			for (int a : { 0, 1, 2, 3, 10, 10007 }) {
				for (int b : { 0, 1, 5, 99999 }) {
					long long got = runCoefficient(a, b, k, n, k - n);
					long long want = refCoefficient(a, b, k, n, k - n);
					CHECK(got == want, "coefficient small");
				}
			}
		}
	}
	// 随机中大规模
	for (g_case = 1; g_case <= 500; g_case++) {
		int k = rnd(0, 1000);
		int n = rnd(0, k);
		int a = rnd(0, 1000000);
		int b = rnd(0, 1000000);
		long long got = runCoefficient(a, b, k, n, k - n);
		long long want = refCoefficient(a, b, k, n, k - n);
		CHECK(got == want, "coefficient random");
	}
	// 边界：k = 1000，n = 0 / 1000，a = b = 10^6
	for (int n : { 0, 1, 500, 999, 1000 }) {
		long long got = runCoefficient(1000000, 1000000, 1000, n, 1000 - n);
		long long want = refCoefficient(1000000, 1000000, 1000, n, 1000 - n);
		CHECK(got == want, "coefficient k=1000");
	}
	// 边界：k = 0，题目允许 0 <= k，此时答案必须是 1（(ax+by)^0 = 1）
	CHECK(runCoefficient(1000000, 1000000, 0, 0, 0) == 1, "coefficient k=0");
	// 边界：a = b = 0，k >= 1 时系数是 0；k = 0 时是 1
	CHECK(runCoefficient(0, 0, 5, 2, 3) == 0, "coefficient a=b=0,k=5");
	CHECK(runCoefficient(0, 0, 0, 0, 0) == 1, "coefficient a=b=0,k=0");
	// 边界：a = 10007（mod 后为 0）、n >= 1
	CHECK(runCoefficient(10007, 1, 10, 3, 7) == 0, "coefficient a=MOD");
	CHECK(runCoefficient(10007, 1, 10, 0, 10) == 1, "coefficient a=MOD,n=0");
}

// ============================================================
// 3. 组合数问题 P2822
// ============================================================

// 独立实现：先算「精确」的 C(i,j)（unsigned long long，i <= 62 不会溢出），
// 再对 k 取余判断是否整除，最后按 min(i,m) 累加成表
static const int BRUTE_N = 62;

static unsigned long long exactC[BRUTE_N + 1][BRUTE_N + 1];

static void buildExactC() {
	memset(exactC, 0, sizeof(exactC));
	for (int i = 0; i <= BRUTE_N; i++) {
		exactC[i][0] = 1;
		for (int j = 1; j <= i; j++) {
			exactC[i][j] = exactC[i - 1][j] + exactC[i - 1][j - 1];
		}
	}
}

// 返回所有 0 <= n,m <= BRUTE_N 的暴力答案表
static vector<vector<long long>> bruteCombTable(int k) {
	vector<vector<long long>> acc(BRUTE_N + 1, vector<long long>(BRUTE_N + 1, 0));
	vector<long long> rowCnt(BRUTE_N + 1, 0);
	for (int n = 0; n <= BRUTE_N; n++) {
		rowCnt.assign(BRUTE_N + 1, 0);
		for (int m = 0; m <= BRUTE_N; m++) {
			rowCnt[m] = (m == 0 ? 0 : rowCnt[m - 1]);
			if (m <= n) {
				rowCnt[m] += (exactC[n][m] % (unsigned long long) k == 0) ? 1 : 0;
			}
		}
		for (int m = 0; m <= BRUTE_N; m++) {
			acc[n][m] = (n == 0 ? 0 : acc[n - 1][m]) + rowCnt[m];
		}
	}
	return acc;
}

static void testCombinationNumber() {
	buildExactC();
	for (int k = 2; k <= 21; k++) {
		using C = Code03_CombinationNumber;
		C::k = k;
		C::build();
		auto want = bruteCombTable(k);
		for (int n = 0; n <= BRUTE_N; n++) {
			for (int m = 0; m <= BRUTE_N; m++) {
				g_case = k * 10000 + n * 100 + m;
				CHECK(C::query(n, m) == want[n][m], "combination small");
			}
		}
	}
	// k = 2、n = m = 2000 的解析解：
	// C(i,j) 是奇数当且仅当 j 是 i 的二进制子集，第 i 行有 2^popcount(i) 个奇数
	// 所以合法对（偶数）个数 = 总对数 - 奇数个数
	{
		using C = Code03_CombinationNumber;
		const int N = 2000;
		C::k = 2;
		C::build();
		long long total = (long long) (N + 1) * (N + 2) / 2;
		long long odd = 0;
		for (int i = 0; i <= N; i++) {
			odd += 1LL << __builtin_popcount((unsigned) i);
		}
		CHECK(C::query(N, N) == (int) (total - odd), "combination k=2 n=m=2000");
		CHECK(C::query(N, N + 100) == (int) (total - odd), "combination m>n");
		// m = 0 时只有 j = 0 一列：C(i,0) = 1 永远是奇数，答案是 0
		CHECK(C::query(N, 0) == 0, "combination k=2 m=0");
	}
	// k = 2 小规模下也用 popcount 公式全面核对一遍（逐列累加，含 m < n 的情形）
	{
		using C = Code03_CombinationNumber;
		C::k = 2;
		C::build();
		for (int n = 0; n <= BRUTE_N; n++) {
			int cnt = 0;
			for (int m = 0; m <= n; m++) {
				// 第 m 列：C(i,m) 是偶数当且仅当 m 不是 i 的二进制子集
				for (int i = m; i <= n; i++) {
					if (((unsigned) i & (unsigned) m) != (unsigned) m) {
						cnt++;
					}
				}
				CHECK(C::query(n, m) == cnt, "combination k=2 popcount");
			}
		}
	}
	// 边界：n = 0
	{
		using C = Code03_CombinationNumber;
		C::k = 5;
		C::build();
		CHECK(C::query(0, 0) == 0, "combination n=m=0");
		CHECK(C::query(0, 2000) == 0, "combination n=0");
	}
	// 边界：k = 21、n = m = 2000，答案必须在 [0, 总对数] 内
	{
		using C = Code03_CombinationNumber;
		C::k = 21;
		C::build();
		int got = C::query(2000, 2000);
		long long total = (long long) 2001 * 2002 / 2;
		CHECK(got >= 0 && got <= total, "combination k=21 range");
		CHECK(C::query(2000, 2000) == C::query(2000, 5000), "combination clamp m");
	}
}

// ============================================================
// 4. 分割的方法数（课上题意）Code04_SplitWays1
// ============================================================

// 独立实现：按位 DP，dp[b] = 以 B[i] = b 结尾的方案数
// 转移：B 不降序且 C 不升序 <=> b[i-1] <= b[i] - (A[i] - A[i-1])
// allowZero = false 时 B[i]、C[i] >= 1；true 时 >= 0（对应 Code04_SplitWays2）
// 方案数很快就超过 long long，所以这里全程对 1e9+7 取模（小数据下和精确值相等）
static const long long SPLIT_MOD = 1000000007LL;

static long long dpSplit(const vector<int>& arr, bool allowZero) {
	int n = (int) arr.size();
	int lo = allowZero ? 0 : 1;
	int hi = allowZero ? arr[0] : arr[0] - 1;
	if (hi < lo) {
		return 0;
	}
	vector<long long> dp(hi + 1, 0);
	for (int b = lo; b <= hi; b++) {
		dp[b] = 1;
	}
	for (int i = 1; i < n; i++) {
		int nhi = allowZero ? arr[i] : arr[i] - 1;
		if (nhi < lo) {
			return 0;
		}
		int d = arr[i] - arr[i - 1];
		vector<long long> pre(dp.size() + 1, 0);
		for (size_t j = 0; j < dp.size(); j++) {
			pre[j + 1] = (pre[j] + dp[j]) % SPLIT_MOD;
		}
		vector<long long> ndp(nhi + 1, 0);
		for (int b = lo; b <= nhi; b++) {
			// B 不降序：b' <= b；C 不升序：b' <= b - d
			// d >= 0 时后者更紧，d < 0 时前者更紧，所以两个都要取 min
			int upper = min(hi, min(b, b - d));
			if (upper >= lo) {
				ndp[b] = (pre[upper + 1] - pre[lo] + SPLIT_MOD) % SPLIT_MOD;
			}
		}
		dp.swap(ndp);
		hi = nhi;
	}
	long long total = 0;
	for (long long v : dp) {
		total = (total + v) % SPLIT_MOD;
	}
	return total;
}

// 小范围组合数 C(N,K) mod p（N、K 都很小，直接乘除再取模会溢出，用逐项乘 + 逆元）
static long long combModSmall(long long N, long long K, long long mod) {
	if (K < 0 || K > N) {
		return 0;
	}
	auto pw = [mod](long long x, long long p) {
		long long ans = 1;
		x %= mod;
		while (p > 0) {
			if (p & 1) {
				ans = ans * x % mod;
			}
			x = x * x % mod;
			p >>= 1;
		}
		return ans;
	};
	long long num = 1, den = 1;
	for (long long i = 1; i <= K; i++) {
		num = num * ((N - K + i) % mod) % mod;
		den = den * (i % mod) % mod;
	}
	return num * pw(den, mod - 2) % mod;
}

// 独立校验：N! mod p（p = 1e9+7，N < p）
static long long factMod(long long n) {
	long long ans = 1;
	for (long long i = 2; i <= n; i++) {
		ans = ans * (i % 1000000007LL) % 1000000007LL;
	}
	return ans;
}

static void testSplitWays1() {
	// 暴力对拍：ways1（枚举）vs dpSplit（DP）vs ways2（组合公式）
	for (g_case = 1; g_case <= 4000; g_case++) {
		int n = rnd(1, 6);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1, 12);
		}
		int got1 = Code04_SplitWays1::ways1(arr);
		long long gotDp = dpSplit(arr, false);
		int got2 = Code04_SplitWays1::ways2(arr);
		CHECK(got1 == (int) gotDp, "split1 brute vs dp");
		CHECK(got2 == (int) gotDp, "split1 formula vs dp");
	}
	// 中等规模：数值大一些，只对 dp 和公式
	for (g_case = 1; g_case <= 300; g_case++) {
		int n = rnd(1, 40);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1, 300);
		}
		long long gotDp = dpSplit(arr, false);
		CHECK(Code04_SplitWays1::ways2(arr) == (int) (gotDp % 1000000007LL),
				"split1 formula vs dp mid");
	}
	// 边界：n = 1，答案就是 A[0] - 1
	for (int v : { 1, 2, 3, 100, 10000000 }) {
		vector<int> arr = { v };
		g_case = v;
		CHECK(Code04_SplitWays1::ways2(arr) == v - 1, "split1 n=1");
	}
	// 边界：整体下降太狠，k <= 0，答案 0
	{
		vector<int> arr = { 5, 1 };
		CHECK(Code04_SplitWays1::ways2(arr) == 0, "split1 k<=0");
	}
	{
		vector<int> arr = { 1 };
		CHECK(Code04_SplitWays1::ways2(arr) == 0, "split1 A={1}");
	}
	{
		vector<int> arr(1000, 1);
		CHECK(Code04_SplitWays1::ways2(arr) == 0, "split1 all one");
	}
	// 大数值 + 小 n 的解析解：A 全等于 V 时，答案 = C(V + n - 2, n)
	// （k = V-1，C(k+n-1, n) = C(V+n-2, n)）
	for (int v : { 2, 3, 1000, 10000000 }) {
		for (int n = 2; n <= 5; n++) {
			vector<int> arr(n, v);
			long long want = combModSmall((long long) v + n - 2, n, 1000000007LL);
			g_case = v * 10 + n;
			CHECK(Code04_SplitWays1::ways2(arr) == (int) want, "split1 equal big V");
		}
	}
	// 最大数据：n = 10^7，全部 A[i] = 10^7
	// 用「答案 * K! * (N-K)! == N! (mod p)」这个独立不变量核对组合数
	{
		const int N = 10000000;
		const int V = 10000000;
		vector<int> arr(N, V);
		int got = Code04_SplitWays1::ways2(arr);
		long long p = 1000000007LL;
		long long bigN = (long long) (V - 1) + N - 1; // k + n - 1
		long long K = N;
		long long lhs = (long long) got % p;
		lhs = lhs * factMod(K) % p;
		lhs = lhs * factMod(bigN - K) % p;
		CHECK(lhs == factMod(bigN), "split1 n=1e7 invariant");
	}
	// 最大数据：n = 10^7，A 随机，跑得动且结果在 [0, MOD)
	{
		const int N = 10000000;
		vector<int> arr(N);
		for (int i = 0; i < N; i++) {
			arr[i] = rnd(1, 10000000);
		}
		int got = Code04_SplitWays1::ways2(arr);
		CHECK(got >= 0 && got < 1000000007, "split1 n=1e7 random range");
	}
}

// ============================================================
// 5. 分割的方法数（LeetCode 题意）Code04_SplitWays2
// ============================================================

static void testSplitWays2() {
	// 暴力对拍：dpSplit（0 可取）vs countOfPairs（组合公式）
	for (g_case = 1; g_case <= 4000; g_case++) {
		int n = rnd(1, 6);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1, 10);
		}
		long long gotDp = dpSplit(arr, true);
		int got = Code04_SplitWays2::countOfPairs(arr);
		CHECK(got == (int) (gotDp % 1000000007LL), "split2 formula vs dp");
	}
	// 中等规模
	for (g_case = 1; g_case <= 300; g_case++) {
		int n = rnd(1, 40);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1, 200);
		}
		long long gotDp = dpSplit(arr, true);
		CHECK(Code04_SplitWays2::countOfPairs(arr) == (int) (gotDp % 1000000007LL),
				"split2 formula vs dp mid");
	}
	// 边界：n = 1，答案就是 A[0] + 1
	for (int v : { 1, 2, 3, 1000 }) {
		vector<int> arr = { v };
		g_case = v;
		CHECK(Code04_SplitWays2::countOfPairs(arr) == v + 1, "split2 n=1");
	}
	// A 全等于 V：答案 = C(V + n, n)（k = V+1，C(k+n-1, n) = C(V+n, n)）
	for (int v : { 1, 2, 5, 1000, 10000000 }) {
		for (int n = 2; n <= 5; n++) {
			vector<int> arr(n, v);
			long long want = combModSmall((long long) v + n, n, 1000000007LL);
			g_case = v * 10 + n;
			CHECK(Code04_SplitWays2::countOfPairs(arr) == (int) want, "split2 equal big V");
		}
	}
	// 边界：k <= 0
	{
		vector<int> arr = { 1 };
		CHECK(Code04_SplitWays2::countOfPairs(arr) == 2, "split2 A={1}");
	}
	// 最大数据：n = 2000、A[i] <= 1000，用阶乘不变量核对
	{
		const int N = 2000;
		vector<int> arr(N);
		for (int i = 0; i < N; i++) {
			arr[i] = rnd(1, 1000);
		}
		int got = Code04_SplitWays2::countOfPairs(arr);
		long long p = 1000000007LL;
		int k = arr[0] + 1;
		for (int i = 1; i < N && k > 0; i++) {
			if (arr[i - 1] > arr[i]) {
				k -= arr[i - 1] - arr[i];
			}
		}
		if (k > 0) {
			long long bigN = (long long) k + N - 1;
			long long K = N;
			long long lhs = (long long) got % p;
			lhs = lhs * factMod(K) % p;
			lhs = lhs * factMod(bigN - K) % p;
			CHECK(lhs == factMod(bigN), "split2 n=2000 invariant");
		}
	}
}

int main() {
	ios::sync_with_stdio(false);
	cerr << "test pascal..." << endl;
	testPascal();
	cerr << "test calculate coefficients..." << endl;
	testCoefficient();
	cerr << "test combination number..." << endl;
	testCombinationNumber();
	cerr << "test split ways 1..." << endl;
	testSplitWays1();
	cerr << "test split ways 2..." << endl;
	testSplitWays2();
	cout << "all pass" << endl;
	return 0;
}