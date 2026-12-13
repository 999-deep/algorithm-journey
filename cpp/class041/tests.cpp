// ============================================================
// 第 041 集【必备】最大公约数、同余原理  ·  tests.cpp
// 本集三题的对拍 / 边界测试：
//   1) Code01_GcdAndLcm        gcd 暴力对拍 + lcm 恒等式
//   2) Code02_NthMagicalNumber 小数据暴力 + 大边界不变量
//   3) Code03_SameMod          f1(BigInteger 精确) vs f2(同余) + __int128 独立参考
// 编译：g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp
// 注意：64 位整数一律用 long long（Windows 的 long 只有 32 位）
// ============================================================
#define NO_MAIN
#include "Code01_GcdAndLcm.cpp"
#include "Code02_NthMagicalNumber.cpp"
#include "Code03_SameMod.cpp"

#include <random>

static int failures = 0;

static void expectTrue(bool ok, const string &what) {
	if (!ok) {
		failures++;
		cout << "FAIL : " << what << endl;
	}
}

// ------------------------------------------------------------
// 1) gcd / lcm
// ------------------------------------------------------------
static long long gcdBrute(long long a, long long b) {
	// 0 和 x 的最大公约数按定义是 x（gcd(0,0) 记 0），循环枚举会漏掉这种情况
	if (a == 0) {
		return b;
	}
	if (b == 0) {
		return a;
	}
	long long g = 1;
	for (long long i = 1; i <= min(a, b); i++) {
		if (a % i == 0 && b % i == 0) {
			g = i;
		}
	}
	return g;
}

static void testGcdLcm() {
	for (long long a = 0; a <= 200; a++) {
		for (long long b = 0; b <= 200; b++) {
			long long g = Code01_GcdAndLcm::gcd(a, b);
			if (a == 0 && b == 0) {
				expectTrue(g == 0, "gcd(0,0) 应为 0");
			} else {
				expectTrue(g == gcdBrute(a, b), "gcd 暴力对拍 a=" + to_string(a) + " b=" + to_string(b));
			}
			// gcd 交换律
			expectTrue(g == Code01_GcdAndLcm::gcd(b, a), "gcd 交换律");
			if (a != 0 && b != 0) {
				// lcm 恒等式：lcm * gcd == a * b；用 __int128 防溢出
				__int128 l = Code01_GcdAndLcm::lcm(a, b);
				expectTrue(l * g == (__int128) a * b, "lcm * gcd == a * b");
			}
		}
	}
	// 0 参与的边界：lcm(0, x) = 0，gcd(0, x) = x
	expectTrue(Code01_GcdAndLcm::gcd(0, 123456789LL) == 123456789LL, "gcd(0,x)");
	expectTrue(Code01_GcdAndLcm::lcm(0, 123456789LL) == 0, "lcm(0,x)");
	// 大数：先除后乘不溢出，结果贴着 10^18 也正确
	long long big = 1000000000LL, big2 = 999999937LL;
	expectTrue(Code01_GcdAndLcm::gcd(big, big2) == 1, "大数 gcd");
	expectTrue(Code01_GcdAndLcm::lcm(big, big2) == big * big2, "大数 lcm = 乘积（互素）");
	// 常见值
	expectTrue(Code01_GcdAndLcm::gcd(1071, 462) == 21, "gcd(1071,462) = 21");
	expectTrue(Code01_GcdAndLcm::lcm(4, 6) == 12, "lcm(4,6) = 12");
	// int 范围内的极限：lcm 先除后乘，a * b 会溢出的那一对
	long long x = 1000000000LL, y = 1000000000LL;
	expectTrue(Code01_GcdAndLcm::lcm(x, y) == 1000000000LL, "lcm(1e9,1e9) = 1e9");
	cout << "gcd / lcm 对拍 ok" << endl;
}

// ------------------------------------------------------------
// 2) 第 n 个神奇数字
// ------------------------------------------------------------
// 暴力：从 1 往上数，第 n 个被 a 或 b 整除的数
static long long magicalBrute(int n, int a, int b) {
	long long cnt = 0;
	for (long long x = 1;; x++) {
		if (x % a == 0 || x % b == 0) {
			if (++cnt == n) {
				return x;
			}
		}
	}
}

// 独立参考：自己二分一遍（和题目实现分开写，边界也用 l + (r - l) / 2）
static long long magicalBinary(int n, int a, int b) {
	long long l = 1, r = (long long) n * min(a, b), ans = r;
	long long lcmAB = Code01_GcdAndLcm::lcm(a, b);
	while (l <= r) {
		long long m = l + (r - l) / 2;
		if (m / a + m / b - m / lcmAB >= n) {
			ans = m;
			r = m - 1;
		} else {
			l = m + 1;
		}
	}
	return ans;
}

static void testNthMagicalNumber() {
	const int MOD = 1000000007;
	// 小数据暴力对拍
	for (int a = 1; a <= 12; a++) {
		for (int b = 1; b <= 12; b++) {
			for (int n = 1; n <= 60; n++) {
				long long want = magicalBrute(n, a, b);
				int got = Code02_NthMagicalNumber::nthMagicalNumber(n, a, b);
				expectTrue(got == (int) (want % MOD),
					"nthMagical a=" + to_string(a) + " b=" + to_string(b) + " n=" + to_string(n));
			}
		}
	}
	// 大边界：n 到 1e9、a / b 到 4e4（LeetCode 878 的数据上限）
	// 答案本身可能超过模数，只比「模完的值」；原始答案另用不变量验证
	int cases[][3] = {
		{1000000000, 1, 1},
		{1000000000, 39999, 40000},
		{1000000000, 40000, 40000},
		{1000000000, 1, 40000},
		{999999999, 2, 3},
		{1000000000, 4, 6},
	};
	for (auto &c : cases) {
		int n = c[0], a = c[1], b = c[2];
		long long raw = magicalBinary(n, a, b);
		int got = Code02_NthMagicalNumber::nthMagicalNumber(n, a, b);
		expectTrue(got == (int) (raw % MOD),
			"nthMagical 大边界 n=" + to_string(n) + " a=" + to_string(a) + " b=" + to_string(b));
		// 不变量：raw 必须是神奇数，且它前面正好有 n-1 个神奇数
		expectTrue(raw % a == 0 || raw % b == 0, "大边界答案本身必须是 a 或 b 的倍数");
		long long lcmAB = Code01_GcdAndLcm::lcm(a, b);
		expectTrue(raw / a + raw / b - raw / lcmAB == n, "大边界答案的计数 == n");
		long long pre = raw - 1;
		expectTrue(pre / a + pre / b - pre / lcmAB == n - 1, "大边界答案前一个数的计数 == n-1");
	}
	// a == b 时第 n 个就是 n * a
	for (int a = 1; a <= 50; a++) {
		expectTrue(Code02_NthMagicalNumber::nthMagicalNumber(37, a, a) == (int) (37LL * a % MOD), "a == b 特例");
	}
	// n = 1、a = 1 的退化情况：答案就是 1
	expectTrue(Code02_NthMagicalNumber::nthMagicalNumber(1, 1, 1) == 1, "n=1,a=b=1");
	cout << "第 n 个神奇数字 对拍 + 大边界 ok" << endl;
}

// ------------------------------------------------------------
// 3) 同余原理：f1（精确）vs f2（边算边取模）
// ------------------------------------------------------------
// 独立参考：|a|,|b|,|c|,|d| <= 2^61 时，中间量不超过 2^125，__int128 装得下
static int ref128(long long a, long long b, long long c, long long d, int mod) {
	__int128 v = ((__int128) a + b) * ((__int128) c - d) + (__int128) a * c - (__int128) b * d;
	__int128 m = mod;
	__int128 r = v % m;
	if (r < 0) {
		r += m;
	}
	return (int) r;
}

static void testSameMod() {
	const int MOD = 1000000007;
	// 手算例子：(1+2)*(3-4) + (1*3 - 2*4) = 3*(-1) + (3-8) = -3 - 5 = -8 -> MOD-8
	expectTrue(Code03_SameMod::f1(1, 2, 3, 4, MOD) == MOD - 8, "f1 负数取模");
	expectTrue(Code03_SameMod::f2(1, 2, 3, 4, MOD) == MOD - 8, "f2 负数取模");

	mt19937_64 rng(20241211);
	// (a) 小值全符号穷举：a,b,c,d 取 -4..4，f1 必须和 __int128 参考一致
	for (long long a = -4; a <= 4; a++) {
		for (long long b = -4; b <= 4; b++) {
			for (long long c = -4; c <= 4; c++) {
				for (long long d = -4; d <= 4; d++) {
					expectTrue(Code03_SameMod::f1(a, b, c, d, MOD) == ref128(a, b, c, d, MOD),
						"f1 小值穷举 a=" + to_string(a) + " b=" + to_string(b) +
						" c=" + to_string(c) + " d=" + to_string(d));
				}
			}
		}
	}
	// (b) 中等值（|v| <= 2^61，正负都有）：f1 与 __int128 参考对拍，中间量到 2^124 量级
	const long long LIM = 1LL << 61;
	const unsigned long long SPAN = 2ULL * (unsigned long long) LIM + 1ULL;
	for (int i = 0; i < 20000; i++) {
		long long a = (long long) (rng() % SPAN) - LIM;
		long long b = (long long) (rng() % SPAN) - LIM;
		long long c = (long long) (rng() % SPAN) - LIM;
		long long d = (long long) (rng() % SPAN) - LIM;
		expectTrue(Code03_SameMod::f1(a, b, c, d, MOD) == ref128(a, b, c, d, MOD), "f1 中值对拍");
	}
	// (c) 全范围（0 ~ 2^63-1）随机：f1 vs f2，复刻原 java main 的做法
	for (int i = 0; i < 100000; i++) {
		long long a = Code03_SameMod::random();
		long long b = Code03_SameMod::random();
		long long c = Code03_SameMod::random();
		long long d = Code03_SameMod::random();
		expectTrue(Code03_SameMod::f1(a, b, c, d, MOD) == Code03_SameMod::f2(a, b, c, d, MOD), "f1 vs f2 全范围");
	}
	// (d) 四项同时取反不变性：((a+b)(c-d) + ac - bd) 在这个变换下不变
	for (int i = 0; i < 20000; i++) {
		long long a = Code03_SameMod::random(), b = Code03_SameMod::random();
		long long c = Code03_SameMod::random(), d = Code03_SameMod::random();
		long long u = Code03_SameMod::f1(a, b, c, d, MOD);
		long long v = Code03_SameMod::f1(-a, -b, -c, -d, MOD);
		expectTrue(u == v, "f1 四项同时取反不变");
	}
	// (e) long long 极值：(a,a,a,a) 时 (c-d) 与 (ac-bd) 都是 0，结果必为 0
	expectTrue(Code03_SameMod::f1(LLONG_MAX, LLONG_MAX, LLONG_MAX, LLONG_MAX, MOD) == 0, "f1 LLONG_MAX 对角");
	expectTrue(Code03_SameMod::f1(LLONG_MIN, LLONG_MIN, LLONG_MIN, LLONG_MIN, MOD) == 0, "f1 LLONG_MIN 对角");
	// (f) 返回范围必须落在 [0, mod)
	for (int i = 0; i < 20000; i++) {
		int r = Code03_SameMod::f1(Code03_SameMod::random(), Code03_SameMod::random(),
			Code03_SameMod::random(), Code03_SameMod::random(), MOD);
		expectTrue(r >= 0 && r < MOD, "f1 返回值在 [0,mod)");
	}
	cout << "同余原理 f1 / f2 对拍 + 极值 ok" << endl;
}

int main() {
	testGcdLcm();
	testNthMagicalNumber();
	testSameMod();
	if (failures == 0) {
		cout << "all pass" << endl;
		return 0;
	}
	cout << "failures : " << failures << endl;
	return 1;
}