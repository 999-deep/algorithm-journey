// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  tests
// 对拍 + 最大数据边界检查
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests       期望输出 all pass
// ============================================================
#define NO_MAIN

#include "Code01_Switch.cpp"
#include "Code02_Bombs.cpp"
#include "Code03_BoringSequence.cpp"
#include "Code04_DoubleString.cpp"
#include "Code04_MeanVariance1.cpp"
#include "Code04_MeanVariance2.cpp"
#include "ExtraQuestion.cpp"

static mt19937 rng(20261211u);

static int rnd(int l, int r) {
	return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int failures = 0;

static void check(bool ok, const string& msg) {
	if (!ok) {
		failures++;
		cout << "FAIL: " << msg << '\n';
	}
}

static bool near(double a, double b, double eps = 1e-7) {
	return fabs(a - b) <= eps * max(1.0, max(fabs(a), fabs(b)));
}

// ------------------------------------------------------------
// 题目1 开关：区间翻转 / 区间求和，对拍暴力
// ------------------------------------------------------------
static void testSwitchSmall() {
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 8);
		Code01_Switch::build(1, n, 1);
		vector<int> open(n + 1, 0); // 暴力：0 关 1 开
		int m = rnd(1, 60);
		for (int k = 1; k <= m; k++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) swap(l, r);
			if (rnd(0, 1) == 0) {
				Code01_Switch::reverse(l, r, 1, n, 1);
				for (int i = l; i <= r; i++) {
					open[i] ^= 1;
				}
			} else {
				int got = Code01_Switch::query(l, r, 1, n, 1);
				int want = 0;
				for (int i = l; i <= r; i++) {
					want += open[i];
				}
				check(got == want, "switch small: got " + to_string(got) + " want " + to_string(want));
			}
		}
		// 全区间再验一次
		int want = 0;
		for (int i = 1; i <= n; i++) {
			want += open[i];
		}
		check(Code01_Switch::query(1, n, 1, n, 1) == want, "switch small: full range mismatch");
	}
}

static void testSwitchMax() {
	const int n = 100000;
	Code01_Switch::build(1, n, 1);
	vector<char> open(n + 1, 0);
	// 大边界：整段翻转 300 次，再查整段
	for (int k = 1; k <= 300; k++) {
		int l = rnd(1, n), r = rnd(1, n);
		if (l > r) swap(l, r);
		Code01_Switch::reverse(l, r, 1, n, 1);
		for (int i = l; i <= r; i++) {
			open[i] ^= 1;
		}
		if (k % 50 == 0) {
			int ql = rnd(1, n), qr = rnd(1, n);
			if (ql > qr) swap(ql, qr);
			int want = 0;
			for (int i = ql; i <= qr; i++) {
				want += open[i];
			}
			check(Code01_Switch::query(ql, qr, 1, n, 1) == want, "switch max: range mismatch");
		}
	}
	int want = 0;
	for (int i = 1; i <= n; i++) {
		want += open[i];
	}
	check(Code01_Switch::query(1, n, 1, n, 1) == want, "switch max: full range mismatch");
}

// ------------------------------------------------------------
// 题目2 贪婪大陆：数「与查询区间相交的地雷区间个数」，对拍暴力
// ------------------------------------------------------------
static void testBombsSmall() {
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 8);
		Code02_Bombs::build(1, n, 1);
		vector<pair<int, int>> bombs;
		int m = rnd(1, 60);
		for (int k = 1; k <= m; k++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) swap(l, r);
			if (rnd(0, 1) == 0) {
				Code02_Bombs::add(0, l, 1, n, 1);
				Code02_Bombs::add(1, r, 1, n, 1);
				bombs.push_back({l, r});
			} else {
				int s = Code02_Bombs::query(0, 1, r, 1, n, 1);
				int e = l == 1 ? 0 : Code02_Bombs::query(1, 1, l - 1, 1, n, 1);
				int got = s - e;
				int want = 0;
				for (auto& b : bombs) {
					if (b.first <= r && b.second >= l) {
						want++;
					}
				}
				check(got == want, "bombs small: got " + to_string(got) + " want " + to_string(want));
			}
		}
	}
}

static void testBombsMax() {
	const int n = 100000;
	Code02_Bombs::build(1, n, 1);
	vector<pair<int, int>> bombs;
	// 大边界：插入 3 万条地雷区间
	for (int k = 1; k <= 30000; k++) {
		int l = rnd(1, n), r = rnd(1, n);
		if (l > r) swap(l, r);
		Code02_Bombs::add(0, l, 1, n, 1);
		Code02_Bombs::add(1, r, 1, n, 1);
		bombs.push_back({l, r});
	}
	for (int k = 1; k <= 40; k++) {
		int l = rnd(1, n), r = rnd(1, n);
		if (l > r) swap(l, r);
		int s = Code02_Bombs::query(0, 1, r, 1, n, 1);
		int e = l == 1 ? 0 : Code02_Bombs::query(1, 1, l - 1, 1, n, 1);
		int got = s - e;
		int want = 0;
		for (auto& b : bombs) {
			if (b.first <= r && b.second >= l) {
				want++;
			}
		}
		check(got == want, "bombs max: range mismatch");
	}
	// 整段查询：开头数 == 结尾数 == 地雷总数
	check(Code02_Bombs::query(0, 1, n, 1, n, 1) == (int) bombs.size(), "bombs max: full starts mismatch");
	check(Code02_Bombs::query(1, 1, n, 1, n, 1) == (int) bombs.size(), "bombs max: full ends mismatch");
}

// ------------------------------------------------------------
// 题目3 无聊的数列：等差区间加 / 单点查询，对拍暴力
// ------------------------------------------------------------
static void testBoringSmall() {
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 8);
		vector<long long> a(n + 1);
		// 先随机初始数组，再让线段树按差分建树
		long long pre = 0;
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(-10, 10);
			Code03_BoringSequence::diff[i] = (int) (a[i] - pre);
			pre = a[i];
		}
		Code03_BoringSequence::build(1, n, 1);
		int m = rnd(1, 60);
		for (int k = 1; k <= m; k++) {
			if (rnd(0, 1) == 0) {
				int l = rnd(1, n), r = rnd(1, n);
				if (l > r) swap(l, r);
				long long first = rnd(-10, 10);
				long long d = rnd(-5, 5);
				long long e = first + d * (r - l);
				Code03_BoringSequence::add(l, l, first, 1, n, 1);
				if (l + 1 <= r) {
					Code03_BoringSequence::add(l + 1, r, d, 1, n, 1);
				}
				if (r < n) {
					Code03_BoringSequence::add(r + 1, r + 1, -e, 1, n, 1);
				}
				for (int i = l; i <= r; i++) {
					a[i] += first + d * (i - l);
				}
			} else {
				int p = rnd(1, n);
				long long got = Code03_BoringSequence::query(1, p, 1, n, 1);
				check(got == a[p], "boring small: got " + to_string(got) + " want " + to_string(a[p]));
			}
		}
	}
}

static void testBoringMax() {
	const int n = 100000;
	vector<long long> a(n + 1, 0);
	Code03_BoringSequence::diff[1] = 0;
	for (int i = 1; i <= n; i++) {
		Code03_BoringSequence::diff[i] = 0;
	}
	Code03_BoringSequence::build(1, n, 1);
	// 大边界：整段加公差为 1 的等差数列若干次，最右端累加值会很大，检查 long long 不溢出
	for (int k = 1; k <= 100; k++) {
		int l = 1, r = n;
		long long first = 1000000000LL;
		long long d = 1000000000LL;
		long long e = first + d * (r - l);
		Code03_BoringSequence::add(l, l, first, 1, n, 1);
		if (l + 1 <= r) {
			Code03_BoringSequence::add(l + 1, r, d, 1, n, 1);
		}
		if (r < n) {
			Code03_BoringSequence::add(r + 1, r + 1, -e, 1, n, 1);
		}
		for (int i = l; i <= r; i++) {
			a[i] += first + d * (i - l);
		}
	}
	for (int p = 1; p <= n; p += 9973) {
		long long got = Code03_BoringSequence::query(1, p, 1, n, 1);
		check(got == a[p], "boring max: point " + to_string(p) + " mismatch");
	}
	check(Code03_BoringSequence::query(1, n, 1, n, 1) == a[n], "boring max: last point mismatch");
}

// ------------------------------------------------------------
// 题目4 科学计数法读入：Kattio 逐行切词 vs 期望值
// ------------------------------------------------------------
static void testDoubleString() {
	string text =
		"5\n"
		"10.203E+0000\n"
		"5.6920E+0001\n"
		"30.888E-0001\n"
		"400.20E+0002\n"
		"0.2373E-0002\n";
	istringstream in(text);
	Code04_DoubleString::Kattio io(in);
	int n = io.nextInt();
	check(n == 5, "double string: n mismatch");
	double want[5] = {10.203, 56.92, 3.0888, 40020.0, 0.002373};
	for (int i = 0; i < n; i++) {
		double got = io.nextDouble();
		check(near(got, want[i], 1e-12), "double string: value " + to_string(i) + " got " + to_string(got));
	}
	// 连续读，验证不会因为空行 / 行尾卡住
	istringstream in2("2\n1e-3\n-4.5E+2\n");
	Code04_DoubleString::Kattio io2(in2);
	check(io2.nextInt() == 2, "double string: n2 mismatch");
	check(near(io2.nextDouble(), 0.001, 1e-15), "double string: 1e-3 mismatch");
	check(near(io2.nextDouble(), -450.0, 1e-12), "double string: -4.5E+2 mismatch");
}

// ------------------------------------------------------------
// 题目5 平均数与方差：两个版本对拍暴力，并互相对拍
// ------------------------------------------------------------
struct BruteMV {
	vector<double> a;
	int n;
	BruteMV(int n) : a(n + 1, 0.0), n(n) {}
	void add(int l, int r, double v) {
		for (int i = l; i <= r; i++) {
			a[i] += v;
		}
	}
	double mean(int l, int r) {
		double s = 0;
		for (int i = l; i <= r; i++) {
			s += a[i];
		}
		return s / (r - l + 1);
	}
	double var(int l, int r) {
		double m = mean(l, r);
		double s = 0;
		for (int i = l; i <= r; i++) {
			s += (a[i] - m) * (a[i] - m);
		}
		return s / (r - l + 1);
	}
};

static void testMeanVarianceSmall() {
	for (int round = 0; round < 200; round++) {
		int n = rnd(1, 8);
		BruteMV bf(n);
		for (int i = 1; i <= n; i++) {
			bf.a[i] = rnd(-10, 10) / 2.0;
			Code04_MeanVariance1::arr[i] = bf.a[i];
			Code04_MeanVariance2::arr[i] = bf.a[i];
		}
		Code04_MeanVariance1::build(1, n, 1);
		Code04_MeanVariance2::build(1, n, 1);
		int m = rnd(1, 50);
		for (int k = 1; k <= m; k++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) swap(l, r);
			int op = rnd(1, 3);
			if (op == 1) {
				double v = rnd(-20, 20) / 4.0;
				Code04_MeanVariance1::add(l, r, v, 1, n, 1);
				Code04_MeanVariance2::add(l, r, v, 1, n, 1);
				bf.add(l, r, v);
			} else if (op == 2) {
				double got1 = Code04_MeanVariance1::query(Code04_MeanVariance1::sum1, l, r, 1, n, 1) / (r - l + 1);
				double got2 = Code04_MeanVariance2::query(Code04_MeanVariance2::sum1, l, r, 1, n, 1) / (r - l + 1);
				double want = bf.mean(l, r);
				check(near(got1, want, 1e-6), "mean var small v1: mean mismatch");
				check(near(got2, want, 1e-6), "mean var small v2: mean mismatch");
				check(near(got1, got2, 0.0), "mean var small: v1 vs v2 mean differ");
			} else {
				double a1 = Code04_MeanVariance1::query(Code04_MeanVariance1::sum1, l, r, 1, n, 1);
				double b1 = Code04_MeanVariance1::query(Code04_MeanVariance1::sum2, l, r, 1, n, 1);
				double size1 = r - l + 1;
				double var1 = b1 / size1 - (a1 / size1) * (a1 / size1);
				double a2 = Code04_MeanVariance2::query(Code04_MeanVariance2::sum1, l, r, 1, n, 1);
				double b2 = Code04_MeanVariance2::query(Code04_MeanVariance2::sum2, l, r, 1, n, 1);
				double size2 = r - l + 1;
				double var2 = b2 / size2 - (a2 / size2) * (a2 / size2);
				double want = bf.var(l, r);
				check(near(var1, want, 1e-5), "mean var small v1: var mismatch");
				check(near(var2, want, 1e-5), "mean var small v2: var mismatch");
				check(near(var1, var2, 0.0), "mean var small: v1 vs v2 var differ");
			}
		}
	}
}

static void testMeanVarianceMax() {
	const int n = 100000;
	for (int i = 1; i <= n; i++) {
		Code04_MeanVariance1::arr[i] = (i % 7) - 3;
		Code04_MeanVariance2::arr[i] = (i % 7) - 3;
	}
	Code04_MeanVariance1::build(1, n, 1);
	Code04_MeanVariance2::build(1, n, 1);
	// 大边界：整段加 + 整段查询，方差应保持恒定（整段平移不改变方差）
	double base = -1;
	for (int k = 1; k <= 50; k++) {
		Code04_MeanVariance1::add(1, n, 3.5, 1, n, 1);
		Code04_MeanVariance2::add(1, n, 3.5, 1, n, 1);
		double a1 = Code04_MeanVariance1::query(Code04_MeanVariance1::sum1, 1, n, 1, n, 1);
		double b1 = Code04_MeanVariance1::query(Code04_MeanVariance1::sum2, 1, n, 1, n, 1);
		double var1 = b1 / n - (a1 / n) * (a1 / n);
		if (base < 0) {
			base = var1;
		}
		check(fabs(var1 - base) <= 1e-6 * max(1.0, base), "mean var max: variance drifted");
	}
	// 两个版本的整段和必须一致（同一逻辑、同一输入）
	double s1 = Code04_MeanVariance1::query(Code04_MeanVariance1::sum1, 1, n, 1, n, 1);
	double s2 = Code04_MeanVariance2::query(Code04_MeanVariance2::sum1, 1, n, 1, n, 1);
	check(near(s1, s2, 0.0), "mean var max: v1 vs v2 sum differ");
}

// ------------------------------------------------------------
// 附加题 色板游戏：区间覆盖 / 区间颜色种数，对拍暴力
// ------------------------------------------------------------
static void testExtraSmall() {
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 12);
		int t = rnd(1, 30);
		ExtraQuestion::build(1, n, 1);
		vector<int> col(n + 1, 1);
		int m = rnd(1, 60);
		for (int k = 1; k <= m; k++) {
			int a = rnd(1, n), b = rnd(1, n);
			if (a > b) swap(a, b);
			if (rnd(0, 1) == 0) {
				int c = rnd(1, t);
				ExtraQuestion::update(a, b, c, 1, n, 1);
				for (int i = a; i <= b; i++) {
					col[i] = c;
				}
			} else {
				int got = ExtraQuestion::query(a, b, n);
				vector<char> seen(t + 1, 0);
				int want = 0;
				for (int i = a; i <= b; i++) {
					if (!seen[col[i]]) {
						seen[col[i]] = 1;
						want++;
					}
				}
				check(got == want, "extra small: got " + to_string(got) + " want " + to_string(want));
			}
		}
	}
}

static void testExtraMax() {
	const int n = 100000;
	const int t = 30;
	ExtraQuestion::build(1, n, 1);
	vector<int> col(n + 1, 1);
	// 大边界：30 种颜色各涂满全段，最后整段只剩最后一次涂的颜色
	for (int c = 1; c <= t; c++) {
		ExtraQuestion::update(1, n, c, 1, n, 1);
	}
	check(ExtraQuestion::query(1, n, n) == 1, "extra max: last full-range paint should leave 1 color");
	// 再把全段切成 30 段、每段一种颜色，整段查询应为 30 种
	int step = n / t;
	for (int c = 1; c <= t; c++) {
		int a = (c - 1) * step + 1;
		int b = (c == t) ? n : c * step;
		ExtraQuestion::update(a, b, c, 1, n, 1);
	}
	check(ExtraQuestion::query(1, n, n) == t, "extra max: 30 colors over full range");
	for (int c = 1; c <= t; c++) {
		int a = (c - 1) * step + 1;
		int b = (c == t) ? n : c * step;
		for (int i = a; i <= b; i++) {
			col[i] = c;
		}
	}
	// 随机覆盖 + 对拍
	for (int k = 1; k <= 200; k++) {
		int a = rnd(1, n), b = rnd(1, n);
		if (a > b) swap(a, b);
		if (k % 2 == 1) {
			int c = rnd(1, t);
			ExtraQuestion::update(a, b, c, 1, n, 1);
			for (int i = a; i <= b; i++) {
				col[i] = c;
			}
		} else {
			int got = ExtraQuestion::query(a, b, n);
			vector<char> seen(t + 1, 0);
			int want = 0;
			for (int i = a; i <= b; i++) {
				if (!seen[col[i]]) {
					seen[col[i]] = 1;
					want++;
				}
			}
			check(got == want, "extra max: range mismatch");
		}
	}
	// 单点查询也验一下
	check(ExtraQuestion::query(1, 1, n) == 1, "extra max: single point");
}

int main() {
	ios::sync_with_stdio(false);
	cout.tie(nullptr);

	testSwitchSmall();
	testSwitchMax();
	testBombsSmall();
	testBombsMax();
	testBoringSmall();
	testBoringMax();
	testDoubleString();
	testMeanVarianceSmall();
	testMeanVarianceMax();
	testExtraSmall();
	testExtraMax();

	if (failures == 0) {
		cout << "all pass" << '\n';
	} else {
		cout << failures << " failure(s)" << '\n';
	}
	return failures == 0 ? 0 : 1;
}