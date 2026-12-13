// ============================================================
// 第 139 集【扩展】裴蜀定理和扩展欧几里得算法  ·  tests
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe && .\tests.exe
// 覆盖：exgcd/逆元、裴蜀定理、Pagodas 博弈、均匀生成器、
//       同余方程、洗牌（暴力模拟 + 大边界交叉验证）
// ============================================================
#define NO_MAIN
#include "Exgcd.cpp"
#include "Code01_BezoutLemma.cpp"
#include "Code02_Pagodas.cpp"
#include "Code03_UniformGenerator.cpp"
#include "Code04_CongruenceEquation.cpp"
#include "Code05_ShuffleCards.cpp"

static int fails = 0;

static void check(bool ok, const string &msg) {
	if (!ok) {
		cout << "FAIL: " << msg << "\n";
		fails++;
	}
}

static long long bruteGcd(long long a, long long b) {
	return b == 0 ? a : bruteGcd(b, a % b);
}

// 独立实现的 exgcd（用 __int128 防溢出），用于交叉验证
static long long egcd128(long long a, long long b, long long &x, long long &y) {
	if (b == 0) {
		x = 1;
		y = 0;
		return a;
	}
	long long x1, y1;
	long long g = egcd128(b, a % b, x1, y1);
	x = y1;
	y = (long long)((__int128)x1 - (__int128)(a / b) * y1);
	return g;
}

static long long powmod128(long long a, long long b, long long mod) {
	long long r = 1 % mod;
	a %= mod;
	while (b > 0) {
		if (b & 1) {
			r = (long long)((__int128)r * a % mod);
		}
		a = (long long)((__int128)a * a % mod);
		b >>= 1;
	}
	return r;
}

// ---------- 1. exgcd 与逆元 ----------
static void testExgcd() {
	mt19937_64 rng(139139);
	for (int it = 0; it < 20000; it++) {
		long long a = rng() % 100000 + 1;
		long long b = rng() % 100000 + 1;
		Exgcd::exgcd(a, b);
		long long g = bruteGcd(a, b);
		check(Exgcd::d == g, "exgcd d 错 a=" + to_string(a) + " b=" + to_string(b));
		check(a * Exgcd::x + b * Exgcd::y == g,
			"exgcd 等式不成立 a=" + to_string(a) + " b=" + to_string(b));
	}
	// 费马小定理求逆元 vs exgcd 求逆元
	long long mod = 1000000007;
	for (int it = 0; it < 200; it++) {
		long long num = rng() % 1000000 + 1;
		Exgcd::exgcd(num, mod);
		long long inv = (Exgcd::x % mod + mod) % mod;
		check(inv == Exgcd::fermat(num, mod),
			"逆元两种算法不一致 num=" + to_string(num));
		check((long long)((__int128)inv * num % mod) == 1,
			"逆元乘积不为 1 num=" + to_string(num));
	}
	// 固定样例：220、170
	Exgcd::exgcd(220, 170);
	check(Exgcd::d == 10 && 220 * Exgcd::x + 170 * Exgcd::y == 10, "220/170 样例错");
	cout << "exgcd + 逆元 ok\n";
}

// ---------- 2. 裴蜀定理：暴力枚举系数 ----------
static long long bezoutBrute(const vector<long long> &a) {
	int n = (int)a.size();
	long long best = LLONG_MAX;
	vector<int> xi(n, 0);
	function<void(int, long long)> dfs = [&](int i, long long s) {
		if (i == n) {
			if (s > 0 && s < best) {
				best = s;
			}
			return;
		}
		for (int v = -20; v <= 20; v++) {
			dfs(i + 1, s + a[i] * v);
		}
	};
	dfs(0, 0);
	return best;
}

static void testBezout() {
	mt19937_64 rng(139001);
	for (int it = 0; it < 300; it++) {
		int n = (int)(rng() % 3) + 1;
		vector<long long> a(n);
		long long ans = 0;
		for (int i = 0; i < n; i++) {
			a[i] = (long long)(rng() % 9) + 1;
			ans = Code01_BezoutLemma::gcd((int)ans, (int)a[i]);
		}
		long long brute = bezoutBrute(a);
		check(brute == ans,
			"裴蜀暴力值不等于 gcd，ans=" + to_string(ans) + " brute=" + to_string(brute));
	}
	// 大边界：n=20，全是 10^5 附近的值，结果应为它们的 gcd
	int n = 20;
	vector<int> v(n);
	v[0] = 100000;
	v[1] = 99998;
	// 全部取偶数，gcd(100000, 99998) = 2 就是整体答案
	for (int i = 2; i < n; i++) {
		v[i] = 100000 - 2 * i;
	}
	int g = 0;
	for (int i = 0; i < n; i++) {
		g = Code01_BezoutLemma::gcd(g, v[i]);
	}
	check(g == 2, "大边界 gcd 应为 2");
	// 全是 1 时答案 1
	int one = 0;
	for (int i = 0; i < 20; i++) {
		one = Code01_BezoutLemma::gcd(one, 1);
	}
	check(one == 1, "全 1 答案应为 1");
	cout << "裴蜀定理 ok\n";
}

// ---------- 3. Pagodas：闭包 + 步数奇偶 ----------
static bool pagodasBrute(int n, int a, int b) {
	vector<char> in(n + 1, 0);
	in[a] = in[b] = 1;
	bool changed = true;
	while (changed) {
		changed = false;
		for (int j = 1; j <= n; j++) {
			if (!in[j]) {
				continue;
			}
			for (int k = j; k <= n; k++) {
				if (!in[k]) {
					continue;
				}
				if (j + k <= n && !in[j + k]) {
					in[j + k] = 1;
					changed = true;
				}
				int df = k - j;
				if (df >= 1 && !in[df]) {
					in[df] = 1;
					changed = true;
				}
			}
		}
	}
	int cnt = 0;
	for (int i = 1; i <= n; i++) {
		if (in[i]) {
			cnt++;
		}
	}
	// 去掉一开始就修好的 a、b 两座，剩下 cnt-2 步，先手走第 1、3、5... 步
	return ((cnt - 2) & 1) == 1;
}

static void testPagodas() {
	for (int n = 2; n <= 16; n++) {
		for (int a = 1; a <= n; a++) {
			for (int b = 1; b <= n; b++) {
				if (a == b) {
					continue;
				}
				bool brute = pagodasBrute(n, a, b);
				bool fast = ((n / Code02_Pagodas::gcd(a, b)) & 1) == 1;
				check(brute == fast, "Pagodas 不一致 n=" + to_string(n) + " a=" + to_string(a)
					+ " b=" + to_string(b));
			}
		}
	}
	mt19937_64 rng(5512);
	for (int it = 0; it < 2000; it++) {
		int n = (int)(rng() % 59) + 2;
		int a = (int)(rng() % n) + 1;
		int b = (int)(rng() % n) + 1;
		if (a == b) {
			continue;
		}
		bool brute = pagodasBrute(n, a, b);
		bool fast = ((n / Code02_Pagodas::gcd(a, b)) & 1) == 1;
		check(brute == fast, "Pagodas 随机不一致 n=" + to_string(n) + " a=" + to_string(a)
			+ " b=" + to_string(b));
	}
	// 大边界
	check(((20000 / Code02_Pagodas::gcd(20000, 10000)) & 1) == 0, "n=20000 a=20000 b=10000");
	cout << "Pagodas ok\n";
}

// ---------- 4. Uniform Generator ----------
static bool uniformBrute(int step, int mod) {
	vector<char> seen(mod, 0);
	int cur = 0, cnt = 0;
	while (!seen[cur]) {
		seen[cur] = 1;
		cnt++;
		cur = (cur + step) % mod;
	}
	return cnt == mod;
}

static void testUniform() {
	for (int step = 1; step <= 60; step++) {
		for (int mod = 1; mod <= 60; mod++) {
			bool brute = uniformBrute(step, mod);
			bool fast = Code03_UniformGenerator::gcd(step, mod) == 1;
			check(brute == fast, "Uniform 不一致 step=" + to_string(step) + " mod=" + to_string(mod));
		}
	}
	// 大边界：互质的两数 Good，不互质 Bad
	check(Code03_UniformGenerator::gcd(100000, 99991) == 1, "100000 与 99991 应互质");
	check(Code03_UniformGenerator::gcd(100000, 50000) != 1, "100000 与 50000 不应互质");
	cout << "均匀生成器 ok\n";
}

// ---------- 5. 同余方程 ----------
static long long solveCongruence(long long a, long long b) {
	Code04_CongruenceEquation::exgcd(a, b);
	return (Code04_CongruenceEquation::x % b + b) % b;
}

static void testCongruence() {
	for (long long a = 1; a <= 120; a++) {
		for (long long b = 2; b <= 120; b++) {
			if (bruteGcd(a, b) != 1) {
				continue;
			}
			long long brute = 0;
			for (long long x = 1; x < b; x++) {
				if (a * x % b == 1) {
					brute = x;
					break;
				}
			}
			long long fast = solveCongruence(a, b);
			check(brute == fast, "同余方程不一致 a=" + to_string(a) + " b=" + to_string(b));
		}
	}
	// 大边界：a、b 接近 2*10^9，用 __int128 独立验证
	mt19937_64 rng(1082);
	int done = 0;
	while (done < 200) {
		long long a = (long long)(rng() % 2000000000ULL) + 1;
		long long b = (long long)(rng() % 2000000000ULL) + 2;
		if (bruteGcd(a, b) != 1) {
			continue;
		}
		long long fast = solveCongruence(a, b);
		check(fast >= 1 && fast < b, "同余方程解越界 a=" + to_string(a) + " b=" + to_string(b));
		check((long long)((__int128)a * fast % b) == 1,
			"同余方程大边界验证失败 a=" + to_string(a) + " b=" + to_string(b));
		done++;
	}
	check(solveCongruence(3, 11) == 4, "3x≡1 (mod 11) 应得 4");
	cout << "同余方程 ok\n";
}

// ---------- 6. 洗牌 ----------
static long long shuffleBrute(long long n, long long m, long long l) {
	vector<long long> card(n), nxt(n);
	for (long long i = 0; i < n; i++) {
		card[i] = i + 1;
	}
	for (long long t = 0; t < m; t++) {
		long long h = n / 2;
		for (long long i = 0; i < h; i++) {
			nxt[2 * i] = card[h + i];
			nxt[2 * i + 1] = card[i];
		}
		card.swap(nxt);
	}
	return card[l - 1];
}

// 独立实现：2^m 的逆元用 __int128 快速幂 + 迭代 egcd
static long long shuffleIndependent(long long n, long long m, long long l) {
	long long mod = n + 1;
	long long p = powmod128(2, m, mod);
	long long x, y;
	egcd128(p, mod, x, y);
	long long inv = (x % mod + mod) % mod;
	return (long long)((__int128)inv * l % mod);
}

static void testShuffle() {
	for (long long n = 2; n <= 16; n += 2) {
		for (long long m = 0; m <= 7; m++) {
			for (long long l = 1; l <= n; l++) {
				long long brute = shuffleBrute(n, m, l);
				long long fast = Code05_ShuffleCards::compute(n, m, l);
				check(brute == fast, "洗牌不一致 n=" + to_string(n) + " m=" + to_string(m)
					+ " l=" + to_string(l) + " brute=" + to_string(brute) + " fast=" + to_string(fast));
			}
		}
	}
	// 原题样例思路自检：n=6 洗一次后 4 1 5 2 6 3
	check(shuffleBrute(6, 1, 1) == 4 && Code05_ShuffleCards::compute(6, 1, 1) == 4, "n=6 样例错");
	check(shuffleBrute(6, 3, 1) == 1 && Code05_ShuffleCards::compute(6, 3, 1) == 1, "洗回原样错");
	// 大边界：n = 10^10，m = 10^10
	long long n = 10000000000LL;
	long long m = 10000000000LL;
	long long ls[4] = {1, 2, n / 2, n};
	for (int i = 0; i < 4; i++) {
		long long fast = Code05_ShuffleCards::compute(n, m, ls[i]);
		long long indep = shuffleIndependent(n, m, ls[i]);
		check(fast == indep, "洗牌大边界两种实现不一致 l=" + to_string(ls[i]));
		check(fast >= 1 && fast <= n, "洗牌大边界结果越界 l=" + to_string(ls[i]));
	}
	// m = 0 时位置 l 就是牌面 l
	for (long long l = 1; l <= 6; l++) {
		check(Code05_ShuffleCards::compute(6, 0, l) == l, "m=0 应保持不变 l=" + to_string(l));
	}
	cout << "洗牌 ok\n";
}

int main() {
	ios::sync_with_stdio(false);
	cout << "开始测试 class139 ...\n";
	testExgcd();
	testBezout();
	testPagodas();
	testUniform();
	testCongruence();
	testShuffle();
	if (fails == 0) {
		cout << "all pass\n";
		return 0;
	}
	cout << "共 " << fails << " 处失败\n";
	return 1;
}