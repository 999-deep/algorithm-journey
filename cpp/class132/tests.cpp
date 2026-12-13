// ============================================================
// 第 132 集 tests.cpp：对拍 + 边界
//   Code01 休息k分钟最大会议和     —— 子集枚举暴力
//   Code02 炮兵阵地                —— 全格子子集枚举暴力
//   Code03 还原数组的方法数        —— 全部赋值枚举暴力（4 个实现互相对拍）
//   Code04 粉刷房子III             —— 全部涂色枚举暴力（4 个实现互相对拍）
//   Code05 挖砖块                  —— 全部「每行取几块」序列枚举暴力
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_MeetingRestK.cpp"
#include "Code02_SoldierPosition1.cpp"
#include "Code02_SoldierPosition2.cpp"
#include "Code03_WaysOfRevert1.cpp"
#include "Code03_WaysOfRevert2.cpp"
#include "Code04_PaintHouseIII.cpp"
#include "Code05_DiggingBricks1.cpp"
#include "Code05_DiggingBricks2.cpp"

static std::mt19937 rng(20261211u);

static int rr(int lo, int hi) {
	return lo + (int)(rng() % (uint32_t)(hi - lo + 1));
}

static int failCount = 0;

static void expect(bool ok, const string& what) {
	if (!ok) {
		cout << "[FAIL] " << what << "\n";
		failCount++;
	}
}

// ============================================================
// Code01：子集枚举
// ============================================================
static long long bruteMeeting(const vector<int>& arr, int k) {
	int n = (int)arr.size();
	long long best = 0;
	for (int mask = 0; mask < (1 << n); mask++) {
		long long sum = 0;
		int prev = -1;
		bool ok = true;
		for (int i = 0; i < n && ok; i++) {
			if ((mask >> i) & 1) {
				if (prev != -1) {
					long long gap = 0;
					for (int t = prev + 1; t < i; t++) {
						gap += arr[t];
					}
					if (gap < k) {
						ok = false;
					}
				}
				sum += arr[i];
				prev = i;
			}
		}
		if (ok) {
			best = std::max(best, sum);
		}
	}
	return best;
}

static void testCode01() {
	cout << "Code01 对拍 ... ";
	for (int it = 0; it < 300; it++) {
		int n = rr(1, 10);
		int v = rr(1, 10);
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rr(1, v);
		}
		int k = rr(1, 30);
		long long b = bruteMeeting(arr, k);
		long long a1 = Code01_MeetingRestK::best1(arr, k);
		long long a2 = Code01_MeetingRestK::best2(arr, k);
		expect(a1 == b, "best1 != brute, n=" + to_string(n) + " k=" + to_string(k));
		expect(a2 == b, "best2 != brute, n=" + to_string(n) + " k=" + to_string(k));
	}
	// k 大于全部会议时长：只能选一个
	{
		vector<int> arr = {5, 3, 9, 2};
		expect(Code01_MeetingRestK::best2(arr, 100) == 9, "k>total 时应选单个最大");
		expect(Code01_MeetingRestK::best1(arr, 100) == 9, "k>total 时应选单个最大(best1)");
	}
	// 中等规模 best1 vs best2
	{
		int n = 20000;
		vector<int> arr(n);
		for (int i = 0; i < n; i++) {
			arr[i] = rr(1, 1000);
		}
		for (int k : {1, 7, 100, 1000}) {
			expect(Code01_MeetingRestK::best1(arr, k) == Code01_MeetingRestK::best2(arr, k),
				"中等规模 best1 != best2, k=" + to_string(k));
		}
	}
	// 最大边界 n = 10^6
	{
		int n = 1000000;
		vector<int> ones(n, 1);
		long long a = Code01_MeetingRestK::best2(ones, 1);
		expect(a == (n + 1) / 2, "n=1e6 全1 k=1 应为 ceil(n/2)");
		vector<int> big(n, 1000000);
		long long b = Code01_MeetingRestK::best2(big, 1000000);
		long long want = (long long)((n + 1) / 2) * 1000000;
		expect(b == want, "n=1e6 全1e6 k=1e6 应为 ceil(n/2)*1e6");
	}
	cout << (failCount == 0 ? "ok" : "有失败") << "\n";
}

// ============================================================
// Code02：全格子子集枚举
// ============================================================
static int bruteSoldier(int n, int m, const vector<vector<int>>& g) {
	int cells = n * m;
	expect(cells <= 20, "bruteSoldier 规模过大");
	int best = 0;
	for (int mask = 0; mask < (1 << cells); mask++) {
		int pc = __builtin_popcount((unsigned)mask);
		if (pc <= best) {
			continue;
		}
		bool ok = true;
		for (int a = 0; a < cells && ok; a++) {
			if (((mask >> a) & 1) == 0) {
				continue;
			}
			int r = a / m, c = a % m;
			if (g[r][c] != 1) {
				ok = false;
				break;
			}
			for (int b = a + 1; b < cells && ok; b++) {
				if (((mask >> b) & 1) == 0) {
					continue;
				}
				int r2 = b / m, c2 = b % m;
				if (r == r2 && std::abs(c - c2) <= 2) {
					ok = false;
				}
				if (c == c2 && std::abs(r - r2) <= 2) {
					ok = false;
				}
			}
		}
		if (ok) {
			best = pc;
		}
	}
	return best;
}

static int callSoldier1(int n, int m, const vector<vector<int>>& g) {
	using S = Code02_SoldierPosition1;
	S::n = n;
	S::m = m;
	S::k = 0;
	memset(S::grid, 0, sizeof(S::grid));
	memset(S::dp, 0, sizeof(S::dp));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			S::grid[i][j] = g[i][j];
		}
	}
	S::prepare(0, 0);
	return S::compute();
}

static int callSoldier2(int n, int m, const vector<vector<int>>& g) {
	using S = Code02_SoldierPosition2;
	S::n = n;
	S::m = m;
	S::k = 0;
	memset(S::grid, 0, sizeof(S::grid));
	memset(S::memo, 0, sizeof(S::memo));
	memset(S::dp, 0, sizeof(S::dp));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			S::grid[i][j] = g[i][j];
		}
	}
	S::prepare(0, 0);
	return S::compute();
}

static void testCode02() {
	cout << "Code02 对拍 ... ";
	for (int it = 0; it < 150; it++) {
		int n = rr(1, 4);
		int m = rr(1, 4);
		vector<vector<int>> g(n, vector<int>(m));
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				g[i][j] = rr(0, 1);
			}
		}
		int b = bruteSoldier(n, m, g);
		int a1 = callSoldier1(n, m, g);
		int a2 = callSoldier2(n, m, g);
		expect(a1 == b, "v1 != brute, n=" + to_string(n) + " m=" + to_string(m));
		expect(a2 == b, "v2 != brute, n=" + to_string(n) + " m=" + to_string(m));
	}
	// 全 1 的 4x4、4x5
	for (int m : {3, 4, 5}) {
		vector<vector<int>> g(4, vector<int>(m, 1));
		int b = bruteSoldier(4, m, g);
		expect(callSoldier1(4, m, g) == b, "全P 4x" + to_string(m) + " v1 != brute");
		expect(callSoldier2(4, m, g) == b, "全P 4x" + to_string(m) + " v2 != brute");
	}
	// 最大边界 n=100, m=10，两版互相对拍
	{
		vector<vector<int>> g(100, vector<int>(10, 1));
		int a1 = callSoldier1(100, 10, g);
		int a2 = callSoldier2(100, 10, g);
		expect(a1 == a2, "100x10 全P v1 != v2");
		expect(a1 > 0, "100x10 全P 答案应为正");
	}
	// 10 列里只有第 0 列可放：同列上下间隔必须 >= 3，所以只能摆 0,3,6,...,99 共 34 个
	{
		vector<vector<int>> g(100, vector<int>(10, 0));
		for (int i = 0; i < 100; i++) {
			g[i][0] = 1;
		}
		int a1 = callSoldier1(100, 10, g);
		int a2 = callSoldier2(100, 10, g);
		expect(a1 == 34, "单列可放应为 34（间隔 3），实际 " + to_string(a1));
		expect(a2 == 34, "单列可放应为 34（空间压缩版），实际 " + to_string(a2));
	}
	cout << (failCount == 0 ? "ok" : "有失败") << "\n";
}

// ============================================================
// Code03：全部赋值枚举
// ============================================================
static long long bruteRevert(int n, int mm, const vector<int>& arr) {
	vector<int> pos;
	for (int i = 1; i <= n; i++) {
		if (arr[i] == 0) {
			pos.push_back(i);
		}
	}
	vector<int> a(n + 1);
	for (int i = 1; i <= n; i++) {
		a[i] = arr[i];
	}
	long long total = 1;
	for (size_t i = 0; i < pos.size(); i++) {
		total *= mm;
	}
	long long cnt = 0;
	for (long long code = 0; code < total; code++) {
		long long x = code;
		for (size_t i = 0; i < pos.size(); i++) {
			a[pos[i]] = (int)(x % mm) + 1;
			x /= mm;
		}
		bool ok = true;
		if (a[1] > a[2]) {
			ok = false;
		}
		if (ok && a[n] > a[n - 1]) {
			ok = false;
		}
		for (int i = 2; i <= n - 1 && ok; i++) {
			if (a[i] > std::max(a[i - 1], a[i + 1])) {
				ok = false;
			}
		}
		if (ok) {
			cnt++;
		}
	}
	return cnt;
}

static int callRevert1(int n, int mm, const vector<int>& arr, int which) {
	using S = Code03_WaysOfRevert1;
	S::n = n;
	S::m = mm;
	for (int i = 1; i <= n; i++) {
		S::arr[i] = arr[i];
	}
	if (which == 1) {
		return S::compute1();
	}
	if (which == 2) {
		return S::compute2();
	}
	return S::compute3();
}

static int callRevert2(int n, int mm, const vector<int>& arr) {
	using S = Code03_WaysOfRevert2;
	S::n = n;
	S::m = mm;
	for (int i = 1; i <= n; i++) {
		S::arr[i] = arr[i];
	}
	return S::compute();
}

static void testCode03() {
	cout << "Code03 对拍 ... ";
	for (int it = 0; it < 200; it++) {
		int n = rr(3, 6);
		int mm = rr(1, 3);
		vector<int> arr(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			if (rr(0, 99) < 60) {
				arr[i] = 0;
			} else {
				arr[i] = rr(1, mm);
			}
		}
		long long b = bruteRevert(n, mm, arr);
		int a1 = callRevert1(n, mm, arr, 1);
		int a2 = callRevert1(n, mm, arr, 2);
		int a3 = callRevert1(n, mm, arr, 3);
		int a4 = callRevert2(n, mm, arr);
		string tag = " n=" + to_string(n) + " m=" + to_string(mm);
		expect(a1 == b, "memo != brute" + tag);
		expect(a2 == b, "dp != brute" + tag);
		expect(a3 == b, "压缩 != brute" + tag);
		expect(a4 == b, "优化 != brute" + tag);
	}
	// 完全确定且合法：只有 1 种
	{
		vector<int> arr = {0, 1, 2, 2, 1};
		expect(callRevert2(4, 2, arr) == 1, "1,2,2,1 应只有 1 种");
		expect(callRevert1(4, 2, arr, 3) == 1, "1,2,2,1 应只有 1 种(压缩)");
	}
	// 完全确定但有严格峰值：0 种
	{
		vector<int> arr = {0, 1, 3, 1};
		expect(callRevert2(3, 3, arr) == 0, "1,3,1 应 0 种");
	}
	// 中等规模：三个 O(n*m^2) 版本 vs 优化版
	{
		int n = 3000;
		int mm = 200;
		vector<int> arr(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			arr[i] = (rr(0, 99) < 70) ? 0 : rr(1, mm);
		}
		int slow = callRevert1(n, mm, arr, 3);
		int slow2 = callRevert1(n, mm, arr, 2);
		int fast = callRevert2(n, mm, arr);
		expect(slow == slow2, "n=3000 压缩 vs 严格dp 不一致");
		expect(slow == fast, "n=3000 优化版 vs 压缩 不一致");
	}
	// 最大边界 n = 10^4 全 0
	{
		int n = 10000;
		int mm = 200;
		vector<int> arr(n + 1, 0);
		int a = callRevert2(n, mm, arr);
		int b = callRevert2(n, mm, arr);
		expect(a == b, "n=1e4 两次运行结果应一致");
		expect(a > 0, "n=1e4 全0 应有方法");
		cout << "(n=1e4 全0 答案 " << a << ") ";
	}
	cout << (failCount == 0 ? "ok" : "有失败") << "\n";
}

// ============================================================
// Code04：全部涂色枚举
// ============================================================
static long long brutePaint(const vector<int>& houses, const vector<vector<int>>& costs, int n, int c, int target) {
	vector<int> free_;
	for (int i = 0; i < n; i++) {
		if (houses[i] == 0) {
			free_.push_back(i);
		}
	}
	long long total = 1;
	for (size_t i = 0; i < free_.size(); i++) {
		total *= c;
	}
	long long best = LLONG_MAX;
	vector<int> col = houses;
	for (long long code = 0; code < total; code++) {
		long long x = code;
		for (size_t i = 0; i < free_.size(); i++) {
			col[free_[i]] = (int)(x % c) + 1;
			x /= c;
		}
		int blocks = 1;
		for (int i = 1; i < n; i++) {
			if (col[i] != col[i - 1]) {
				blocks++;
			}
		}
		if (blocks != target) {
			continue;
		}
		long long sum = 0;
		for (size_t i = 0; i < free_.size(); i++) {
			sum += costs[free_[i]][col[free_[i]] - 1];
		}
		best = std::min(best, sum);
	}
	return best == LLONG_MAX ? -1 : best;
}

static void testCode04() {
	cout << "Code04 对拍 ... ";
	for (int it = 0; it < 200; it++) {
		int n = rr(1, 5);
		int c = rr(1, 3);
		vector<int> houses(n);
		for (int i = 0; i < n; i++) {
			houses[i] = (rr(0, 99) < 50) ? 0 : rr(1, c);
		}
		vector<vector<int>> costs(n, vector<int>(c));
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < c; j++) {
				costs[i][j] = rr(1, 9);
			}
		}
		int target = rr(1, n);
		long long b = brutePaint(houses, costs, n, c, target);
		int a1 = Code04_PaintHouseIII::minCost1(houses, costs, n, c, target);
		int a2 = Code04_PaintHouseIII::minCost2(houses, costs, n, c, target);
		int a3 = Code04_PaintHouseIII::minCost3(houses, costs, n, c, target);
		int a4 = Code04_PaintHouseIII::minCost4(houses, costs, n, c, target);
		string tag = " n=" + to_string(n) + " c=" + to_string(c) + " t=" + to_string(target);
		expect(a1 == b, "minCost1 != brute" + tag);
		expect(a2 == b, "minCost2 != brute" + tag);
		expect(a3 == b, "minCost3 != brute" + tag);
		expect(a4 == b, "minCost4 != brute" + tag);
	}
	// LeetCode 官方三个例子
	{
		vector<int> hs = {0, 0, 0, 0, 0};
		vector<vector<int>> cs = {{1, 10}, {10, 1}, {10, 1}, {1, 10}, {5, 1}};
		expect(Code04_PaintHouseIII::minCost1(hs, cs, 5, 2, 3) == 9, "例1 minCost1");
		expect(Code04_PaintHouseIII::minCost2(hs, cs, 5, 2, 3) == 9, "例1 minCost2");
		expect(Code04_PaintHouseIII::minCost3(hs, cs, 5, 2, 3) == 9, "例1 minCost3");
		expect(Code04_PaintHouseIII::minCost4(hs, cs, 5, 2, 3) == 9, "例1 minCost4");
	}
	{
		vector<int> hs = {0, 2, 1, 2, 0};
		vector<vector<int>> cs = {{1, 10}, {10, 1}, {10, 1}, {1, 10}, {5, 1}};
		expect(Code04_PaintHouseIII::minCost1(hs, cs, 5, 2, 3) == 11, "例2 minCost1");
		expect(Code04_PaintHouseIII::minCost2(hs, cs, 5, 2, 3) == 11, "例2 minCost2");
		expect(Code04_PaintHouseIII::minCost3(hs, cs, 5, 2, 3) == 11, "例2 minCost3");
		expect(Code04_PaintHouseIII::minCost4(hs, cs, 5, 2, 3) == 11, "例2 minCost4");
	}
	{
		vector<int> hs = {3, 1, 2, 3};
		vector<vector<int>> cs = {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}, {1, 1, 1}};
		expect(Code04_PaintHouseIII::minCost1(hs, cs, 4, 3, 3) == -1, "例3 minCost1");
		expect(Code04_PaintHouseIII::minCost2(hs, cs, 4, 3, 3) == -1, "例3 minCost2");
		expect(Code04_PaintHouseIII::minCost3(hs, cs, 4, 3, 3) == -1, "例3 minCost3");
		expect(Code04_PaintHouseIII::minCost4(hs, cs, 4, 3, 3) == -1, "例4 minCost4");
	}
	// 最大边界 n=100, c=20, t=100
	{
		int n = 100, c = 20, target = 100;
		vector<int> hs(n, 0);
		vector<vector<int>> cs(n, vector<int>(c));
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < c; j++) {
				cs[i][j] = rr(1, 10000);
			}
		}
		int a4 = Code04_PaintHouseIII::minCost4(hs, cs, n, c, target);
		int a3 = Code04_PaintHouseIII::minCost3(hs, cs, n, c, target);
		expect(a4 == a3, "n=100,c=20,t=100 minCost3 != minCost4");
		expect(a4 > 0, "n=100,c=20,t=100 应有解");
		// t=1（全部同色）：minCost3 与 minCost4 必须一致
		int t1 = Code04_PaintHouseIII::minCost4(hs, cs, n, c, 1);
		int t1b = Code04_PaintHouseIII::minCost3(hs, cs, n, c, 1);
		expect(t1 == t1b, "t=1 minCost3 != minCost4");
	}
	cout << (failCount == 0 ? "ok" : "有失败") << "\n";
}

// ============================================================
// Code05：每行取几块的序列枚举
// ============================================================
static int bg[51][51];
static int bm;
static int bbest;

static void dfsBrick(int i, int n, int prevCnt, int used, int sum) {
	if (i > n) {
		bbest = std::max(bbest, sum);
		return;
	}
	int up = std::min(i, prevCnt + 1);
	for (int j = 0; j <= up; j++) {
		if (used + j > bm) {
			continue;
		}
		int add = 0;
		for (int k = 1; k <= j; k++) {
			add += bg[i][k];
		}
		dfsBrick(i + 1, n, j, used + j, sum + add);
	}
}

static int bruteBricks(int n, int m) {
	bm = m;
	bbest = 0;
	dfsBrick(1, n, 0, 0, 0);
	return bbest;
}

static void loadBricks(int n, const vector<vector<int>>& g) {
	for (int i = 0; i <= n + 1; i++) {
		for (int j = 0; j <= n + 1; j++) {
			bg[i][j] = 0;
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= i; j++) {
			bg[i][j] = g[i][j];
		}
	}
}

static int callBricks1(int n, int m, const vector<vector<int>>& g) {
	using S = Code05_DiggingBricks1;
	S::n = n;
	S::m = m;
	memset(S::grid, 0, sizeof(S::grid));
	memset(S::dp, 0, sizeof(S::dp));
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= i; j++) {
			S::grid[i][j] = g[i][j];
		}
	}
	return S::compute();
}

static int callBricks2(int n, int m, const vector<vector<int>>& g) {
	using S = Code05_DiggingBricks2;
	S::n = n;
	S::m = m;
	memset(S::grid, 0, sizeof(S::grid));
	memset(S::dp, 0, sizeof(S::dp));
	memset(S::max, 0, sizeof(S::max));
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= i; j++) {
			S::grid[i][j] = g[i][j];
		}
	}
	return S::compute();
}

static void testCode05() {
	cout << "Code05 对拍 ... ";
	for (int it = 0; it < 120; it++) {
		int n = rr(1, 7);
		int m = rr(1, 20);
		vector<vector<int>> g(n + 2, vector<int>(n + 2, 0));
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= i; j++) {
				g[i][j] = rr(0, 100);
			}
		}
		loadBricks(n, g);
		int b = bruteBricks(n, m);
		int a1 = callBricks1(n, m, g);
		int a2 = callBricks2(n, m, g);
		string tag = " n=" + to_string(n) + " m=" + to_string(m);
		expect(a1 == b, "v1 != brute" + tag);
		expect(a2 == b, "v2 != brute" + tag);
	}
	// 大边界 n=50, m=1300：两版互相对拍
	for (int it = 0; it < 5; it++) {
		int n = 50, m = 1300;
		vector<vector<int>> g(n + 2, vector<int>(n + 2, 0));
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= i; j++) {
				g[i][j] = rr(1, 100);
			}
		}
		int a1 = callBricks1(n, m, g);
		int a2 = callBricks2(n, m, g);
		expect(a1 == a2, "n=50 m=1300 v1 != v2, it=" + to_string(it));
		if (it == 0) {
			cout << "(n=50 答案 " << a1 << ") ";
		}
	}
	cout << (failCount == 0 ? "ok" : "有失败") << "\n";
}

int main() {
	cout << "==== class132 tests ====\n";
	testCode01();
	testCode02();
	testCode03();
	testCode04();
	testCode05();
	if (failCount != 0) {
		cout << "有 " << failCount << " 项失败\n";
		return 1;
	}
	cout << "all pass\n";
	return 0;
}