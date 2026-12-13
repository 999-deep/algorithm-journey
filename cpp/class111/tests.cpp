// ============================================================
// 第 111 集 对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：tests.exe  必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_FallingSquares.cpp"
#include "Code02_VasesAndFlowers.cpp"
#include "Code03_SquareRoot.cpp"
#include "Code04_QueryModUpdate.cpp"
#include "Code05_Posters1.cpp"
#include "Code05_Posters2.cpp"

#include <random>

static mt19937_64 rng(20261211ULL);

static long long rnd(long long l, long long r) {
	return l + (long long) (rng() % (unsigned long long) (r - l + 1));
}

static void fail(const string& who, const string& what) {
	cout << "FAIL [" << who << "] " << what << "\n";
	exit(1);
}

// 精确整数平方根（向下取整），用来验证 Code03 里的 std::sqrt 强制转 long long
static long long isqrtExact(long long x) {
	long long r = (long long) sqrtl((long double) x);
	while ((r + 1) <= 3037000499LL && (r + 1) * (r + 1) <= x) r++;
	while (r * r > x) r--;
	return r;
}

// ============================================================
// 1. 掉落的方块：暴力维护已落下方块
// ============================================================
static vector<int> bruteFalling(const vector<vector<int>>& pos) {
	struct Block {
		long long l, r, top;
	};
	vector<Block> blk;
	vector<int> ans;
	long long best = 0;
	for (const vector<int>& p : pos) {
		long long l = p[0];
		long long r = p[0] + p[1] - 1;
		long long base = 0;
		for (const Block& b : blk) {
			// 闭整数区间有公共点才算「压在上面」，只是端点相接不算
			if (std::max(l, b.l) <= std::min(r, b.r)) {
				base = std::max(base, b.top);
			}
		}
		long long top = base + p[1];
		blk.push_back(Block{l, r, top});
		best = std::max(best, top);
		ans.push_back((int) best);
	}
	return ans;
}

static void testFalling() {
	// 小数据随机：故意让区间高度重叠
	for (int t = 0; t < 400; t++) {
		int n = (int) rnd(1, 8);
		vector<vector<int>> pos(n, vector<int>(2));
		for (int i = 0; i < n; i++) {
			pos[i][0] = (int) rnd(1, 6);
			pos[i][1] = (int) rnd(1, 5);
		}
		vector<int> exp = bruteFalling(pos);
		vector<int> got = Code01_FallingSquares::fallingSquares(pos);
		if (exp != got) fail("FallingSquares/small", "case " + to_string(t));
	}
	// 中等随机
	for (int t = 0; t < 60; t++) {
		int n = (int) rnd(1, 60);
		vector<vector<int>> pos(n, vector<int>(2));
		for (int i = 0; i < n; i++) {
			pos[i][0] = (int) rnd(1, 40);
			pos[i][1] = (int) rnd(1, 20);
		}
		vector<int> exp = bruteFalling(pos);
		vector<int> got = Code01_FallingSquares::fallingSquares(pos);
		if (exp != got) fail("FallingSquares/mid", "case " + to_string(t));
	}
	// 最大边界：1000 个方块，left 到 1e8，len 到 1e6
	for (int t = 0; t < 5; t++) {
		int n = 1000;
		vector<vector<int>> pos(n, vector<int>(2));
		for (int i = 0; i < n; i++) {
			pos[i][0] = (int) rnd(1, 100000000);
			pos[i][1] = (int) rnd(1, 1000000);
		}
		vector<int> exp = bruteFalling(pos);
		vector<int> got = Code01_FallingSquares::fallingSquares(pos);
		if (exp != got) fail("FallingSquares/big", "case " + to_string(t));
	}
	// 全部叠在同一个位置：答案必须是 len 的前缀和
	{
		int n = 1000;
		vector<vector<int>> pos(n, vector<int>(2, 1000000));
		vector<int> got = Code01_FallingSquares::fallingSquares(pos);
		long long h = 0;
		for (int i = 0; i < n; i++) {
			h += 1000000;
			if (got[i] != (int) h) fail("FallingSquares/stack", "case " + to_string(i));
		}
	}
	cout << "[1] FallingSquares (brute force + max size) ok\n";
}

// ============================================================
// 2. 瓶子里的花朵
// ============================================================
static void testVases() {
	for (int t = 0; t < 300; t++) {
		int n = (int) rnd(1, 15);
		vector<int> st(n + 1, 0); // 1..n
		Code02_VasesAndFlowers::n = n;
		Code02_VasesAndFlowers::build(1, n, 1);
		int m = (int) rnd(1, 40);
		for (int q = 0; q < m; q++) {
			if (rnd(0, 1) == 0) {
				int from = (int) rnd(0, n - 1);
				int flowers = (int) rnd(1, n + 3);
				vector<int> picked;
				for (int p = from + 1; p <= n && (int) picked.size() < flowers; p++) {
					if (!st[p]) picked.push_back(p);
				}
				array<int, 2> exp;
				if (picked.empty()) {
					exp = array<int, 2>{-1, -1};
				} else {
					for (int p : picked) st[p] = 1;
					exp = array<int, 2>{picked.front() - 1, picked.back() - 1};
				}
				array<int, 2> got = Code02_VasesAndFlowers::insert(from, flowers);
				if (got != exp) {
					fail("Vases/insert", "t=" + to_string(t) + " q=" + to_string(q) +
					                     " exp=" + to_string(exp[0]) + "," + to_string(exp[1]) +
					                     " got=" + to_string(got[0]) + "," + to_string(got[1]));
				}
			} else {
				int left = (int) rnd(0, n - 1);
				int right = (int) rnd(0, n - 1);
				if (left > right) swap(left, right);
				int cnt = 0;
				for (int p = left + 1; p <= right + 1; p++) {
					if (st[p]) {
						cnt++;
						st[p] = 0;
					}
				}
				int got = Code02_VasesAndFlowers::clear(left, right);
				if (got != cnt) fail("Vases/clear", "t=" + to_string(t) + " q=" + to_string(q));
			}
		}
	}
	// 边界：n = 50000，一次性插满、再插、再清空
	{
		int n = 50000;
		Code02_VasesAndFlowers::n = n;
		Code02_VasesAndFlowers::build(1, n, 1);
		array<int, 2> a = Code02_VasesAndFlowers::insert(0, n);
		if (a[0] != 0 || a[1] != n - 1) fail("Vases/big", "insert all");
		array<int, 2> b = Code02_VasesAndFlowers::insert(0, 1);
		if (b[0] != -1 || b[1] != -1) fail("Vases/big", "insert into full");
		int c = Code02_VasesAndFlowers::clear(0, n - 1);
		if (c != n) fail("Vases/big", "clear all");
		array<int, 2> d = Code02_VasesAndFlowers::insert(n - 1, 5);
		if (d[0] != n - 1 || d[1] != n - 1) fail("Vases/big", "insert last");
	}
	cout << "[2] VasesAndFlowers (brute force + max n) ok\n";
}

// ============================================================
// 3. 范围开平方 + 区间和
// ============================================================
static void testSquareRoot() {
	for (int t = 0; t < 200; t++) {
		int n = (int) rnd(1, 40);
		vector<long long> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = (long long) rnd(1, 1000000000000LL);
			Code03_SquareRoot::arr[i] = a[i];
		}
		Code03_SquareRoot::build(1, n, 1);
		int m = (int) rnd(1, 40);
		for (int q = 0; q < m; q++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) swap(l, r);
			if (rnd(0, 1) == 0) {
				for (int i = l; i <= r; i++) a[i] = isqrtExact(a[i]);
				Code03_SquareRoot::sqrt(l, r, 1, n, 1);
			} else {
				long long s = 0;
				for (int i = l; i <= r; i++) s += a[i];
				long long got = Code03_SquareRoot::query(l, r, 1, n, 1);
				if (s != got) fail("SquareRoot/query", "t=" + to_string(t) + " q=" + to_string(q));
			}
		}
		// 末尾整段核对
		long long s = 0;
		for (int i = 1; i <= n; i++) s += a[i];
		if (s != Code03_SquareRoot::query(1, n, 1, n, 1)) fail("SquareRoot/full", "t=" + to_string(t));
	}
	// 边界：n = 1e5，初值全是 1e12；反复开方到 1，和必须是 1e5
	{
		int n = 100000;
		for (int i = 1; i <= n; i++) Code03_SquareRoot::arr[i] = 1000000000000LL;
		Code03_SquareRoot::build(1, n, 1);
		if (Code03_SquareRoot::query(1, n, 1, n, 1) != 1000000000000LL * n) fail("SquareRoot/big", "init sum");
		for (int round = 0; round <= 8; round++) {
			long long expect = 1000000000000LL;
			for (int k = 0; k < round; k++) expect = isqrtExact(expect);
			if (Code03_SquareRoot::query(1, n, 1, n, 1) != expect * n) {
				fail("SquareRoot/big", "round " + to_string(round));
			}
			Code03_SquareRoot::sqrt(1, n, 1, n, 1);
		}
		if (Code03_SquareRoot::query(1, n, 1, n, 1) != n) fail("SquareRoot/big", "all ones");
	}
	cout << "[3] SquareRoot (brute force + 1e12 x 1e5) ok\n";
}

// ============================================================
// 4. 区间取模 / 单点改 / 区间和
// ============================================================
static void testQueryMod() {
	for (int t = 0; t < 200; t++) {
		int n = (int) rnd(1, 40);
		vector<long long> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = (long long) rnd(1, 1000000000);
			Code04_QueryModUpdate::arr[i] = (int) a[i];
		}
		Code04_QueryModUpdate::build(1, n, 1);
		int m = (int) rnd(1, 50);
		for (int q = 0; q < m; q++) {
			int op = (int) rnd(1, 3);
			if (op == 1) {
				int l = (int) rnd(1, n);
				int r = (int) rnd(1, n);
				if (l > r) swap(l, r);
				long long s = 0;
				for (int i = l; i <= r; i++) s += a[i];
				long long got = Code04_QueryModUpdate::query(l, r, 1, n, 1);
				if (s != got) fail("QueryMod/query", "t=" + to_string(t) + " q=" + to_string(q));
			} else if (op == 2) {
				int l = (int) rnd(1, n);
				int r = (int) rnd(1, n);
				if (l > r) swap(l, r);
				int x = (int) rnd(1, 1000000000);
				for (int i = l; i <= r; i++) a[i] %= x;
				Code04_QueryModUpdate::mod(l, r, x, 1, n, 1);
			} else {
				int k = (int) rnd(1, n);
				int x = (int) rnd(1, 1000000000);
				a[k] = x;
				Code04_QueryModUpdate::update(k, x, 1, n, 1);
			}
		}
		long long s = 0;
		for (int i = 1; i <= n; i++) s += a[i];
		if (s != Code04_QueryModUpdate::query(1, n, 1, n, 1)) fail("QueryMod/full", "t=" + to_string(t));
	}
	// 边界：n = 1e5，全 1e9，sum 超过 int 范围；整体取模后逐个核对
	{
		int n = 100000;
		for (int i = 1; i <= n; i++) Code04_QueryModUpdate::arr[i] = 1000000000;
		Code04_QueryModUpdate::build(1, n, 1);
		if (Code04_QueryModUpdate::query(1, n, 1, n, 1) != 1000000000LL * n) fail("QueryMod/big", "init sum");
		Code04_QueryModUpdate::mod(1, n, 7, 1, n, 1);
		long long expect = (long long) (1000000000 % 7) * n;
		if (Code04_QueryModUpdate::query(1, n, 1, n, 1) != expect) fail("QueryMod/big", "mod 7");
		Code04_QueryModUpdate::update(1, 1000000000, 1, n, 1);
		expect += 1000000000 - (long long) (1000000000 % 7);
		if (Code04_QueryModUpdate::query(1, n, 1, n, 1) != expect) fail("QueryMod/big", "point update");
	}
	cout << "[4] QueryModUpdate (brute force + 1e9 x 1e5) ok\n";
}

// ============================================================
// 5/6. 贴海报：独立暴力
//    (a) 逐个海报做区间差，判断是否被后来的海报完全盖住
//    (b) 把 [1,n] 按所有端点切成单元格，逐格染色，数不同颜色
// ============================================================
static int brutePostersDiff(const vector<pair<int, int>>& ps) {
	int cnt = 0;
	int m = (int) ps.size();
	for (int i = 0; i < m; i++) {
		vector<pair<int, int>> cur;
		cur.push_back(ps[i]);
		for (int j = i + 1; j < m && !cur.empty(); j++) {
			vector<pair<int, int>> nxt;
			for (const pair<int, int>& seg : cur) {
				int l = seg.first, r = seg.second;
				if (ps[j].second < l || ps[j].first > r) {
					nxt.push_back(seg);
					continue;
				}
				if (ps[j].first > l) nxt.push_back(make_pair(l, ps[j].first - 1));
				if (ps[j].second < r) nxt.push_back(make_pair(ps[j].second + 1, r));
			}
			cur.swap(nxt);
		}
		if (!cur.empty()) cnt++;
	}
	return cnt;
}

// 直接把 [1,n] 的每个格子（整数点）按顺序染色，最后数不同颜色。
// 格子模型：第 i 格就是整数点 i，海报 [x,y] 覆盖 x..y 这些格子。
static int brutePostersPoints(const vector<pair<int, int>>& ps, int n) {
	vector<int> last(n + 2, 0);
	for (int i = 0; i < (int) ps.size(); i++) {
		for (int p = ps[i].first; p <= ps[i].second; p++) {
			last[p] = i + 1;
		}
	}
	vector<char> seen(ps.size() + 1, 0);
	int cnt = 0;
	for (int p = 1; p <= n; p++) {
		if (last[p] != 0 && !seen[last[p]]) {
			seen[last[p]] = 1;
			cnt++;
		}
	}
	return cnt;
}

// 大 n 版本：只保留「所有海报端点 + 每段空隙里的一个代表点」，
// 因为空隙内部没有任何端点，任何海报对空隙要么全盖要么全不盖，一个代表点就够。
// 染色方式和线段树无关，是最朴素的逐个覆盖。
static int brutePostersReps(const vector<pair<int, int>>& ps, int lo, int hi) {
	vector<int> rep;
	rep.push_back(lo);
	rep.push_back(hi);
	for (const pair<int, int>& p : ps) {
		rep.push_back(p.first);
		rep.push_back(p.second);
	}
	sort(rep.begin(), rep.end());
	rep.erase(unique(rep.begin(), rep.end()), rep.end());
	vector<int> all = rep;
	for (int i = 1; i < (int) rep.size(); i++) {
		if (rep[i - 1] + 1 < rep[i]) {
			all.push_back(rep[i - 1] + 1);
		}
	}
	sort(all.begin(), all.end());
	all.erase(unique(all.begin(), all.end()), all.end());
	vector<int> last(all.size(), 0);
	for (int i = 0; i < (int) ps.size(); i++) {
		int a = (int) (lower_bound(all.begin(), all.end(), ps[i].first) - all.begin());
		int b = (int) (lower_bound(all.begin(), all.end(), ps[i].second) - all.begin());
		for (int j = a; j <= b; j++) {
			last[j] = i + 1;
		}
	}
	vector<char> seen(ps.size() + 1, 0);
	int cnt = 0;
	for (int j = 0; j < (int) last.size(); j++) {
		if (last[j] != 0 && !seen[last[j]]) {
			seen[last[j]] = 1;
			cnt++;
		}
	}
	return cnt;
}

static void testPosters() {
	// Posters1：小数据，两种暴力都跑
	for (int t = 0; t < 300; t++) {
		int n = (int) rnd(1, 30);
		int m = (int) rnd(1, 12);
		vector<pair<int, int>> ps(m);
		Code05_Posters1::num[1] = n;
		int size = 1;
		for (int i = 0; i < m; i++) {
			int x = (int) rnd(1, n);
			int y = (int) rnd(1, n);
			if (x > y) swap(x, y);
			ps[i] = make_pair(x, y);
			Code05_Posters1::pl[i + 1] = x;
			Code05_Posters1::pr[i + 1] = y;
			Code05_Posters1::num[++size] = x;
			Code05_Posters1::num[++size] = y;
		}
		size = Code05_Posters1::collect(size);
		Code05_Posters1::build(1, size, 1);
		for (int i = 1; i <= m; i++) {
			int jobl = Code05_Posters1::rank(1, size, Code05_Posters1::pl[i]);
			int jobr = Code05_Posters1::rank(1, size, Code05_Posters1::pr[i]);
			Code05_Posters1::update(jobl, jobr, i, 1, size, 1);
		}
		// visited 是静态数组，真实程序只跑一组；这里循环多组，必须手动清
		fill(Code05_Posters1::visited + 1, Code05_Posters1::visited + m + 1, false);
		int got = Code05_Posters1::query(1, Code05_Posters1::rank(1, size, n), 1, size, 1);
		int e1 = brutePostersDiff(ps);
		int e2 = brutePostersPoints(ps, n);
		int e3 = brutePostersReps(ps, 1, n);
		if (e1 != e2 || e2 != e3) fail("Posters1/brute", "三套暴力互相不一致 t=" + to_string(t));
		if (got != e1) fail("Posters1", "t=" + to_string(t) + " exp=" + to_string(e1) + " got=" + to_string(got));
	}
	// Posters1 最大边界：n = 1e7，m = 1000
	{
		int n = 10000000;
		int m = 1000;
		vector<pair<int, int>> ps(m);
		int size = 0;
		Code05_Posters1::num[++size] = n;
		for (int i = 0; i < m; i++) {
			int x = (int) rnd(1, n);
			int y = (int) rnd(1, n);
			if (x > y) swap(x, y);
			ps[i] = make_pair(x, y);
			Code05_Posters1::pl[i + 1] = x;
			Code05_Posters1::pr[i + 1] = y;
			Code05_Posters1::num[++size] = x;
			Code05_Posters1::num[++size] = y;
		}
		size = Code05_Posters1::collect(size);
		Code05_Posters1::build(1, size, 1);
		for (int i = 1; i <= m; i++) {
			int jobl = Code05_Posters1::rank(1, size, Code05_Posters1::pl[i]);
			int jobr = Code05_Posters1::rank(1, size, Code05_Posters1::pr[i]);
			Code05_Posters1::update(jobl, jobr, i, 1, size, 1);
		}
		fill(Code05_Posters1::visited + 1, Code05_Posters1::visited + m + 1, false);
		int got = Code05_Posters1::query(1, Code05_Posters1::rank(1, size, n), 1, size, 1);
		int exp = brutePostersReps(ps, 1, n);
		if (got != exp) fail("Posters1/big", "exp=" + to_string(exp) + " got=" + to_string(got));
		if (got <= 0 || got > m) fail("Posters1/big", "answer out of range");
	}
	cout << "[5] Posters1 (two brute forces + 1e7/1000) ok\n";

	// Posters2：多组数据，随机坐标 + 大量重复端点
	for (int t = 0; t < 200; t++) {
		int n = (int) rnd(1, 20);
		int maxc = (int) rnd(2, 12);
		vector<pair<int, int>> ps(n);
		for (int i = 0; i < n; i++) {
			int x = (int) rnd(1, maxc);
			int y = (int) rnd(1, maxc);
			if (x > y) swap(x, y);
			ps[i] = make_pair(x, y);
			Code05_Posters2::pl[i + 1] = x;
			Code05_Posters2::pr[i + 1] = y;
			Code05_Posters2::num[2 * i + 1] = x;
			Code05_Posters2::num[2 * i + 2] = y;
		}
		int m = Code05_Posters2::collect(2 * n);
		Code05_Posters2::build(1, m, 1);
		for (int i = 1; i <= n; i++) {
			int jobl = Code05_Posters2::rank(1, m, Code05_Posters2::pl[i]);
			int jobr = Code05_Posters2::rank(1, m, Code05_Posters2::pr[i]);
			Code05_Posters2::update(jobl, jobr, i, 1, m, 1);
		}
		int got = Code05_Posters2::query(1, m, 1, m, 1);
		int exp = brutePostersReps(ps, 1, maxc);
		int exp2 = brutePostersPoints(ps, maxc);
		if (exp != exp2) fail("Posters2/brute", "两套暴力不一致 t=" + to_string(t));
		if (got != exp) {
			fail("Posters2", "t=" + to_string(t) + " n=" + to_string(n) + " exp=" + to_string(exp) + " got=" + to_string(got));
		}
		// 模拟多次数据之间的 visited 重置
		fill(Code05_Posters2::visited + 1, Code05_Posters2::visited + n + 1, false);
	}
	// Posters2 边界：n = 3000，坐标到 1e7
	{
		int n = 3000;
		vector<pair<int, int>> ps(n);
		for (int i = 0; i < n; i++) {
			int x = (int) rnd(1, 10000000);
			int y = (int) rnd(1, 10000000);
			if (x > y) swap(x, y);
			ps[i] = make_pair(x, y);
			Code05_Posters2::pl[i + 1] = x;
			Code05_Posters2::pr[i + 1] = y;
			Code05_Posters2::num[2 * i + 1] = x;
			Code05_Posters2::num[2 * i + 2] = y;
		}
		int m = Code05_Posters2::collect(2 * n);
		Code05_Posters2::build(1, m, 1);
		for (int i = 1; i <= n; i++) {
			int jobl = Code05_Posters2::rank(1, m, Code05_Posters2::pl[i]);
			int jobr = Code05_Posters2::rank(1, m, Code05_Posters2::pr[i]);
			Code05_Posters2::update(jobl, jobr, i, 1, m, 1);
		}
		int got = Code05_Posters2::query(1, m, 1, m, 1);
		int exp = brutePostersReps(ps, 1, 10000000);
		if (got != exp) fail("Posters2/big", "exp=" + to_string(exp) + " got=" + to_string(got));
		fill(Code05_Posters2::visited + 1, Code05_Posters2::visited + n + 1, false);
	}
	// Posters2 满容量：n = 10000（MAXN = 10001 的上限）
	{
		int n = 10000;
		for (int i = 1; i <= n; i++) {
			int x = (int) rnd(1, 10000000);
			int y = (int) rnd(1, 10000000);
			if (x > y) swap(x, y);
			Code05_Posters2::pl[i] = x;
			Code05_Posters2::pr[i] = y;
			Code05_Posters2::num[2 * i - 1] = x;
			Code05_Posters2::num[2 * i] = y;
		}
		int m = Code05_Posters2::collect(2 * n);
		Code05_Posters2::build(1, m, 1);
		for (int i = 1; i <= n; i++) {
			int jobl = Code05_Posters2::rank(1, m, Code05_Posters2::pl[i]);
			int jobr = Code05_Posters2::rank(1, m, Code05_Posters2::pr[i]);
			Code05_Posters2::update(jobl, jobr, i, 1, m, 1);
		}
		int got = Code05_Posters2::query(1, m, 1, m, 1);
		if (got <= 0 || got > n) fail("Posters2/full", "answer out of range");
		fill(Code05_Posters2::visited + 1, Code05_Posters2::visited + n + 1, false);
	}
	cout << "[6] Posters2 (multi case + 1e7 coordinate + n=10000) ok\n";
}

int main() {
	testFalling();
	testVases();
	testSquareRoot();
	testQueryMod();
	testPosters();
	cout << "all pass\n";
	return 0;
}