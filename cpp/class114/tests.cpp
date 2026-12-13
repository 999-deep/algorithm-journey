// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值
// tests.cpp：本集 9 个 cpp 的暴力对拍 + 最大数据边界检查
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests   必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_DynamicSegmentTree.cpp"
#include "Code02_CountIntervals.cpp"
#include "Code03_SegmentTreeSetminQueryMaxSum1.cpp"
#include "Code03_SegmentTreeSetminQueryMaxSum2.cpp"
#include "Code04_SegmentTreeAddSetminQueryMaxSum.cpp"
#include "Code05_MaximumMinimumHistory1.cpp"
#include "Code05_MaximumMinimumHistory2.cpp"
#include "Code06_FakestPlayer1.cpp"
#include "Code06_FakestPlayer2.cpp"

#include <random>

static std::mt19937_64 rng(20251211ULL);

static long long rnd(long long lo, long long hi) {
	return lo + (long long) (rng() % (unsigned long long) (hi - lo + 1));
}

static int fails = 0;

static void check(bool ok, const string& what) {
	if (!ok) {
		cout << "FAIL: " << what << '\n';
		fails++;
		if (fails > 20) {
			cout << "too many failures, abort\n";
			exit(1);
		}
	}
}

// ------------------------------------------------------------
// 独立实现 1：分段常数表（区间加 + 区间和），用来验证开点线段树
// 和线段树完全无关，纯 map
// ------------------------------------------------------------
struct PieceTable {
	map<long long, long long> mp; // 键 = 一段的起点，值 = 这一段的数

	PieceTable() {
		mp[1] = 0;
	}

	void split(long long p) {
		if (p < 1) {
			return;
		}
		auto it = mp.lower_bound(p);
		if (it != mp.end() && it->first == p) {
			return;
		}
		long long v = prev(it)->second;
		mp[p] = v;
	}

	void add(long long l, long long r, long long v) {
		split(l);
		split(r + 1);
		for (auto it = mp.find(l); it != mp.end() && it->first <= r; ++it) {
			it->second += v;
		}
	}

	long long query(long long l, long long r) {
		split(l);
		split(r + 1);
		long long ans = 0;
		auto it = mp.find(l);
		while (it != mp.end() && it->first <= r) {
			auto nx = next(it);
			ans += it->second * (nx->first - it->first);
			it = nx;
		}
		return ans;
	}
};

// ------------------------------------------------------------
// 独立实现 2：有序的「已置 1 区间」并集，用来验证 Code02
// ------------------------------------------------------------
struct IntervalUnion {
	set<pair<long long, long long>> segs;
	long long total = 0;

	void addInterval(long long l, long long r) {
		pair<long long, long long> p = {l, r};
		auto it = segs.lower_bound(p);
		if (it != segs.begin()) {
			auto pr = prev(it);
			if (pr->second >= p.first - 1) {
				p.first = pr->first;
				p.second = max(p.second, pr->second);
				total -= pr->second - pr->first + 1;
				it = segs.erase(pr);
			}
		}
		while (it != segs.end() && it->first <= p.second + 1) {
			p.second = max(p.second, it->second);
			total -= it->second - it->first + 1;
			it = segs.erase(it);
		}
		segs.insert(p);
		total += p.second - p.first + 1;
	}
};

// ============================================================
// Code01 动态开点线段树（P2781）
// ============================================================
static void resetCode01() {
	Code01_DynamicSegmentTree::clear();
	Code01_DynamicSegmentTree::cnt = 1;
}

static void testCode01Small() {
	for (int iter = 0; iter < 300; iter++) {
		int n = (int) rnd(1, 40);
		resetCode01();
		vector<long long> a(n + 1, 0);
		for (int t = 0; t < 60; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			if (rnd(0, 1) == 0) {
				long long v = rnd(-1000, 1000);
				for (int i = l; i <= r; i++) {
					a[i] += v;
				}
				Code01_DynamicSegmentTree::add(l, r, v, 1, n, 1);
			} else {
				long long want = 0;
				for (int i = l; i <= r; i++) {
					want += a[i];
				}
				long long got = Code01_DynamicSegmentTree::query(l, r, 1, n, 1);
				check(want == got, "Code01 small query n=" + to_string(n) + " l=" + to_string(l) +
				      " r=" + to_string(r) + " want=" + to_string(want) + " got=" + to_string(got));
			}
		}
	}
}

static void testCode01Big() {
	// n = 10^9（题目上限），用 map 分段常数表当独立实现
	const int n = 1000000000;
	resetCode01();
	PieceTable pt;
	for (int t = 0; t < 400; t++) {
		int l = (int) rnd(1, n);
		int r = (int) rnd(1, n);
		if (l > r) {
			swap(l, r);
		}
		if (rnd(0, 1) == 0) {
			long long v = rnd(-1000000000LL, 1000000000LL);
			pt.add(l, r, v);
			Code01_DynamicSegmentTree::add(l, r, v, 1, n, 1);
		} else {
			long long want = pt.query(l, r);
			long long got = Code01_DynamicSegmentTree::query(l, r, 1, n, 1);
			check(want == got, "Code01 big query l=" + to_string(l) + " r=" + to_string(r) +
			      " want=" + to_string(want) + " got=" + to_string(got));
		}
	}
	// 再查一次全范围，确认整棵树的一致性
	long long want = pt.query(1, n);
	long long got = Code01_DynamicSegmentTree::query(1, n, 1, n, 1);
	check(want == got, "Code01 big full-range");
}

// ============================================================
// Code02 统计区间中的整数数目（LeetCode 2276）
// ============================================================
static void testCode02Small() {
	for (int iter = 0; iter < 120; iter++) {
		int n = (int) rnd(1, 60);
		vector<int> a(n + 1, 0);
		Code02_CountIntervals::CountIntervals obj;
		for (int t = 0; t < 60; t++) {
			if (rnd(0, 2) == 0) {
				int l = (int) rnd(1, n);
				int r = (int) rnd(1, n);
				if (l > r) {
					swap(l, r);
				}
				for (int i = l; i <= r; i++) {
					a[i] = 1;
				}
				obj.add(l, r);
			}
			int want = 0;
			for (int i = 1; i <= n; i++) {
				want += a[i];
			}
			check(want == obj.count(), "Code02 small count iter=" + to_string(iter));
		}
	}
	// 全场置 1 的边界：count 必须等于 n
	{
		Code02_CountIntervals::CountIntervals obj;
		obj.add(1, 60);
		check(obj.count() == 60, "Code02 cover all");
	}
}

static void testCode02Big() {
	// 值域到 10^9，用区间并集当独立实现
	Code02_CountIntervals::CountIntervals obj;
	IntervalUnion uu;
	for (int t = 0; t < 4000; t++) {
		long long l = rnd(1, 1000000000LL);
		long long r = rnd(1, 1000000000LL);
		if (l > r) {
			swap(l, r);
		}
		uu.addInterval(l, r);
		int a = (int) l, b = (int) r;
		obj.add(a, b);
		check((int) uu.total == obj.count(), "Code02 big count at t=" + to_string(t) +
		      " want=" + to_string(uu.total) + " got=" + to_string(obj.count()));
	}
	// 整个值域置 1，答案一定是 10^9
	Code02_CountIntervals::CountIntervals obj2;
	obj2.add(1, 1000000000);
	check(obj2.count() == 1000000000, "Code02 big full cover");
}

// ============================================================
// Code03_1 线段树区间最值操作（对数器版，直接用内部函数）
// 注意：本实现用 LOWEST = -100001 作为「不存在次大值」的哨兵，
// 元素值和 chmin 的参数都必须严格大于 -100001，否则叶子会死递归
// ============================================================
using S31 = Code03_SegmentTreeSetminQueryMaxSum1;

static void testCode03Small() {
	for (int iter = 0; iter < 200; iter++) {
		int n = (int) rnd(1, 30);
		vector<int> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = (int) rnd(-1000, 1000);
			S31::arr[i] = a[i];
		}
		S31::build(1, n, 1);
		for (int t = 0; t < 80; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(0, 2);
			if (op == 0) {
				int x = (int) rnd(-1500, 1500);
				for (int i = l; i <= r; i++) {
					a[i] = min(a[i], x);
				}
				S31::setMin(l, r, x, 1, n, 1);
			} else if (op == 1) {
				int want = INT_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, a[i]);
				}
				int got = S31::queryMax(l, r, 1, n, 1);
				check(want == got, "Code03_1 small max iter=" + to_string(iter));
			} else {
				long long want = 0;
				for (int i = l; i <= r; i++) {
					want += a[i];
				}
				long long got = S31::querySum(l, r, 1, n, 1);
				check(want == got, "Code03_1 small sum iter=" + to_string(iter));
			}
		}
	}
}

static void testCode03Boundary() {
	// n = MAXN-1 = 100000（本题数组上限），值取 ±100000，正好是哨兵 -100001 的上限
	const int n = S31::MAXN - 1;
	vector<int> a(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		a[i] = (int) rnd(-100000, 100000);
		S31::arr[i] = a[i];
	}
	S31::build(1, n, 1);
	for (int t = 0; t < 60; t++) {
		int l = (int) rnd(1, n);
		int r = (int) rnd(1, n);
		if (l > r) {
			swap(l, r);
		}
		int op = (int) rnd(0, 2);
		if (op == 0) {
			int x = (int) rnd(-100000, 100000);
			for (int i = l; i <= r; i++) {
				a[i] = min(a[i], x);
			}
			S31::setMin(l, r, x, 1, n, 1);
		} else if (op == 1) {
			int want = INT_MIN;
			for (int i = l; i <= r; i++) {
				want = max(want, a[i]);
			}
			int got = S31::queryMax(l, r, 1, n, 1);
			check(want == got, "Code03_1 boundary max t=" + to_string(t));
		} else {
			long long want = 0;
			for (int i = l; i <= r; i++) {
				want += a[i];
			}
			long long got = S31::querySum(l, r, 1, n, 1);
			check(want == got, "Code03_1 boundary sum t=" + to_string(t));
		}
	}
	// 整段查询，和暴力总和比
	long long want = 0;
	for (int i = 1; i <= n; i++) {
		want += a[i];
	}
	check(want == S31::querySum(1, n, 1, n, 1), "Code03_1 boundary total");
}

// ============================================================
// Code03_2 Gorgeous Sequence（HDU 5306）：build 从 stdin 读，用 freopen 喂数据
// 原题保证 a[i] >= 0、chmin 的 x >= 0，所以 LOWEST = -1 这个哨兵成立
// ============================================================
static const char* TMP_STDIN = "class114_tests_stdin.tmp";
using S32 = Code03_SegmentTreeSetminQueryMaxSum2;

static void feedStdin(const string& text) {
	FILE* f = fopen(TMP_STDIN, "w");
	fwrite(text.data(), 1, text.size(), f);
	fclose(f);
	freopen(TMP_STDIN, "r", stdin);
}

static void restoreStdin() {
	freopen("CON", "r", stdin);
}

static void testCode0302() {
	for (int iter = 0; iter < 30; iter++) {
		int n = (int) rnd(1, 25);
		vector<int> a(n + 1, 0);
		string input;
		for (int i = 1; i <= n; i++) {
			a[i] = (int) rnd(0, 1000);
			input += to_string(a[i]);
			input += (i == n ? '\n' : ' ');
		}
		feedStdin(input);
		S32::in.ptr = 0;
		S32::in.len = 0;
		S32::build(1, n, 1);
		restoreStdin();
		for (int t = 0; t < 60; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(0, 2);
			if (op == 0) {
				int x = (int) rnd(0, 1500);
				for (int i = l; i <= r; i++) {
					a[i] = min(a[i], x);
				}
				S32::setMin(l, r, x, 1, n, 1);
			} else if (op == 1) {
				int want = INT_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, a[i]);
				}
				check(want == S32::queryMax(l, r, 1, n, 1), "Code03_2 max iter=" + to_string(iter));
			} else {
				long long want = 0;
				for (int i = l; i <= r; i++) {
					want += a[i];
				}
				check(want == S32::querySum(l, r, 1, n, 1), "Code03_2 sum iter=" + to_string(iter));
			}
		}
	}
	// 边界：n = MAXN-1 = 1000000（本题数组上限），build 一遍 + 少量操作
	{
		const int n = S32::MAXN - 1;
		string input;
		vector<int> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = (int) rnd(0, 1000000000LL);
			input += to_string(a[i]);
			input += (i == n ? '\n' : ' ');
		}
		feedStdin(input);
		S32::in.ptr = 0;
		S32::in.len = 0;
		S32::build(1, n, 1);
		restoreStdin();
		for (int t = 0; t < 12; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			if (t % 2 == 0) {
				int x = (int) rnd(0, 1000000000LL);
				for (int i = l; i <= r; i++) {
					a[i] = min(a[i], x);
				}
				S32::setMin(l, r, x, 1, n, 1);
			} else {
				int want = INT_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, a[i]);
				}
				check(want == S32::queryMax(l, r, 1, n, 1), "Code03_2 boundary max t=" + to_string(t));
				long long ws = 0;
				for (int i = l; i <= r; i++) {
					ws += a[i];
				}
				check(ws == S32::querySum(l, r, 1, n, 1), "Code03_2 boundary sum t=" + to_string(t));
			}
		}
	}
}

// ============================================================
// Code04 区间加 + 区间最值操作（对数器版）
// ============================================================
using S4 = Code04_SegmentTreeAddSetminQueryMaxSum;

static void testCode04Small() {
	for (int iter = 0; iter < 250; iter++) {
		int n = (int) rnd(1, 30);
		vector<long long> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(-1000, 1000);
			S4::arr[i] = (int) a[i];
		}
		S4::build(1, n, 1);
		for (int t = 0; t < 80; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(0, 3);
			if (op == 0) {
				long long v = rnd(-500, 500);
				for (int i = l; i <= r; i++) {
					a[i] += v;
				}
				S4::add(l, r, v, 1, n, 1);
			} else if (op == 1) {
				long long v = rnd(-1500, 1500);
				for (int i = l; i <= r; i++) {
					a[i] = min(a[i], v);
				}
				S4::setMin(l, r, v, 1, n, 1);
			} else if (op == 2) {
				long long want = LLONG_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, a[i]);
				}
				long long got = S4::queryMax(l, r, 1, n, 1);
				check(want == got, "Code04 small max iter=" + to_string(iter));
			} else {
				long long want = 0;
				for (int i = l; i <= r; i++) {
					want += a[i];
				}
				long long got = S4::querySum(l, r, 1, n, 1);
				check(want == got, "Code04 small sum iter=" + to_string(iter));
			}
		}
	}
}

static void testCode04Boundary() {
	// n = MAXN-1 = 500000（本题数组上限）
	const int n = S4::MAXN - 1;
	vector<long long> a(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		a[i] = rnd(-1000000000LL, 1000000000LL);
		S4::arr[i] = (int) a[i];
	}
	S4::build(1, n, 1);
	for (int t = 0; t < 30; t++) {
		int l = (int) rnd(1, n);
		int r = (int) rnd(1, n);
		if (l > r) {
			swap(l, r);
		}
		int op = (int) rnd(0, 3);
		if (op == 0) {
			long long v = rnd(-1000000000LL, 1000000000LL);
			for (int i = l; i <= r; i++) {
				a[i] += v;
			}
			S4::add(l, r, v, 1, n, 1);
		} else if (op == 1) {
			long long v = rnd(-3000000000LL, 3000000000LL);
			for (int i = l; i <= r; i++) {
				a[i] = min(a[i], v);
			}
			S4::setMin(l, r, v, 1, n, 1);
		} else if (op == 2) {
			long long want = LLONG_MIN;
			for (int i = l; i <= r; i++) {
				want = max(want, a[i]);
			}
			check(want == S4::queryMax(l, r, 1, n, 1), "Code04 boundary max t=" + to_string(t));
		} else {
			long long want = 0;
			for (int i = l; i <= r; i++) {
				want += a[i];
			}
			check(want == S4::querySum(l, r, 1, n, 1), "Code04 boundary sum t=" + to_string(t));
		}
	}
}

// ============================================================
// Code05_1 / Code05_2 历史最值（P6242 模板线段树 3）
// 暴力对拍 + 两版实现互相交叉验证
// ============================================================
using S51 = Code05_MaximumMinimumHistory1;
using S52 = Code05_MaximumMinimumHistory2;

static void testCode05Small() {
	for (int iter = 0; iter < 150; iter++) {
		int n = (int) rnd(1, 25);
		vector<long long> a(n + 1, 0), b(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(-1000, 1000);
			b[i] = a[i];
			S51::arr[i] = (int) a[i];
			S52::arr[i] = (int) a[i];
		}
		S51::build(1, n, 1);
		S52::build(1, n, 1);
		for (int t = 0; t < 60; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(1, 5);
			if (op == 1) {
				long long v = rnd(-200, 200);
				for (int i = l; i <= r; i++) {
					a[i] += v;
				}
				S51::add(l, r, v, 1, n, 1);
				S52::add(l, r, v, 1, n, 1);
			} else if (op == 2) {
				long long v = rnd(-1500, 1500);
				for (int i = l; i <= r; i++) {
					a[i] = min(a[i], v);
				}
				S51::setMin(l, r, v, 1, n, 1);
				S52::setMin(l, r, v, 1, n, 1);
			} else if (op == 3) {
				long long want = 0;
				for (int i = l; i <= r; i++) {
					want += a[i];
				}
				check(want == S51::querySum(l, r, 1, n, 1), "Code05_1 small sum iter=" + to_string(iter));
				check(want == S52::querySum(l, r, 1, n, 1), "Code05_2 small sum iter=" + to_string(iter));
			} else if (op == 4) {
				long long want = LLONG_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, a[i]);
				}
				check(want == S51::queryMax(l, r, 1, n, 1), "Code05_1 small max iter=" + to_string(iter));
				check(want == S52::queryMax(l, r, 1, n, 1), "Code05_2 small max iter=" + to_string(iter));
			} else {
				long long want = LLONG_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, b[i]);
				}
				check(want == S51::queryHistoryMax(l, r, 1, n, 1),
				      "Code05_1 small history iter=" + to_string(iter));
				check(want == S52::queryHistoryMax(l, r, 1, n, 1),
				      "Code05_2 small history iter=" + to_string(iter));
			}
			// 任何操作做完，都更新 B 数组
			for (int i = 1; i <= n; i++) {
				b[i] = max(b[i], a[i]);
			}
		}
	}
}

static void testCode05Cross() {
	// 两版实现（Java 直译版 vs 作者手写 C++ 版）在同一批中等规模数据上逐条比对
	for (int iter = 0; iter < 4; iter++) {
		int n = (int) rnd(150, 300);
		for (int i = 1; i <= n; i++) {
			int v = (int) rnd(-1000000000LL, 1000000000LL);
			S51::arr[i] = v;
			S52::arr[i] = v;
		}
		S51::build(1, n, 1);
		S52::build(1, n, 1);
		for (int t = 0; t < 3000; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(1, 5);
			if (op == 1) {
				long long v = rnd(-1000000000LL, 1000000000LL);
				S51::add(l, r, v, 1, n, 1);
				S52::add(l, r, v, 1, n, 1);
			} else if (op == 2) {
				long long v = rnd(-1000000000LL, 1000000000LL);
				S51::setMin(l, r, v, 1, n, 1);
				S52::setMin(l, r, v, 1, n, 1);
			} else if (op == 3) {
				check(S51::querySum(l, r, 1, n, 1) == S52::querySum(l, r, 1, n, 1),
				      "Code05 cross sum t=" + to_string(t));
			} else if (op == 4) {
				check(S51::queryMax(l, r, 1, n, 1) == S52::queryMax(l, r, 1, n, 1),
				      "Code05 cross max t=" + to_string(t));
			} else {
				check(S51::queryHistoryMax(l, r, 1, n, 1) == S52::queryHistoryMax(l, r, 1, n, 1),
				      "Code05 cross history t=" + to_string(t));
			}
		}
	}
}

static void testCode05Boundary() {
	// n = MAXN-1 = 500000（本题数组上限）
	const int n = S51::MAXN - 1;
	vector<long long> a(n + 1, 0), b(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		a[i] = rnd(-1000000000LL, 1000000000LL);
		b[i] = a[i];
		S51::arr[i] = (int) a[i];
	}
	S51::build(1, n, 1);
	for (int t = 0; t < 24; t++) {
		int l = (int) rnd(1, n);
		int r = (int) rnd(1, n);
		if (l > r) {
			swap(l, r);
		}
		int op = (int) rnd(1, 5);
		if (op == 1) {
			long long v = rnd(-1000000000LL, 1000000000LL);
			for (int i = l; i <= r; i++) {
				a[i] += v;
			}
			S51::add(l, r, v, 1, n, 1);
		} else if (op == 2) {
			long long v = rnd(-1000000000LL, 1000000000LL);
			for (int i = l; i <= r; i++) {
				a[i] = min(a[i], v);
			}
			S51::setMin(l, r, v, 1, n, 1);
		} else if (op == 3) {
			long long want = 0;
			for (int i = l; i <= r; i++) {
				want += a[i];
			}
			check(want == S51::querySum(l, r, 1, n, 1), "Code05 boundary sum t=" + to_string(t));
		} else if (op == 4) {
			long long want = LLONG_MIN;
			for (int i = l; i <= r; i++) {
				want = max(want, a[i]);
			}
			check(want == S51::queryMax(l, r, 1, n, 1), "Code05 boundary max t=" + to_string(t));
		} else {
			long long want = LLONG_MIN;
			for (int i = l; i <= r; i++) {
				want = max(want, b[i]);
			}
			check(want == S51::queryHistoryMax(l, r, 1, n, 1),
			      "Code05 boundary history t=" + to_string(t));
		}
		// B 数组语义：任何操作做完都更新
		for (int i = 1; i <= n; i++) {
			b[i] = max(b[i], a[i]);
		}
	}
}

// ============================================================
// Code06_1 / Code06_2 最假女选手（LOJ 6565）：暴力对拍 + 两版交叉验证
// ============================================================
using S61 = Code06_FakestPlayer1;
using S62 = Code06_FakestPlayer2;

static void testCode06Small() {
	for (int iter = 0; iter < 150; iter++) {
		int n = (int) rnd(1, 25);
		vector<int> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = (int) rnd(-1000, 1000);
			S61::arr[i] = a[i];
			S62::arr[i] = a[i];
		}
		S61::build(1, n, 1);
		S62::build(1, n, 1);
		for (int t = 0; t < 60; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(1, 6);
			if (op == 1) {
				int v = (int) rnd(-300, 300);
				for (int i = l; i <= r; i++) {
					a[i] += v;
				}
				S61::add(l, r, v, 1, n, 1);
				S62::add(l, r, v, 1, n, 1);
			} else if (op == 2) {
				int v = (int) rnd(-1500, 1500);
				for (int i = l; i <= r; i++) {
					a[i] = max(a[i], v);
				}
				S61::setMax(l, r, v, 1, n, 1);
				S62::setMax(l, r, v, 1, n, 1);
			} else if (op == 3) {
				int v = (int) rnd(-1500, 1500);
				for (int i = l; i <= r; i++) {
					a[i] = min(a[i], v);
				}
				S61::setMin(l, r, v, 1, n, 1);
				S62::setMin(l, r, v, 1, n, 1);
			} else if (op == 4) {
				long long want = 0;
				for (int i = l; i <= r; i++) {
					want += a[i];
				}
				check(want == S61::querySum(l, r, 1, n, 1), "Code06_1 small sum iter=" + to_string(iter));
				check(want == S62::querySum(l, r, 1, n, 1), "Code06_2 small sum iter=" + to_string(iter));
			} else if (op == 5) {
				int want = INT_MIN;
				for (int i = l; i <= r; i++) {
					want = max(want, a[i]);
				}
				check(want == S61::queryMax(l, r, 1, n, 1), "Code06_1 small max iter=" + to_string(iter));
				check(want == S62::queryMax(l, r, 1, n, 1), "Code06_2 small max iter=" + to_string(iter));
			} else {
				int want = INT_MAX;
				for (int i = l; i <= r; i++) {
					want = min(want, a[i]);
				}
				check(want == S61::queryMin(l, r, 1, n, 1), "Code06_1 small min iter=" + to_string(iter));
				check(want == S62::queryMin(l, r, 1, n, 1), "Code06_2 small min iter=" + to_string(iter));
			}
		}
	}
}

static void testCode06Cross() {
	for (int iter = 0; iter < 4; iter++) {
		int n = (int) rnd(150, 300);
		for (int i = 1; i <= n; i++) {
			int v = (int) rnd(-100000, 100000);
			S61::arr[i] = v;
			S62::arr[i] = v;
		}
		S61::build(1, n, 1);
		S62::build(1, n, 1);
		for (int t = 0; t < 4000; t++) {
			int l = (int) rnd(1, n);
			int r = (int) rnd(1, n);
			if (l > r) {
				swap(l, r);
			}
			int op = (int) rnd(1, 6);
			if (op == 1) {
				int v = (int) rnd(-100000, 100000);
				S61::add(l, r, v, 1, n, 1);
				S62::add(l, r, v, 1, n, 1);
			} else if (op == 2) {
				int v = (int) rnd(-1000000, 1000000);
				S61::setMax(l, r, v, 1, n, 1);
				S62::setMax(l, r, v, 1, n, 1);
			} else if (op == 3) {
				int v = (int) rnd(-1000000, 1000000);
				S61::setMin(l, r, v, 1, n, 1);
				S62::setMin(l, r, v, 1, n, 1);
			} else if (op == 4) {
				check(S61::querySum(l, r, 1, n, 1) == S62::querySum(l, r, 1, n, 1),
				      "Code06 cross sum t=" + to_string(t));
			} else if (op == 5) {
				check(S61::queryMax(l, r, 1, n, 1) == S62::queryMax(l, r, 1, n, 1),
				      "Code06 cross max t=" + to_string(t));
			} else {
				check(S61::queryMin(l, r, 1, n, 1) == S62::queryMin(l, r, 1, n, 1),
				      "Code06 cross min t=" + to_string(t));
			}
		}
	}
}

static void testCode06Boundary() {
	// n = MAXN-1 = 500000（本题数组上限）。注意：本实现 maxv/minv 都是 int，
	// 且 INF = 1000000001，所以元素值必须留在 ±10^9 以内，add 的幅度要给小一点
	const int n = S61::MAXN - 1;
	vector<int> a(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		a[i] = (int) rnd(-1000000000LL, 1000000000LL);
		S61::arr[i] = a[i];
	}
	S61::build(1, n, 1);
	for (int t = 0; t < 24; t++) {
		int l = (int) rnd(1, n);
		int r = (int) rnd(1, n);
		if (l > r) {
			swap(l, r);
		}
		int op = (int) rnd(1, 6);
		if (op == 1) {
			int v = (int) rnd(-1000000, 1000000);
			for (int i = l; i <= r; i++) {
				a[i] += v;
			}
			S61::add(l, r, v, 1, n, 1);
		} else if (op == 2) {
			int v = (int) rnd(-1000000000LL, 1000000000LL);
			for (int i = l; i <= r; i++) {
				a[i] = max(a[i], v);
			}
			S61::setMax(l, r, v, 1, n, 1);
		} else if (op == 3) {
			int v = (int) rnd(-1000000000LL, 1000000000LL);
			for (int i = l; i <= r; i++) {
				a[i] = min(a[i], v);
			}
			S61::setMin(l, r, v, 1, n, 1);
		} else if (op == 4) {
			long long want = 0;
			for (int i = l; i <= r; i++) {
				want += a[i];
			}
			check(want == S61::querySum(l, r, 1, n, 1), "Code06 boundary sum t=" + to_string(t));
		} else if (op == 5) {
			int want = INT_MIN;
			for (int i = l; i <= r; i++) {
				want = max(want, a[i]);
			}
			check(want == S61::queryMax(l, r, 1, n, 1), "Code06 boundary max t=" + to_string(t));
		} else {
			int want = INT_MAX;
			for (int i = l; i <= r; i++) {
				want = min(want, a[i]);
			}
			check(want == S61::queryMin(l, r, 1, n, 1), "Code06 boundary min t=" + to_string(t));
		}
	}
}

int main() {
	setvbuf(stdout, nullptr, _IONBF, 0);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cout << "start tests" << '\n';

	testCode01Small();
	cout << "  Code01 small ok" << '\n';
	testCode01Big();
	cout << "  Code01 n=1e9 ok" << '\n';

	testCode02Small();
	cout << "  Code02 small ok" << '\n';
	testCode02Big();
	cout << "  Code02 n=1e9 ok" << '\n';

	testCode03Small();
	cout << "  Code03_1 small ok" << '\n';
	testCode03Boundary();
	cout << "  Code03_1 n=100000 ok" << '\n';

	testCode0302();
	cout << "  Code03_2 small + n=1000000 ok" << '\n';

	testCode04Small();
	cout << "  Code04 small ok" << '\n';
	testCode04Boundary();
	cout << "  Code04 n=500000 ok" << '\n';

	testCode05Small();
	cout << "  Code05 small ok" << '\n';
	testCode05Cross();
	cout << "  Code05 cross ok" << '\n';
	testCode05Boundary();
	cout << "  Code05 n=500000 ok" << '\n';

	testCode06Small();
	cout << "  Code06 small ok" << '\n';
	testCode06Cross();
	cout << "  Code06 cross ok" << '\n';
	testCode06Boundary();
	cout << "  Code06 n=500000 ok" << '\n';

	if (fails != 0) {
		cout << "failed " << fails << " checks\n";
		return 1;
	}
	cout << "all pass" << '\n';
	return 0;
}
