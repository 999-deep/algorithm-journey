// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目
// tests.cpp：本集 8 个文件的暴力对拍 + 最大数据边界检查
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests   必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_MinimumIntervalQuery1.cpp"
#include "Code01_MinimumIntervalQuery2.cpp"
#include "Code02_SkylineLeetcode1.cpp"
#include "Code02_SkylineLeetcode2.cpp"
#include "Code02_SkylineLuogu.cpp"
#include "Code03_AreaSum.cpp"
#include "Code04_PerimeterSum1.cpp"
#include "Code04_PerimeterSum2.cpp"

#include <random>

static mt19937 rng(20251211u);

static void check(bool ok, const string& what) {
	if (!ok) {
		cout << "FAIL: " << what << '\n';
		exit(1);
	}
}

// 用一段文本当 stdin 跑某个 ACM 版的 solve()，返回它写到 stdout 的文本
template <typename F>
static string runMain(const string& input, F f) {
	istringstream in(input);
	ostringstream out;
	streambuf* oldIn = cin.rdbuf(in.rdbuf());
	streambuf* oldOut = cout.rdbuf(out.rdbuf());
	cin.clear();
	f();
	cout.flush();
	cin.rdbuf(oldIn);
	cout.rdbuf(oldOut);
	cin.clear();
	return out.str();
}

// ------------------------------------------------------------
// Code01（两个版本）：包含每个查询的最小区间
// ------------------------------------------------------------
static int bruteMinInterval(const vector<vector<int>>& iv, int q) {
	int best = -1;
	for (const auto& e : iv) {
		if (e[0] <= q && q <= e[1]) {
			int len = e[1] - e[0] + 1;
			if (best == -1 || len < best) {
				best = len;
			}
		}
	}
	return best;
}

static void testCode01Small() {
	for (int iter = 0; iter < 600; iter++) {
		int n = (int) (rng() % 8) + 1;
		int m = (int) (rng() % 8) + 1;
		vector<vector<int>> iv(n, vector<int>(2));
		for (int i = 0; i < n; i++) {
			int l = (int) (rng() % 10) + 1;
			int r = l + (int) (rng() % 6);
			iv[i][0] = l;
			iv[i][1] = r;
		}
		vector<int> qs(m);
		for (int i = 0; i < m; i++) {
			qs[i] = (int) (rng() % 16) + 1;
		}
		vector<int> want(m);
		for (int i = 0; i < m; i++) {
			want[i] = bruteMinInterval(iv, qs[i]);
		}
		check(Code01_MinimumIntervalQuery1::minInterval(iv, qs) == want, "Code01 v1 small");
		check(Code01_MinimumIntervalQuery2::minInterval(iv, qs) == want, "Code01 v2 small");
	}
	// 边界小样例：没覆盖、单点区间、完全相同的区间
	{
		vector<vector<int>> iv = {{1, 1}, {2, 3}, {2, 3}, {5, 9}};
		vector<int> qs = {0, 1, 2, 3, 4, 5, 9, 10};
		vector<int> want(8, -1);
		want[1] = 1;
		want[2] = 2;
		want[3] = 2;
		want[5] = 5;
		want[6] = 5;
		check(Code01_MinimumIntervalQuery1::minInterval(iv, qs) == want, "Code01 v1 edge");
		check(Code01_MinimumIntervalQuery2::minInterval(iv, qs) == want, "Code01 v2 edge");
	}
}

static void testCode01Max() {
	const int N = 100000, M = 100000;
	vector<vector<int>> iv(N, vector<int>(2));
	for (int i = 0; i < N; i++) {
		int l = (int) (rng() % 10000000) + 1;
		int len = (int) (rng() % 1000) + 1;
		iv[i][0] = l;
		iv[i][1] = l + len - 1;
	}
	vector<int> qs(M);
	for (int i = 0; i < M; i++) {
		qs[i] = (int) (rng() % 10000000) + 1;
	}
	vector<int> a = Code01_MinimumIntervalQuery1::minInterval(iv, qs);
	vector<int> b = Code01_MinimumIntervalQuery2::minInterval(iv, qs);
	check(a == b, "Code01 max: 现成堆 vs 手写堆");
	// 随机抽 120 个查询，用暴力核对
	for (int t = 0; t < 120; t++) {
		int i = (int) (rng() % M);
		check(a[i] == bruteMinInterval(iv, qs[i]), "Code01 max: 与暴力核对");
	}
	// 极值：区间长度本身不能溢出 int
	{
		vector<vector<int>> one = {{1, 1000000000}};
		vector<int> q = {1, 500000000, 1000000000, 1000000001};
		vector<int> want = {1000000000, 1000000000, 1000000000, -1};
		check(Code01_MinimumIntervalQuery1::minInterval(one, q) == want, "Code01 v1 极值");
		check(Code01_MinimumIntervalQuery2::minInterval(one, q) == want, "Code01 v2 极值");
	}
}

// ------------------------------------------------------------
// Code02（三个版本）：天际线
// ------------------------------------------------------------
static vector<pair<int, int>> bruteSkyline(const vector<array<int, 3>>& bld) {
	// bld[i] = {left, right, height}，覆盖 [left, right-1]
	int lo = INT_MAX, hi = INT_MIN;
	for (const auto& e : bld) {
		lo = min(lo, e[0]);
		hi = max(hi, e[1]);
	}
	vector<pair<int, int>> ans;
	int pre = 0;
	for (int x = lo; x <= hi; x++) {
		int h = 0;
		for (const auto& e : bld) {
			if (e[0] <= x && x < e[1] && e[2] > h) {
				h = e[2];
			}
		}
		if (h != pre) {
			ans.push_back({x, h});
		}
		pre = h;
	}
	return ans;
}

static vector<vector<int>> toVec(const vector<array<int, 3>>& bld) {
	vector<vector<int>> r;
	for (const auto& e : bld) {
		r.push_back({e[0], e[1], e[2]});
	}
	return r;
}

static vector<pair<int, int>> toPairs(const vector<vector<int>>& v) {
	vector<pair<int, int>> r;
	for (const auto& e : v) {
		r.push_back({e[0], e[1]});
	}
	return r;
}

static vector<pair<int, int>> parsePairs(const string& s) {
	istringstream in(s);
	vector<pair<int, int>> r;
	int x, h;
	while (in >> x >> h) {
		r.push_back({x, h});
	}
	return r;
}

static string bldToInput(const vector<array<int, 3>>& bld) {
	ostringstream out;
	for (const auto& e : bld) {
		out << e[0] << ' ' << e[2] << ' ' << e[1] << '\n';
	}
	return out.str();
}

static void testCode02Small() {
	for (int iter = 0; iter < 600; iter++) {
		int n = (int) (rng() % 5) + 1;
		vector<array<int, 3>> bld;
		for (int i = 0; i < n; i++) {
			int l = (int) (rng() % 8) + 1;
			int r = l + (int) (rng() % 5) + 1;
			int h = (int) (rng() % 6) + 1;
			bld.push_back({l, r, h});
		}
		vector<pair<int, int>> want = bruteSkyline(bld);
		check(toPairs(Code02_SkylineLeetcode1::getSkyline(toVec(bld))) == want, "Skyline leetcode1 small");
		check(toPairs(Code02_SkylineLeetcode2::getSkyline(toVec(bld))) == want, "Skyline leetcode2 small");
		check(parsePairs(runMain(bldToInput(bld), [] { Code02_SkylineLuogu::solve(); })) == want,
			  "Skyline luogu small");
	}
	// 同 x 处同时出现 +1 和 -1 的扫描线：贴着边、完全重合、包含关系
	{
		vector<array<int, 3>> bld = {{1, 4, 3}, {4, 6, 5}, {2, 5, 3}, {1, 6, 1}, {2, 3, 4}};
		vector<pair<int, int>> want = bruteSkyline(bld);
		check(toPairs(Code02_SkylineLeetcode1::getSkyline(toVec(bld))) == want, "Skyline leetcode1 edge");
		check(toPairs(Code02_SkylineLeetcode2::getSkyline(toVec(bld))) == want, "Skyline leetcode2 edge");
		check(parsePairs(runMain(bldToInput(bld), [] { Code02_SkylineLuogu::solve(); })) == want,
			  "Skyline luogu edge");
	}
	// 单栋楼
	{
		vector<array<int, 3>> bld = {{7, 9, 4}};
		vector<pair<int, int>> want = {{7, 4}, {9, 0}};
		check(toPairs(Code02_SkylineLeetcode1::getSkyline(toVec(bld))) == want, "Skyline leetcode1 single");
		check(toPairs(Code02_SkylineLeetcode2::getSkyline(toVec(bld))) == want, "Skyline leetcode2 single");
	}
}

static void testCode02Max() {
	const int N = 10000;
	vector<array<int, 3>> bld;
	for (int i = 0; i < N; i++) {
		int l = (int) (rng() % 1000000000) + 1;
		int r = l + (int) (rng() % 1000000) + 1;
		int h = (int) (rng() % 1000000000) + 1;
		bld.push_back({l, r, h});
	}
	vector<pair<int, int>> a = toPairs(Code02_SkylineLeetcode1::getSkyline(toVec(bld)));
	vector<pair<int, int>> b = toPairs(Code02_SkylineLeetcode2::getSkyline(toVec(bld)));
	check(a == b, "Skyline max: 现成堆 vs 手写堆");
	check(!a.empty() && a.back().second == 0, "Skyline max: 最后一点应落回高度 0");
	bool inc = true;
	for (size_t i = 1; i < a.size(); i++) {
		if (a[i].first <= a[i - 1].first || a[i].second == a[i - 1].second) {
			inc = false;
		}
	}
	check(inc, "Skyline max: x 严格递增且相邻高度不同");

	// 洛谷版（自己实现堆）用同一批数据交叉验证
	const int NL = 6000;
	vector<array<int, 3>> bld2(bld.begin(), bld.begin() + NL);
	vector<pair<int, int>> c = toPairs(Code02_SkylineLeetcode1::getSkyline(toVec(bld2)));
	check(parsePairs(runMain(bldToInput(bld2), [] { Code02_SkylineLuogu::solve(); })) == c,
		  "Skyline 洛谷版 vs Leetcode 版");
}

// ------------------------------------------------------------
// Code03：矩形面积并
// ------------------------------------------------------------
static long long bruteAreaGrid(const vector<array<int, 4>>& recs) {
	static bool g[24][24];
	memset(g, 0, sizeof(g));
	const int OFF = 8;
	for (const auto& r : recs) {
		for (int x = r[0]; x < r[2]; x++) {
			for (int y = r[1]; y < r[3]; y++) {
				g[x + OFF][y + OFF] = true;
			}
		}
	}
	long long area = 0;
	for (int x = 0; x < 24; x++) {
		for (int y = 0; y < 24; y++) {
			area += g[x][y];
		}
	}
	return area;
}

// 独立实现：坐标压缩后逐格判断是否被覆盖（完全不依赖线段树）
static long long bruteAreaCompressed(const vector<array<int, 4>>& recs) {
	vector<int> xs, ys;
	for (const auto& r : recs) {
		xs.push_back(r[0]);
		xs.push_back(r[2]);
		ys.push_back(r[1]);
		ys.push_back(r[3]);
	}
	sort(xs.begin(), xs.end());
	xs.erase(unique(xs.begin(), xs.end()), xs.end());
	sort(ys.begin(), ys.end());
	ys.erase(unique(ys.begin(), ys.end()), ys.end());
	long long area = 0;
	for (size_t i = 0; i + 1 < xs.size(); i++) {
		for (size_t j = 0; j + 1 < ys.size(); j++) {
			bool cov = false;
			for (const auto& r : recs) {
				if (r[0] <= xs[i] && xs[i] < r[2] && r[1] <= ys[j] && ys[j] < r[3]) {
					cov = true;
					break;
				}
			}
			if (cov) {
				area += (long long) (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
			}
		}
	}
	return area;
}

static void loadAreaRecs(const vector<array<int, 4>>& recs, int& n) {
	n = (int) recs.size();
	for (int i = 1; i <= n; i++) {
		for (int k = 0; k < 4; k++) {
			Code03_AreaSum::rec[i][k] = recs[i - 1][k];
		}
	}
}

static string areaToInput(const vector<array<int, 4>>& recs) {
	ostringstream out;
	out << recs.size() << '\n';
	for (const auto& r : recs) {
		out << r[0] << ' ' << r[1] << ' ' << r[2] << ' ' << r[3] << '\n';
	}
	return out.str();
}

static void testCode03Small() {
	for (int iter = 0; iter < 500; iter++) {
		int n = (int) (rng() % 6) + 1;
		vector<array<int, 4>> recs;
		for (int i = 0; i < n; i++) {
			int x1 = (int) (rng() % 8);
			int y1 = (int) (rng() % 8);
			int x2 = x1 + (int) (rng() % 4) + 1;
			int y2 = y1 + (int) (rng() % 4) + 1;
			recs.push_back({x1, y1, x2, y2});
		}
		long long want = bruteAreaGrid(recs);
		int nn;
		loadAreaRecs(recs, nn);
		check(Code03_AreaSum::compute(nn) == want, "AreaSum small grid");
	}
	// 负数坐标 + 大坐标，用压缩暴力核对；同时走一遍 solve() 的读写流程
	for (int iter = 0; iter < 120; iter++) {
		int n = (int) (rng() % 12) + 1;
		vector<array<int, 4>> recs;
		for (int i = 0; i < n; i++) {
			int x1 = (int) (rng() % 61) - 30;
			int y1 = (int) (rng() % 61) - 30;
			int x2 = x1 + (int) (rng() % 300000) + 1;
			int y2 = y1 + (int) (rng() % 300000) + 1;
			recs.push_back({x1, y1, x2, y2});
		}
		long long want = bruteAreaCompressed(recs);
		int nn;
		loadAreaRecs(recs, nn);
		check(Code03_AreaSum::compute(nn) == want, "AreaSum 负坐标/大坐标");
		long long fromMain = atoll(runMain(areaToInput(recs), [] { Code03_AreaSum::solve(); }).c_str());
		check(fromMain == want, "AreaSum solve() 输出");
	}
}

static void testCode03Max() {
	// 1) 单矩形 1e9 × 1e9：答案 1e18，验证 long long 累乘
	{
		vector<array<int, 4>> recs = {{0, 0, 1000000000, 1000000000}};
		int n;
		loadAreaRecs(recs, n);
		check(Code03_AreaSum::compute(n) == 1000000000000000000LL, "AreaSum 1e18 边界");
	}
	// 2) n = 1e5 个互不相交的 1×3 矩形，2n 个 y 值两两不同（离散化最大规模 + m+1 越界点）
	{
		const int N = 100000;
		vector<array<int, 4>> recs;
		recs.reserve(N);
		for (int i = 0; i < N; i++) {
			recs.push_back({i * 2, i * 2, i * 2 + 1, i * 2 + 3});
		}
		int n;
		loadAreaRecs(recs, n);
		check(Code03_AreaSum::compute(n) == 3LL * N, "AreaSum n=1e5 全异 y 值");
	}
	// 3) n = 1e5 个完全重合的矩形：答案退化成单个矩形面积
	{
		const int N = 100000;
		vector<array<int, 4>> recs;
		recs.reserve(N);
		for (int i = 0; i < N; i++) {
			recs.push_back({-1000, -2000, 3000, 4000});
		}
		int n;
		loadAreaRecs(recs, n);
		check(Code03_AreaSum::compute(n) == 4000LL * 6000LL, "AreaSum n=1e5 全重合");
	}
}

// ------------------------------------------------------------
// Code04（两个版本）：矩形周长并
// ------------------------------------------------------------
static long long brutePerimeterGrid(const vector<array<int, 4>>& recs) {
	static bool g[24][24];
	memset(g, 0, sizeof(g));
	const int OFF = 8;
	for (const auto& r : recs) {
		for (int x = r[0]; x < r[2]; x++) {
			for (int y = r[1]; y < r[3]; y++) {
				g[x + OFF][y + OFF] = true;
			}
		}
	}
	long long p = 0;
	const int dx[4] = {1, -1, 0, 0};
	const int dy[4] = {0, 0, 1, -1};
	for (int x = 0; x < 24; x++) {
		for (int y = 0; y < 24; y++) {
			if (!g[x][y]) {
				continue;
			}
			for (int d = 0; d < 4; d++) {
				int nx = x + dx[d], ny = y + dy[d];
				if (nx < 0 || ny < 0 || nx >= 24 || ny >= 24 || !g[nx][ny]) {
					p++;
				}
			}
		}
	}
	return p;
}

static void loadPerimRecs(const vector<array<int, 4>>& recs, int& n) {
	n = (int) recs.size();
	for (int i = 1; i <= n; i++) {
		for (int k = 0; k < 4; k++) {
			Code04_PerimeterSum1::rec[i][k] = recs[i - 1][k];
			Code04_PerimeterSum2::rec[i][k] = recs[i - 1][k];
		}
	}
}

static string perimToInput(const vector<array<int, 4>>& recs) {
	ostringstream out;
	out << recs.size() << '\n';
	for (const auto& r : recs) {
		out << r[0] << ' ' << r[1] << ' ' << r[2] << ' ' << r[3] << '\n';
	}
	return out.str();
}

static void testCode04Small() {
	for (int iter = 0; iter < 500; iter++) {
		int n = (int) (rng() % 5) + 1;
		vector<array<int, 4>> recs;
		for (int i = 0; i < n; i++) {
			int x1 = (int) (rng() % 7) - 3;
			int y1 = (int) (rng() % 7) - 3;
			int x2 = x1 + (int) (rng() % 4) + 1;
			int y2 = y1 + (int) (rng() % 4) + 1;
			recs.push_back({x1, y1, x2, y2});
		}
		long long want = brutePerimeterGrid(recs);
		int nn;
		loadPerimRecs(recs, nn);
		check(Code04_PerimeterSum1::compute(nn) == want, "PerimeterSum1 small");
		check(Code04_PerimeterSum2::compute(nn) == want, "PerimeterSum2 small");
	}
	// 同一条竖线上同时有 +1 和 -1 的扫描线（排序坑）
	{
		vector<array<int, 4>> recs = {{0, 0, 2, 2}, {2, 0, 4, 2}, {0, 1, 4, 3}, {2, 1, 4, 3}};
		long long want = brutePerimeterGrid(recs);
		int nn;
		loadPerimRecs(recs, nn);
		check(Code04_PerimeterSum1::compute(nn) == want, "PerimeterSum1 扫描线同 x");
		check(Code04_PerimeterSum2::compute(nn) == want, "PerimeterSum2 扫描线同 x");
	}
}

static void testCode04Max() {
	// 1) 单个 1e9 × 1e9 矩形：周长 4e9，超出 int，验证 long long
	{
		vector<array<int, 4>> recs = {{0, 0, 1000000000, 1000000000}};
		int nn;
		loadPerimRecs(recs, nn);
		check(Code04_PerimeterSum1::compute(nn) == 4000000000LL, "PerimeterSum1 4e9 边界");
		check(Code04_PerimeterSum2::compute(nn) == 4000000000LL, "PerimeterSum2 4e9 边界");
	}
	// 2) n = 5000 个互不相交的 1×1 矩形，2n 个 y 值两两不同（m+1 越界点）
	{
		const int N = 5000;
		vector<array<int, 4>> recs;
		recs.reserve(N);
		for (int i = 0; i < N; i++) {
			recs.push_back({i * 2, i * 2, i * 2 + 1, i * 2 + 1});
		}
		int nn;
		loadPerimRecs(recs, nn);
		check(Code04_PerimeterSum1::compute(nn) == 4LL * N, "PerimeterSum1 n=5000 全异 y 值");
		check(Code04_PerimeterSum2::compute(nn) == 4LL * N, "PerimeterSum2 n=5000 全异 y 值");
		long long fromMain = atoll(runMain(perimToInput(recs), [] { Code04_PerimeterSum1::solve(); }).c_str());
		check(fromMain == 4LL * N, "PerimeterSum1 solve() 输出");
	}
	// 3) n = 5000 个完全重合的矩形：周长退化成单个矩形
	{
		const int N = 5000;
		vector<array<int, 4>> recs;
		recs.reserve(N);
		for (int i = 0; i < N; i++) {
			recs.push_back({0, 0, 1000, 500});
		}
		int nn;
		loadPerimRecs(recs, nn);
		check(Code04_PerimeterSum1::compute(nn) == 3000LL, "PerimeterSum1 n=5000 全重合");
		check(Code04_PerimeterSum2::compute(nn) == 3000LL, "PerimeterSum2 n=5000 全重合");
		long long fromMain2 = atoll(runMain(perimToInput(recs), [] { Code04_PerimeterSum2::solve(); }).c_str());
		check(fromMain2 == 3000LL, "PerimeterSum2 solve() 输出");
	}
}

// ------------------------------------------------------------
int main() {
	// 先关掉 stdio 同步：各 ACM 版的 solve() 内部也会调，
	// 但那是首次调用才会真正切换缓冲区；先在这里做完，runMain 的 rdbuf 替换才不会被冲掉
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	testCode01Small();
	testCode01Max();
	cout << "Code01_MinimumIntervalQuery1/2 ok\n";

	testCode02Small();
	testCode02Max();
	cout << "Code02_Skyline(3 个版本) ok\n";

	testCode03Small();
	testCode03Max();
	cout << "Code03_AreaSum ok\n";

	testCode04Small();
	testCode04Max();
	cout << "Code04_PerimeterSum1/2 ok\n";

	cout << "all pass\n";
	return 0;
}