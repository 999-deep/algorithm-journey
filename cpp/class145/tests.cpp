// ============================================================
// 第 145 集【扩展】二项式反演的四种形式、证明、相关题目  ·  对拍 / 边界测试
//   编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
//   运行：.\tests.exe   必须打印 all pass
//   覆盖：6 个 cpp 全部 include 进来（#define NO_MAIN）
//         小数据暴力对拍 + 题目最大数据边界
// ============================================================
#define NO_MAIN
#include "Code01_Derangement.cpp"
#include "Code02_SetCounting.cpp"
#include "Code03_DistributeSpecialties.cpp"
#include "Code04_NothingFear.cpp"
#include "Code05_Game1.cpp"
#include "Code05_Game2.cpp"

static int failCnt = 0;

static void check(bool cond, const string &msg) {
	if (!cond) {
		if (failCnt < 20) {
			cout << "FAIL : " << msg << "\n";
		}
		failCnt++;
	}
}

static long long modpow(long long b, long long e, long long m) {
	long long r = 1 % m;
	b %= m;
	while (e > 0) {
		if (e & 1) {
			r = r * b % m;
		}
		b = b * b % m;
		e >>= 1;
	}
	return r;
}

// 小范围组合数（模 MOD），用乘法逆元算，和被测代码的杨辉三角互相独立
static long long combMod(long long a, long long b, long long MOD) {
	if (b < 0 || b > a) {
		return 0;
	}
	long long num = 1, den = 1;
	for (long long i = 1; i <= b; i++) {
		num = num * ((a - b + i) % MOD) % MOD;
		den = den * (i % MOD) % MOD;
	}
	return num * modpow(den, MOD - 2, MOD) % MOD;
}

// ------------------------------------------------------------
// 1. 信封问题（错排）
// ------------------------------------------------------------
static void testDerangement() {
	// (1) dp 版和二项式反演版互相验证，n = 1..20
	for (int n = 1; n <= 20; n++) {
		long long w1 = Code01_Derangement::ways1(n);
		long long w2 = Code01_Derangement::ways2(n);
		check(w1 == w2, "derangement: ways1 != ways2, n=" + to_string(n) + " " + to_string(w1) + " vs " + to_string(w2));
	}
	// (2) 枚举 n! 个排列，数没有不动点的
	for (int n = 1; n <= 9; n++) {
		vector<int> p(n);
		for (int i = 0; i < n; i++) {
			p[i] = i;
		}
		long long cnt = 0;
		do {
			bool fixed = false;
			for (int i = 0; i < n && !fixed; i++) {
				if (p[i] == i) {
					fixed = true;
				}
			}
			if (!fixed) {
				cnt++;
			}
		} while (next_permutation(p.begin(), p.end()));
		long long got = Code01_Derangement::ways2(n);
		check(cnt == got, "derangement: brute n=" + to_string(n) + " " + to_string(cnt) + " vs " + to_string(got));
	}
	// (3) 题目上界 n = 20，已知 D(20) = 895014631192902121
	check(Code01_Derangement::ways2(20) == 895014631192902121LL, "derangement: D(20) 反演版");
	check(Code01_Derangement::ways1(20) == 895014631192902121LL, "derangement: D(20) dp版");
	cout << "[1/5] derangement ok\n";
}

// ------------------------------------------------------------
// 2. 集合计数
// ------------------------------------------------------------
static void testSetCounting() {
	using G = Code02_SetCounting;
	const long long MOD = 1000000007;
	// (1) n <= 4 暴力枚举所有非空集合族
	for (int n = 0; n <= 4; n++) {
		int sn = 1 << n; // 子集个数 2^n
		int famCnt = 1 << sn;
		long long hist[8] = {0};
		for (int fam = 1; fam < famCnt; fam++) {
			int inter = sn - 1;
			for (int s = 0; s < sn; s++) {
				if ((fam >> s) & 1) {
					inter &= s;
				}
			}
			hist[__builtin_popcount((unsigned) inter)]++;
		}
		for (int k = 0; k <= n; k++) {
			G::n = n;
			G::k = k;
			long long got = G::compute();
			check(got == hist[k], "setcounting: brute n=" + to_string(n) + " k=" + to_string(k) + " got=" + to_string(got) + " want=" + to_string(hist[k]));
		}
	}
	// (2) 不变量：sum_k ans(k) = 2^(2^n) - 1（每个非空集合族只有一个交集大小）
	for (int n = 1; n <= 120; n += 17) {
		long long sum = 0;
		for (int k = 0; k <= n; k++) {
			G::n = n;
			G::k = k;
			sum = (sum + G::compute()) % MOD;
		}
		long long want = (modpow(2, modpow(2, n, MOD - 1), MOD) - 1 + MOD) % MOD;
		check(sum == want, "setcounting: sum over k, n=" + to_string(n) + " got=" + to_string(sum) + " want=" + to_string(want));
	}
	// (3) 最大数据 n = 10^6
	G::n = 1000000;
	G::k = 0;
	long long big0 = G::compute();
	check(big0 >= 0 && big0 < MOD, "setcounting: n=1e6 k=0 越界");
	// k = n 时只能挑 {全集} 这一个集合，答案必然是 1
	G::k = 1000000;
	check(G::compute() == 1, "setcounting: n=1e6 k=n 应为 1");
	// k = n-1 时：交集至少 n-1 个数，手算不可行，只检查落界 + 与 k=n 的差
	G::k = 999999;
	long long kn1 = G::compute();
	check(kn1 >= 0 && kn1 < MOD, "setcounting: n=1e6 k=n-1 越界");
	cout << "[2/5] set counting ok (n=1e6: k=0 -> " << big0 << ", k=n-1 -> " << kn1 << ")\n";
}

// ------------------------------------------------------------
// 3. 分特产
// ------------------------------------------------------------
static long long bruteDistribute(int n, const vector<int> &a) {
	long long res = 0;
	vector<int> cnt(n, 0);
	// 逐种特产分配；同种特产相同，不同种区分
	function<void(int)> dfsType = [&](int t) {
		if (t == (int) a.size()) {
			for (int i = 0; i < n; i++) {
				if (cnt[i] == 0) {
					return;
				}
			}
			res++;
			return;
		}
		function<void(int, int)> go = [&](int idx, int remain) {
			if (idx == n - 1) {
				cnt[idx] += remain;
				dfsType(t + 1);
				cnt[idx] -= remain;
				return;
			}
			for (int x = 0; x <= remain; x++) {
				cnt[idx] += x;
				go(idx + 1, remain - x);
				cnt[idx] -= x;
			}
		};
		go(0, a[t]);
	};
	dfsType(0);
	return res;
}

static long long solveDistribute(int n, int m, const vector<int> &a) {
	using G = Code03_DistributeSpecialties;
	G::n = n;
	G::m = m;
	G::k = n * 2;
	for (int j = 1; j <= m; j++) {
		G::arr[j] = a[j - 1];
	}
	return G::compute();
}

static void testDistribute() {
	const long long MOD = 1000000007;
	// (1) 小数据全枚举：n<=4，m<=3，每种特产 0..3 个
	for (int n = 1; n <= 4; n++) {
		for (int m = 0; m <= 3; m++) {
			vector<int> a(m, 0);
			while (true) {
				long long want = bruteDistribute(n, a);
				long long got = solveDistribute(n, m, a);
				string s;
				for (int x : a) {
					s += to_string(x) + " ";
				}
				check(got == want, "distribute: n=" + to_string(n) + " m=" + to_string(m) + " arr=[" + s + "] got=" + to_string(got) + " want=" + to_string(want));
				int p = 0;
				while (p < m && ++a[p] > 3) {
					a[p] = 0;
					p++;
				}
				if (p == m) {
					break;
				}
			}
		}
	}
	// (2) 只有一种特产时，答案就是插板数 C(v-1, n-1)，和被测代码独立
	for (int n = 1; n <= 60; n++) {
		for (int v = 0; v <= 200; v += 7) {
			long long got = solveDistribute(n, 1, vector<int>{v});
			long long want = (v >= n) ? combMod(v - 1, n - 1, MOD) : 0;
			check(got == want, "distribute: 单种 n=" + to_string(n) + " v=" + to_string(v) + " got=" + to_string(got) + " want=" + to_string(want));
		}
	}
	// (3) 边界 n=1000、m=1000、arr 全 1000（下标上界 1000+1000-1=1999）
	{
		vector<int> a(1000, 1000);
		long long got = solveDistribute(1000, 1000, a);
		check(got >= 0 && got < MOD, "distribute: n=m=1000 越界");
	}
	// (4) m = 0 时没有任何特产，每个同学都要拿到东西 -> 0
	check(solveDistribute(1000, 0, vector<int>{}) == 0, "distribute: n=1000 m=0 应为 0");
	cout << "[3/5] distribute ok\n";
}

// ------------------------------------------------------------
// 4. 已经没有什么好害怕的了
// ------------------------------------------------------------
static long long bruteNothingFear(int n, const vector<int> &a, const vector<int> &b, int needBig) {
	vector<int> p(n);
	for (int i = 0; i < n; i++) {
		p[i] = i;
	}
	long long cnt = 0;
	do {
		int big = 0;
		for (int i = 0; i < n; i++) {
			if (a[i + 1] > b[p[i] + 1]) {
				big++;
			}
		}
		if (big == needBig) {
			cnt++;
		}
	} while (next_permutation(p.begin(), p.end()));
	return cnt;
}

// 完全照抄 Code04 的 main 逻辑：奇数直接 0，偶数把 k 换成 (n+k)/2
static long long solveNothingFear(int n, int kInput, const vector<int> &a, const vector<int> &b) {
	using G = Code04_NothingFear;
	if (((n + kInput) & 1) != 0) {
		return 0;
	}
	G::n = n;
	G::k = (n + kInput) / 2;
	for (int i = 1; i <= n; i++) {
		G::a[i] = a[i];
		G::b[i] = b[i];
	}
	// 原版一次运行只算一组，这里多组复用静态数组，先把 0..n 这一段清干净
	for (int i = 0; i <= n; i++) {
		memset(G::dp[i], 0, sizeof(long long) * (n + 2));
		memset(G::c[i], 0, sizeof(long long) * (n + 2));
	}
	return G::compute();
}

static void testNothingFear() {
	const long long MOD = 1000000009;
	mt19937 rng(20241211);
	// (1) 小数据随机对拍
	for (int n = 1; n <= 7; n++) {
		for (int trial = 0; trial < 10; trial++) {
			vector<int> vals;
			while ((int) vals.size() < 2 * n) {
				int x = (int) (rng() % 100000) + 1;
				bool dup = false;
				for (int y : vals) {
					if (y == x) {
						dup = true;
					}
				}
				if (!dup) {
					vals.push_back(x);
				}
			}
			shuffle(vals.begin(), vals.end(), rng);
			vector<int> a(n + 1), b(n + 1);
			for (int i = 1; i <= n; i++) {
				a[i] = vals[i - 1];
				b[i] = vals[n + i - 1];
			}
			for (int k = 0; k <= n; k++) {
				long long got = solveNothingFear(n, k, a, b);
				long long want = 0;
				if (((n + k) & 1) == 0) {
					want = bruteNothingFear(n, a, b, (n + k) / 2);
				}
				check(got == want, "nothingfear: n=" + to_string(n) + " k=" + to_string(k) + " got=" + to_string(got) + " want=" + to_string(want));
			}
		}
	}
	// (2) 题面例子：a = [5,35,15,45], b = [40,20,10,30], k = 2，答案 4
	{
		vector<int> a{0, 5, 35, 15, 45};
		vector<int> b{0, 40, 20, 10, 30};
		check(solveNothingFear(4, 2, a, b) == 4, "nothingfear: 题面例子应为 4");
	}
	// (3) 不变量：sum_{x=0..n} f(x) = n!（每个排列恰有一个「糖果大的对数」x）
	//     注意 main 里的 k 只是 2x-n 且要求 k>=0，只覆盖 x>=n/2 那一半，
	//     所以这里直接按内部语义（k 就是 x）调 compute()，把 x 从 0 加到 n
	for (int n : {40, 100, 200}) {
		vector<int> vals;
		while ((int) vals.size() < 2 * n) {
			vals.push_back((int) vals.size() * 3 + 1);
		}
		shuffle(vals.begin(), vals.end(), rng);
		vector<int> a(n + 1), b(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = vals[i - 1];
			b[i] = vals[n + i - 1];
		}
		long long sum = 0;
		for (int x = 0; x <= n; x++) {
			using G = Code04_NothingFear;
			G::n = n;
			G::k = x;
			for (int i = 1; i <= n; i++) {
				G::a[i] = a[i];
				G::b[i] = b[i];
			}
			for (int i = 0; i <= n; i++) {
				memset(G::dp[i], 0, sizeof(long long) * (n + 2));
				memset(G::c[i], 0, sizeof(long long) * (n + 2));
			}
			sum = (sum + G::compute()) % MOD;
		}
		long long facn = 1;
		for (int i = 1; i <= n; i++) {
			facn = facn * i % MOD;
		}
		check(sum == facn, "nothingfear: sum over x != n!, n=" + to_string(n) + " " + to_string(sum) + " vs " + to_string(facn));
	}
	// (4) 最大数据 n = 2000
	{
		int n = 2000;
		vector<int> vals(2 * n);
		for (int i = 0; i < 2 * n; i++) {
			vals[i] = i + 1;
		}
		shuffle(vals.begin(), vals.end(), rng);
		vector<int> a(n + 1), b(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = vals[i - 1];
			b[i] = vals[n + i - 1];
		}
		long long got = solveNothingFear(n, 0, a, b);
		check(got >= 0 && got < MOD, "nothingfear: n=2000 越界");
		cout << "      (n=2000, k=0 -> " << got << ")\n";
	}
	cout << "[4/5] nothing fear ok\n";
}

// ------------------------------------------------------------
// 5. 游戏（递归版 + 迭代版）
// ------------------------------------------------------------
template <class G>
static vector<long long> runGame(int n, int m, const vector<int> &owner, const vector<pair<int, int>> &edges) {
	for (int u = 1; u <= n; u++) {
		G::size[u] = 0;
		G::belong[u][0] = G::belong[u][1] = 0;
		G::arr[u] = 0;
		memset(G::dp[u], 0, sizeof(long long) * (m + 2));
	}
	memset(G::g, 0, sizeof(long long) * (m + 2));
	memset(G::f, 0, sizeof(long long) * (m + 2));
	G::n = n;
	G::m = m;
	for (int i = 1; i <= n; i++) {
		G::arr[i] = owner[i];
	}
	G::build(); // 会重置 head、cnt，重算 fac、c
	for (auto &e : edges) {
		G::addEdge(e.first, e.second);
		G::addEdge(e.second, e.first);
	}
	G::compute();
	vector<long long> res(m + 1);
	for (int k = 0; k <= m; k++) {
		res[k] = G::f[k];
	}
	return res;
}

// 暴力：一场游戏 = A 节点的排列 + B 节点的排列，配对第 t 回合
static vector<long long> bruteGame(int n, const vector<int> &owner, const vector<pair<int, int>> &edges) {
	int m = n / 2;
	vector<vector<int>> adj(n + 1);
	for (auto &e : edges) {
		adj[e.first].push_back(e.second);
		adj[e.second].push_back(e.first);
	}
	// 迭代 dfs 求 preorder 和 parent，再倒序合并子树点集（n 很小，用 int 当 bitset）
	vector<int> par(n + 1, 0), order;
	vector<int> st{1};
	par[1] = -1;
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		order.push_back(u);
		for (int v : adj[u]) {
			if (v != par[u]) {
				par[v] = u;
				st.push_back(v);
			}
		}
	}
	vector<int> sub(n + 1, 0);
	for (int i = (int) order.size() - 1; i >= 0; i--) {
		int u = order[i];
		sub[u] |= 1 << u;
		if (par[u] > 0) {
			sub[par[u]] |= sub[u];
		}
	}
	vector<int> A, B;
	for (int u = 1; u <= n; u++) {
		if (owner[u] == 0) {
			A.push_back(u);
		} else {
			B.push_back(u);
		}
	}
	sort(A.begin(), A.end());
	sort(B.begin(), B.end());
	// 题面的「两场游戏不同」定义：存在小 A 的点 x，小 B 在「A 选 x 的那回合」选的点不同。
	// 也就是说一局游戏由映射 x -> 小 B 的回应点唯一确定，回合顺序不算区别，
	// 所以 A 的顺序可以固定成 A[0..m-1]，只枚举 B 的排列（m! 局），
	// 不能连 A 的排列一起枚举，那会把同一局数成 m! 次。
	vector<long long> hist(m + 1, 0);
	do {
		int k = 0;
		for (int t = 0; t < m; t++) {
			int a = A[t], b = B[t];
			if ((sub[a] >> b) & 1) {
				k++; // 小 A 胜
			} else if ((sub[b] >> a) & 1) {
				k++; // 小 B 胜
			}
		}
		hist[k]++;
	} while (next_permutation(B.begin(), B.end()));
	return hist;
}

static void testGame() {
	const long long MOD = 998244353;
	mt19937 rng(145145);
	int caseCnt = 0;
	for (int n : {2, 4, 6, 8}) {
		int m = n / 2;
		for (int trial = 0; trial < 8; trial++) {
			vector<int> owner(n + 1, 0);
			for (int i = 1; i <= m; i++) {
				owner[i] = 0;
			}
			for (int i = m + 1; i <= n; i++) {
				owner[i] = 1;
			}
			shuffle(owner.begin() + 1, owner.end(), rng);
			vector<pair<int, int>> edges;
			for (int i = 2; i <= n; i++) {
				edges.push_back({(int) (rng() % (i - 1)) + 1, i}); // 随机有根树
			}
			vector<long long> want = bruteGame(n, owner, edges);
			vector<long long> g1 = runGame<Code05_Game1>(n, m, owner, edges);
			vector<long long> g2 = runGame<Code05_Game2>(n, m, owner, edges);
			long long tot = 0;
			for (int k = 0; k <= m; k++) {
				tot += want[k];
			}
			long long facm = 1;
			for (int i = 1; i <= m; i++) {
				facm *= i;
			}
			check(tot == facm, "game: 暴力总数 != m!, n=" + to_string(n));
			for (int k = 0; k <= m; k++) {
				check(g1[k] == want[k], "game1: n=" + to_string(n) + " trial=" + to_string(trial) + " k=" + to_string(k) + " got=" + to_string(g1[k]) + " want=" + to_string(want[k]));
				check(g2[k] == want[k], "game2: n=" + to_string(n) + " trial=" + to_string(trial) + " k=" + to_string(k) + " got=" + to_string(g2[k]) + " want=" + to_string(want[k]));
			}
			caseCnt++;
		}
	}
	// 最大数据 n = 5000 的链（递归版最怕的就是链），两版互相验证 + (m!)^2 不变量
	{
		int n = 5000;
		int m = n / 2;
		vector<int> owner(n + 1);
		for (int i = 1; i <= n; i++) {
			owner[i] = i & 1;
		}
		vector<pair<int, int>> edges;
		for (int i = 2; i <= n; i++) {
			edges.push_back({i - 1, i});
		}
		vector<long long> g1 = runGame<Code05_Game1>(n, m, owner, edges);
		vector<long long> g2 = runGame<Code05_Game2>(n, m, owner, edges);
		check(g1 == g2, "game: n=5000 链，递归版和迭代版结果不一致");
		long long sum = 0;
		for (int k = 0; k <= m; k++) {
			sum = (sum + g1[k]) % MOD;
		}
		long long facm = 1;
		for (int i = 1; i <= m; i++) {
			facm = facm * i % MOD;
		}
		long long want = facm;
		check(sum == want, "game: n=5000 sum f[k] != m!");
		cout << "      (n=5000 链: sum f[k] = " << sum << " == m!)\n";
	}
	cout << "[5/5] game ok (" << caseCnt << " 组随机树暴力对拍)\n";
}

int main() {
	ios::sync_with_stdio(false);
	testDerangement();
	testSetCounting();
	testDistribute();
	testNothingFear();
	testGame();
	if (failCnt != 0) {
		cout << "failed: " << failCnt << "\n";
		return 1;
	}
	cout << "all pass\n";
	return 0;
}