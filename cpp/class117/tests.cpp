// ============================================================
// 第 117 集【扩展】倍增算法和ST表  ·  tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：
//   1. 国旗计划（Code01）：小数据「枚举子集」暴力对拍 + 20 万条线段/1e9 点的最大边界
//   2. ST 表最大最小值（Code02）：全区间暴力对拍 + 50000 最大数据
//   3. ST 表 GCD（Code03）：全区间暴力对拍 + 1000 最大数据
//   4. 出现次数最多的数（Code04_1 / Code04_2）：暴力统计对拍 + 10 万最大数据
//   5. 二进制两个小问题（TwoSmallQuestions）：打印结果逐位核对 + 最大 x 边界
// ============================================================
#define NO_MAIN
#include "Code01_FlagPlan.cpp"
#include "Code02_SparseTableMaximumMinimum.cpp"
#include "Code03_SparseTableGCD.cpp"
#include "Code04_FrequentValues1.cpp"
#include "Code04_FrequentValues2.cpp"
#include "TwoSmallQuestions.cpp"

static int failed = 0;

#define CHECK(cond, msg)                                              \
	do {                                                              \
		if (!(cond)) {                                                \
			cout << "FAIL: " << msg << "  (tests.cpp:" << __LINE__ << ")\n"; \
			failed++;                                                 \
		}                                                             \
	} while (0)

static mt19937 rng(20251211u);

static int rnd(int l, int r) { // [l, r]
	return l + (int) (rng() % (unsigned) (r - l + 1));
}

// ---------------- 1. 国旗计划 ----------------
// 把环上的线段看成「从 a 顺时针走到 b」的弧，dist(a, x) = a 到 x 的顺时针距离
struct Arc {
	int a, b;
};

static int distOnCircle(int a, int x, int m) {
	return ((x - a) % m + m) % m;
}

// 线段 X 是否完全包含线段 Y（弧的话还要保证 Y 的方向也落在 X 里）
static bool arcContains(const Arc &X, const Arc &Y, int m) {
	int span = distOnCircle(X.a, X.b, m);
	int cy = distOnCircle(X.a, Y.a, m);
	int dy = distOnCircle(X.a, Y.b, m);
	return cy <= span && dy <= span && cy <= dy;
}

// 点 p 是否被线段 s 覆盖
// 注意：题目要的是「连续弧被覆盖」，不是「离散点被覆盖」——
// 例如 (1,3) 和 (3,5) 表面上盖住了 5 个点，但 5→1 那条边没被盖住，不算覆盖整环。
// 所以把圆按半格放大 2 倍：点 p 的坐标是 (2p) mod 2m，线段 a->b 覆盖 [A, A+S]，
// S = 2 * dist(a,b)，这样「点 + 边」都被算进去，用整数就能判连续覆盖。
static int scaledSpan(const Arc &s, int m) {
	return 2 * distOnCircle(s.a, s.b, m);
}

static bool arcCovers(const Arc &s, int q, int m) {
	int M = 2 * m;
	int A = (2 * s.a) % M;
	int S = scaledSpan(s, m);
	return ((q - A) % M + M) % M <= S;
}

static bool arcsCoverAll(const vector<Arc> &seg, int m) {
	int M = 2 * m;
	for (int q = 0; q < M; q++) {
		bool ok = false;
		for (const Arc &s : seg) {
			if (arcCovers(s, q, m)) {
				ok = true;
				break;
			}
		}
		if (!ok) {
			return false;
		}
	}
	return true;
}

// 暴力答案：必须选 x，枚举所有子集，找能覆盖整个环的最小子集大小
static int bruteFlagPlan(const vector<Arc> &seg, int m, int x) {
	int n = (int) seg.size();
	int best = n + 1;
	for (int mask = 0; mask < (1 << n); mask++) {
		if (!((mask >> x) & 1)) {
			continue;
		}
		int cnt = __builtin_popcount((unsigned) mask);
		if (cnt >= best) {
			continue;
		}
		vector<Arc> sub;
		for (int i = 0; i < n; i++) {
			if ((mask >> i) & 1) {
				sub.push_back(seg[i]);
			}
		}
		if (arcsCoverAll(sub, m)) {
			best = cnt;
		}
	}
	return best;
}

// 造一个满足题面保证（能覆盖整个环 + 线段互不包含）的随机实例
// 做法：先在一个「起点 1、按 gap 顺时针铺满整圈」的标准位置上造线段：
//   gap[i] 之和 == m，线段 i 的右端点至少盖到下一段的起点，于是必然覆盖整环；
//   每段长度只比 gap 多 0~1，长短接近，配合校验就几乎不会出现包含关系。
// 造完再做一次随机旋转（旋转是环上的对称变换，不会破坏上面两条性质）。
static bool validFlagPlanInstance(const vector<Arc> &seg, int m) {
	if (!arcsCoverAll(seg, m)) {
		return false;
	}
	int n = (int) seg.size();
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (i != j && arcContains(seg[i], seg[j], m)) {
				return false;
			}
		}
	}
	return true;
}

static bool makeFlagPlanInstance(int m, int n, vector<Arc> &seg) {
	int base = m / n, extra = m % n;
	vector<int> l(n), len(n);
	int cur = 1;
	for (int i = 0; i < n; i++) {
		int gap = base + (i < extra ? 1 : 0);
		l[i] = cur;
		len[i] = gap + rnd(0, 1);
		cur += gap;
	}
	int rot = rnd(0, m - 1);
	seg.clear();
	for (int i = 0; i < n; i++) {
		int a = (l[i] - 1 + rot) % m + 1;
		int b = (l[i] + len[i] - 1 + rot) % m + 1;
		if (a == b) {
			return false;
		}
		seg.push_back({a, b});
	}
	return validFlagPlanInstance(seg, m);
}

static void loadFlagPlan(const vector<Arc> &seg, int m) {
	Code01_FlagPlan::n = (int) seg.size();
	Code01_FlagPlan::m = m;
	for (int i = 1; i <= Code01_FlagPlan::n; i++) {
		Code01_FlagPlan::line[i][0] = i;
		Code01_FlagPlan::line[i][1] = seg[i - 1].a;
		Code01_FlagPlan::line[i][2] = seg[i - 1].b;
	}
	Code01_FlagPlan::compute();
}

// 独立实现：从线段 x 出发在「展开两遍」的线段上贪心跳，数一共用几条线段
static int greedyFlagPlan(int x) {
	int n = Code01_FlagPlan::n, m = Code01_FlagPlan::m;
	auto &L = Code01_FlagPlan::line;
	int aim = L[x][1] + m;
	int cur = x, cnt = 1;
	while (L[cur][2] < aim) {
		int lo = cur, hi = n << 1;
		while (lo < hi) {
			int mid = (lo + hi + 1) >> 1;
			if (L[mid][1] <= L[cur][2]) {
				lo = mid;
			} else {
				hi = mid - 1;
			}
		}
		if (lo == cur) {
			return -1;
		}
		cur = lo;
		cnt++;
		if (cnt > n + 2) {
			return -1;
		}
	}
	return cnt;
}

static void testFlagPlan() {
	// 1.1 小数据：枚举子集暴力对拍
	int cases = 0;
	for (int attempt = 0; attempt < 20000 && cases < 400; attempt++) {
		int m = rnd(5, 12);
		int n = rnd(2, min(6, m - 1));
		vector<Arc> seg;
		if (!makeFlagPlanInstance(m, n, seg)) {
			continue;
		}
		// 双保险：生成器造出来的实例必须真的满足题面保证
		if (!arcsCoverAll(seg, m)) {
			cout << "生成器 bug: 没覆盖整环\n";
			failed++;
			return;
		}
		bool contained = false;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < n; j++) {
				if (i != j && arcContains(seg[i], seg[j], m)) {
					contained = true;
				}
			}
		}
		if (contained) {
			cout << "生成器 bug: 存在包含关系的线段\n";
			failed++;
			return;
		}
		loadFlagPlan(seg, m);
		for (int x = 1; x <= n; x++) {
			int got = Code01_FlagPlan::ans[x];
			int want = bruteFlagPlan(seg, m, x - 1);
			CHECK(got == want, "国旗计划小数据 m=" << m << " n=" << n << " x=" << x
					<< " got=" << got << " want=" << want);
		}
		cases++;
	}
	CHECK(cases >= 300, "国旗计划小数据用例数不足: " << cases);
	cout << "  国旗计划 小数据对拍: " << cases << " 组\n";

	// 1.2 最大边界：n = 200000, m = 1e9，相邻线段首尾相接，最后一条跨过 m 接回起点
	{
		const int n = 200000, m = 1000000000, step = 5000;
		vector<Arc> seg(n);
		for (int i = 0; i < n; i++) {
			int a = 1 + i * step;
			int e = a + step;
			seg[i] = {a, (e - 1) % m + 1};
		}
		loadFlagPlan(seg, m);
		int base = -1;
		for (int t = 0; t < 20; t++) {
			int x = rnd(1, n);
			int got = Code01_FlagPlan::ans[x];
			int want = greedyFlagPlan(x);
			CHECK(got == want, "国旗计划大边界 x=" << x << " got=" << got << " want=" << want);
			if (base < 0) {
				base = got;
			}
			CHECK(got >= 2 && got <= n + 1, "国旗计划大边界答案越界 x=" << x << " got=" << got);
		}
		// 这个实例是均匀平移的，除跨环位置外答案应当只差 1
		int mn = INT_MAX, mx = 0;
		for (int x = 1; x <= n; x++) {
			mn = min(mn, Code01_FlagPlan::ans[x]);
			mx = max(mx, Code01_FlagPlan::ans[x]);
		}
		CHECK(mx - mn <= 1, "国旗计划大边界答案不一致: min=" << mn << " max=" << mx);
		CHECK(mn == (m + step - 1) / step, "国旗计划大边界答案数量级不对: min=" << mn);
		cout << "  国旗计划 最大边界: n=200000 m=1e9 ans=" << mn << "~" << mx << "\n";
	}
}

// ---------------- 2. ST 表最大最小值 ----------------
static void testSTMaxMin() {
	using S = Code02_SparseTableMaximumMinimum;
	// 2.1 小数据全区间暴力对拍
	for (int t = 0; t < 300; t++) {
		int n = rnd(1, 60);
		for (int i = 1; i <= n; i++) {
			S::arr[i] = rnd(0, 1000000);
		}
		S::build(n);
		for (int l = 1; l <= n; l++) {
			for (int r = l; r <= n; r++) {
				int mx = INT_MIN, mn = INT_MAX;
				for (int i = l; i <= r; i++) {
					mx = max(mx, S::arr[i]);
					mn = min(mn, S::arr[i]);
				}
				CHECK(S::query(l, r) == mx - mn, "ST最值 n=" << n << " l=" << l << " r=" << r);
			}
		}
	}
	// 2.2 最大数据 n = 50000
	{
		int n = 50000;
		for (int i = 1; i <= n; i++) {
			S::arr[i] = rnd(0, 1000000);
		}
		S::build(n);
		for (int t = 0; t < 2000; t++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int mx = INT_MIN, mn = INT_MAX;
			for (int i = l; i <= r; i++) {
				mx = max(mx, S::arr[i]);
				mn = min(mn, S::arr[i]);
			}
			CHECK(S::query(l, r) == mx - mn, "ST最值大边界 l=" << l << " r=" << r);
		}
		int wholeMax = INT_MIN, wholeMin = INT_MAX;
		for (int i = 1; i <= n; i++) {
			wholeMax = max(wholeMax, S::arr[i]);
			wholeMin = min(wholeMin, S::arr[i]);
		}
		CHECK(S::query(1, n) == wholeMax - wholeMin, "ST最值 全区间");
		cout << "  ST最值: 小数据 300 组 + n=50000 边界\n";
	}
}

// ---------------- 3. ST 表 GCD ----------------
static int gcdBrute(int a, int b) {
	while (b) {
		int t = a % b;
		a = b;
		b = t;
	}
	return a;
}

static void testSTGCD() {
	using S = Code03_SparseTableGCD;
	for (int t = 0; t < 300; t++) {
		int n = rnd(1, 50);
		for (int i = 1; i <= n; i++) {
			S::arr[i] = rnd(1, 1000000000);
		}
		S::build(n);
		for (int l = 1; l <= n; l++) {
			for (int r = l; r <= n; r++) {
				int g = 0;
				for (int i = l; i <= r; i++) {
					g = gcdBrute(g, S::arr[i]);
				}
				CHECK(S::query(l, r) == g, "ST-GCD n=" << n << " l=" << l << " r=" << r
						<< " got=" << S::query(l, r) << " want=" << g);
			}
		}
	}
	// 最大数据 n = 1000，大量相同因子
	{
		int n = 1000;
		for (int i = 1; i <= n; i++) {
			S::arr[i] = rnd(1, 1000) * 100000;
		}
		S::build(n);
		for (int t = 0; t < 500; t++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int g = 0;
			for (int i = l; i <= r; i++) {
				g = gcdBrute(g, S::arr[i]);
			}
			CHECK(S::query(l, r) == g, "ST-GCD大边界 l=" << l << " r=" << r);
		}
		cout << "  ST-GCD: 小数据 300 组 + n=1000 边界\n";
	}
}

// ---------------- 4. 出现次数最多的数 ----------------
static int bruteFrequent(const int *a, int l, int r) {
	if (l > r) {
		swap(l, r);
	}
	int best = 0, run = 1;
	for (int i = l + 1; i <= r; i++) {
		if (a[i] == a[i - 1]) {
			run++;
		} else {
			best = max(best, run);
			run = 1;
		}
	}
	return max(best, run);
}

template <typename T>
static void testFrequentOne(const char *name) {
	// 4.1 随机有序数组（大量重复）
	for (int t = 0; t < 300; t++) {
		int n = rnd(1, 80);
		int v = rnd(1, 8);
		for (int i = 1; i <= n; i++) {
			T::arr[i] = rnd(-v, v);
		}
		sort(T::arr + 1, T::arr + n + 1);
		T::build(n);
		for (int l = 1; l <= n; l++) {
			for (int r = 1; r <= n; r++) {
				int got = T::query(l, r); // l > r 时函数内部会交换
				int want = bruteFrequent(T::arr, l, r);
				CHECK(got == want, name << " n=" << n << " l=" << l << " r=" << r
						<< " got=" << got << " want=" << want);
			}
		}
	}
	// 4.2 全相同的极端数组
	{
		int n = 1000;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = 7;
		}
		T::build(n);
		CHECK(T::query(1, n) == n, name << " 全相同");
		CHECK(T::query(500, 500) == 1, name << " 单点");
	}
	// 4.3 最大数据 n = 100000（10 万），值域 -100000 ~ 100000
	{
		int n = 100000;
		for (int i = 1; i <= n; i++) {
			T::arr[i] = rnd(-100000, 100000);
		}
		sort(T::arr + 1, T::arr + n + 1);
		T::build(n);
		for (int t = 0; t < 50; t++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			CHECK(T::query(l, r) == bruteFrequent(T::arr, l, r),
					name << " 大边界 l=" << l << " r=" << r);
		}
		CHECK(T::query(1, n) == bruteFrequent(T::arr, 1, n), name << " 全区间");
	}
	cout << "  " << name << ": 小数据 300 组 + 全相同 + n=100000 边界\n";
}

// ---------------- 5. 二进制两个小问题 ----------------
static string captureOutput(void (*fn)()) {
	ostringstream oss;
	streambuf *old = cout.rdbuf(oss.rdbuf());
	fn();
	cout.rdbuf(old);
	return oss.str();
}

static int g_x = 0, g_m = 0;

static void callShow1() {
	TwoSmallQuestions::show1(g_x, g_m);
}

static void callShow2() {
	TwoSmallQuestions::show2(g_x);
}

static void testTwoSmallQuestions() {
	// 5.1 show1：每个二进制位都要打印对，而且一共 m 行
	vector<int> xs = {101, 1, 2, 255, 1023, 1024};
	for (int x : xs) {
		for (int m = 1; m <= 12; m++) {
			if (x >= (1 << m) && m < 12) {
				continue; // 题面保证 m 个二进制位一定能表示 x
			}
			g_x = x;
			g_m = m;
			string out = captureOutput(callShow1);
			int lines = 0;
			for (size_t pos = 0; pos < out.size();) {
				size_t nxt = out.find('\n', pos);
				if (nxt == string::npos) {
					break;
				}
				lines++;
				pos = nxt + 1;
			}
			CHECK(lines == m, "show1 行数 x=" << x << " m=" << m << " lines=" << lines);
			for (int p = 0; p < m; p++) {
				string want = "的第" + to_string(p) + "位是" + (((x >> p) & 1) ? "1" : "0");
				CHECK(out.find(want) != string::npos,
						"show1 x=" << x << " m=" << m << " 缺 " << want);
			}
		}
	}
	// 5.2 show2：<=x 最大的 2 的幂的指数
	vector<int> ys = {1, 2, 3, 13, 16, 17, 999, 1048575, 1048576, 2000000000};
	for (int t = 0; t < 200; t++) {
		ys.push_back(rnd(1, 2000000000));
	}
	for (int x : ys) {
		int power = 0;
		while ((1LL << (power + 1)) <= (long long) x) {
			power++;
		}
		g_x = x;
		string out = captureOutput(callShow2);
		string want = "是2的" + to_string(power) + "次方";
		CHECK(out.find(want) != string::npos, "show2 x=" << x << " 缺 " << want << " 实际:" << out);
	}
	cout << "  TwoSmallQuestions: show1/show2 全位核对 + x=2e9 边界\n";
}

int main() {
	cout << "测试开始\n";
	testFlagPlan();
	testSTMaxMin();
	testSTGCD();
	testFrequentOne<Code04_FrequentValues1>("FrequentValues1");
	testFrequentOne<Code04_FrequentValues2>("FrequentValues2");
	testTwoSmallQuestions();
	if (failed == 0) {
		cout << "all pass\n";
		return 0;
	}
	cout << "failed = " << failed << "\n";
	return 1;
}