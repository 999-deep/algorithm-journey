// ============================================================
// 第 143 集【扩展】同余最短路 —— tests.cpp
// 暴力对拍 + 最大数据边界检查
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_Elevator.cpp"
#include "Code02_CattleFence.cpp"
#include "Code03_SmallMultiple.cpp"
#include "Code04_MomoEquation1.cpp"
#include "Code04_MomoEquation2.cpp"
#include "Code04_MomoEquation3.cpp"
#include "Code05_Knapsack.cpp"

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
// 1. 跳楼机 P3403
// ============================================================

// 暴力：楼层 1..h，能 +x / +y / +z（回到 1 层已经在集合里）
static long long bruteElevator(long long h, int x, int y, int z) {
	vector<char> vis((size_t) h + 1, 0);
	vector<long long> q;
	q.reserve((size_t) h + 1);
	vis[1] = 1;
	q.push_back(1);
	long long cnt = 1;
	for (size_t head = 0; head < q.size(); head++) {
		long long u = q[head];
		int d[3] = { x, y, z };
		for (int k = 0; k < 3; k++) {
			long long v = u + d[k];
			if (v <= h && !vis[(size_t) v]) {
				vis[(size_t) v] = 1;
				q.push_back(v);
				cnt++;
			}
		}
	}
	return cnt;
}

static long long runElevator(long long h, int x, int y, int z) {
	using E = Code01_Elevator;
	E::h = h - 1;
	E::x = x;
	E::y = y;
	E::z = z;
	E::prepare();
	for (int i = 0; i < x; i++) {
		E::addEdge(i, (i + y) % x, y);
		E::addEdge(i, (i + z) % x, z);
	}
	return E::compute();
}

static void testElevator() {
	// 小数据暴力对拍
	for (g_case = 1; g_case <= 300; g_case++) {
		long long h = rnd(1, 400);
		int x = rnd(1, 40), y = rnd(1, 40), z = rnd(1, 40);
		long long got = runElevator(h, x, y, z);
		long long want = bruteElevator(h, x, y, z);
		CHECK(got == want, "elevator small");
	}
	// 中等数据暴力对拍（h 到 20 万）
	for (g_case = 1; g_case <= 10; g_case++) {
		long long h = rnd(1000, 200000);
		int x = rnd(1, 100000), y = rnd(1, 100000), z = rnd(1, 100000);
		long long got = runElevator(h, x, y, z);
		long long want = bruteElevator(h, x, y, z);
		CHECK(got == want, "elevator mid");
	}
	// 边界：h = 2^63-1
	long long HMAX = 9223372036854775807LL;
	CHECK(runElevator(HMAX, 1, 1, 1) == HMAX, "elevator hmax x=y=z=1");
	CHECK(runElevator(1, 1, 1, 1) == 1, "elevator h=1");
	CHECK(runElevator(1, 99999, 99998, 99997) == 1, "elevator h=1 big step");
	for (int t : { 2, 3, 7, 99991, 100000 }) {
		long long want = (HMAX - 1) / t + 1;
		CHECK(runElevator(HMAX, t, t, t) == want, "elevator hmax equal steps");
	}
	// 只有一个方向能走：h=1e18, x=1 -> 全部到达
	CHECK(runElevator(1000000000000000000LL, 1, 99999, 100000)
			== 1000000000000000000LL, "elevator x=1");
}

// ============================================================
// 2. 牛场围栏 P2662
// ============================================================

// 暴力：把所有可消出的长度标出来，再做完全背包到一定上界，最后一个凑不出的就是答案
static int bruteFence(int m, const vector<int>& arr) {
	static bool al[3005];
	memset(al, 0, sizeof(al));
	int mn = INT_MAX;
	for (int a : arr) {
		for (int j = max(1, a - m); j <= a; j++) {
			al[j] = true;
			mn = min(mn, j);
		}
	}
	if (mn == 1) {
		return -1; // 1 能拼出一切
	}
	int g = 0;
	for (int j = 1; j <= 3000; j++) {
		if (al[j]) {
			g = std::gcd(g, j);
		}
	}
	if (g != 1) {
		return -1; // 有无限多个长度永远凑不出
	}
	int mx = 0;
	for (int j = 1; j <= 3000; j++) {
		if (al[j]) {
			mx = j;
		}
	}
	int B = 2 * mx * mx + 5 * mx + 10;
	vector<char> reach(B + 1, 0);
	reach[0] = 1;
	for (int j = 1; j <= mx; j++) {
		if (al[j]) {
			for (int s = j; s <= B; s++) {
				if (reach[s - j]) {
					reach[s] = 1;
				}
			}
		}
	}
	for (int s = B - mx + 1; s <= B; s++) {
		CHECK(reach[s] != 0, "fence brute bound too small");
	}
	int ans = -1;
	for (int s = 1; s <= B; s++) {
		if (!reach[s]) {
			ans = s;
		}
	}
	return ans;
}

static int runFence(int m, const vector<int>& arr) {
	using F = Code02_CattleFence;
	F::n = (int) arr.size();
	F::m = m;
	F::x = F::inf;
	int minj = INT_MAX;
	for (int i = 0; i < (int) arr.size(); i++) {
		F::arr[i + 1] = arr[i];
		minj = min(minj, max(1, arr[i] - m));
	}
	F::x = minj;
	F::prepare();
	return F::compute();
}

// 独立实现（大数据的交叉验证）：隐式边最短路，不建链式前向星
static int refFence(int m, const vector<int>& arr) {
	static bool al[3005];
	memset(al, 0, sizeof(al));
	int mn = INT_MAX;
	for (int a : arr) {
		for (int j = max(1, a - m); j <= a; j++) {
			al[j] = true;
			mn = min(mn, j);
		}
	}
	if (mn == 1) {
		return -1;
	}
	vector<int> lens;
	for (int j = mn; j <= 3000; j++) {
		if (al[j]) {
			lens.push_back(j);
		}
	}
	int x = mn;
	vector<int> dist(x, INT_MAX);
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
	dist[0] = 0;
	pq.push({ 0, 0 });
	while (!pq.empty()) {
		pair<int, int> cur = pq.top();
		pq.pop();
		int d = cur.first, u = cur.second;
		if (d != dist[u]) {
			continue;
		}
		for (int len : lens) {
			int v = (u + len) % x;
			if (d + len < dist[v]) {
				dist[v] = d + len;
				pq.push({ dist[v], v });
			}
		}
	}
	int ans = 0;
	for (int i = 1; i < x; i++) {
		if (dist[i] == INT_MAX) {
			return -1;
		}
		ans = max(ans, dist[i] - x);
	}
	return ans;
}

static void testFence() {
	// 小数据暴力对拍
	for (g_case = 1; g_case <= 400; g_case++) {
		int n = rnd(1, 6);
		int m = rnd(1, 25);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1, 30);
		}
		int got = runFence(m, arr);
		int want = bruteFence(m, arr);
		CHECK(got == want, "fence small");
	}
	// 随机大数据 vs 独立实现
	for (g_case = 1; g_case <= 20; g_case++) {
		int n = rnd(1, 100);
		int m = rnd(1, 3000);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1, 3000);
		}
		int got = runFence(m, arr);
		int want = refFence(m, arr);
		CHECK(got == want, "fence big");
	}
	// 构造：x 落在中间（边数上界附近）
	for (g_case = 1; g_case <= 5; g_case++) {
		int n = 100, m = 1500;
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rnd(1500, 3000);
		}
		int got = runFence(m, arr);
		int want = refFence(m, arr);
		CHECK(got == want, "fence heavy");
	}
	// 边界：arr[i] <= m 导致 1 可用
	{
		vector<int> arr = { 5, 7, 9 };
		CHECK(runFence(10, arr) == -1, "fence 1 reachable");
		CHECK(refFence(10, arr) == -1, "fence 1 reachable ref");
	}
	// 边界：范围短、凑不出 1、2
	{
		vector<int> arr = { 4, 6, 8 };
		CHECK(runFence(1, arr) == 2, "fence 3..8");
		CHECK(refFence(1, arr) == 2, "fence 3..8 ref");
	}
	// 边界：只有 2999 / 3000 两种长度，最大凑不出的数是 Frobenius 数
	{
		vector<int> arr = { 3000 };
		CHECK(runFence(1, arr) == 2999 * 3000 - 2999 - 3000, "fence frobenius 2999/3000");
		CHECK(refFence(1, arr) == 2999 * 3000 - 2999 - 3000, "fence frobenius ref");
	}
	// 单根木棍，len 1..3000, m = 2999 -> 能消出 1..3000 全部，答案 -1
	{
		vector<int> arr = { 3000 };
		CHECK(runFence(2999, arr) == -1, "fence single stick all lengths");
	}
}

// ============================================================
// 3. 正整数倍的最小数位和 ARC084 B
// ============================================================

// 独立实现：状态是余数，边是「末尾加数字 d」，代价 d，跑 dijkstra
static int refSmallMultiple(int k) {
	vector<int> dist(k, INT_MAX);
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
	for (int d = 1; d <= 9; d++) {
		int r = d % k;
		if (d < dist[r]) {
			dist[r] = d;
			pq.push({ d, r });
		}
	}
	while (!pq.empty()) {
		pair<int, int> cur = pq.top();
		pq.pop();
		int cost = cur.first, u = cur.second;
		if (cost != dist[u]) {
			continue;
		}
		for (int d = 0; d <= 9; d++) {
			int v = (u * 10 + d) % k;
			if (cost + d < dist[v]) {
				dist[v] = cost + d;
				pq.push({ dist[v], v });
			}
		}
	}
	return dist[0];
}

static int runSmallMultiple(int k) {
	using S = Code03_SmallMultiple;
	S::k = k;
	memset(S::visit, 0, sizeof(S::visit));
	return S::bfs();
}

static void testSmallMultiple() {
	for (g_case = 2; g_case <= 2000; g_case++) {
		int got = runSmallMultiple(g_case);
		int want = refSmallMultiple(g_case);
		CHECK(got == want, "small multiple up to 2000");
	}
	for (g_case = 1; g_case <= 20; g_case++) {
		int k = rnd(2001, 100000);
		int got = runSmallMultiple(k);
		int want = refSmallMultiple(k);
		CHECK(got == want, "small multiple random big");
	}
	for (int k : { 2, 9, 10, 65536, 99991, 100000 }) {
		CHECK(runSmallMultiple(k) == refSmallMultiple(k), "small multiple boundary");
	}
	CHECK(runSmallMultiple(2) == 1, "small multiple k=2 (10)");
	CHECK(runSmallMultiple(10) == 1, "small multiple k=10 (10)");
}

// ============================================================
// 4. 墨墨的等式 P2371（三个版本）
// ============================================================

static long long bruteMomo(const vector<int>& vals, long long l, long long r) {
	int R = (int) r;
	vector<char> reach(R + 1, 0);
	reach[0] = 1;
	for (int v : vals) {
		if (v > 0) {
			for (int s = v; s <= R; s++) {
				if (reach[s - v]) {
					reach[s] = 1;
				}
			}
		}
	}
	long long cnt = 0;
	for (long long s = l; s <= r; s++) {
		cnt += reach[(size_t) s];
	}
	return cnt;
}

static long long runMomo1(const vector<int>& vals, long long l, long long r) {
	using M = Code04_MomoEquation1;
	M::n = (int) vals.size();
	M::l = l - 1;
	M::r = r;
	M::x = 0;
	bool inited = false;
	for (int vi : vals) {
		if (vi != 0) {
			if (!inited) {
				M::x = vi;
				M::prepare();
				inited = true;
			} else {
				for (int j = 0; j < M::x; j++) {
					M::addEdge(j, (j + vi) % M::x, vi);
				}
			}
		}
	}
	if (!inited) {
		// 原 java 里 x 一直是 0 的情形（全 0 输入），先清掉上一轮残留
		M::x = 1;
		M::prepare();
		M::x = 0;
	}
	return M::compute();
}

static long long runMomo2(const vector<int>& vals, long long l, long long r) {
	using M = Code04_MomoEquation2;
	M::n = (int) vals.size();
	M::l = l - 1;
	M::r = r;
	for (int i = 1; i <= M::n; i++) {
		M::v[i] = vals[i - 1];
	}
	return M::compute();
}

static long long runMomo3(const vector<int>& vals, long long l, long long r) {
	using M = Code04_MomoEquation3;
	M::n = (int) vals.size();
	M::l = l - 1;
	M::r = r;
	M::size = 0;
	for (int x : vals) {
		if (x != 0) {
			M::v[++M::size] = x;
		}
	}
	if (M::size == 0) {
		M::v[1] = 0; // compute 会读 v[1]，对应 java 的零初始化
	}
	return M::compute();
}

static void testMomo() {
	// 小数据三版本暴力对拍（含 0 和空集合）
	for (g_case = 1; g_case <= 250; g_case++) {
		int n = rnd(0, 5);
		vector<int> vals(n);
		for (int i = 0; i < n; i++) {
			vals[i] = rnd(0, 12);
		}
		long long l = rnd(1, 200);
		long long r = l + rnd(0, 200);
		long long want = bruteMomo(vals, l, r);
		CHECK(runMomo1(vals, l, r) == want, "momo1 small");
		CHECK(runMomo2(vals, l, r) == want, "momo2 small");
		CHECK(runMomo3(vals, l, r) == want, "momo3 small");
	}
	// 中等数据（数值到 500，区间到 5000）
	for (g_case = 1; g_case <= 40; g_case++) {
		int n = rnd(0, 6);
		vector<int> vals(n);
		for (int i = 0; i < n; i++) {
			vals[i] = rnd(0, 500);
		}
		long long l = rnd(1, 2000);
		long long r = l + rnd(0, 3000);
		long long want = bruteMomo(vals, l, r);
		CHECK(runMomo1(vals, l, r) == want, "momo1 mid");
		CHECK(runMomo2(vals, l, r) == want, "momo2 mid");
		CHECK(runMomo3(vals, l, r) == want, "momo3 mid");
	}
	// 边界：什么也凑不出的输入
	{
		vector<int> vals = { 0, 0 };
		CHECK(runMomo1(vals, 1, 100) == 0, "momo1 all zero");
		CHECK(runMomo2(vals, 1, 100) == 0, "momo2 all zero");
		CHECK(runMomo3(vals, 1, 100) == 0, "momo3 all zero");
	}
	// 边界：有 1 -> 区间内全部可达
	{
		vector<int> vals = { 0, 1, 7, 13 };
		CHECK(runMomo1(vals, 1, 1000000000000LL) == 1000000000000LL, "momo1 has 1");
		CHECK(runMomo2(vals, 1, 1000000000000LL) == 1000000000000LL, "momo2 has 1");
		CHECK(runMomo3(vals, 1, 1000000000000LL) == 1000000000000LL, "momo3 has 1");
	}
	// 大边界：所有数都等于 v，可达数就是 v 的倍数
	for (int v : { 1, 2, 3, 484, 499999, 500000 }) {
		vector<int> vals(12, v);
		long long l = 1, r = 1000000000000LL;
		long long want = r / v - (l - 1) / v;
		CHECK(runMomo1(vals, l, r) == want, "momo1 big equal");
		CHECK(runMomo2(vals, l, r) == want, "momo2 big equal");
		CHECK(runMomo3(vals, l, r) == want, "momo3 big equal");
	}
	// 最大数据：n=12、数值 4e5~5e5、区间到 1e12，三版本必须一致
	for (g_case = 1; g_case <= 2; g_case++) {
		vector<int> vals(12);
		for (int i = 0; i < 12; i++) {
			vals[i] = rnd(400000, 500000);
		}
		long long l = rnd(1, 1000000);
		long long r = 1000000000000LL;
		long long a = runMomo1(vals, l, r);
		long long b = runMomo2(vals, l, r);
		long long c = runMomo3(vals, l, r);
		CHECK(a == b && b == c, "momo heavy agree");
		CHECK(a >= 0 && a <= r - l + 1, "momo heavy range");
	}
}

// ============================================================
// 5. 背包 P9140
// ============================================================

static long long bruteKnapsack(const vector<int>& vv, const vector<int>& cc, int jobv) {
	const long long NEG = LLONG_MIN / 4;
	vector<long long> dp(jobv + 1, NEG);
	dp[0] = 0;
	for (int s = 1; s <= jobv; s++) {
		for (size_t i = 0; i < vv.size(); i++) {
			if (s >= vv[i] && dp[s - vv[i]] != NEG) {
				dp[s] = max(dp[s], dp[s - vv[i]] + cc[i]);
			}
		}
	}
	return dp[jobv] == NEG ? -1 : dp[jobv];
}

static void knapsackPrepare(const vector<int>& vv, const vector<int>& cc) {
	using K = Code05_Knapsack;
	K::n = (int) vv.size();
	double best = 0;
	for (int i = 1; i <= K::n; i++) {
		K::v[i] = vv[i - 1];
		K::c[i] = cc[i - 1];
		double ratio = (double) cc[i - 1] / vv[i - 1];
		if (ratio > best) {
			best = ratio;
			K::x = vv[i - 1];
			K::y = cc[i - 1];
		}
	}
	K::compute();
}

static long long knapsackQuery(long long jobv) {
	using K = Code05_Knapsack;
	int r = (int) (jobv % K::x);
	if (K::dp[r] == K::inf) {
		return -1;
	}
	return jobv / K::x * K::y + K::dp[r];
}

static void testKnapsack() {
	// 小数据暴力对拍。
	// 注意：本题同余最短路的公式只在「体积足够大」时成立（题目保证 jobv >= 1e11），
	// 体积很小时答案可能被高估（dp 的补偿用了比 jobv 还大的非基准物品体积），
	// 所以这里只对 V >= 2000 的部分对拍，小体积段不属于该算法的适用范围。
	for (g_case = 1; g_case <= 300; g_case++) {
		int n = rnd(1, 4);
		vector<int> vv(n), cc(n);
		for (int i = 0; i < n; i++) {
			vv[i] = rnd(1, 8);
			cc[i] = rnd(1, 20);
		}
		knapsackPrepare(vv, cc);
		for (int t = 0; t < 5; t++) {
			int jobv = rnd(2000, 3000);
			long long got = knapsackQuery(jobv);
			long long want = bruteKnapsack(vv, cc, jobv);
			CHECK(got == want, "knapsack small");
		}
	}
	// 单物品
	{
		knapsackPrepare({ 3 }, { 7 });
		CHECK(knapsackQuery(12) == 28, "knapsack 3|7 12");
		CHECK(knapsackQuery(13) == -1, "knapsack 3|7 13");
		CHECK(knapsackQuery(3) == 7, "knapsack 3|7 3");
		CHECK(knapsackQuery(1000000000000LL) == -1, "knapsack 3|7 1e12");
	}
	// 全部等比例：v=2i, c=i，每单位体积价值 0.5
	{
		vector<int> vv, cc;
		for (int i = 1; i <= 4; i++) {
			vv.push_back(2 * i);
			cc.push_back(i);
		}
		knapsackPrepare(vv, cc);
		CHECK(knapsackQuery(1000000000000LL) == 500000000000LL, "knapsack equal ratio even");
		CHECK(knapsackQuery(999999999999LL) == -1, "knapsack equal ratio odd");
	}
	// 有 1 号物品：任意体积都能凑满，答案恰好 = jobv
	{
		vector<int> vv = { 1 }, cc = { 1 };
		for (int i = 2; i <= 50; i++) {
			int vi = rnd(2, 100000);
			vv.push_back(vi);
			cc.push_back(vi - 1); // 比值都 < 1
		}
		knapsackPrepare(vv, cc);
		for (int t = 0; t < 20; t++) {
			long long jobv = rnd((int) 1e9, 2000000000) * 500LL + rnd(0, 499);
			CHECK(knapsackQuery(jobv) == jobv, "knapsack v=1");
		}
		CHECK(knapsackQuery(1000000000000LL) == 1000000000000LL, "knapsack v=1 1e12");
	}
	// 最大数据：n=50、m 由循环代替、v 全 = 99991，只有 99991 的倍数能凑
	{
		vector<int> vv(50, 99991), cc;
		int maxc = 0;
		for (int i = 0; i < 50; i++) {
			int ci = rnd(1, 1000000);
			cc.push_back(ci);
			maxc = max(maxc, ci);
		}
		knapsackPrepare(vv, cc);
		for (int t = 0; t < 100000; t++) {
			long long jobv = rnd(100000, 1000000) * 1000000LL + rnd(0, 999999);
			long long got = knapsackQuery(jobv);
			long long want = (jobv % 99991 == 0) ? jobv / 99991 * maxc : -1;
			CHECK(got == want, "knapsack big 99991");
		}
	}
	// 最大数据：n=50、v 各不相同（v 到 1e5），跑 1e5 次查询看规模
	{
		vector<int> vv, cc;
		for (int i = 0; i < 50; i++) {
			vv.push_back(rnd(90000, 100000));
			cc.push_back(rnd(1, 1000000));
		}
		knapsackPrepare(vv, cc);
		long long last = -1;
		for (int t = 0; t < 100000; t++) {
			long long jobv = rnd(100000, 1000000) * 1000000LL + rnd(0, 999999);
			long long got = knapsackQuery(jobv);
			CHECK(got >= -1 && got <= jobv * 1000000LL, "knapsack big range");
			last = got;
		}
		(void) last;
	}
}

int main() {
	ios::sync_with_stdio(false);
	cerr << "test elevator..." << endl;
	testElevator();
	cerr << "test cattle fence..." << endl;
	testFence();
	cerr << "test small multiple..." << endl;
	testSmallMultiple();
	cerr << "test momo equation..." << endl;
	testMomo();
	cerr << "test knapsack..." << endl;
	testKnapsack();
	cout << "all pass" << endl;
	return 0;
}