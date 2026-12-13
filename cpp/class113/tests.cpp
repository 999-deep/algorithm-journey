// ============================================================
// 第 113 集【扩展】线段树专题4-线段树解决区间合并的问题
// tests.cpp：本集 4 题的暴力对拍 + 最大数据边界检查
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests   必须打印 all pass
// ============================================================
#define NO_MAIN
#include "Code01_SequenceOperation.cpp"
#include "Code02_LongestAlternateSubstring.cpp"
#include "Code03_TunnelWarfare.cpp"
#include "Code04_Hotel.cpp"

#include <random>
#include <chrono>

static mt19937 rng(20251211u);

static void check(bool ok, const string& what) {
	if (!ok) {
		cout << "FAIL: " << what << '\n';
		exit(1);
	}
}

// ------------------------------------------------------------
// Code01 序列操作：随机小数据，暴力维护数组
// ------------------------------------------------------------
static int bruteLongest1(const vector<int>& a, int l, int r) {
	int best = 0, cur = 0;
	for (int i = l; i <= r; i++) {
		if (a[i] == 1) {
			cur++;
			best = max(best, cur);
		} else {
			cur = 0;
		}
	}
	return best;
}

static void testCode01Small() {
	for (int iter = 0; iter < 400; iter++) {
		int n = (int) (rng() % 13) + 1;
		vector<int> a(n + 1, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = (int) (rng() & 1);
			Code01_SequenceOperation::arr[i] = a[i];
		}
		Code01_SequenceOperation::build(1, n, 1);
		int m = 60;
		for (int t = 0; t < m; t++) {
			int op = (int) (rng() % 5);
			int l = (int) (rng() % n) + 1;
			int r = (int) (rng() % n) + 1;
			if (l > r) swap(l, r);
			if (op == 0) {
				for (int i = l; i <= r; i++) a[i] = 0;
				Code01_SequenceOperation::update(l, r, 0, 1, n, 1);
			} else if (op == 1) {
				for (int i = l; i <= r; i++) a[i] = 1;
				Code01_SequenceOperation::update(l, r, 1, 1, n, 1);
			} else if (op == 2) {
				for (int i = l; i <= r; i++) a[i] ^= 1;
				Code01_SequenceOperation::reverse(l, r, 1, n, 1);
			} else if (op == 3) {
				int want = 0;
				for (int i = l; i <= r; i++) want += a[i];
				int got = Code01_SequenceOperation::querySum(l, r, 1, n, 1);
				check(want == got, "Code01 querySum n=" + to_string(n) + " l=" + to_string(l) + " r=" + to_string(r));
			} else {
				int want = bruteLongest1(a, l, r);
				array<int, 3> got = Code01_SequenceOperation::queryLongest(l, r, 1, n, 1);
				check(want == got[0], "Code01 queryLongest n=" + to_string(n) + " l=" + to_string(l) + " r=" + to_string(r));
			}
		}
	}
	cout << "[ok] Code01 small random (400 x 60 ops)\n";
}

// 最大 n 边界：n = MAXN-1 = 100000，深递归 + 数组上界
static void testCode01MaxN() {
	int n = Code01_SequenceOperation::MAXN - 1;
	vector<int> a(n + 2, 0);
	for (int i = 1; i <= n; i++) {
		a[i] = (int) (rng() & 1);
		Code01_SequenceOperation::arr[i] = a[i];
	}
	Code01_SequenceOperation::build(1, n, 1);
	// 只在整段上做少量操作，便于用 O(n) 暴力重算核对
	struct Op { int op, l, r; };
	vector<Op> ops = { {3, 1, n}, {4, 1, n}, {2, 1, n}, {3, 1, n}, {4, 1, n},
	                   {0, 1, n / 2}, {4, 1, n}, {1, n / 3, n}, {3, 1, n}, {4, 1, n} };
	for (const Op& o : ops) {
		if (o.op == 0) {
			for (int i = o.l; i <= o.r; i++) a[i] = 0;
			Code01_SequenceOperation::update(o.l, o.r, 0, 1, n, 1);
		} else if (o.op == 1) {
			for (int i = o.l; i <= o.r; i++) a[i] = 1;
			Code01_SequenceOperation::update(o.l, o.r, 1, 1, n, 1);
		} else if (o.op == 2) {
			for (int i = o.l; i <= o.r; i++) a[i] ^= 1;
			Code01_SequenceOperation::reverse(o.l, o.r, 1, n, 1);
		} else if (o.op == 3) {
			long long want = 0;
			for (int i = o.l; i <= o.r; i++) want += a[i];
			long long got = Code01_SequenceOperation::querySum(o.l, o.r, 1, n, 1);
			check(want == got, "Code01 maxN querySum");
		} else {
			int want = bruteLongest1(a, o.l, o.r);
			int got = Code01_SequenceOperation::queryLongest(o.l, o.r, 1, n, 1)[0];
			check(want == got, "Code01 maxN queryLongest");
		}
	}
	cout << "[ok] Code01 max n = 100000 (deep recursion + 整段操作)\n";
}

// ------------------------------------------------------------
// Code02 最长 LR 交替子串
// ------------------------------------------------------------
static int bruteAlternate(const vector<int>& a, int n) {
	int best = 1, cur = 1;
	for (int i = 2; i <= n; i++) {
		if (a[i] != a[i - 1]) {
			cur++;
		} else {
			cur = 1;
		}
		best = max(best, cur);
	}
	return best;
}

static void testCode02Small() {
	for (int iter = 0; iter < 400; iter++) {
		int n = (int) (rng() % 40) + 1;
		vector<int> a(n + 2, 0); // 初始全 'L'，用 0 表示
		for (int i = 1; i <= n; i++) Code02_LongestAlternateSubstring::arr[i] = 0;
		Code02_LongestAlternateSubstring::build(1, n, 1);
		int q = 120;
		for (int t = 0; t < q; t++) {
			int idx = (int) (rng() % n) + 1;
			a[idx] ^= 1;
			Code02_LongestAlternateSubstring::reverse(idx, 1, n, 1);
			int want = bruteAlternate(a, n);
			int got = Code02_LongestAlternateSubstring::len[1];
			check(want == got, "Code02 n=" + to_string(n) + " after toggle " + to_string(idx));
		}
	}
	cout << "[ok] Code02 small random (400 x 120 toggles)\n";
}

// 最大 n 边界：n = MAXN-1，20 万次翻转后与 O(n) 暴力核对最终答案
static void testCode02MaxN() {
	int n = Code02_LongestAlternateSubstring::MAXN - 1;
	for (int i = 1; i <= n; i++) Code02_LongestAlternateSubstring::arr[i] = 0;
	Code02_LongestAlternateSubstring::build(1, n, 1);
	vector<int> a(n + 2, 0);
	int q = n;
	for (int t = 0; t < q; t++) {
		int idx = (int) (rng() % n) + 1;
		a[idx] ^= 1;
		Code02_LongestAlternateSubstring::reverse(idx, 1, n, 1);
	}
	// 只核对最终状态（中间状态已在 small 里全量核对）
	int want = bruteAlternate(a, n);
	int got = Code02_LongestAlternateSubstring::len[1];
	check(want == got, "Code02 maxN final = " + to_string(got) + " want " + to_string(want));
	cout << "[ok] Code02 max n = 200000, q = 200000\n";
}

// ------------------------------------------------------------
// Code03 地道相连的房子
// ------------------------------------------------------------
static int bruteQuery(const vector<char>& alive, int n, int x) {
	if (!alive[x]) return 0;
	int l = x, r = x;
	while (l - 1 >= 1 && alive[l - 1]) l--;
	while (r + 1 <= n && alive[r + 1]) r++;
	return r - l + 1;
}

static void testCode03Small() {
	for (int iter = 0; iter < 300; iter++) {
		int n = (int) (rng() % 30) + 1;
		vector<char> alive(n + 2, 1);
		Code03_TunnelWarfare::build(1, n, 1);
		int m = 100;
		vector<int> hist;
		for (int t = 0; t < m; t++) {
			int kind = (int) (rng() % 3);
			if (kind == 0) { // D
				int x = (int) (rng() % n) + 1;
				alive[x] = 0;
				hist.push_back(x);
				Code03_TunnelWarfare::update(x, 0, 1, n, 1);
			} else if (kind == 1 && !hist.empty()) { // R
				int x = hist.back();
				hist.pop_back();
				alive[x] = 1;
				Code03_TunnelWarfare::update(x, 1, 1, n, 1);
			} else { // Q
				int x = (int) (rng() % n) + 1;
				int want = bruteQuery(alive, n, x);
				int got = Code03_TunnelWarfare::query(x, 1, n, 1);
				check(want == got, "Code03 n=" + to_string(n) + " x=" + to_string(x));
			}
		}
	}
	cout << "[ok] Code03 small random (300 x 100 ops)\n";
}

static void testCode03MaxN() {
	int n = Code03_TunnelWarfare::MAXN - 1;
	vector<char> alive(n + 2, 1);
	Code03_TunnelWarfare::build(1, n, 1);
	vector<int> hist;
	int m = 50000;
	int queries = 0;
	for (int t = 0; t < m; t++) {
		int kind = (int) (rng() % 3);
		if (kind == 0) {
			int x = (int) (rng() % n) + 1;
			alive[x] = 0;
			hist.push_back(x);
			Code03_TunnelWarfare::update(x, 0, 1, n, 1);
		} else if (kind == 1 && !hist.empty()) {
			int x = hist.back();
			hist.pop_back();
			alive[x] = 1;
			Code03_TunnelWarfare::update(x, 1, 1, n, 1);
		} else {
			int x = (int) (rng() % n) + 1;
			// 暴力 O(n) 扩展，控制查询次数在几百次以内
			if ((t % 137) == 0) {
				int want = bruteQuery(alive, n, x);
				int got = Code03_TunnelWarfare::query(x, 1, n, 1);
				check(want == got, "Code03 maxN x=" + to_string(x));
				queries++;
			} else {
				Code03_TunnelWarfare::query(x, 1, n, 1);
			}
		}
	}
	check(queries > 0, "Code03 maxN 没有执行暴力核对");
	cout << "[ok] Code03 max n = 50000, m = 50000 (暴力核对 " + to_string(queries) + " 次)\n";
}

// ------------------------------------------------------------
// Code04 旅馆
// ------------------------------------------------------------
static int bruteFindLeft(vector<int>& room, int n, int x) {
	for (int i = 1; i + x - 1 <= n; i++) {
		bool ok = true;
		for (int j = i; j <= i + x - 1; j++) {
			if (room[j] != 0) { ok = false; break; }
		}
		if (ok) return i;
	}
	return 0;
}

static void testCode04Small() {
	for (int iter = 0; iter < 300; iter++) {
		int n = (int) (rng() % 20) + 1;
		vector<int> room(n + 2, 0);
		Code04_Hotel::build(1, n, 1);
		int m = 60;
		for (int t = 0; t < m; t++) {
			int op = (int) (rng() % 2) + 1;
			if (op == 1) {
				int x = (int) (rng() % n) + 1;
				int want = bruteFindLeft(room, n, x);
				int got;
				if (Code04_Hotel::len[1] < x) {
					got = 0;
				} else {
					got = Code04_Hotel::queryLeft(x, 1, n, 1);
					Code04_Hotel::update(got, got + x - 1, 1, 1, n, 1);
				}
				check(want == got, "Code04 op1 x=" + to_string(x) + " n=" + to_string(n));
				if (got != 0) {
					for (int j = got; j <= got + x - 1; j++) room[j] = 1;
				}
			} else {
				int x = (int) (rng() % n) + 1;
				int y = (int) (rng() % n) + 1;
				int r = min(x + y - 1, n);
				for (int j = x; j <= r; j++) room[j] = 0;
				Code04_Hotel::update(x, r, 0, 1, n, 1);
			}
		}
	}
	cout << "[ok] Code04 small random (300 x 60 ops)\n";
}

static void testCode04MaxN() {
	int n = Code04_Hotel::MAXN - 1;
	vector<int> room(n + 2, 0);
	Code04_Hotel::build(1, n, 1);
	int m = 50000;
	int checked = 0;
	for (int t = 0; t < m; t++) {
		int op = (int) (rng() % 2) + 1;
		if (op == 1) {
			int x = (int) (rng() % n) + 1;
			int got;
			if (Code04_Hotel::len[1] < x) {
				got = 0;
			} else {
				got = Code04_Hotel::queryLeft(x, 1, n, 1);
				Code04_Hotel::update(got, got + x - 1, 1, 1, n, 1);
			}
			// 暴力扫描 O(n)，只核对少数几次
			if ((t % 211) == 0) {
				int want = bruteFindLeft(room, n, x);
				check(want == got, "Code04 maxN x=" + to_string(x) + " got " + to_string(got) + " want " + to_string(want));
				checked++;
			}
			if (got != 0) {
				for (int j = got; j <= got + x - 1; j++) room[j] = 1;
			}
		} else {
			int x = (int) (rng() % n) + 1;
			int y = (int) (rng() % n) + 1;
			int r = min(x + y - 1, n);
			for (int j = x; j <= r; j++) room[j] = 0;
			Code04_Hotel::update(x, r, 0, 1, n, 1);
		}
	}
	// 最后整段清空再查一次，验证懒标记在所有层都正确下推
	Code04_Hotel::update(1, n, 0, 1, n, 1);
	for (int i = 1; i <= n; i++) room[i] = 0;
	int left = Code04_Hotel::queryLeft(n, 1, n, 1);
	check(left == 1 && Code04_Hotel::len[1] == n, "Code04 maxN 整段清空后 len[1] != n");
	check(checked > 0, "Code04 maxN 没有执行暴力核对");
	cout << "[ok] Code04 max n = 50000, m = 50000 (暴力核对 " + to_string(checked) + " 次)\n";
}

int main() {
	ios::sync_with_stdio(false);
	cout.tie(nullptr);
	auto begin = chrono::steady_clock::now();

	testCode01Small();
	testCode01MaxN();
	testCode02Small();
	testCode02MaxN();
	testCode03Small();
	testCode03MaxN();
	testCode04Small();
	testCode04MaxN();

	auto ms = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - begin).count();
	cout << "耗时 " << ms << " ms\n";
	cout << "all pass\n";
	return 0;
}