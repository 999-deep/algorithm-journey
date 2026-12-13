// ============================================================
// 第 129 集【扩展】动态规划优化专题3-倍增优化  ·  tests.cpp
// 对拍 + 边界测试：
//   Code01 参加会议II      : 子集暴力 vs dp
//   Code02 跑路            : 布尔矩阵乘方 + BFS vs 倍增+Floyd
//   Code03 统计重复个数    : 构造字符串贪心匹配 vs 倍增
//   Code04 寻找最近和次近  : O(n^2) 暴力 vs 有序表 / 手搓链表
//   Code05 开车旅行        : O(n^2) 暴力 near + 逐步模拟 vs 倍增表
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "Code01_MaximumNumberOfEvents.cpp"
#include "Code02_RanAway.cpp"
#include "Code03_CountRepetitions.cpp"
#include "Code04_FindNear.cpp"
#include "Code05_RoadTrip.cpp"

using namespace std;

static mt19937 rng(20261211u);

static long long rnd(long long l, long long r) { // [l, r]
	return l + (long long)(rng() % (unsigned long long)(r - l + 1));
}

static void expect(bool ok, const string& msg) {
	if (!ok) {
		cout << "FAIL: " << msg << "\n";
		exit(1);
	}
}

// ------------------------------------------------------------
// Code01 : 参加会议II
// ------------------------------------------------------------
static int brute01(vector<vector<int>> ev, int k) {
	int n = (int)ev.size();
	int best = 0;
	for (int mask = 0; mask < (1 << n); mask++) {
		if (__builtin_popcount((unsigned)mask) > k) continue;
		vector<vector<int>> pick;
		for (int i = 0; i < n; i++) {
			if (mask >> i & 1) pick.push_back(ev[i]);
		}
		sort(pick.begin(), pick.end(), [](const vector<int>& x, const vector<int>& y) {
			return x[0] < y[0];
		});
		bool ok = true;
		int val = 0;
		for (int i = 0; i < (int)pick.size(); i++) {
			val += pick[i][2];
			// 结束时间必须严格小于下一个会议的开始时间
			if (i > 0 && pick[i - 1][1] >= pick[i][0]) {
				ok = false;
				break;
			}
		}
		if (ok) best = max(best, val);
	}
	return best;
}

static void test01() {
	cout << "[Code01] 参加会议II 对拍 ...\n";
	for (int iter = 0; iter < 1500; iter++) {
		int n = (int)rnd(1, 9);
		int k = (int)rnd(1, 3);
		vector<vector<int>> ev(n, vector<int>(3));
		for (int i = 0; i < n; i++) {
			int s = (int)rnd(1, 20);
			int e = (int)rnd(1, 20);
			if (s > e) swap(s, e);
			ev[i] = {s, e, (int)rnd(1, 100)};
		}
		int got = Code01_MaximumNumberOfEvents::maxValue(ev, k);
		int want = brute01(ev, k);
		expect(got == want, "Code01 对拍不一致 iter=" + to_string(iter) + " got=" + to_string(got) + " want=" + to_string(want));
	}
	// 边界：n*k <= 10^6
	{
		int n = 1000, k = 1000;
		vector<vector<int>> ev(n, vector<int>(3));
		for (int i = 0; i < n; i++) {
			int s = (int)rnd(1, 1000000000);
			int e = (int)rnd(1, 1000000000);
			if (s > e) swap(s, e);
			ev[i] = {s, e, (int)rnd(1, 1000000)};
		}
		int all = Code01_MaximumNumberOfEvents::maxValue(ev, k);
		int one = Code01_MaximumNumberOfEvents::maxValue(ev, 1);
		expect(all >= one, "Code01 k 越大收益不应变小");
		expect(one >= 0 && all >= 0, "Code01 收益应为非负");
	}
	// 边界：n=1，k 很大
	{
		vector<vector<int>> ev = {{1, 1000000000, 1000000}};
		expect(Code01_MaximumNumberOfEvents::maxValue(ev, 1000000) == 1000000, "Code01 n=1,k 很大");
	}
	cout << "[Code01] ok\n";
}

// ------------------------------------------------------------
// Code02 : 跑路
// ------------------------------------------------------------
// 独立实现：布尔矩阵乘方求出所有 2^p 步可达关系，再 BFS 求最少秒数
static int brute02(int n, const vector<pair<int, int>>& edges) {
	const int P = 64;
	vector<vector<vector<char>>> reach(P + 1, vector<vector<char>>(n + 1, vector<char>(n + 1, 0)));
	for (auto& e : edges) reach[0][e.first][e.second] = 1;
	for (int p = 1; p <= P; p++) {
		for (int i = 1; i <= n; i++) {
			for (int k = 1; k <= n; k++) {
				if (!reach[p - 1][i][k]) continue;
				for (int j = 1; j <= n; j++) {
					if (reach[p - 1][k][j]) reach[p][i][j] = 1;
				}
			}
		}
	}
	vector<vector<char>> adj(n + 1, vector<char>(n + 1, 0));
	for (int p = 0; p <= P; p++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (reach[p][i][j]) adj[i][j] = 1;
			}
		}
	}
	vector<int> d(n + 1, -1);
	queue<int> q;
	d[1] = 0;
	q.push(1);
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (int v = 1; v <= n; v++) {
			if (adj[u][v] && d[v] == -1) {
				d[v] = d[u] + 1;
				q.push(v);
			}
		}
	}
	return d[n];
}

static int run02(int n, const vector<pair<int, int>>& edges) {
	using S = Code02_RanAway;
	memset(S::st, 0, sizeof(S::st));
	memset(S::time_, 0, sizeof(S::time_));
	S::n = n;
	S::build();
	for (auto& e : edges) {
		S::st[e.first][e.second][0] = true;
		S::time_[e.first][e.second] = 1;
	}
	return S::compute();
}

static void test02() {
	cout << "[Code02] 跑路 对拍 ...\n";
	for (int iter = 0; iter < 1200; iter++) {
		int n = (int)rnd(2, 7);
		// 先连一条 1->2->...->n 的链，保证可达
		vector<pair<int, int>> edges;
		for (int i = 1; i < n; i++) edges.push_back({i, i + 1});
		int extra = (int)rnd(0, 3 * n);
		for (int i = 0; i < extra; i++) {
			int u = (int)rnd(1, n), v = (int)rnd(1, n);
			edges.push_back({u, v});
		}
		int got = run02(n, edges);
		int want = brute02(n, edges);
		expect(got == want, "Code02 对拍不一致 iter=" + to_string(iter) + " got=" + to_string(got) + " want=" + to_string(want));
	}
	// 最大边界：n=50, m=10^4（链保证连通 + 随机边），与独立实现交叉验证
	{
		int n = 50;
		vector<pair<int, int>> edges;
		for (int i = 1; i < n; i++) edges.push_back({i, i + 1});
		for (int i = 0; i < 9950; i++) {
			edges.push_back({(int)rnd(1, n), (int)rnd(1, n)});
		}
		int got = run02(n, edges);
		int want = brute02(n, edges);
		expect(got == want, "Code02 最大数据不一致 got=" + to_string(got) + " want=" + to_string(want));
		expect(got >= 1 && got <= n, "Code02 答案范围异常");
	}
	cout << "[Code02] ok\n";
}

// ------------------------------------------------------------
// Code03 : 统计重复个数
// ------------------------------------------------------------
static int brute03(const string& s1, int a, const string& s2, int b) {
	string x, p;
	for (int i = 0; i < a; i++) x += s1;
	for (int i = 0; i < b; i++) p += s2;
	int cnt = 0;
	size_t j = 0;
	for (char c : x) {
		if (c == p[j]) {
			j++;
			if (j == p.size()) {
				cnt++;
				j = 0;
			}
		}
	}
	return cnt;
}

static void test03() {
	cout << "[Code03] 统计重复个数 对拍 ...\n";
	for (int iter = 0; iter < 2000; iter++) {
		int n1 = (int)rnd(1, 5), n2 = (int)rnd(1, 3);
		string s1, s2;
		for (int i = 0; i < n1; i++) s1 += (char)('a' + rnd(0, 1));
		for (int i = 0; i < n2; i++) s2 += (char)('a' + rnd(0, 1));
		int a = (int)rnd(1, 4), b = (int)rnd(1, 4);
		int got = Code03_CountRepetitions::getMaxRepetitions(s1, a, s2, b);
		int want = brute03(s1, a, s2, b);
		expect(got == want, "Code03 对拍不一致 iter=" + to_string(iter) + " s1=" + s1 + " a=" + to_string(a) + " s2=" + s2 + " b=" + to_string(b) + " got=" + to_string(got) + " want=" + to_string(want));
	}
	// 边界：a、b 取 10^6，长度 100
	{
		string s1(100, 'a'), s2(100, 'a');
		int got = Code03_CountRepetitions::getMaxRepetitions(s1, 1000000, s2, 1000000);
		expect(got == 1, "Code03 全 a 应返回 1，实得 " + to_string(got));
	}
	// 边界：s2 含 s1 中没有的字符 -> 0
	{
		expect(Code03_CountRepetitions::getMaxRepetitions("abc", 1000, "d", 1) == 0, "Code03 缺字符应返回 0");
	}
	cout << "[Code03] ok\n";
}

// ------------------------------------------------------------
// Code04 / Code05 共用的 O(n^2) 暴力求 near
// ------------------------------------------------------------
static void bruteNear(int n, const vector<int>& arr, vector<int>& t1, vector<int>& d1, vector<int>& t2, vector<int>& d2) {
	t1.assign(n + 1, 0);
	d1.assign(n + 1, 0);
	t2.assign(n + 1, 0);
	d2.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		vector<tuple<long long, int, int>> v; // (距离, 数值, 下标)
		for (int j = i + 1; j <= n; j++) {
			v.push_back({llabs((long long)arr[i] - (long long)arr[j]), arr[j], j});
		}
		sort(v.begin(), v.end());
		if (v.size() >= 1) {
			d1[i] = (int)get<0>(v[0]);
			t1[i] = get<2>(v[0]);
		}
		if (v.size() >= 2) {
			d2[i] = (int)get<0>(v[1]);
			t2[i] = get<2>(v[1]);
		}
	}
}

static void test04() {
	cout << "[Code04] 寻找最近和次近 对拍 ...\n";
	using S = Code04_FindNear;
	for (int iter = 0; iter < 1500; iter++) {
		int n = (int)rnd(1, 40);
		vector<int> val(n + 1, 0);
		// 无重复值
		unordered_set<int> used;
		for (int i = 1; i <= n; i++) {
			int x;
			do {
				x = (int)rnd(-1000000000LL, 1000000000LL);
			} while (used.count(x));
			used.insert(x);
			val[i] = x;
		}
		for (int i = 1; i <= n; i++) S::arr[i] = val[i];
		S::n = n;

		vector<int> t1, d1, t2, d2;
		bruteNear(n, val, t1, d1, t2, d2);

		// 有序表实现
		S::near1();
		for (int i = 1; i <= n; i++) {
			expect(S::to1[i] == t1[i] && S::dist1[i] == d1[i], "Code04 near1 第一近错 iter=" + to_string(iter) + " i=" + to_string(i));
			expect(S::to2[i] == t2[i] && S::dist2[i] == d2[i], "Code04 near1 第二近错 iter=" + to_string(iter) + " i=" + to_string(i));
		}
		// 手搓双向链表实现
		S::near2();
		for (int i = 1; i <= n; i++) {
			expect(S::to1[i] == t1[i] && S::dist1[i] == d1[i], "Code04 near2 第一近错 iter=" + to_string(iter) + " i=" + to_string(i));
			expect(S::to2[i] == t2[i] && S::dist2[i] == d2[i], "Code04 near2 第二近错 iter=" + to_string(iter) + " i=" + to_string(i));
		}
	}
	// 边界：n = 10000
	{
		int n = 10000;
		unordered_set<int> used;
		for (int i = 1; i <= n; i++) {
			int x;
			do {
				x = (int)rnd(-1000000000LL, 1000000000LL);
			} while (used.count(x));
			used.insert(x);
			S::arr[i] = x;
		}
		S::n = n;
		S::near2();
		for (int i = 1; i <= n; i++) {
			expect((S::to1[i] == 0) == (S::dist1[i] == 0), "Code04 边界 to1/dist1 不一致");
			expect(S::to1[i] == 0 || S::to1[i] > i, "Code04 第一近必须在右侧");
		}
	}
	cout << "[Code04] ok\n";
}

// ------------------------------------------------------------
// Code05 : 开车旅行
// ------------------------------------------------------------
static void bruteTravel(int s, long long x, const vector<int>& to1, const vector<int>& d1,
					   const vector<int>& to2, const vector<int>& d2, long long& A, long long& B) {
	A = 0;
	B = 0;
	bool turnA = true;
	while (true) {
		if (turnA) {
			if (to2[s] == 0 || d2[s] > x) break;
			x -= d2[s];
			A += d2[s];
			s = to2[s];
		} else {
			if (to1[s] == 0 || d1[s] > x) break;
			x -= d1[s];
			B += d1[s];
			s = to1[s];
		}
		turnA = !turnA;
	}
}

static void test05() {
	cout << "[Code05] 开车旅行 对拍 ...\n";
	using S = Code05_RoadTrip;
	for (int iter = 0; iter < 800; iter++) {
		int n = (int)rnd(2, 12);
		vector<int> val(n + 1, 0);
		unordered_set<int> used;
		for (int i = 1; i <= n; i++) {
			int x;
			do {
				x = (int)rnd(-1000000000LL, 1000000000LL);
			} while (used.count(x));
			used.insert(x);
			val[i] = x;
		}
		for (int i = 1; i <= n; i++) S::arr[i] = val[i];
		S::n = n;
		S::near();
		S::st();

		vector<int> t1, d1, t2, d2;
		bruteNear(n, val, t1, d1, t2, d2);
		for (int i = 1; i <= n; i++) {
			expect(S::to1[i] == t1[i] && S::dist1[i] == d1[i], "Code05 near 第一近错 iter=" + to_string(iter) + " i=" + to_string(i));
			expect(S::to2[i] == t2[i] && S::dist2[i] == d2[i], "Code05 near 第二近错 iter=" + to_string(iter) + " i=" + to_string(i));
		}
		// 倍增表不变量：a 距离 + b 距离 == 总距离
		for (int i = 1; i <= n; i++) {
			for (int p = 0; p <= S::MAXP; p++) {
				expect(S::sta[i][p] + S::stb[i][p] == S::stdist[i][p], "Code05 sta+stb!=stdist iter=" + to_string(iter));
			}
		}
		// 逐步模拟 vs 倍增
		for (int q = 0; q < 20; q++) {
			int s = (int)rnd(1, n);
			long long x = rnd(0, 4000000000LL);
			long long A, B;
			bruteTravel(s, x, t1, d1, t2, d2, A, B);
			S::travel(s, x);
			expect(S::a == A && S::b == B, "Code05 travel 错 iter=" + to_string(iter) + " s=" + to_string(s) + " x=" + to_string(x) + " got=" + to_string(S::a) + "," + to_string(S::b) + " want=" + to_string(A) + "," + to_string(B));
		}
		// best 与暴力一致（比值相同则取 arr 值最大）
		{
			int x0 = (int)rnd(0, 1000000000LL);
			int got = S::best(x0);
			int ans = 0;
			double minv = DBL_MAX;
			for (int i = 1; i < n; i++) {
				S::travel(i, x0);
				double cur = S::b == 0 ? DBL_MAX : (double)S::a / (double)S::b;
				if (ans == 0 || cur < minv || (cur == minv && S::arr[i] > S::arr[ans])) {
					ans = i;
					minv = cur;
				}
			}
			expect(got == ans, "Code05 best 错 iter=" + to_string(iter));
		}
	}
	// 最大边界：n = 10^5
	{
		int n = 100000;
		unordered_set<int> used;
		for (int i = 1; i <= n; i++) {
			int x;
			do {
				x = (int)rnd(-1000000000LL, 1000000000LL);
			} while (used.count(x));
			used.insert(x);
			S::arr[i] = x;
		}
		S::n = n;
		long long t0 = (long long)clock();
		S::near();
		S::st();
		long long t1 = (long long)clock();
		for (int i = 1; i <= n; i++) {
			for (int p = 0; p <= S::MAXP; p++) {
				expect(S::sta[i][p] + S::stb[i][p] == S::stdist[i][p], "Code05 边界 sta+stb!=stdist");
			}
			expect(S::to1[i] == 0 || S::to1[i] > i, "Code05 边界 to1 必须在右侧");
			expect(S::to2[i] == 0 || S::to2[i] > i, "Code05 边界 to2 必须在右侧");
		}
		// 距离随 x 单调不减
		for (int q = 0; q < 30; q++) {
			int s = (int)rnd(1, n);
			long long sum1, sum2;
			S::travel(s, 0);
			sum1 = S::a + S::b;
			S::travel(s, 1000000000LL);
			sum2 = S::a + S::b;
			expect(sum2 >= sum1, "Code05 距离随 x 单调不减");
			expect(sum2 <= 1000000000LL, "Code05 总距离不应超过 x");
		}
		cout << "[Code05] n=1e5 建表耗时 " << (t1 - t0) << " ms\n";
	}
	cout << "[Code05] ok\n";
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	test01();
	test02();
	test03();
	test04();
	test05();
	cout << "all pass\n";
	return 0;
}