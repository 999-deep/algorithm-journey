// ============================================================
// 第 146 集【扩展】康托展开、约瑟夫环、完美洗牌 —— tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// 说明：本集递归深度只有 O(log n)（线段树），--stack 参数按规范保留，不影响结果。
// ============================================================
#define NO_MAIN
#include "Code01_CantorExpansion.cpp"
#include "Code02_InverseCantorExpansion.cpp"
#include "Code03_Joseph.cpp"
#include "Code04_JosephFollowUp.cpp"
#include "Code05_PerfectShuffle.cpp"
#include "Code06_WiggleSortII.cpp"

#include <numeric>
#include <random>

// ============================================================
// 公共小工具
// ============================================================

#define CHECK(cond, what)                                                  \
	do {                                                                   \
		if (!(cond)) {                                                     \
			cerr << "FAIL [" << what << "]\n";                             \
			exit(1);                                                       \
		}                                                                  \
	} while (0)

static mt19937 trng(20261211u);

// [l, r] 闭区间随机
static int rnd(int l, int r) {
	return (int) (trng() % (unsigned) (r - l + 1)) + l;
}

// 判断 a 是否是 1..n 的排列
static bool isPermutationOf1ToN(const vector<int>& a, int n) {
	if ((int) a.size() != n) {
		return false;
	}
	vector<char> seen(n + 1, 0);
	for (int x : a) {
		if (x < 1 || x > n || seen[x]) {
			return false;
		}
		seen[x] = 1;
	}
	return true;
}

// ============================================================
// 1. 康托展开 P5367
// ============================================================

static vector<long long> g_facMod;

static void buildFacMod(int n, long long MOD) {
	g_facMod.assign(n + 1, 1);
	for (int i = 1; i <= n; i++) {
		g_facMod[i] = g_facMod[i - 1] * i % MOD;
	}
}

// O(n^2) 暴力康托：逐位数「右边比它小的个数」，乘 (n-1-i)!
static long long cantorBrute(const vector<int>& p) {
	const long long MOD = Code01_CantorExpansion::MOD;
	int n = (int) p.size();
	buildFacMod(n, MOD);
	long long ans = 1; // 排名从 1 开始
	for (int i = 0; i < n; i++) {
		int cnt = 0;
		for (int j = i + 1; j < n; j++) {
			if (p[j] < p[i]) {
				cnt++;
			}
		}
		ans = (ans + (long long) cnt * g_facMod[n - 1 - i]) % MOD;
	}
	return ans;
}

static long long runCantor(const vector<int>& p) {
	int n = (int) p.size();
	Code01_CantorExpansion::n = n;
	for (int i = 1; i <= n; i++) {
		Code01_CantorExpansion::arr[i] = p[i - 1];
	}
	return Code01_CantorExpansion::compute();
}

static void testCantorExpansion() {
	cout << "[1] 康托展开 P5367" << endl;

	// (a) 小数据：真去枚举全排列，数它排第几，验证「排名从 1 开始」的约定
	for (int n = 1; n <= 7; n++) {
		vector<int> p(n);
		iota(p.begin(), p.end(), 1);
		long long expect = 1;
		do {
			CHECK(runCantor(p) == expect % Code01_CantorExpansion::MOD,
			      "康托展开：全排列枚举的排名必须一致");
			expect++;
		} while (next_permutation(p.begin(), p.end()));
	}

	// (b) 中等数据：随机排列，和 O(n^2) 暴力康托对拍
	for (int t = 0; t < 300; t++) {
		int n = rnd(1, 100);
		vector<int> p(n);
		iota(p.begin(), p.end(), 1);
		shuffle(p.begin(), p.end(), trng);
		long long got = runCantor(p);
		long long want = cantorBrute(p);
		CHECK(got == want, "康托展开：O(n^2) 暴力对拍");
	}

	// (c) 最大边界 n = 10^6
	const int N = 1000000;
	const long long MOD = Code01_CantorExpansion::MOD;
	buildFacMod(N, MOD);
	CHECK(g_facMod[N] != 0, "n! mod MOD 应该非 0");

	// 升序排列是第 1 名
	vector<int> p(N);
	iota(p.begin(), p.end(), 1);
	CHECK(runCantor(p) == 1, "康托展开：升序排列排名必须是 1");

	// 降序排列的排名是 n!（莱默码是 n-1, n-2, ..., 0）
	reverse(p.begin(), p.end());
	CHECK(runCantor(p) == g_facMod[N], "康托展开：降序排列排名必须是 n! 取模");

	// 大 n 下验证任意位置的贡献：只打乱前 k 位、后面保持升序。
	// 这样第 i 位的莱默码只由 p[i..k-1] 决定（后面的数都比 k 大，不会算成「更小」），
	// 可以 O(k^2) 独立算出来，不需要树状数组。
	{
		const int K = 2000;
		vector<int> q(N);
		iota(q.begin(), q.end(), 1);
		vector<int> head(K);
		iota(head.begin(), head.end(), 1);
		shuffle(head.begin(), head.end(), trng);
		for (int i = 0; i < K; i++) {
			q[i] = head[i];
		}
		long long want = 1;
		for (int i = 0; i < K; i++) {
			int cnt = 0;
			for (int j = i + 1; j < K; j++) {
				if (q[j] < q[i]) {
					cnt++;
				}
			}
			want = (want + (long long) cnt * g_facMod[N - 1 - i]) % MOD;
		}
		CHECK(runCantor(q) == want, "康托展开：n=1e6 只剩前 2000 位乱序，独立 O(k^2) 推算排名");
	}
}

// ============================================================
// 2. 逆康托展开 U72177
// ============================================================

static vector<int> runInverseCantor(const vector<int>& s, long long m) {
	int n = (int) s.size();
	Code02_InverseCantorExpansion::n = n;
	Code02_InverseCantorExpansion::m = m;
	for (int i = 1; i <= n; i++) {
		Code02_InverseCantorExpansion::arr[i] = s[i - 1];
	}
	Code02_InverseCantorExpansion::compute();
	vector<int> out(n);
	for (int i = 1; i <= n; i++) {
		out[i - 1] = (int) Code02_InverseCantorExpansion::arr[i];
	}
	return out;
}

// 精确（不取模）求排列的 0 基排名下标，只对 n <= 20 用，n! 放得进 __int128
static unsigned __int128 rankExact(const vector<int>& s) {
	int n = (int) s.size();
	vector<char> used(n + 1, 0);
	unsigned __int128 R = 0;
	for (int i = 0; i < n; i++) {
		int c = 0;
		for (int v = 1; v < s[i]; v++) {
			if (!used[v]) {
				c++;
			}
		}
		R = R * (unsigned __int128) (n - i) + (unsigned __int128) c;
		used[s[i]] = 1;
	}
	return R;
}

// 独立实现：精确排名的下标 +m，再还原成排列（不用线段树、不用阶乘进制数组）
static vector<int> inverseExact(const vector<int>& s, long long m) {
	int n = (int) s.size();
	unsigned __int128 R = rankExact(s) + (unsigned __int128) m;
	vector<int> d(n);
	for (int i = n - 1; i >= 0; i--) {
		int base = n - i;
		d[i] = (int) (R % (unsigned __int128) base);
		R /= (unsigned __int128) base;
	}
	vector<int> out(n);
	vector<char> used(n + 1, 0);
	for (int i = 0; i < n; i++) {
		int k = d[i] + 1;
		int v = 1;
		while (true) {
			if (!used[v] && --k == 0) {
				break;
			}
			v++;
		}
		out[i] = v;
		used[v] = 1;
	}
	return out;
}

static void testInverseCantorExpansion() {
	cout << "[2] 逆康托展开 U72177" << endl;

	// (a) 小数据：真的把全排列按字典序排出来，直接取第 idx+m 个
	for (int n = 2; n <= 7; n++) {
		vector<int> p(n);
		iota(p.begin(), p.end(), 1);
		vector<vector<int>> perms;
		do {
			perms.push_back(p);
		} while (next_permutation(p.begin(), p.end()));
		int total = (int) perms.size();
		for (int t = 0; t < 40; t++) {
			int idx = rnd(0, total - 2);
			long long maxM = (long long) (total - 1 - idx);
			long long m = rnd(1, (int) min<long long>(maxM, 5000));
			vector<int> got = runInverseCantor(perms[idx], m);
			CHECK(got == perms[idx + (int) m], "逆康托展开：全排列枚举对拍");
		}
	}

	// (b) n = 8..20：用 __int128 精确排名做独立实现交叉验证（会覆盖大量进位）
	for (int n = 8; n <= 20; n++) {
		unsigned __int128 total = 1;
		for (int i = 2; i <= n; i++) {
			total *= (unsigned __int128) i;
		}
		vector<int> p(n);
		iota(p.begin(), p.end(), 1);
		for (int t = 0; t < 30; t++) {
			shuffle(p.begin(), p.end(), trng);
			unsigned __int128 R = rankExact(p);
			unsigned __int128 room = total - 1 - R;
			if (room == 0) {
				continue;
			}
			long long m = rnd(1, 1000000);
			if ((unsigned __int128) m > room) {
				m = (long long) room;
			}
			vector<int> got = runInverseCantor(p, m);
			vector<int> want = inverseExact(p, m);
			CHECK(got == want, "逆康托展开：__int128 精确实现交叉验证");
		}
	}

	// (c) n = 10^5 边界：m 取到 10^15 上限，结果必须仍是 1..n 的排列
	const int N = 100000;
	vector<int> s(N);
	iota(s.begin(), s.end(), 1);

	// c1. 升序排列排名是 1，往后数 m 个就是 next_permutation 走 m 步，直接对照
	vector<int> cur = s;
	int done = 0;
	for (int m : {1, 2, 3, 7, 20, 100}) {
		while (done < m) {
			next_permutation(cur.begin(), cur.end());
			done++;
		}
		vector<int> got = runInverseCantor(s, m);
		CHECK(got == cur, "逆康托展开：n=1e5 时 next_permutation 走 m 步对拍");
	}

	// c2. 任意排列往后数几步，同样用 next_permutation 对照
	vector<int> rp = s;
	shuffle(rp.begin(), rp.end(), trng);
	cur = rp;
	for (int k = 0; k < 5; k++) {
		next_permutation(cur.begin(), cur.end());
	}
	CHECK(runInverseCantor(rp, 5) == cur, "逆康托展开：n=1e5 任意排列 +5 对拍");

	// c3. m = 10^15 上限（题目保证 x+m <= n!）
	const long long BIG_M = 1000000000000000LL;
	CHECK(isPermutationOf1ToN(runInverseCantor(s, BIG_M), N), "逆康托展开：m=1e15 结果必须是排列");
	CHECK(isPermutationOf1ToN(runInverseCantor(rp, BIG_M), N), "逆康托展开：m=1e15 随机起点结果必须是排列");

	// c4. n = 2 的最小情况
	vector<int> two{1, 2};
	vector<int> got2 = runInverseCantor(two, 1);
	CHECK(got2[0] == 2 && got2[1] == 1, "逆康托展开：n=2, m=1 应得到 2 1");
}

// ============================================================
// 3. 约瑟夫环 P8671
// ============================================================

static int bruteJoseph(int n, int k) {
	vector<int> v(n);
	iota(v.begin(), v.end(), 1);
	int idx = 0;
	while ((int) v.size() > 1) {
		idx = (idx + k - 1) % (int) v.size();
		v.erase(v.begin() + idx);
	}
	return v[0];
}

static void testJoseph() {
	cout << "[3] 约瑟夫环 P8671" << endl;

	// (a) 小数据：链表（vector 删除）真模拟
	for (int n = 1; n <= 120; n++) {
		for (int k = 1; k <= 40; k++) {
			CHECK(Code03_Joseph::compute(n, k) == bruteJoseph(n, k), "约瑟夫环：暴力模拟对拍");
		}
	}
	// (b) 中等数据抽查
	for (int t = 0; t < 60; t++) {
		int n = rnd(1, 600);
		int k = rnd(1, 600);
		CHECK(Code03_Joseph::compute(n, k) == bruteJoseph(n, k), "约瑟夫环：中等数据对拍");
	}

	// (c) 最大边界 n, k = 10^6
	const int N = 1000000;
	CHECK(Code03_Joseph::compute(N, 1) == N, "约瑟夫环：k=1 时最后剩 n");
	// k=2 有闭式解：2*(n - 2^floor(log2 n)) + 1（与递推完全独立）
	int high = 1;
	while (high * 2 <= N) {
		high *= 2;
	}
	CHECK(Code03_Joseph::compute(N, 2) == 2 * (N - high) + 1, "约瑟夫环：k=2 的闭式解");
	int r = Code03_Joseph::compute(N, N);
	CHECK(r >= 1 && r <= N, "约瑟夫环：1e6 边界答案必须在 1..n");
}

// ============================================================
// 4. 约瑟夫环加强
// ============================================================

static void testJosephFollowUp() {
	cout << "[4] 约瑟夫环加强" << endl;

	// (a) 随机对拍：joseph1（链表模拟）vs joseph2（O(n) 递推）
	for (int t = 0; t < 30000; t++) {
		int n = rnd(1, 60);
		vector<int> arr(n, 1);
		for (int i = 1; i < n; i++) {
			arr[i] = rnd(1, 100);
		}
		int a = Code04_JosephFollowUp::joseph1(n, arr);
		int b = Code04_JosephFollowUp::joseph2(n, arr);
		CHECK(a == b, "约瑟夫环加强：链表模拟与 O(n) 递推对拍");
	}

	// (b) 报数很大（10^6）时也对拍，n 取小一点让暴力跑得动
	for (int t = 0; t < 200; t++) {
		int n = rnd(1, 50);
		vector<int> arr(n, 1);
		for (int i = 1; i < n; i++) {
			arr[i] = rnd(1, 1000000);
		}
		int a = Code04_JosephFollowUp::joseph1(n, arr);
		int b = Code04_JosephFollowUp::joseph2(n, arr);
		CHECK(a == b, "约瑟夫环加强：大报数对拍");
	}

	// (c) 最大边界 n = 10^6
	const int N = 1000000;
	// 每轮都报到 1：每轮删掉的都是当前节点，最后一定剩 n
	vector<int> allOne(N, 1);
	CHECK(Code04_JosephFollowUp::joseph2(N, allOne) == N, "约瑟夫环加强：arr 全 1 最后剩 n");
	// 报数全取 10^6 上限，答案必须落在 1..N
	vector<int> allBig(N, 1000000);
	int r = Code04_JosephFollowUp::joseph2(N, allBig);
	CHECK(r >= 1 && r <= N, "约瑟夫环加强：arr 全 1e6 答案区间");
	// n = 1 的特殊情况
	vector<int> one(1, 1);
	CHECK(Code04_JosephFollowUp::joseph1(1, one) == 1, "约瑟夫环加强：n=1 暴力版");
	CHECK(Code04_JosephFollowUp::joseph2(1, one) == 1, "约瑟夫环加强：n=1 递推版");
}

// ============================================================
// 5. 完美洗牌
// ============================================================

// 题面要求的最终形态：[r1, l1, r2, l2, ..., rk, lk]
static vector<int> expectShuffle(const vector<int>& a, int l, int r) {
	vector<int> out = a;
	int n = r - l + 1;
	int half = n / 2;
	vector<int> tmp(n);
	int j = 0;
	for (int k = 0; k < half; k++) {
		tmp[j++] = out[l + half + k];
		tmp[j++] = out[l + k];
	}
	for (int k = 0; k < n; k++) {
		out[l + k] = tmp[k];
	}
	return out;
}

static void testPerfectShuffle() {
	cout << "[5] 完美洗牌" << endl;

	// (a) 所有偶数长度 2..400 全覆盖，顺便验证「目标形态」本身
	const int SZ = 500;
	vector<int> base(SZ);
	for (int i = 0; i < SZ; i++) {
		base[i] = rnd(0, 100000);
	}
	for (int len = 2; len <= 400; len += 2) {
		int l = rnd(0, SZ - len);
		int r = l + len - 1;
		vector<int> want = expectShuffle(base, l, r);

		vector<int> a1 = base;
		Code05_PerfectShuffle::shuffle1(a1, l, r);
		CHECK(a1 == want, "完美洗牌：shuffle1 的目标形态");

		vector<int> a2 = base;
		Code05_PerfectShuffle::shuffle2(a2, l, r);
		CHECK(a2 == want, "完美洗牌：shuffle2 与目标形态一致（长度 2..400）");
	}

	// (b) 大数组随机范围对拍（和原 java 的 main 用同一套随机逻辑）
	const int N = 10000;
	vector<int> arr1 = Code05_PerfectShuffle::randomArray(N, 100000);
	vector<int> arr2 = Code05_PerfectShuffle::copyArray(arr1);
	for (int t = 0; t < 20000; t++) {
		int a = rnd(0, N - 1);
		int b = rnd(0, N - 1);
		int l = min(a, b);
		int r = max(a, b);
		if (((r - l + 1) & 1) == 0) {
			Code05_PerfectShuffle::shuffle1(arr1, l, r);
			Code05_PerfectShuffle::shuffle2(arr2, l, r);
		}
	}
	for (int i = 0; i < N; i++) {
		CHECK(arr1[i] == arr2[i], "完美洗牌：50000 次随机范围后整体一致");
	}

	// (c) 长度是 3^k - 1（正好一个 split 段）以及 3^k + 1 这类边界
	for (int len : {2, 8, 26, 80, 4, 28, 82}) {
		vector<int> a(len);
		for (int i = 0; i < len; i++) {
			a[i] = rnd(0, 9);
		}
		vector<int> want = expectShuffle(a, 0, len - 1);
		vector<int> got = a;
		Code05_PerfectShuffle::shuffle2(got, 0, len - 1);
		CHECK(got == want, "完美洗牌：3^k-1 / 其它长度的整段调整");
	}
}

// ============================================================
// 6. 摇摆排序 II（LeetCode 324）
// ============================================================

static bool isWiggle(const vector<int>& a) {
	int n = (int) a.size();
	for (int i = 0; i + 1 < n; i++) {
		if ((i & 1) == 0) {
			if (!(a[i] < a[i + 1])) {
				return false;
			}
		} else {
			if (!(a[i] > a[i + 1])) {
				return false;
			}
		}
	}
	return true;
}

static void checkWiggleOne(const vector<int>& src, const char* what) {
	vector<int> expect = src;
	sort(expect.begin(), expect.end());
	vector<int> a = src;
	Code06_WiggleSortII::wiggleSort(a);
	CHECK(isWiggle(a), what);
	vector<int> got = a;
	sort(got.begin(), got.end());
	CHECK(got == expect, "摇摆排序：元素多重集必须保持不变");
}

// 判断一个多重集能否排成 a[0]<a[1]>a[2]<a[3]...（严格不等号）
//
// 判据（奇数长度时比「众数 <= (n+1)/2」更严）：
//   (1) 众数出现次数 mx <= (n+1)/2；
//   (2) 若 n 为奇数且 mx == (n+1)/2，则众数必须是最小值。
// 例：{0,1,1,1,2} 与 {1,1,2,2,2} 虽然 mx=3=(5+1)/2，但都排不出 a0<a1>a2<...，
// 因为奇数长度的峰只有 k 个、谷有 k+1 个，出现 k+1 次的值只能全塞进谷位，
// 而谷位含位置 0，位置 0 前面没有元素，只能是「不大于所有邻居」，故该值必须最小。
static bool canWiggle(const vector<int>& a) {
	int n = (int) a.size();
	if (n == 0) {
		return true;
	}
	vector<int> s = a;
	sort(s.begin(), s.end());
	int mx = 1, cur = 1, majVal = s[0];
	for (int i = 1; i < n; i++) {
		if (s[i] == s[i - 1]) {
			if (++cur > mx) {
				mx = cur;
				majVal = s[i];
			}
		} else {
			cur = 1;
		}
	}
	if (mx > (n + 1) / 2) {
		return false;
	}
	if ((n & 1) && mx == (n + 1) / 2) {
		return majVal == s[0];
	}
	return true;
}

// 暴力判据（只给很小的 n 用）：枚举全排列，看有没有一个能摇摆起来的
static bool canWiggleBrute(const vector<int>& a) {
	vector<int> s = a;
	sort(s.begin(), s.end());
	do {
		if (isWiggle(s)) {
			return true;
		}
	} while (next_permutation(s.begin(), s.end()));
	return false;
}

// 生成「保证有解」的数组
static vector<int> genValidWiggle(int n, int alpha) {
	for (int attempt = 0; attempt < 500; attempt++) {
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = rnd(0, alpha - 1);
		}
		if (canWiggle(a)) {
			return a;
		}
	}
	return vector<int>();
}

static void testWiggleSortII() {
	cout << "[6] 摇摆排序 II" << endl;

	// (0) 先验证 canWiggle 这条判据本身：与「枚举全排列」的结论逐个对齐
	for (int n = 1; n <= 7; n++) {
		for (int t = 0; t < 400; t++) {
			vector<int> a(n);
			for (int i = 0; i < n; i++) {
				a[i] = rnd(0, 2);
			}
			CHECK(canWiggle(a) == canWiggleBrute(a), "摇摆排序：有解判据与全排列枚举一致");
		}
	}
	// 两个「看着够多其实无解」的例子，必须被判成无解
	{
		vector<int> a{0, 1, 1, 1, 2};
		CHECK(!canWiggle(a), "摇摆排序：{0,1,1,1,2} 应判为无解");
	}
	{
		vector<int> a{1, 1, 2, 2, 2};
		CHECK(!canWiggle(a), "摇摆排序：{1,1,2,2,2} 应判为无解");
	}
	{
		vector<int> a{0, 0, 0, 1, 2};
		CHECK(canWiggle(a), "摇摆排序：{0,0,0,1,2} 应判为有解");
	}

	// (a) 小数据随机（值域 2..6），重复值多，是对严格不等号最狠的考验
	for (int n = 1; n <= 200; n++) {
		for (int t = 0; t < 8; t++) {
			vector<int> a = genValidWiggle(n, rnd(2, 6));
			if (a.empty()) {
				continue;
			}
			checkWiggleOne(a, "摇摆排序：小数据随机（有解保证）");
		}
	}

	// (b) 每个 n 连跑 3 次，暴露随机化带来的不稳定
	for (int n = 1; n <= 80; n++) {
		vector<int> a = genValidWiggle(n, 3);
		if (a.empty()) {
			continue;
		}
		for (int t = 0; t < 3; t++) {
			checkWiggleOne(a, "摇摆排序：同一输入重复运行");
		}
	}

	// (c) 极端重复：中位数占了 ceil(n/2) 个，是唯一可能失败的结构
	{
		int n = 100000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = i / 2; // 0,0,1,1,2,2,... 每个值恰好两个
		}
		checkWiggleOne(a, "摇摆排序：n=1e5 每个值两个");
	}
	{
		int n = 99999;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (i < 50000) ? 0 : (i - 49999); // 0 出现 50000 次 = ceil(n/2)
		}
		checkWiggleOne(a, "摇摆排序：n=99999 最小值占一半");
	}
	{
		int n = 100000;
		vector<int> a(n);
		for (int i = 0; i < n; i++) {
			a[i] = (i < 50000) ? 0 : (i - 49999); // 0 出现 50000 次 = n/2
		}
		checkWiggleOne(a, "摇摆排序：n=1e5 最小值占一半");
	}
	{
		vector<int> a{0, 1, 0};
		checkWiggleOne(a, "摇摆排序：n=3 最小值占 2 个");
	}
	{
		vector<int> a{0, 1};
		checkWiggleOne(a, "摇摆排序：n=2");
	}
}

// ============================================================

int main() {
	testCantorExpansion();
	testInverseCantorExpansion();
	testJoseph();
	testJosephFollowUp();
	testPerfectShuffle();
	testWiggleSortII();
	cout << "all pass" << endl;
	return 0;
}