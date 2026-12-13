// ============================================================================
// class173 测试与对拍
//
// 本文件不 include 任何题目源码（每个题目源码都带自己的 main），
// 而是以「黑盒」方式调用 out\ 目录下 16 个编译好的可执行文件：
//   1）随机小数据：用暴力解算标准答案，喂给 ...1.exe 和 ...2.exe，逐 token 比对
//   2）边界数据：n=1、l=r、k 越界、b>n 等
//   3）大数据：两版互相对拍（结果必须完全一致），同时观察耗时与是否崩溃
//
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -o out\tests.exe tests.cpp
// 运行：在 class173 目录下执行 out\tests.exe
// ============================================================================

#include <bits/stdc++.h>

typedef long long ll;

static std::mt19937 rng(20261212u);

static int rnd(int l, int r) {
	return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int passed = 0;
static int failed = 0;

// ---------------------------------------------------------------- 进程交互
// 临时文件名带进程唯一后缀：以前多个 tests.exe 僵尸进程共用 tmp_in/tmp_out 会互相踩踏
static std::string tmpTag() {
	static std::string tag = []() {
		char buf[64];
		std::snprintf(buf, sizeof(buf), "%d_%d", (int) std::time(nullptr) % 100000, (int) std::rand());
		return std::string(buf);
	}();
	return tag;
}

static std::string runExe(const std::string& exe, const std::string& input) {
	std::string fin = "tmp_in_" + tmpTag() + ".txt";
	std::string fout = "tmp_out_" + tmpTag() + ".txt";
	{
		std::FILE* f = std::fopen(fin.c_str(), "wb");
		std::fwrite(input.data(), 1, input.size(), f);
		std::fclose(f);
	}
	std::string cmd = exe + " < " + fin + " > " + fout;
	int rc = std::system(cmd.c_str());
	if (rc != 0) {
		return std::string("<<<EXIT ") + std::to_string(rc) + ">>>";
	}
	std::FILE* f = std::fopen(fout.c_str(), "rb");
	if (!f) {
		return "<<<NOOUT>>>";
	}
	std::string s;
	char buf[1 << 16];
	std::size_t n;
	while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
		s.append(buf, n);
	}
	std::fclose(f);
	return s;
}

// 把输出切成 token（忽略空白差异），顺便把 <<<...>>> 视为一个 token
static std::vector<std::string> tokens(const std::string& s) {
	std::vector<std::string> v;
	std::size_t i = 0;
	while (i < s.size()) {
		while (i < s.size() && std::isspace((unsigned char) s[i])) {
			i++;
		}
		if (i >= s.size()) {
			break;
		}
		std::size_t j = i;
		while (j < s.size() && !std::isspace((unsigned char) s[j])) {
			j++;
		}
		v.push_back(s.substr(i, j - i));
		i = j;
	}
	return v;
}

static void report(const std::string& name, bool ok, const std::string& detail = "") {
	if (ok) {
		passed++;
		std::printf("  [PASS] %s\n", name.c_str());
	} else {
		failed++;
		std::printf("  [FAIL] %s %s\n", name.c_str(), detail.c_str());
	}
}

// 两版都要和标准答案完全一致
static void checkBoth(const std::string& name, const std::string& exe1, const std::string& exe2,
		const std::string& input, const std::string& expect) {
	std::string o1 = runExe(exe1, input);
	std::string o2 = runExe(exe2, input);
	std::vector<std::string> e = tokens(expect);
	std::vector<std::string> a1 = tokens(o1);
	std::vector<std::string> a2 = tokens(o2);
	bool ok = (a1 == e) && (a2 == e);
	std::string detail;
	if (!ok) {
		detail = "expect=" + expect.substr(0, 120) + " got1=" + o1.substr(0, 120) + " got2=" + o2.substr(0, 120);
		std::replace(detail.begin(), detail.end(), '\n', ' ');
	}
	report(name, ok, detail);
}

// 两版输出一致即可（大数据对拍）
static void checkSame(const std::string& name, const std::string& exe1, const std::string& exe2,
		const std::string& input) {
	std::string o1 = runExe(exe1, input);
	std::string o2 = runExe(exe2, input);
	bool ok = (o1 == o2) && !o1.empty() && o1.find("<<<") == std::string::npos;
	report(name, ok, ok ? "" : ("len1=" + std::to_string(o1.size()) + " len2=" + std::to_string(o2.size())));
}

// =========================================================== 1. P5356 由乃打扑克
// 输入：n m / arr[1..n] / m 行 op l r x（op=1 询问区间第 x 小，op=2 区间加 x）
static std::string pokerBrute(const std::vector<int>& a0, const std::vector<std::array<int, 4>>& ops) {
	std::vector<ll> a(a0.size() + 1);
	for (std::size_t i = 1; i < a0.size(); i++) {
		a[i] = a0[i];
	}
	std::string out;
	for (auto& op : ops) {
		int o = op[0], l = op[1], r = op[2], x = op[3];
		if (o == 2) {
			for (int i = l; i <= r; i++) {
				a[i] += x;
			}
		} else {
			if (x < 1 || x > r - l + 1) {
				out += "-1\n";
				continue;
			}
			std::vector<ll> t(a.begin() + l, a.begin() + r + 1);
			std::nth_element(t.begin(), t.begin() + (x - 1), t.end());
			out += std::to_string(t[x - 1]) + "\n";
		}
	}
	return out;
}

static void testPoker() {
	const std::string e1 = "out\\Code01_Poker1.exe";
	const std::string e2 = "out\\Code01_Poker2.exe";
	std::printf("[P5356 由乃打扑克]\n");
	// 边界：n = 1
	{
		std::vector<int> a = {0, 7};
		std::vector<std::array<int, 4>> ops = {{1, 1, 1, 1}, {1, 1, 1, 5}, {2, 1, 1, -3}, {1, 1, 1, 1}};
		std::string in = "1 4\n7\n1 1 1 1\n1 1 1 5\n2 1 1 -3\n1 1 1 1\n";
		checkBoth("n=1 边界", e1, e2, in, pokerBrute(a, ops));
	}
	// 随机
	for (int tc = 0; tc < 40; tc++) {
		int n = rnd(1, 60), m = rnd(1, 60);
		std::vector<int> a(n + 1);
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(-1000, 1000);
			in += std::to_string(a[i]) + (i == n ? "\n" : " ");
		}
		std::vector<std::array<int, 4>> ops;
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n), r = rnd(1, n);
			if (l > r) {
				std::swap(l, r);
			}
			int op = rnd(1, 2);
			int x = (op == 1) ? rnd(1, r - l + 3) : rnd(-50, 50);
			ops.push_back({op, l, r, x});
			in += std::to_string(op) + " " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(x) + "\n";
		}
		checkBoth("随机# " + std::to_string(tc), e1, e2, in, pokerBrute(a, ops));
	}
	// 大数据对拍
	{
		int n = 100000, m = 20000;
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 1; i <= n; i++) {
			in += std::to_string(rnd(-100000, 100000)) + (i == n ? "\n" : " ");
		}
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n), r = rnd(l, n);
			if (i % 2 == 0) {
				in += "1 " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(rnd(1, r - l + 1)) + "\n";
			} else {
				in += "2 " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(rnd(-100, 100)) + "\n";
			}
		}
		checkSame("大数据 n=1e5 m=2e4 两版一致", e1, e2, in);
	}
}

// =========================================================== 2. P3863 序列
// 输入：n m / arr[1..n] / m 行 op x y z 或 op x y（op=1 区间加，op=2 询问）
// 第 idx 条操作之前，S_0..S_idx 一共 idx+1 个时刻都已经存在，
// 统计其中 arr[x] >= v 的时刻个数（等价于题面的「过去多少秒满足」）
static std::string seqBrute(const std::vector<int>& a0, const std::vector<std::vector<int>>& ops) {
	std::vector<ll> a(a0.size() + 1);
	for (std::size_t i = 1; i < a0.size(); i++) {
		a[i] = a0[i];
	}
	std::vector<std::vector<ll>> hist;
	hist.push_back(a);
	std::string out;
	for (auto& op : ops) {
		if (op[0] == 1) {
			for (int i = op[1]; i <= op[2]; i++) {
				a[i] += op[3];
			}
			hist.push_back(a);
		} else {
			int x = op[1];
			ll v = op[2];
			int c = 0;
			for (auto& snap : hist) {
				if (snap[x] >= v) {
					c++;
				}
			}
			out += std::to_string(c) + "\n";
			// 查询这一秒也算过去的一秒：数组不变，但时间轴要往前走一格
			hist.push_back(a);
		}
	}
	return out;
}

static void testSequence() {
	const std::string e1 = "out\\Code02_Sequence1.exe";
	const std::string e2 = "out\\Code02_Sequence2.exe";
	std::printf("[P3863 序列]\n");
	{
		std::vector<int> a = {0, 5};
		std::vector<std::vector<int>> ops = {{2, 1, 6}, {1, 1, 1, 10}, {2, 1, 20}};
		std::string in = "1 3\n5\n2 1 6\n1 1 1 10\n2 1 20\n";
		checkBoth("n=1 边界", e1, e2, in, seqBrute(a, ops));
	}
	for (int tc = 0; tc < 40; tc++) {
		int n = rnd(1, 50), m = rnd(1, 50);
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(-100, 100);
			in += std::to_string(a[i]) + (i == n ? "\n" : " ");
		}
		std::vector<std::vector<int>> ops;
		for (int i = 0; i < m; i++) {
			if (rnd(1, 2) == 1) {
				int l = rnd(1, n), r = rnd(l, n), v = rnd(-100, 100);
				ops.push_back({1, l, r, v});
				in += "1 " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(v) + "\n";
			} else {
				int x = rnd(1, n), v = rnd(-300, 300);
				ops.push_back({2, x, v});
				in += "2 " + std::to_string(x) + " " + std::to_string(v) + "\n";
			}
		}
		checkBoth("随机# " + std::to_string(tc), e1, e2, in, seqBrute(a, ops));
	}
	{
		int n = 100000, m = 20000;
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 1; i <= n; i++) {
			in += std::to_string(rnd(-1000, 1000)) + (i == n ? "\n" : " ");
		}
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n), r = rnd(l, n);
			if (i % 2 == 0) {
				in += "1 " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(rnd(-10, 10)) + "\n";
			} else {
				in += "2 " + std::to_string(rnd(1, n)) + " " + std::to_string(rnd(-2000, 2000)) + "\n";
			}
		}
		checkSame("大数据 n=1e5 m=2e4 两版一致", e1, e2, in);
	}
}

// =========================================================== 3. CF10590 磁力块
// 输入：x0 y0 p0 range0 / n / n 行 x y m p range，输出能吸到的块数
struct Stone {
	ll x, y, m, p, r;
};

static int magnetBrute(ll x0, ll y0, ll p0, ll r0, std::vector<Stone> s) {
	int n = (int) s.size();
	std::vector<ll> d(n);
	for (int i = 0; i < n; i++) {
		d[i] = (s[i].x - x0) * (s[i].x - x0) + (s[i].y - y0) * (s[i].y - y0);
	}
	std::vector<char> used(n, 0);
	std::vector<int> q;
	for (int i = 0; i < n; i++) {
		if (s[i].m <= p0 && d[i] <= r0 * r0) {
			used[i] = 1;
			q.push_back(i);
		}
	}
	for (std::size_t h = 0; h < q.size(); h++) {
		int cur = q[h];
		for (int i = 0; i < n; i++) {
			if (!used[i] && s[i].m <= s[cur].p && d[i] <= s[cur].r * s[cur].r) {
				used[i] = 1;
				q.push_back(i);
			}
		}
	}
	return (int) q.size();
}

static void testMagnet() {
	const std::string e1 = "out\\Code03_Magnet1.exe";
	const std::string e2 = "out\\Code03_Magnet2.exe";
	std::printf("[CF10590 磁力块]\n");
	{
		std::string in = "0 0 0 0\n0\n";
		checkBoth("n=0 边界", e1, e2, in, "0\n");
	}
	for (int tc = 0; tc < 40; tc++) {
		int n = rnd(1, 40);
		ll x0 = rnd(-30, 30), y0 = rnd(-30, 30), p0 = rnd(0, 30), r0 = rnd(0, 30);
		std::string in = std::to_string(x0) + " " + std::to_string(y0) + " " + std::to_string(p0) + " "
				+ std::to_string(r0) + "\n" + std::to_string(n) + "\n";
		std::vector<Stone> s(n);
		for (int i = 0; i < n; i++) {
			s[i].x = rnd(-30, 30);
			s[i].y = rnd(-30, 30);
			s[i].m = rnd(0, 40);
			s[i].p = rnd(0, 40);
			s[i].r = rnd(0, 40);
			in += std::to_string(s[i].x) + " " + std::to_string(s[i].y) + " " + std::to_string(s[i].m) + " "
					+ std::to_string(s[i].p) + " " + std::to_string(s[i].r) + "\n";
		}
		checkBoth("随机# " + std::to_string(tc), e1, e2, in, std::to_string(magnetBrute(x0, y0, p0, r0, s)) + "\n");
	}
	{
		int n = 100000;
		std::string in = "0 0 0 2000000000\n" + std::to_string(n) + "\n";
		for (int i = 0; i < n; i++) {
			in += std::to_string(rnd(-1000, 1000)) + " " + std::to_string(rnd(-1000, 1000)) + " "
					+ std::to_string(rnd(0, 1000000000)) + " " + std::to_string(rnd(0, 1000000000)) + " "
					+ std::to_string(rnd(0, 1000000000)) + "\n";
		}
		checkSame("大数据 n=1e5 两版一致", e1, e2, in);
	}
}

// =========================================================== 4. P5046 区间逆序对
// 输入：n m / perm[1..n] / m 行 l r（强制在线，l^lastAns, r^lastAns）
static std::string invBrute(const std::vector<int>& a0, const std::vector<std::pair<int, int>>& qs) {
	std::string out;
	ll last = 0;
	for (auto& q : qs) {
		int l = (int) (last ^ q.first);
		int r = (int) (last ^ q.second);
		ll c = 0;
		for (int i = l; i <= r; i++) {
			for (int j = i + 1; j <= r; j++) {
				if (a0[i] > a0[j]) {
					c++;
				}
			}
		}
		last = c;
		out += std::to_string(c) + "\n";
	}
	return out;
}

static void testInversion() {
	const std::string e1 = "out\\Code04_Inversion1.exe";
	const std::string e2 = "out\\Code04_Inversion2.exe";
	std::printf("[P5046 区间逆序对]\n");
	{
		std::string in = "1 2\n1\n1 1\n1 1\n";
		std::vector<int> a = {0, 1};
		checkBoth("n=1 边界", e1, e2, in, invBrute(a, {{1, 1}, {1, 1}}));
	}
	for (int tc = 0; tc < 40; tc++) {
		int n = rnd(1, 70), m = rnd(1, 40);
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = i;
		}
		std::shuffle(a.begin() + 1, a.end(), rng);
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 1; i <= n; i++) {
			in += std::to_string(a[i]) + (i == n ? "\n" : " ");
		}
		// 输入里的 l r 是「解码后」再异或 lastAns，所以这里要按暴力模拟生成
		std::vector<std::pair<int, int>> qs;
		std::vector<std::string> lines(m);
		ll last = 0;
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n), r = rnd(l, n);
			// qs 里存「写进输入的那一对编码值」，暴力解内部再解码，避免二次异或
			qs.push_back({(int) (last ^ l), (int) (last ^ r)});
			ll c = 0;
			for (int x = l; x <= r; x++) {
				for (int y = x + 1; y <= r; y++) {
					if (a[x] > a[y]) {
						c++;
					}
				}
			}
			lines[i] = std::to_string((int) (last ^ l)) + " " + std::to_string((int) (last ^ r)) + "\n";
			last = c;
		}
		for (auto& s : lines) {
			in += s;
		}
		checkBoth("随机# " + std::to_string(tc), e1, e2, in, invBrute(a, qs));
	}
	{
		// 中等规模但带 lastAns 编码，必须和暴力对拍（原版这里直接给未编码的 (l, r)，
		// 第二行起解码出越界下标，两版读越界内存结果不同，是测试自己的错）
		int n = 800, m = 200;
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = i;
		}
		std::shuffle(a.begin() + 1, a.end(), rng);
		std::vector<std::pair<int, int>> qs;
		ll last = 0;
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n), r = rnd(l, n);
			ll c = 0;
			for (int x = l; x <= r; x++) {
				for (int y = x + 1; y <= r; y++) {
					if (a[x] > a[y]) {
						c++;
					}
				}
			}
			qs.push_back({(int) (last ^ l), (int) (last ^ r)});
			last = c;
		}
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 1; i <= n; i++) {
			in += std::to_string(a[i]) + (i == n ? "\n" : " ");
		}
		for (auto& q : qs) {
			in += std::to_string(q.first) + " " + std::to_string(q.second) + "\n";
		}
		checkBoth("中等规模 n=800 m=200（带 lastAns 编码）", e1, e2, in, invBrute(a, qs));
	}
	{
		// 1e5 规模只看两版一致：m=1 时 lastAns=0，输入里的 (l, r) 就是真值，不会越界
		int n = 100000, m = 1;
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = i;
		}
		std::shuffle(a.begin() + 1, a.end(), rng);
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 1; i <= n; i++) {
			in += std::to_string(a[i]) + (i == n ? "\n" : " ");
		}
		in += "1 " + std::to_string(n) + "\n";
		checkSame("大数据 n=1e5 m=1 两版一致", e1, e2, in);
	}
}

// =========================================================== 5. P3603 雪辉（两版）
// 输入：n m f / val[1..n] / n-1 行边 / m 个查询（k 然后 k 行 u v）
static std::string treeBrute(int n, int f, const std::vector<int>& val, const std::vector<std::pair<int, int>>& edges,
		const std::vector<std::vector<std::pair<int, int>>>& queries) {
	std::vector<std::vector<int>> g(n + 1);
	for (auto& e : edges) {
		g[e.first].push_back(e.second);
		g[e.second].push_back(e.first);
	}
	std::vector<int> par(n + 1, 0), dep(n + 1, 0);
	std::vector<int> st = {1};
	par[1] = 0;
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		for (int v : g[u]) {
			if (v != par[u]) {
				par[v] = u;
				dep[v] = dep[u] + 1;
				st.push_back(v);
			}
		}
	}
	std::string out;
	int lastAns = 0;
	for (auto& qs : queries) {
		std::vector<char> seen(n + 1, 0);
		std::vector<char> has(30005, 0);
		int distinct = 0;
		for (auto& p : qs) {
			int x = p.first, y = p.second;
			if (f > 0) {
				x ^= lastAns;
				y ^= lastAns;
			}
			std::vector<int> path;
			int a = x, b = y;
			while (dep[a] > dep[b]) {
				path.push_back(a);
				a = par[a];
			}
			while (dep[b] > dep[a]) {
				path.push_back(b);
				b = par[b];
			}
			while (a != b) {
				path.push_back(a);
				a = par[a];
				path.push_back(b);
				b = par[b];
			}
			path.push_back(a);
			for (int u : path) {
				if (!seen[u]) {
					seen[u] = 1;
					if (!has[val[u]]) {
						has[val[u]] = 1;
						distinct++;
					}
				}
			}
		}
		int mex = 0;
		while (mex < 30004 && has[mex]) {
			mex++;
		}
		out += std::to_string(distinct) + " " + std::to_string(mex) + "\n";
		lastAns = distinct + mex;
	}
	return out;
}

static void testSnow(int which) {
	std::string tag = (which == 1) ? "重链剖分版" : "随机撒点版";
	std::string e1 = (which == 1) ? "out\\Code05_HLD1.exe" : "out\\Code06_Random1.exe";
	std::string e2 = (which == 1) ? "out\\Code05_HLD2.exe" : "out\\Code06_Random2.exe";
	std::printf("[P3603 雪辉 %s]\n", tag.c_str());
	for (int tc = 0; tc < 25; tc++) {
		int n = rnd(20, 60), m = rnd(1, 15);
		int f = rnd(0, 1);
		std::vector<int> val(n + 1);
		std::string in = std::to_string(n) + " " + std::to_string(m) + " " + std::to_string(f) + "\n";
		for (int i = 1; i <= n; i++) {
			val[i] = rnd(0, 12); // 小值域，mex 才有区分度
			in += std::to_string(val[i]) + (i == n ? "\n" : " ");
		}
		std::vector<std::pair<int, int>> edges;
		for (int i = 2; i <= n; i++) {
			int p = rnd(1, i - 1);
			edges.push_back({p, i});
			in += std::to_string(p) + " " + std::to_string(i) + "\n";
		}
		// 逐题生成：先按已解码的 (x,y) 求出本题答案，才能算出下一题要写进输入的编码值
		std::vector<std::vector<std::pair<int, int>>> queries;
		int last = 0;
		// 走路径要父指针，先建好树
		std::vector<std::vector<int>> g(n + 1);
		for (auto& e : edges) {
			g[e.first].push_back(e.second);
			g[e.second].push_back(e.first);
		}
		std::vector<int> par(n + 1, 0), dep(n + 1, 0);
		{
			std::vector<int> st = {1};
			while (!st.empty()) {
				int u = st.back();
				st.pop_back();
				for (int v : g[u]) {
					if (v != par[u]) {
						par[v] = u;
						dep[v] = dep[u] + 1;
						st.push_back(v);
					}
				}
			}
		}
		for (int i = 0; i < m; i++) {
			int k = rnd(1, 4);
			in += std::to_string(k) + "\n";
			std::vector<std::pair<int, int>> qs;
			std::vector<char> seen(n + 1, 0), has(30005, 0);
			int distinct = 0;
			for (int j = 0; j < k; j++) {
				int x = rnd(1, n), y = rnd(1, n);
				// qs 里存「写进输入的那一对编码值」，treeBrute 内部再按 f 解码
				if (f > 0) {
					qs.push_back({x ^ last, y ^ last});
					in += std::to_string(x ^ last) + " " + std::to_string(y ^ last) + "\n";
				} else {
					qs.push_back({x, y});
					in += std::to_string(x) + " " + std::to_string(y) + "\n";
				}
				int a = x, b = y;
				while (dep[a] > dep[b]) {
					a = par[a];
				}
				while (dep[b] > dep[a]) {
					b = par[b];
				}
				while (a != b) {
					a = par[a];
					b = par[b];
				}
				int lca = a;
				for (int u = x;; u = par[u]) {
					if (!seen[u]) {
						seen[u] = 1;
						if (!has[val[u]]) {
							has[val[u]] = 1;
							distinct++;
						}
					}
					if (u == lca) {
						break;
					}
				}
				for (int u = y;; u = par[u]) {
					if (!seen[u]) {
						seen[u] = 1;
						if (!has[val[u]]) {
							has[val[u]] = 1;
							distinct++;
						}
					}
					if (u == lca) {
						break;
					}
				}
			}
			int mex = 0;
			while (mex < 30004 && has[mex]) {
				mex++;
			}
			last = distinct + mex;
			queries.push_back(qs);
		}
		checkBoth("随机# " + std::to_string(tc), e1, e2, in, treeBrute(n, f, val, edges, queries));
	}
	{
		int n = 30000, m = 300;
		std::vector<int> val(n + 1);
		std::string in = std::to_string(n) + " " + std::to_string(m) + " 0\n";
		for (int i = 1; i <= n; i++) {
			val[i] = rnd(0, 30000);
			in += std::to_string(val[i]) + (i == n ? "\n" : " ");
		}
		for (int i = 2; i <= n; i++) {
			in += std::to_string(rnd(1, i - 1)) + " " + std::to_string(i) + "\n";
		}
		for (int i = 0; i < m; i++) {
			int k = rnd(1, 5);
			in += std::to_string(k) + "\n";
			for (int j = 0; j < k; j++) {
				in += std::to_string(rnd(1, n)) + " " + std::to_string(rnd(1, n)) + "\n";
			}
		}
		checkSame("大数据 n=3e4 m=300 两版一致", e1, e2, in);
	}
}

// =========================================================== 6. P2325 王室联邦
// 输入：n b / n-1 行边；输出：省数 / belong[1..n] / 省会列表
// 答案不唯一，只能做合法性校验
static bool royalCheck(const std::string& out, int n, int b, const std::vector<std::pair<int, int>>& edges,
		std::string& why) {
	std::vector<std::string> t = tokens(out);
	if (t.size() < 2) {
		why = "输出太短";
		return false;
	}
	int cntb = std::atoi(t[0].c_str());
	if (cntb <= 0) {
		why = "省数 <= 0";
		return false;
	}
	if (t.size() < (std::size_t) (1 + n + cntb)) {
		why = "token 数不足";
		return false;
	}
	std::vector<int> belong(n + 1), capital(cntb + 1);
	for (int i = 1; i <= n; i++) {
		belong[i] = std::atoi(t[i].c_str());
		if (belong[i] < 1 || belong[i] > cntb) {
			why = "belong 越界 " + std::to_string(belong[i]);
			return false;
		}
	}
	for (int i = 1; i <= cntb; i++) {
		capital[i] = std::atoi(t[n + i].c_str());
		if (capital[i] < 1 || capital[i] > n) {
			why = "省会越界";
			return false;
		}
		// 注意：题面允许「省会在省外」，所以这里不能要求 belong[capital[i]] == i
	}
	std::vector<int> sz(cntb + 1, 0);
	for (int i = 1; i <= n; i++) {
		sz[belong[i]]++;
	}
	for (int i = 1; i <= cntb; i++) {
		if (sz[i] < b || sz[i] > 3 * b) {
			why = "省 " + std::to_string(i) + " 大小 " + std::to_string(sz[i]) + " 不在 [" + std::to_string(b) + ",3b]";
			return false;
		}
	}
	// 题面要求：省内任意点 v 到省会 cap 的路径上，除 cap 本身外都还在本省（cap 允许在省外，
	// 也允许是省内点的后代，所以必须按 LCA 两侧分别走，不能只沿父亲链往上找 cap）
	std::vector<std::vector<int>> g(n + 1);
	for (auto& e : edges) {
		g[e.first].push_back(e.second);
		g[e.second].push_back(e.first);
	}
	std::vector<int> par(n + 1, 0), dep(n + 1, 0);
	{
		std::vector<int> st = {1};
		par[1] = 0;
		while (!st.empty()) {
			int u = st.back();
			st.pop_back();
			for (int v : g[u]) {
				if (v != par[u]) {
					par[v] = u;
					dep[v] = dep[u] + 1;
					st.push_back(v);
				}
			}
		}
	}
	for (int c = 1; c <= cntb; c++) {
		int cap = capital[c];
		for (int v = 1; v <= n; v++) {
			if (belong[v] != c) {
				continue;
			}
			int a = v, bb = cap;
			while (dep[a] > dep[bb]) {
				a = par[a];
			}
			while (dep[bb] > dep[a]) {
				bb = par[bb];
			}
			while (a != bb) {
				a = par[a];
				bb = par[bb];
			}
			int lca = a;
			if (lca != cap && belong[lca] != c) {
				why = "第 " + std::to_string(c) + " 省的点 " + std::to_string(v) + " 到省会路径上有点 " + std::to_string(lca)
						+ " 不在本省";
				return false;
			}
			for (int u = v; u != lca; u = par[u]) {
				if (belong[u] != c) {
					why = "第 " + std::to_string(c) + " 省的点 " + std::to_string(v) + " 到省会路径上有省外点 "
							+ std::to_string(u);
					return false;
				}
			}
			for (int u = cap; u != lca; u = par[u]) {
				if (belong[u] != c) {
					why = "第 " + std::to_string(c) + " 省的省会 " + std::to_string(cap) + " 到点 " + std::to_string(v)
							+ " 的路径上有省外点 " + std::to_string(u);
					return false;
				}
			}
		}
	}
	return true;
}

static void testRoyal() {
	const std::string e1 = "out\\Code07_Royal1.exe";
	const std::string e2 = "out\\Code07_Royal2.exe";
	std::printf("[P2325 王室联邦]\n");
	int ok = 0, tot = 0;
	for (int tc = 0; tc < 30; tc++) {
		int n = rnd(5, 40);
		int b = rnd(2, std::max(2, n / 2));
		std::string in = std::to_string(n) + " " + std::to_string(b) + "\n";
		std::vector<std::pair<int, int>> edges;
		for (int i = 2; i <= n; i++) {
			int p = rnd(1, i - 1);
			edges.push_back({p, i});
			in += std::to_string(p) + " " + std::to_string(i) + "\n";
		}
		for (const std::string& exe : {e1, e2}) {
			tot++;
			std::string why;
			std::string o = runExe(exe, in);
			if (royalCheck(o, n, b, edges, why)) {
				ok++;
			} else {
				std::printf("  [FAIL] 校验不通过 n=%d b=%d %s 输出=%s\n", n, b, why.c_str(), o.substr(0, 100).c_str());
			}
		}
	}
	if (ok == tot) {
		passed++;
		std::printf("  [PASS] 30 组随机树 × 2 版 = %d 个输出全部通过合法性校验（省大小 b..3b、省会合法、连通）\n", tot);
	} else {
		failed++;
		std::printf("  [FAIL] 合法性校验 %d/%d\n", ok, tot);
	}
}

// =========================================================== 7. CF1491H 区间父变小
// 输入：n m / fa[2..n] / m 行：(1 x y z 区间减) 或 (2 x y 求 lca)
static std::string fatherBrute(int n, std::vector<int> fa, const std::vector<std::vector<int>>& ops) {
	std::string out;
	for (auto& op : ops) {
		if (op[0] == 2) {
			int x = op[1], y = op[2];
			std::vector<char> isAnc(n + 1, 0);
			int a = x;
			while (true) {
				isAnc[a] = 1;
				if (a == 1) {
					break;
				}
				a = fa[a];
			}
			int b = y;
			while (!isAnc[b]) {
				b = fa[b];
			}
			out += std::to_string(b) + "\n";
		} else {
			int l = op[1], r = op[2], v = op[3];
			for (int i = l; i <= r; i++) {
				fa[i] = std::max(1, fa[i] - v);
			}
		}
	}
	return out;
}

static void testFather() {
	const std::string e1 = "out\\Code08_FatherMinus1.exe";
	const std::string e2 = "out\\Code08_FatherMinus2.exe";
	std::printf("[CF1491H 区间父变小]\n");
	for (int tc = 0; tc < 35; tc++) {
		int n = rnd(2, 60), m = rnd(1, 40);
		std::vector<int> fa(n + 1, 1);
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 2; i <= n; i++) {
			fa[i] = rnd(1, i - 1);
			in += std::to_string(fa[i]) + (i == n ? "\n" : " ");
		}
		std::vector<std::vector<int>> ops;
		for (int i = 0; i < m; i++) {
			if (rnd(1, 2) == 1) {
				int l = rnd(1, n), r = rnd(l, n), v = rnd(1, n);
				ops.push_back({1, l, r, v});
				in += "1 " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(v) + "\n";
			} else {
				int x = rnd(1, n), y = rnd(1, n);
				ops.push_back({2, x, y});
				in += "2 " + std::to_string(x) + " " + std::to_string(y) + "\n";
			}
		}
		checkBoth("随机# " + std::to_string(tc), e1, e2, in, fatherBrute(n, fa, ops));
	}
	{
		int n = 100000, m = 20000;
		std::string in = std::to_string(n) + " " + std::to_string(m) + "\n";
		for (int i = 2; i <= n; i++) {
			in += std::to_string(rnd(1, i - 1)) + (i == n ? "\n" : " ");
		}
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n), r = rnd(l, n);
			if (i % 2 == 0) {
				in += "1 " + std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(rnd(1, 100)) + "\n";
			} else {
				in += "2 " + std::to_string(rnd(1, n)) + " " + std::to_string(rnd(1, n)) + "\n";
			}
		}
		checkSame("大数据 n=1e5 m=2e4 两版一致", e1, e2, in);
	}
}

int main() {
	std::printf("======== class173 测试开始 ========\n");
	testPoker();
	testSequence();
	testMagnet();
	testInversion();
	testSnow(1);
	testSnow(2);
	testRoyal();
	testFather();
	std::printf("======== 结束：PASS %d，FAIL %d ========\n", passed, failed);
	return failed == 0 ? 0 : 1;
}