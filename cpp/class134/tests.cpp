// ============================================================
// class134 测试：高斯消元解决异或方程组
//   Code01 : 小数据 2^n 暴力对拍 + 秩公式独立实现（最大 n=300 交叉验证）
//   Code02 : 小数据 2^n 暴力 + 标记法独立实现（n=35 边界交叉验证）
//   Code03 : 小数据「逐个前缀暴力数解」对拍 + 最大 n=1000,m=2000 独立实现
//   ShowDetails : 解的个数对拍 + 回代验证
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_GaussEor.cpp"
#include "Code02_MinimumOperations.cpp"
#include "Code03_AlienInsectLegs.cpp"
#include "ShowDetails.cpp"

static mt19937_64 rng(0x5DEECE66DULL);
static int g_fail = 0;

static int randInt(int lo, int hi) {
	return (int)uniform_int_distribution<long long>(lo, hi)(rng);
}

static void fail(const string& s) {
	cout << "FAIL: " << s << "\n";
	g_fail++;
}

// ============================================================
// Code01_GaussEor
// ============================================================
// 暴力：枚举所有非空子集，把每个数的质因子出现次数奇偶压成 bitset<303>，
// 子集内异或为 0 就是完全平方数
static int bruteCode01(const vector<long long>& a) {
	int n = (int)a.size();
	vector<bitset<303>> e(n);
	for (int i = 0; i < n; i++) {
		long long x = a[i];
		for (int k = 1; k <= Code01_GaussEor::cnt; k++) {
			int p = Code01_GaussEor::prime[k];
			bool odd = false;
			while (x % p == 0) {
				x /= p;
				odd = !odd;
			}
			if (odd) {
				e[i].set(k - 1);
			}
		}
		if (x != 1) {
			fail("bruteCode01: 数字含 >2000 的质因子，生成器有误");
		}
	}
	int N = 1 << n;
	vector<bitset<303>> par(N);
	par[0].reset();
	int total = 0;
	for (int mask = 1; mask < N; mask++) {
		int lb = mask & (-mask);
		int i = __builtin_ctz((unsigned)mask);
		par[mask] = par[mask ^ lb] ^ e[i];
		if (par[mask].none()) {
			total++;
		}
	}
	return total;
}

// 独立实现：异或方程组的解数 = 2^(n - rank(A)) - 1（A 的列是每个数的质因子奇偶向量）
static int indepCode01(const vector<long long>& a) {
	int n = (int)a.size();
	vector<bitset<303>> basis(303);
	int rank = 0;
	for (int i = 0; i < n; i++) {
		bitset<303> v;
		long long x = a[i];
		for (int k = 1; k <= Code01_GaussEor::cnt; k++) {
			int p = Code01_GaussEor::prime[k];
			bool odd = false;
			while (x % p == 0) {
				x /= p;
				odd = !odd;
			}
			if (odd) {
				v.set(k - 1);
			}
		}
		for (int b = 302; b >= 0; b--) {
			if (!v.test(b)) {
				continue;
			}
			if (basis[b].none()) {
				basis[b] = v;
				rank++;
				break;
			}
			v ^= basis[b];
		}
	}
	long long res = 1;
	for (int i = 0; i < n - rank; i++) {
		res = res * 2 % Code01_GaussEor::MOD;
	}
	return (int)((res - 1 + Code01_GaussEor::MOD) % Code01_GaussEor::MOD);
}

static int solveCode01(const vector<long long>& a) {
	Code01_GaussEor::n = (int)a.size();
	for (int i = 1; i <= Code01_GaussEor::n; i++) {
		Code01_GaussEor::arr[i] = a[i - 1];
	}
	return Code01_GaussEor::compute();
}

// 生成质因子都不超过 2000 的数（题目保证的性质），偶尔给 1
static long long genSmooth() {
	long long x = 1;
	int times = randInt(1, 8);
	for (int t = 0; t < times; t++) {
		int p = Code01_GaussEor::prime[randInt(1, Code01_GaussEor::cnt)];
		while (randInt(0, 3) > 0 && x <= 1000000000000000000LL / p) {
			x *= p;
		}
	}
	return x;
}

static void testCode01() {
	cout << "[Code01] ...\n";
	Code01_GaussEor::prepare();
	if (Code01_GaussEor::cnt != 303) {
		fail("2000 以内质数个数应为 303，实际 " + to_string(Code01_GaussEor::cnt));
	}
	// 固定小样例
	{
		struct {
			vector<long long> a;
			int want;
		} cases[] = {
			{{1}, 1},
			{{4}, 1},
			{{2}, 0},
			{{2, 2}, 1},
			{{2, 3, 6}, 1},        // 只有 {2,3,6} 乘积 36
			{{1, 1}, 3},           // 三个非空子集乘积都是 1
			{{4, 9, 36}, 7},       // 7 个非空子集的乘积全是平方数
			{{1000000000000000000LL}, 1}, // 10^18 = (2*5)^18，指数偶
		};
		for (auto& c : cases) {
			int b = bruteCode01(c.a);
			int s = solveCode01(c.a);
			int d = indepCode01(c.a);
			if (b != c.want || s != c.want || d != c.want) {
				fail("Code01 固定样例 n=" + to_string(c.a.size()) + " brute=" + to_string(b)
					+ " solve=" + to_string(s) + " indep=" + to_string(d) + " want=" + to_string(c.want));
			}
		}
	}
	// 小数据随机对拍
	for (int tc = 0; tc < 300; tc++) {
		int n = randInt(1, 12);
		vector<long long> a(n);
		for (int i = 0; i < n; i++) {
			if (i > 0 && randInt(0, 4) == 0) {
				a[i] = a[i - 1];          // 制造重复值
			} else if (randInt(0, 9) == 0) {
				a[i] = 1;                 // 制造 1
			} else {
				a[i] = genSmooth();
			}
		}
		int b = bruteCode01(a);
		int s = solveCode01(a);
		int d = indepCode01(a);
		if (b != s || s != d) {
			fail("Code01 随机对拍 tc=" + to_string(tc) + " n=" + to_string(n)
				+ " brute=" + to_string(b) + " solve=" + to_string(s) + " indep=" + to_string(d));
		}
	}
	// 中等规模：暴力不行，用秩公式独立实现交叉验证
	for (int tc = 0; tc < 30; tc++) {
		int n = randInt(13, 80);
		vector<long long> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (randInt(0, 9) == 0) ? 1 : genSmooth();
		}
		int s = solveCode01(a);
		int d = indepCode01(a);
		if (s != d) {
			fail("Code01 中规模交叉验证 tc=" + to_string(tc) + " n=" + to_string(n)
				+ " solve=" + to_string(s) + " indep=" + to_string(d));
		}
	}
	// 最大边界 n=300
	for (int tc = 0; tc < 5; tc++) {
		int n = 300;
		vector<long long> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (randInt(0, 9) == 0) ? 1 : genSmooth();
		}
		int s = solveCode01(a);
		int d = indepCode01(a);
		if (s != d) {
			fail("Code01 最大边界 n=300 tc=" + to_string(tc) + " solve=" + to_string(s)
				+ " indep=" + to_string(d));
		}
		if (s < 0 || s >= Code01_GaussEor::MOD) {
			fail("Code01 答案越界: " + to_string(s));
		}
	}
	// n=300 全 1：答案应为 2^300 - 1
	{
		vector<long long> a(300, 1);
		int s = solveCode01(a);
		int d = indepCode01(a);
		if (s != d) {
			fail("Code01 n=300 全 1: solve=" + to_string(s) + " indep=" + to_string(d));
		}
	}
	// 状态可复用性：同一输入连跑两次结果一致（矩阵有正确清零）
	{
		vector<long long> a;
		for (int i = 0; i < 20; i++) {
			a.push_back(genSmooth());
		}
		int s1 = solveCode01(a);
		int s2 = solveCode01(a);
		if (s1 != s2) {
			fail("Code01 compute() 未正确重置状态");
		}
	}
}

// ============================================================
// Code02_MinimumOperations
// ============================================================
static int solveCode02(int n, const vector<pair<int, int>>& edges) {
	using C = Code02_MinimumOperations;
	C::n = n;
	C::prepare();
	for (auto& e : edges) {
		C::mat[e.first][e.second] = 1;
		C::mat[e.second][e.first] = 1;
	}
	C::gauss(n);
	int sign = 1;
	for (int i = 1; i <= n; i++) {
		if (C::mat[i][i] == 0) {
			sign = 0;
			break;
		}
	}
	if (sign == 1) {
		int ans = 0;
		for (int i = 1; i <= n; i++) {
			if (C::mat[i][n + 1] == 1) {
				ans++;
			}
		}
		return ans;
	}
	C::ans = n;
	C::dfs(n, 0);
	return C::ans;
}

// 暴力：枚举所有操作集合（n <= 18）
static int bruteCode02(int n, const vector<pair<int, int>>& edges) {
	vector<unsigned> mask(n, 0);
	for (int i = 0; i < n; i++) {
		mask[i] |= 1u << i;
	}
	for (auto& e : edges) {
		mask[e.first - 1] |= 1u << (e.second - 1);
		mask[e.second - 1] |= 1u << (e.first - 1);
	}
	unsigned full = (n >= 32) ? 0xFFFFFFFFu : ((1u << n) - 1);
	int best = INT_MAX;
	unsigned lim = 1u << n;
	for (unsigned s = 0; s < lim; s++) {
		unsigned st = 0;
		int c = 0;
		for (int i = 0; i < n; i++) {
			if ((s >> i) & 1u) {
				st ^= mask[i];
				c++;
			}
		}
		if (st == full && c < best) {
			best = c;
		}
	}
	return best; // INT_MAX = 无解
}

// 独立实现：按「列主元 + 自由元枚举」的高斯消元，最小权值解
static int indepCode02(int n, const vector<pair<int, int>>& edges) {
	vector<unsigned long long> rows(n, 0);
	for (int i = 0; i < n; i++) {
		rows[i] = (1ULL << i) | (1ULL << n); // 系数位 i，第 n 位是右端
	}
	for (auto& e : edges) {
		rows[e.first - 1] |= 1ULL << (e.second - 1);
		rows[e.second - 1] |= 1ULL << (e.first - 1);
	}
	vector<int> pivotCol;
	int r = 0;
	for (int c = 0; c < n && r < n; c++) {
		int p = -1;
		for (int i = r; i < n; i++) {
			if ((rows[i] >> c) & 1ULL) {
				p = i;
				break;
			}
		}
		if (p < 0) {
			continue;
		}
		std::swap(rows[r], rows[p]);
		for (int i = 0; i < n; i++) {
			if (i != r && ((rows[i] >> c) & 1ULL)) {
				rows[i] ^= rows[r];
			}
		}
		pivotCol.push_back(c);
		r++;
	}
	for (int i = r; i < n; i++) {
		if ((rows[i] >> n) & 1ULL) {
			return -1; // 无解
		}
	}
	vector<int> freeCols;
	{
		vector<bool> isPivot(n, false);
		for (int c : pivotCol) {
			isPivot[c] = true;
		}
		for (int c = 0; c < n; c++) {
			if (!isPivot[c]) {
				freeCols.push_back(c);
			}
		}
	}
	vector<int> x(n, 0);
	int best = INT_MAX;
	function<void(int, int)> rec = [&](int idx, int cnt) {
		if (cnt >= best) {
			return;
		}
		if (idx == (int)freeCols.size()) {
			int total = cnt;
			for (int k = 0; k < (int)pivotCol.size(); k++) {
				int val = (int)((rows[k] >> n) & 1ULL);
				for (int j : freeCols) {
					if ((rows[k] >> j) & 1ULL) {
						val ^= x[j];
					}
				}
				total += val;
			}
			best = min(best, total);
			return;
		}
		x[freeCols[idx]] = 0;
		rec(idx + 1, cnt);
		x[freeCols[idx]] = 1;
		rec(idx + 1, cnt + 1);
	};
	rec(0, 0);
	return best;
}

static void testCode02() {
	cout << "[Code02] ...\n";
	// 固定样例
	{
		// n=3 三角形：A = J，一个操作即可点亮全部
		vector<pair<int, int>> e = {{1, 2}, {1, 3}, {2, 3}};
		if (solveCode02(3, e) != 1) {
			fail("Code02 三角形应为 1，实际 " + to_string(solveCode02(3, e)));
		}
		if (bruteCode02(3, e) != 1 || indepCode02(3, e) != 1) {
			fail("Code02 三角形暴力/独立实现不为 1");
		}
		// n=1 无边：必须操作自己
		if (solveCode02(1, {}) != 1) {
			fail("Code02 n=1 无边应为 1");
		}
		// n=2 一条边：(1,0)->op1 后 (1,1) 或 op2 同理，最少 1
		vector<pair<int, int>> e2 = {{1, 2}};
		if (solveCode02(2, e2) != 1) {
			fail("Code02 一条边应为 1");
		}
	}
	// 小数据随机对拍 n <= 14
	int compared = 0;
	for (int tc = 0; tc < 400; tc++) {
		int n = randInt(1, 14);
		vector<pair<int, int>> edges;
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				if (randInt(0, 99) < 45) {
					edges.push_back({i, j});
				}
			}
		}
		int b = bruteCode02(n, edges);
		int s = solveCode02(n, edges);
		int d = indepCode02(n, edges);
		if (b == INT_MAX) {
			continue; // 无解的情况题目不会给，跳过
		}
		compared++;
		if (b != s || s != d) {
			fail("Code02 随机对拍 tc=" + to_string(tc) + " n=" + to_string(n)
				+ " brute=" + to_string(b) + " solve=" + to_string(s) + " indep=" + to_string(d));
		}
	}
	if (compared < 200) {
		fail("Code02 可对拍用例太少: " + to_string(compared));
	}
	// n = 18 边界再抽几个
	for (int tc = 0; tc < 3; tc++) {
		int n = 18;
		vector<pair<int, int>> edges;
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				if (randInt(0, 99) < 60) {
					edges.push_back({i, j});
				}
			}
		}
		int b = bruteCode02(n, edges);
		if (b == INT_MAX) {
			continue;
		}
		int s = solveCode02(n, edges);
		int d = indepCode02(n, edges);
		if (b != s || s != d) {
			fail("Code02 n=18 对拍失败 tc=" + to_string(tc) + " brute=" + to_string(b)
				+ " solve=" + to_string(s) + " indep=" + to_string(d));
		}
	}
	// n = 35 最大边界：K35（m=595）、完全无边、随机稠密 / 稀疏、链、环、星
	{
		int n = 35;
		vector<pair<int, int>> k35;
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				k35.push_back({i, j});
			}
		}
		if ((int)k35.size() != 595) {
			fail("K35 边数不是 595");
		}
		int a1 = solveCode02(n, k35), b1 = indepCode02(n, k35);
		if (a1 != b1) {
			fail("K35: solve=" + to_string(a1) + " indep=" + to_string(b1));
		}
		int a2 = solveCode02(n, {}), b2 = indepCode02(n, {});
		if (a2 != b2 || a2 != n) {
			fail("n=35 无边: solve=" + to_string(a2) + " indep=" + to_string(b2));
		}
		vector<pair<int, int>> path, cycle, star;
		for (int i = 1; i < n; i++) {
			path.push_back({i, i + 1});
		}
		cycle = path;
		cycle.push_back({n, 1});
		for (int i = 2; i <= n; i++) {
			star.push_back({1, i});
		}
		vector<vector<pair<int, int>>> more = {path, cycle, star};
		for (int t = 0; t < (int)more.size(); t++) {
			int a = solveCode02(n, more[t]);
			int b = indepCode02(n, more[t]);
			if (a != b) {
				fail("n=35 结构图 " + to_string(t) + ": solve=" + to_string(a) + " indep=" + to_string(b));
			}
		}
		for (int tc = 0; tc < 10; tc++) {
			vector<pair<int, int>> edges;
			int p = randInt(5, 95);
			for (int i = 1; i <= n; i++) {
				for (int j = i + 1; j <= n; j++) {
					if (randInt(0, 99) < p) {
						edges.push_back({i, j});
					}
				}
			}
			int a = solveCode02(n, edges);
			int b = indepCode02(n, edges);
			if (b < 0) {
				continue; // 随机图可能无解，题目保证有解，跳过
			}
			if (a != b) {
				fail("n=35 随机图 tc=" + to_string(tc) + ": solve=" + to_string(a) + " indep=" + to_string(b));
			}
			if (a < 0 || a > n) {
				fail("n=35 答案越界: " + to_string(a));
			}
		}
	}
}

// ============================================================
// Code03_AlienInsectLegs
// ============================================================
struct C3Res {
	bool det = false;
	int need = 0;
	vector<int> x;
};

static C3Res solveCode03(int n, int m, const vector<string>& rows, const vector<int>& rhs) {
	using C = Code03_AlienInsectLegs;
	int s = max(n, m);
	for (int i = 1; i <= s + 1; i++) {
		for (int k = 0; k < C::MAXM; k++) {
			C::mat[i][k] = 0;
		}
	}
	for (int i = 1; i <= m; i++) {
		for (int j = 1; j <= n; j++) {
			C::set(i, j, rows[i - 1][j - 1] - '0');
		}
		C::set(i, s + 1, rhs[i - 1]);
	}
	C::n = n;
	C::m = m;
	C::s = s;
	C::gauss(s);
	C3Res res;
	for (int i = 1; i <= n; i++) {
		if (C::get(i, i) == 0) {
			res.det = false;
			return res;
		}
	}
	res.det = true;
	res.need = C::need;
	res.x.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		res.x[i] = C::get(i, s + 1);
	}
	return res;
}

// 暴力：对每个前缀 k，枚举 2^n 个赋值数解，第一个恰有 1 解的 k 就是答案
static bool bruteCode03(int n, int m, const vector<string>& rows, const vector<int>& rhs,
	int& need, vector<int>& x) {
	for (int k = 1; k <= m; k++) {
		int cntSol = 0;
		vector<int> sol;
		for (int mask = 0; mask < (1 << n); mask++) {
			bool ok = true;
			for (int e = 0; e < k && ok; e++) {
				int par = 0;
				for (int j = 0; j < n; j++) {
					if (rows[e][j] == '1' && ((mask >> j) & 1)) {
						par ^= 1;
					}
				}
				if (par != rhs[e]) {
					ok = false;
				}
			}
			if (ok) {
				cntSol++;
				if (cntSol > 1) {
					break;
				}
				sol.assign(n, 0);
				for (int j = 0; j < n; j++) {
					sol[j] = (mask >> j) & 1;
				}
			}
		}
		if (cntSol == 1) {
			need = k;
			x = sol;
			return true;
		}
	}
	return false;
}

// 独立实现：bitset 增量求秩找最小 k，再对前 k 行高斯消元求唯一解
static bool indepCode03(int n, int m, const vector<string>& rows, const vector<int>& rhs,
	int& need, vector<int>& x) {
	static bitset<1005> base[1005];
	static bitset<1005> keep[2005]; // m 最多 2000 行，need 可能大于 n
	static bitset<1005> mm[2005];
	for (int i = 0; i < n; i++) {
		base[i].reset();
	}
	int rank = 0;
	need = -1;
	for (int k = 0; k < m; k++) {
		bitset<1005> v;
		for (int j = 0; j < n; j++) {
			if (rows[k][j] == '1') {
				v.set(j);
			}
		}
		if (rhs[k]) {
			v.set(n);
		}
		keep[k] = v;
		for (int b = n - 1; b >= 0; b--) {
			if (!v.test(b)) {
				continue;
			}
			if (base[b].none()) {
				base[b] = v;
				rank++;
				break;
			}
			v ^= base[b];
		}
		if (rank == n) {
			need = k + 1;
			break;
		}
	}
	if (need < 0) {
		return false;
	}
	for (int i = 0; i < need; i++) {
		mm[i] = keep[i];
	}
	x.assign(n + 1, 0);
	vector<int> pivotRow(n, -1);
	int r = 0;
	for (int c = 0; c < n && r < need; c++) {
		int p = -1;
		for (int i = r; i < need; i++) {
			if (mm[i].test(c)) {
				p = i;
				break;
			}
		}
		if (p < 0) {
			continue;
		}
		std::swap(mm[r], mm[p]);
		for (int i = 0; i < need; i++) {
			if (i != r && mm[i].test(c)) {
				mm[i] ^= mm[r];
			}
		}
		pivotRow[c] = r;
		r++;
	}
	// 必须等全部列消完之后再读右端，否则后面列的消元会改掉前面的右端值
	for (int c = 0; c < n; c++) {
		if (pivotRow[c] >= 0) {
			x[c + 1] = mm[pivotRow[c]].test(n) ? 1 : 0;
		}
	}
	return true;
}

static void testCode03() {
	cout << "[Code03] ...\n";
	// 小数据随机对拍：先取一个真解，再按真解生成一致的方程
	for (int tc = 0; tc < 400; tc++) {
		int n = randInt(1, 6);
		int m = randInt(1, 10);
		vector<int> trueX(n);
		for (int j = 0; j < n; j++) {
			trueX[j] = randInt(0, 1);
		}
		vector<string> rows(m);
		vector<int> rhs(m);
		for (int e = 0; e < m; e++) {
			string s(n, '0');
			for (int j = 0; j < n; j++) {
				s[j] = (randInt(0, 3) == 0) ? '1' : '0'; // 稀疏一点，制造多次确定
			}
			rows[e] = s;
			int par = 0;
			for (int j = 0; j < n; j++) {
				if (s[j] == '1' && trueX[j]) {
					par ^= 1;
				}
			}
			rhs[e] = par;
		}
		C3Res r = solveCode03(n, m, rows, rhs);
		int bNeed;
		vector<int> bX;
		bool bDet = bruteCode03(n, m, rows, rhs, bNeed, bX);
		if (bDet != r.det) {
			fail("Code03 可解性不一致 tc=" + to_string(tc) + " n=" + to_string(n)
				+ " m=" + to_string(m) + " brute=" + to_string((int)bDet)
				+ " solve=" + to_string((int)r.det));
			continue;
		}
		if (bDet) {
			if (bNeed != r.need) {
				fail("Code03 need 不一致 tc=" + to_string(tc) + " brute=" + to_string(bNeed)
					+ " solve=" + to_string(r.need));
			}
			for (int j = 0; j < n; j++) {
				if (bX[j] != r.x[j + 1]) {
					fail("Code03 解不一致 tc=" + to_string(tc) + " 变量 " + to_string(j + 1));
					break;
				}
			}
		}
	}
	// 冗余方程：前 3 条已定解（x = 1,0,1），后面是它们的重复，need 必须是 3
	{
		int n = 3;
		vector<string> rows = {"100", "010", "011", "100", "011"};
		vector<int> rhs = {1, 0, 1, 1, 1};
		C3Res r = solveCode03(n, 5, rows, rhs);
		if (!r.det || r.need != 3) {
			fail("Code03 冗余方程 need 应为 3，实际 " + to_string(r.need));
		}
	}
	// 最大边界：n=1000, m=2000，与独立实现交叉验证
	{
		int n = 1000, m = 2000;
		vector<int> trueX(n);
		for (int j = 0; j < n; j++) {
			trueX[j] = randInt(0, 1);
		}
		vector<string> rows(m);
		vector<int> rhs(m);
		for (int e = 0; e < m; e++) {
			string s(n, '0');
			for (int j = 0; j < n; j++) {
				s[j] = (randInt(0, 1) == 1) ? '1' : '0';
			}
			int par = 0;
			for (int j = 0; j < n; j++) {
				if (s[j] == '1' && trueX[j]) {
					par ^= 1;
				}
			}
			rows[e] = s;
			rhs[e] = par;
		}
		C3Res r = solveCode03(n, m, rows, rhs);
		int iNeed;
		vector<int> iX;
		bool iDet = indepCode03(n, m, rows, rhs, iNeed, iX);
		if (!r.det || !iDet) {
			fail("Code03 最大数据应当有唯一解 det=" + to_string((int)r.det) + "/" + to_string((int)iDet));
		} else {
			if (r.need != iNeed) {
				fail("Code03 最大数据 need 不一致 solve=" + to_string(r.need)
					+ " indep=" + to_string(iNeed));
			}
			for (int j = 1; j <= n; j++) {
				if (r.x[j] != iX[j]) {
					fail("Code03 最大数据解不一致，变量 " + to_string(j));
					break;
				}
			}
			// 解必须满足全部 m 条方程
			for (int e = 0; e < m; e++) {
				int par = 0;
				for (int j = 0; j < n; j++) {
					if (rows[e][j] == '1' && r.x[j + 1]) {
						par ^= 1;
					}
				}
				if (par != rhs[e]) {
					fail("Code03 最大数据解不满足第 " + to_string(e + 1) + " 条方程");
					break;
				}
			}
		}
	}
	// 无法确定：n=2，两条方程都是 x1 = 0，x2 自由
	{
		int n = 2;
		vector<string> rows = {"10", "10"};
		vector<int> rhs = {0, 0};
		C3Res r = solveCode03(n, 2, rows, rhs);
		if (r.det) {
			fail("Code03 应输出 Cannot Determine");
		}
	}
}

// ============================================================
// ShowDetails
// ============================================================
// 返回解的个数（0 表示矛盾，-1 表示解回代不成立），附带检查主元/自由元结构
static int showCount(int n, const vector<vector<int>>& a) {
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n + 1; j++) {
			ShowDetails::mat[i][j] = a[i - 1][j - 1];
		}
	}
	ShowDetails::gauss(n);
	int piv = 0;
	bool bad = false;
	for (int i = 1; i <= n; i++) {
		if (ShowDetails::mat[i][i] == 1) {
			piv++;
		}
		bool allZero = true;
		for (int j = 1; j <= n; j++) {
			if (ShowDetails::mat[i][j] != 0) {
				allZero = false;
				break;
			}
		}
		if (allZero && ShowDetails::mat[i][n + 1] == 1) {
			bad = true;
		}
	}
	if (bad) {
		return 0;
	}
	vector<int> x(n, 0);
	for (int i = 1; i <= n; i++) {
		if (ShowDetails::mat[i][i] == 1) {
			x[i - 1] = ShowDetails::mat[i][n + 1];
		}
	}
	for (int i = 0; i < n; i++) {
		int par = 0;
		for (int j = 0; j < n; j++) {
			if (a[i][j]) {
				par ^= x[j];
			}
		}
		if (par != a[i][n]) {
			return -1;
		}
	}
	return 1 << (n - piv);
}

static int bruteShowCount(int n, const vector<vector<int>>& a) {
	int cnt = 0;
	for (int mask = 0; mask < (1 << n); mask++) {
		bool ok = true;
		for (int i = 0; i < n && ok; i++) {
			int par = 0;
			for (int j = 0; j < n; j++) {
				if (a[i][j] && ((mask >> j) & 1)) {
					par ^= 1;
				}
			}
			if (par != a[i][n]) {
				ok = false;
			}
		}
		if (ok) {
			cnt++;
		}
	}
	return cnt;
}

static void testShowDetails() {
	cout << "[ShowDetails] ...\n";
	// 课上的四个例子
	{
		vector<vector<int>> unique = {
			{1, 1, 1, 0, 0},
			{1, 0, 1, 1, 1},
			{0, 1, 1, 1, 1},
			{0, 0, 1, 1, 0},
		};
		int c = showCount(4, unique);
		if (c != 1 || bruteShowCount(4, unique) != 1) {
			fail("ShowDetails 唯一解例: 消元后=" + to_string(c));
		}
		vector<vector<int>> conflict = {
			{1, 1, 0, 1},
			{1, 0, 1, 1},
			{0, 1, 1, 1},
		};
		if (showCount(3, conflict) != 0 || bruteShowCount(3, conflict) != 0) {
			fail("ShowDetails 矛盾例判断错误");
		}
		vector<vector<int>> multi = {
			{1, 0, 1, 1},
			{0, 1, 1, 1},
			{1, 1, 0, 0},
		};
		if (showCount(3, multi) != 2 || bruteShowCount(3, multi) != 2) {
			fail("ShowDetails 多解例判断错误");
		}
		vector<vector<int>> multi2 = {
			{1, 0, 1, 1, 0},
			{0, 1, 1, 1, 0},
			{1, 1, 0, 0, 0},
			{0, 0, 1, 1, 1},
		};
		if (showCount(4, multi2) != 2 || bruteShowCount(4, multi2) != 2) {
			fail("ShowDetails 最后一个多解例判断错误");
		}
	}
	// 随机小方程组：解数对拍（0/唯一/多解都覆盖）
	for (int tc = 0; tc < 300; tc++) {
		int n = randInt(1, 5);
		vector<vector<int>> a(n, vector<int>(n + 1));
		for (int i = 0; i < n; i++) {
			for (int j = 0; j <= n; j++) {
				a[i][j] = randInt(0, 2) == 0; // 稀疏
			}
		}
		int want = bruteShowCount(n, a);
		int got = showCount(n, a);
		if (got != want) {
			fail("ShowDetails 随机对拍 tc=" + to_string(tc) + " n=" + to_string(n)
				+ " brute=" + to_string(want) + " got=" + to_string(got));
		}
	}
}

int main() {
	ios::sync_with_stdio(false);
	cout.tie(nullptr);
	testCode01();
	testCode02();
	testCode03();
	testShowDetails();
	if (g_fail != 0) {
		cout << "failed: " << g_fail << "\n";
		return 1;
	}
	cout << "all pass\n";
	return 0;
}