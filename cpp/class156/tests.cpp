// ============================================================
// class156【挺难】带权并查集的原理和扩展题目 · 全题测试
//
// 本集 9 个 java 文件都只有 ACM 模式的 main（LeetCode 那份没有 main），
// 原仓库没有给本集单独的对拍器，所以这里把每个 main 的读入输出流程都当成
// 「被测程序」原样跑（#define NO_MAIN 后 include 实现文件，再用 rdbuf 重定向
// cin/cout 调 solve()），逐个和独立写的暴力对拍：
//
//   Code01 推导部分和       暴力 = 约束图上每次 BFS 求 pot[l]-pot[r]
//   Code02 狡猾的商人       暴力 = 全部约束做一次带权 BFS，看是否自洽
//   Code03 错误答案数量     暴力 = 逐条 BFS，判断"能不能推出且推出来不一样"
//   Code04 银河英雄传说     暴力 = 显式维护每一列的飞船序列与位置
//   Code05 除法求值         暴力 = 比例图 BFS
//   Code06 食物链           暴力 = n*n 关系矩阵 (0 同类 / 1 吃 / 2 被吃) 传递闭包
//   Code07 关押罪犯         暴力 = 枚举 2^n 种关押方案；大规模用"二分 + 二分图判定"参考解
//   Code08 团伙             暴力 = F 边并起来，再把"同一个点的所有敌人"并成类，数根
//   Code09 异或关系         暴力 = 逐位 GF(2) 线性基，判断每位能否唯一确定
//
// 编译（PowerShell 里 -Wl,--stack 必须整体加引号）：
//   g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
// 运行：tests.exe  ->  全过打印 all pass（exit 0），任何不一致打印 FAIL: ... 并 exit 1
// ============================================================
#define NO_MAIN

#include "Code01_DerivePartialSums.cpp"
#include "Code02_CunningMerchant.cpp"
#include "Code03_WrongAnswers.cpp"
#include "Code04_LegendOfHeroes.cpp"
#include "Code05_EvaluateDivision.cpp"
#include "Code06_JudgeFoodChain.cpp"
#include "Code07_DetainCriminals.cpp"
#include "Code08_Gangster.cpp"
#include "Code09_ExclusiveOR.cpp"

#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <sstream>
#include <algorithm>
#include <random>
#include <queue>
#include <functional>
#include <climits>
#include <cstdlib>
#include <cstdint>

// ------------------------------------------------------------
// 通用工具
// ------------------------------------------------------------
static std::mt19937 rng(20261211u);
static long long g_checks = 0;

static int rnd(int lo, int hi) {
	return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

static void check(bool cond, const std::string& msg) {
	g_checks++;
	if (!cond) {
		std::cout << "FAIL: " << msg << std::endl;
		std::exit(1);
	}
}

// 重定向 cin / cout 跑一次 solve()，返回它打印的全部内容
template <class Solver>
static std::string runSolve(Solver& solver, const std::string& input) {
	std::istringstream in(input);
	std::ostringstream out;
	std::streambuf* oldIn = std::cin.rdbuf(in.rdbuf());
	std::streambuf* oldOut = std::cout.rdbuf(out.rdbuf());
	std::cin.clear();
	solver.solve();
	std::cout.rdbuf(oldOut);
	std::cin.rdbuf(oldIn);
	std::cin.clear();
	return out.str();
}

static void checkText(const std::string& got, const std::string& want, const std::string& msg) {
	g_checks++;
	if (got != want) {
		std::cout << "FAIL: " << msg << "\n--- got ---\n" << got << "--- want ---\n" << want << std::endl;
		std::exit(1);
	}
}

// 带权约束图：pot[u] - pot[v] = w 的连边，查询 pot[l] - pot[r]
// 用法与 Code01/02/03 的 dist 完全一致（dist 就是"负前缀和"那套权值）
struct WeightedGraph {
	int nodes;
	std::vector<std::vector<std::pair<int, long long>>> g;

	void init(int n) {
		nodes = n;
		g.assign(n + 1, std::vector<std::pair<int, long long>>());
	}

	// pot[u] - pot[v] = w
	void addConstraint(int u, int v, long long w) {
		g[u].push_back(std::make_pair(v, -w)); // pot[v] = pot[u] - w
		g[v].push_back(std::make_pair(u, w));  // pot[u] = pot[v] + w
	}

	// 从 start 出发做一次 BFS，p[] 是相对势
	void bfs(int start, std::vector<char>& vis, std::vector<long long>& p) const {
		vis.assign(nodes + 1, 0);
		p.assign(nodes + 1, 0);
		std::queue<int> q;
		q.push(start);
		vis[start] = 1;
		while (!q.empty()) {
			int x = q.front();
			q.pop();
			for (size_t i = 0; i < g[x].size(); i++) {
				int y = g[x][i].first;
				long long d = g[x][i].second;
				if (!vis[y]) {
					vis[y] = 1;
					p[y] = p[x] + d;
					q.push(y);
				}
			}
		}
	}

	// 能否推出 pot[l] - pot[r]；能则 out 赋值并返回 true
	bool diffOf(int l, int r, long long& out) const {
		std::vector<char> vis;
		std::vector<long long> p;
		bfs(l, vis, p);
		if (!vis[r]) {
			return false;
		}
		out = p[l] - p[r];
		return true;
	}

	// 全部约束是否互相自洽（同一连通块里两次推出的势必须相等）
	// 注意：必须整张图一次性打完势再逐边核对，不能每个起点重开一次 BFS——
	// 否则 p[] 只剩最后一个连通块的值，别的块的边会被拿去和错的值比较。
	bool consistent() const {
		std::vector<char> vis(nodes + 1, 0);
		std::vector<long long> p(nodes + 1, 0);
		std::queue<int> q;
		for (int s = 1; s <= nodes; s++) {
			if (vis[s]) {
				continue;
			}
			vis[s] = 1;
			p[s] = 0;
			q.push(s);
			while (!q.empty()) {
				int x = q.front();
				q.pop();
				for (size_t i = 0; i < g[x].size(); i++) {
					int y = g[x][i].first;
					long long d = g[x][i].second;
					if (!vis[y]) {
						vis[y] = 1;
						p[y] = p[x] + d;
						q.push(y);
					}
				}
			}
		}
		for (int x = 1; x <= nodes; x++) {
			for (size_t i = 0; i < g[x].size(); i++) {
				int y = g[x][i].first;
				long long d = g[x][i].second;
				if (p[y] != p[x] + d) {
					return false;
				}
			}
		}
		return true;
	}
};

// ------------------------------------------------------------
// 1. Code01 推导部分和：暴力 = 约束图上每次 BFS
// ------------------------------------------------------------
static void test01() {
	int unknownCnt = 0;
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 6);
		std::vector<long long> a(n + 2, 0);
		for (int i = 1; i <= n; i++) {
			a[i] = rnd(-10, 10);
		}
		// pref[i] = a[1..i-1]，pot[i] = -pref[i]，于是 pot[l]-pot[r] = a[l..r-1]
		std::vector<long long> pref(n + 2, 0);
		for (int i = 2; i <= n + 1; i++) {
			pref[i] = pref[i - 1] + a[i - 1];
		}
		int m = rnd(0, 8);
		int q = rnd(1, 6);
		WeightedGraph wg;
		wg.init(n + 1);
		std::ostringstream in;
		std::ostringstream exp;
		in << n << ' ' << m << ' ' << q << '\n';
		for (int i = 1; i <= m; i++) {
			int l = rnd(1, n);
			int r = rnd(l, n);
			long long v = pref[r + 1] - pref[l]; // a[l..r]
			in << l << ' ' << r << ' ' << v << '\n';
			wg.addConstraint(l, r + 1, v); // pot[l]-pot[r+1] = v
		}
		for (int i = 1; i <= q; i++) {
			int l = rnd(1, n);
			int r = rnd(l, n);
			in << l << ' ' << r << '\n';
			long long got;
			if (wg.diffOf(l, r + 1, got)) {
				exp << got << '\n';
			} else {
				exp << "UNKNOWN" << '\n';
				unknownCnt++;
			}
			// 顺带核对：只要能推出来，就必须等于真实累加和
			check(!wg.diffOf(l, r + 1, got) || got == pref[r + 1] - pref[l], "test01 推出的值和真实累加和不一致");
		}
		Code01_DerivePartialSums solver;
		checkText(runSolve(solver, in.str()), exp.str(), "test01 round " + std::to_string(round));
	}
	check(unknownCnt > 0, "test01 没有覆盖到 UNKNOWN 分支");

	// 直接调 API 的小检查（unite / query 语义）
	Code01_DerivePartialSums api;
	api.init(5); // 原题 n=4
	api.unite(1, 3, 7);  // a[1..2] = 7
	api.unite(2, 4, 1);  // a[2..3] = 1
	long long v;
	v = api.query(1, 3);
	check(v == 7, "test01 API: 1~2 应为 7");
	v = api.query(2, 4);
	check(v == 1, "test01 API: 2~3 应为 1");
	// a1+a2=7、a2+a3=1 只有两条方程，a1+a2+a3 其实推不出来（= 8 - a2），必须是 UNKNOWN
	v = api.query(1, 4);
	check(v == Code01_DerivePartialSums::INF, "test01 API: 三条未知数两条方程，1~3 应推不出来");
	v = api.query(1, 2);
	check(v == Code01_DerivePartialSums::INF, "test01 API: 单点应推不出来");
	// 再补一条 a[1..3] = 8，三个未知数三条独立方程 → a1/a2/a3 全部定死：7 / 0 / 1
	api.unite(1, 4, 8);
	v = api.query(1, 4);
	check(v == 8, "test01 API: 补约束后 1~3 应为 8");
	v = api.query(1, 2);
	check(v == 7, "test01 API: 补约束后 a1 应为 7");
	v = api.query(2, 3);
	check(v == 0, "test01 API: 补约束后 a2 应为 0");
	v = api.query(3, 4);
	check(v == 1, "test01 API: 补约束后 a3 应为 1");
}

// ------------------------------------------------------------
// 2. Code02 狡猾的商人：暴力 = 一次带权 BFS 看整体是否自洽
// ------------------------------------------------------------
static void test02() {
	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 5);
		int m = rnd(0, 6);
		WeightedGraph wg;
		wg.init(n + 1);
		std::ostringstream in;
		in << 1 << '\n' << n << ' ' << m << '\n';
		for (int i = 1; i <= m; i++) {
			int l = rnd(1, n);
			int r = rnd(l, n);
			int v = rnd(-8, 8);
			in << l << ' ' << r << ' ' << v << '\n';
			wg.addConstraint(l, r + 1, v);
		}
		std::string want = wg.consistent() ? "true\n" : "false\n";
		Code02_CunningMerchant solver;
		checkText(runSolve(solver, in.str()), want, "test02 round " + std::to_string(round));
	}

	// 洛谷 P2294 样例题面：2 组，期望 true / false
	std::string sample =
			"2\n"
			"3 3\n"
			"1 2 10\n"
			"1 3 -5\n"
			"3 3\n"
			"-15\n";
	sample = "2\n3 3\n1 2 10\n1 3 -5\n3 3 -15\n5 3\n1 5 100\n3 5 50\n1 2 51\n";
	Code02_CunningMerchant s2;
	checkText(runSolve(s2, sample), "true\nfalse\n", "test02 洛谷样例");

	// 边界：n=1，只有 a[1] 一个数字；矛盾两条
	std::string edge = "1\n1 2\n1 1 5\n1 1 6\n";
	Code02_CunningMerchant s3;
	checkText(runSolve(s3, edge), "false\n", "test02 n=1 矛盾");
	std::string edge2 = "1\n1 1\n1 1 5\n";
	Code02_CunningMerchant s4;
	checkText(runSolve(s4, edge2), "true\n", "test02 n=1 单条");
}

// ------------------------------------------------------------
// 3. Code03 错误答案数量：暴力 = 逐条 BFS（顺序敏感）
// ------------------------------------------------------------
static void test03() {
	for (int round = 0; round < 300; round++) {
		std::ostringstream in;
		std::ostringstream exp;
		int cases = rnd(1, 2);
		for (int c = 0; c < cases; c++) {
			int n = rnd(1, 5);
			int m = rnd(1, 8);
			WeightedGraph wg;
			wg.init(n + 1);
			int err = 0;
			in << n << ' ' << m << '\n';
			for (int i = 1; i <= m; i++) {
				int l = rnd(1, n);
				int r = rnd(l, n);
				int v = rnd(-6, 6);
				in << l << ' ' << r << ' ' << v << '\n';
				long long got;
				if (wg.diffOf(l, r + 1, got) && got != v) {
					err++;
				} else {
					wg.addConstraint(l, r + 1, v);
				}
			}
			exp << err << '\n';
		}
		Code03_WrongAnswers solver;
		checkText(runSolve(solver, in.str()), exp.str(), "test03 round " + std::to_string(round));
	}

	// 边界：同一条操作重复两次 —— 第二次不矛盾
	std::string same = "1 2\n1 1 5\n1 1 5\n";
	Code03_WrongAnswers s2;
	checkText(runSolve(s2, same), "0\n", "test03 重复同一条不算错");
	// 边界：n=1，两条互相矛盾
	std::string bad = "1 2\n1 1 5\n1 1 7\n";
	Code03_WrongAnswers s3;
	checkText(runSolve(s3, bad), "1\n", "test03 n=1 矛盾计 1 次");
}

// ------------------------------------------------------------
// 4. Code04 银河英雄传说：暴力 = 显式维护每列飞船
// ------------------------------------------------------------
struct Brute04 {
	int n;
	std::vector<int> colOf;
	std::vector<int> pos;
	std::vector<std::vector<int>> cols;

	void init(int n_) {
		n = n_;
		colOf.assign(n + 1, 0);
		pos.assign(n + 1, 0);
		cols.assign(n + 1, std::vector<int>());
		for (int i = 1; i <= n; i++) {
			colOf[i] = i;
			pos[i] = 0;
			cols[i].push_back(i);
		}
	}

	void mergeColumn(int l, int r) {
		int lc = colOf[l];
		int rc = colOf[r];
		if (lc == rc) {
			return;
		}
		int base = (int) cols[rc].size();
		for (int k = 0; k < (int) cols[lc].size(); k++) {
			int ship = cols[lc][k];
			colOf[ship] = rc;
			pos[ship] = base + k;
			cols[rc].push_back(ship);
		}
		cols[lc].clear();
	}

	int query(int l, int r) {
		if (colOf[l] != colOf[r]) {
			return -1;
		}
		return std::abs(pos[l] - pos[r]) - 1;
	}
};

static void test04() {
	// 手算：M 2 3 -> [3,2]；C 1 2 -> -1；M 2 4 -> [4,3,2]；C 4 2 -> 1
	std::string hand = "4\nM 2 3\nC 1 2\nM 2 4\nC 4 2\n";
	Code04_LegendOfHeroes sh;
	checkText(runSolve(sh, hand), "-1\n1\n", "test04 手算样例");

	for (int round = 0; round < 300; round++) {
		int t = rnd(1, 200);
		Brute04 brute;
		brute.init(30000);
		std::ostringstream in;
		std::ostringstream exp;
		in << t << '\n';
		int labels = rnd(2, 12);
		for (int i = 1; i <= t; i++) {
			int l = rnd(1, labels);
			int r = rnd(1, labels);
			if (rnd(0, 1) == 0) {
				in << "M " << l << ' ' << r << '\n';
				brute.mergeColumn(l, r);
			} else {
				in << "C " << l << ' ' << r << '\n';
				exp << brute.query(l, r) << '\n';
			}
		}
		Code04_LegendOfHeroes solver;
		checkText(runSolve(solver, in.str()), exp.str(), "test04 round " + std::to_string(round));
	}

	// 中等规模精确对拍（3000 次操作还是能跑动显式模拟的）
	{
		int t = 3000;
		Brute04 brute;
		brute.init(30000);
		std::ostringstream in;
		std::ostringstream exp;
		in << t << '\n';
		for (int i = 1; i <= t; i++) {
			int l = rnd(1, 30000);
			int r = rnd(1, 30000);
			if (rnd(0, 2) == 0) {
				in << "M " << l << ' ' << r << '\n';
				brute.mergeColumn(l, r);
			} else {
				in << "C " << l << ' ' << r << '\n';
				exp << brute.query(l, r) << '\n';
			}
		}
		Code04_LegendOfHeroes solver;
		checkText(runSolve(solver, in.str()), exp.str(), "test04 中等规模");
	}

	// 最大规模 smoke：t = 5*10^5，只检查输出行数 / 取值范围 / 不崩
	{
		int t = 500000;
		std::ostringstream in;
		in << t << '\n';
		for (int i = 1; i <= t; i++) {
			int l = rnd(1, 30000);
			int r = rnd(1, 30000);
			in << ((rnd(0, 1) == 0) ? "M " : "C ") << l << ' ' << r << '\n';
		}
		Code04_LegendOfHeroes solver;
		std::string got = runSolve(solver, in.str());
		std::istringstream is(got);
		long long cnt = 0;
		long long val;
		while (is >> val) {
			cnt++;
			check(val >= -1 && val <= 29998, "test04 大规模答案越界");
		}
		check(cnt > 0, "test04 大规模应有查询输出");
	}
}

// ------------------------------------------------------------
// 5. Code05 除法求值：暴力 = 比例图 BFS
// ------------------------------------------------------------
static double brute05(const std::vector<std::vector<std::string>>& eq, const std::vector<double>& val,
		const std::string& a, const std::string& b) {
	std::vector<std::string> names;
	auto idOf = [&](const std::string& s) {
		for (size_t i = 0; i < names.size(); i++) {
			if (names[i] == s) {
				return (int) i;
			}
		}
		return -1;
	};
	std::vector<std::pair<std::string, std::string>> edges;
	for (size_t i = 0; i < eq.size(); i++) {
		edges.push_back(std::make_pair(eq[i][0], eq[i][1]));
		names.push_back(eq[i][0]);
		names.push_back(eq[i][1]);
	}
	// 去重
	std::sort(names.begin(), names.end());
	names.erase(std::unique(names.begin(), names.end()), names.end());
	int n = (int) names.size();
	std::vector<std::vector<std::pair<int, double>>> g(n);
	for (size_t i = 0; i < edges.size(); i++) {
		int u = idOf(edges[i].first);
		int v = idOf(edges[i].second);
		g[u].push_back(std::make_pair(v, val[i]));
		g[v].push_back(std::make_pair(u, 1.0 / val[i]));
	}
	int s = idOf(a);
	int t = idOf(b);
	if (s < 0 || t < 0) {
		return -1.0;
	}
	std::vector<double> ratio(n, 0.0);
	std::vector<char> vis(n, 0);
	std::queue<int> q;
	q.push(s);
	vis[s] = 1;
	ratio[s] = 1.0;
	while (!q.empty()) {
		int x = q.front();
		q.pop();
		for (size_t i = 0; i < g[x].size(); i++) {
			int y = g[x][i].first;
			if (!vis[y]) {
				vis[y] = 1;
				ratio[y] = ratio[x] * g[x][i].second;
				q.push(y);
			}
		}
	}
	if (!vis[t]) {
		return -1.0;
	}
	return ratio[t] / ratio[s];
}

static void test05() {
	// LeetCode 官方样例 1
	{
		std::vector<std::vector<std::string>> eq = { {"a", "b"}, {"b", "c"} };
		std::vector<double> val = { 2.0, 3.0 };
		std::vector<std::vector<std::string>> qs = { {"a", "c"}, {"b", "a"}, {"a", "e"}, {"a", "a"}, {"x", "x"} };
		Code05_EvaluateDivision solver;
		std::vector<double> ans = solver.calcEquation(eq, val, qs);
		double want[5] = { 6.0, 0.5, -1.0, 1.0, -1.0 };
		check((int) ans.size() == 5, "test05 样例答案个数");
		for (int i = 0; i < 5; i++) {
			check(std::abs(ans[i] - want[i]) < 1e-9, "test05 LeetCode 样例 1 第 " + std::to_string(i) + " 个答案");
		}
	}
	// LeetCode 官方样例 2
	{
		std::vector<std::vector<std::string>> eq = { {"a", "b"}, {"b", "c"}, {"bc", "cd"} };
		std::vector<double> val = { 1.5, 2.5, 5.0 };
		std::vector<std::vector<std::string>> qs = { {"a", "c"}, {"c", "b"}, {"bc", "cd"}, {"cd", "bc"} };
		Code05_EvaluateDivision solver;
		std::vector<double> ans = solver.calcEquation(eq, val, qs);
		double want[4] = { 3.75, 0.4, 5.0, 0.2 };
		for (int i = 0; i < 4; i++) {
			check(std::abs(ans[i] - want[i]) < 1e-9, "test05 LeetCode 样例 2 第 " + std::to_string(i) + " 个答案");
		}
	}
	// LeetCode 官方样例 3：a/c 推不出来
	{
		std::vector<std::vector<std::string>> eq = { {"a", "b"}, {"c", "d"} };
		std::vector<double> val = { 2.0, 3.0 };
		std::vector<std::vector<std::string>> qs = { {"a", "c"}, {"a", "d"} };
		Code05_EvaluateDivision solver;
		std::vector<double> ans = solver.calcEquation(eq, val, qs);
		check(std::abs(ans[0] + 1.0) < 1e-9 && std::abs(ans[1] + 1.0) < 1e-9, "test05 推不出来应为 -1.0");
	}

	// 随机对拍：先造真实数值，再反推比例，保证数据自洽
	for (int round = 0; round < 300; round++) {
		int k = rnd(2, 5);
		std::vector<std::string> name(k);
		std::vector<double> real(k);
		for (int i = 0; i < k; i++) {
			name[i] = "v" + std::to_string(i);
			real[i] = (double) rnd(1, 9) / (double) rnd(1, 5);
		}
		std::vector<std::vector<std::string>> eq;
		std::vector<double> val;
		int m = rnd(1, 6);
		for (int i = 0; i < m; i++) {
			int x = rnd(0, k - 1);
			int y = rnd(0, k - 1);
			if (x == y) {
				continue;
			}
			eq.push_back({ name[x], name[y] });
			val.push_back(real[x] / real[y]);
		}
		std::vector<std::vector<std::string>> qs;
		std::vector<int> qx, qy;
		int q = rnd(1, 8);
		for (int i = 0; i < q; i++) {
			int x = rnd(0, k);   // 第 k 号故意不存在
			int y = rnd(0, k);
			std::string sx = (x == k) ? "ghost" : name[x];
			std::string sy = (y == k) ? "ghost" : name[y];
			qs.push_back({ sx, sy });
			qx.push_back(x);
			qy.push_back(y);
		}
		Code05_EvaluateDivision solver;
		std::vector<double> ans = solver.calcEquation(eq, val, qs);
		for (int i = 0; i < q; i++) {
			double want = brute05(eq, val, qs[i][0], qs[i][1]);
			if (want < 0) {
				check(std::abs(ans[i] + 1.0) < 1e-9, "test05 随机: 应为 -1.0");
			} else {
				double diff = std::abs(ans[i] - want);
				check(diff <= 1e-6 * std::max(1.0, std::abs(want)), "test05 随机: 比例不一致");
			}
			// 只要两个变量都存在且连通，答案还得和真实数值比对上
			if (qx[i] < k && qy[i] < k && want >= 0) {
				double trueRatio = real[qx[i]] / real[qy[i]];
				check(std::abs(ans[i] - trueRatio) <= 1e-6 * std::max(1.0, std::abs(trueRatio)), "test05 随机: 与真实数值不符");
			}
		}
	}

	// 一条等式都没有
	{
		std::vector<std::vector<std::string>> eq = {};
		std::vector<double> val = {};
		std::vector<std::vector<std::string>> qs = { {"a", "a"} };
		Code05_EvaluateDivision solver;
		std::vector<double> ans = solver.calcEquation(eq, val, qs);
		check(std::abs(ans[0] + 1.0) < 1e-9, "test05 空等式应为 -1.0");
	}
}

// ------------------------------------------------------------
// 6. Code06 食物链：暴力 = n*n 关系矩阵 + 传递闭包
// ------------------------------------------------------------
struct Brute06 {
	int n;
	std::vector<std::vector<int>> rel; // -1 未知, 0 同类, 1 i吃j, 2 i被j吃
	int ans;

	void init(int n_) {
		n = n_;
		ans = 0;
		rel.assign(n + 1, std::vector<int>(n + 1, -1));
		for (int i = 1; i <= n; i++) {
			rel[i][i] = 0;
		}
	}

	void closure() {
		bool changed = true;
		while (changed) {
			changed = false;
			for (int i = 1; i <= n; i++) {
				for (int j = 1; j <= n; j++) {
					if (rel[i][j] < 0) {
						continue;
					}
					for (int k = 1; k <= n; k++) {
						if (rel[j][k] < 0) {
							continue;
						}
						int v = (rel[i][j] + rel[j][k]) % 3;
						if (rel[i][k] < 0) {
							rel[i][k] = v;
							changed = true;
						}
					}
				}
			}
		}
	}

	void add(int op, int l, int r) {
		if (l > n || r > n || (op == 2 && l == r) || l < 1 || r < 1) {
			ans++;
			return;
		}
		int v = (op == 1) ? 0 : 1;
		if (rel[l][r] >= 0) {
			if (rel[l][r] != v) {
				ans++;
			}
			return;
		}
		// 未知就一定是真话（一致性由构造保证），加入后闭包
		rel[l][r] = v;
		rel[r][l] = (3 - v) % 3;
		closure();
	}
};

static void test06() {
	// NOI2001 食物链经典样例，答案 3
	std::string sample =
			"100 7\n"
			"1 101 1\n"
			"2 1 2\n"
			"2 2 3\n"
			"2 3 3\n"
			"1 1 3\n"
			"2 3 1\n"
			"1 5 5\n";
	Code06_JudgeFoodChain s1;
	checkText(runSolve(s1, sample), "3\n", "test06 经典样例");

	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 6);
		int k = rnd(1, 20);
		Brute06 brute;
		brute.init(n);
		std::ostringstream in;
		in << n << ' ' << k << '\n';
		for (int i = 1; i <= k; i++) {
			int op = rnd(1, 2);
			int l = rnd(1, n + 1); // n+1 用来测越界假话
			int r = rnd(1, n + 1);
			in << op << ' ' << l << ' ' << r << '\n';
			brute.add(op, l, r);
		}
		Code06_JudgeFoodChain solver;
		checkText(runSolve(solver, in.str()), std::to_string(brute.ans) + "\n", "test06 round " + std::to_string(round));
	}

	// 边界：n=1，只有 1 1 1（同类）是真话，2 1 1（自己吃自己）是假话
	{
		std::string edge = "1 2\n1 1 1\n2 1 1\n";
		Code06_JudgeFoodChain solver;
		checkText(runSolve(solver, edge), "1\n", "test06 n=1 自食");
	}
	// 边界：编号越界
	{
		std::string edge = "3 2\n1 4 1\n1 1 3\n";
		Code06_JudgeFoodChain solver;
		checkText(runSolve(solver, edge), "1\n", "test06 编号越界");
	}
	// 最大规模：先铺一条"真话链"，用真实三色关系把 1~n 全部连进同一个连通块；
	// 剩下的每一条都故意写成与真实色彩相悖的话。因为所有点已经连通、关系已定死，
	// 这些假话必然被判出来，输出必须精确等于假话条数。
	// （早先的写法是随机撒点再"撞"一对同色/相食的点，撞不到时会写出真话，计数就不准了。）
	{
		int n = 50000;
		int k = 100000;
		std::vector<int> sp(n + 1);
		for (int i = 1; i <= n; i++) {
			sp[i] = i % 3;
		}
		std::ostringstream in;
		in << n << ' ' << k << '\n';
		int written = 0;
		for (int i = 2; i <= n; i++) {
			int l, r, op;
			if (sp[i] == sp[i - 1]) {
				op = 1;
				l = i;
				r = i - 1;
			} else if (sp[i] == (sp[i - 1] + 1) % 3) {
				op = 2; // i 吃 i-1
				l = i;
				r = i - 1;
			} else {
				op = 2; // i-1 吃 i
				l = i - 1;
				r = i;
			}
			in << op << ' ' << l << ' ' << r << '\n';
			written++;
		}
		int falseCnt = 0;
		while (written < k) {
			int l = rnd(1, n);
			int r = rnd(1, n);
			while (r == l) {
				r = rnd(1, n);
			}
			// 同类硬说成吃、不同类硬说成同类，都是必假的话
			int op = (sp[l] == sp[r]) ? 2 : 1;
			in << op << ' ' << l << ' ' << r << '\n';
			written++;
			falseCnt++;
		}
		Code06_JudgeFoodChain solver;
		std::string got = runSolve(solver, in.str());
		check(std::atoi(got.c_str()) == falseCnt,
				"test06 最大规模：假话数量应精确等于故意造的条数，want " + std::to_string(falseCnt) + " got " + got);
	}
}

// ------------------------------------------------------------
// 7. Code07 关押罪犯：暴力 = 枚举 2^n；大规模 = 二分 + 二分图判定
// ------------------------------------------------------------
static int brute07(int n, const std::vector<std::array<int, 3>>& es) {
	int best = INT_MAX;
	for (int mask = 0; mask < (1 << n); mask++) {
		int mx = 0;
		for (size_t i = 0; i < es.size(); i++) {
			int bl = (mask >> (es[i][0] - 1)) & 1;
			int br = (mask >> (es[i][1] - 1)) & 1;
			if (bl == br) {
				mx = std::max(mx, es[i][2]);
			}
		}
		best = std::min(best, mx);
	}
	return best;
}

// 参考解：答案一定是 0 或某个仇恨值；对候选 x，把所有 v > x 的边拿出来判二分图。
// check(x) 关于 x 单调（x 越大，留下的边越少，越容易二分图），所以对候选值二分即可。
// （最初写成"从小到大逐个候选扫"，最坏 10^5 个候选 × 10^5 条边 = 10^10，直接跑死。）
static int ref07(int n, const std::vector<std::array<int, 3>>& es) {
	std::vector<int> cand;
	cand.push_back(0);
	for (size_t i = 0; i < es.size(); i++) {
		cand.push_back(es[i][2]);
	}
	std::sort(cand.begin(), cand.end());
	cand.erase(std::unique(cand.begin(), cand.end()), cand.end());

	std::vector<std::vector<int>> g(n + 1);
	std::vector<int> col(n + 1, -1);
	std::vector<int> st;

	// 只留 v > x 的边，判断能不能二染色
	auto feasible = [&](int x) -> bool {
		for (int i = 1; i <= n; i++) {
			g[i].clear();
			col[i] = -1;
		}
		for (size_t i = 0; i < es.size(); i++) {
			if (es[i][2] > x) {
				g[es[i][0]].push_back(es[i][1]);
				g[es[i][1]].push_back(es[i][0]);
			}
		}
		for (int s = 1; s <= n; s++) {
			if (col[s] != -1) {
				continue;
			}
			col[s] = 0;
			st.clear();
			st.push_back(s);
			while (!st.empty()) {
				int u = st.back();
				st.pop_back();
				for (size_t i = 0; i < g[u].size(); i++) {
					int v = g[u][i];
					if (col[v] == -1) {
						col[v] = col[u] ^ 1;
						st.push_back(v);
					} else if (col[v] == col[u]) {
						return false;
					}
				}
			}
		}
		return true;
	};

	int lo = 0, hi = (int) cand.size() - 1;
	while (lo < hi) {
		int mid = lo + (hi - lo) / 2;
		if (feasible(cand[mid])) {
			hi = mid;
		} else {
			lo = mid + 1;
		}
	}
	return cand[lo];
}

static void test07() {
	// 手算：两个互不相干的仇恨对，答案是 0；三点全 10 的三角，答案是 10
	{
		std::string a = "4 2\n1 2 5\n3 4 5\n";
		Code07_DetainCriminals s;
		checkText(runSolve(s, a), "0\n", "test07 两对分开应为 0");
		std::string b = "3 3\n1 2 10\n2 3 10\n1 3 10\n";
		Code07_DetainCriminals s2;
		checkText(runSolve(s2, b), "10\n", "test07 三角应为 10");
	}

	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 8);
		int m = rnd(0, 12);
		std::vector<std::array<int, 3>> es;
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n);
			int r = rnd(1, n);
			while (r == l && n > 1) {
				r = rnd(1, n);
			}
			int v = rnd(1, 20);
			es.push_back({ l, r, v });
			in << l << ' ' << r << ' ' << v << '\n';
		}
		int want = brute07(n, es);
		int ref = ref07(n, es);
		check(ref == want, "test07 参考解与枚举暴力不一致");
		Code07_DetainCriminals solver;
		checkText(runSolve(solver, in.str()), std::to_string(want) + "\n", "test07 round " + std::to_string(round));
	}

	// 最大规模：n = 20000, m = 10^5，与二分参考解精确对拍
	{
		int n = 20000;
		int m = 100000;
		std::vector<std::array<int, 3>> es;
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n);
			int r = rnd(1, n);
			while (r == l) {
				r = rnd(1, n);
			}
			int v = rnd(1, 1000000000);
			es.push_back({ l, r, v });
			in << l << ' ' << r << ' ' << v << '\n';
		}
		int want = ref07(n, es);
		Code07_DetainCriminals solver;
		checkText(runSolve(solver, in.str()), std::to_string(want) + "\n", "test07 最大规模");
	}

	// 边界：所有仇恨值相同（全等）
	{
		int n = 5;
		int m = 10;
		std::vector<std::array<int, 3>> es;
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < m; i++) {
			int l = rnd(1, n);
			int r = rnd(1, n);
			while (r == l) {
				r = rnd(1, n);
			}
			es.push_back({ l, r, 7 });
			in << l << ' ' << r << ' ' << 7 << '\n';
		}
		Code07_DetainCriminals solver;
		checkText(runSolve(solver, in.str()), std::to_string(brute07(n, es)) + "\n", "test07 全等权重");
	}
}

// ------------------------------------------------------------
// 8. Code08 团伙：暴力 = F 边合并 + 「同一个点的所有敌人并成一类」
// ------------------------------------------------------------
struct SimpleDSU {
	std::vector<int> f;
	void init(int n) {
		f.resize(n + 1);
		for (int i = 0; i <= n; i++) {
			f[i] = i;
		}
	}
	int find(int x) {
		while (x != f[x]) {
			f[x] = f[f[x]];
			x = f[x];
		}
		return x;
	}
	void unite(int a, int b) {
		f[find(a)] = find(b);
	}
};

static int brute08(int n, const std::vector<std::pair<char, std::pair<int, int>>>& ops) {
	SimpleDSU d;
	d.init(n);
	std::vector<std::vector<int>> enemy(n + 1);
	for (size_t i = 0; i < ops.size(); i++) {
		int l = ops[i].second.first;
		int r = ops[i].second.second;
		if (ops[i].first == 'F') {
			d.unite(l, r);
		} else {
			enemy[l].push_back(r);
			enemy[r].push_back(l);
		}
	}
	// 同一个点的所有敌人互为朋友
	for (int z = 1; z <= n; z++) {
		for (size_t i = 1; i < enemy[z].size(); i++) {
			d.unite(enemy[z][0], enemy[z][i]);
		}
	}
	int cnt = 0;
	for (int i = 1; i <= n; i++) {
		if (d.find(i) == i) {
			cnt++;
		}
	}
	return cnt;
}

static void test08() {
	// 手算：E 1 2 让 1、2 敌对；F 1 3 让 1、3 同帮 => {1,3} {2} {4} = 3 个帮
	{
		std::string hand = "4 2\nE 1 2\nF 1 3\n";
		Code08_Gangster s;
		checkText(runSolve(s, hand), "3\n", "test08 手算样例");
	}
	// 手算：同一个人的两个敌人是朋友
	{
		std::string hand = "3 2\nE 1 2\nE 1 3\n";
		Code08_Gangster s;
		checkText(runSolve(s, hand), "2\n", "test08 敌人的敌人是朋友");
	}
	// 手算：m = 0，每个人自己一个帮
	{
		std::string hand = "5 0\n";
		Code08_Gangster s;
		checkText(runSolve(s, hand), "5\n", "test08 无事实");
	}

	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 8);
		int m = rnd(0, 10);
		std::vector<std::pair<char, std::pair<int, int>>> ops;
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < m; i++) {
			char c = (rnd(0, 1) == 0) ? 'F' : 'E';
			int l = rnd(1, n);
			int r = rnd(1, n);
			while (r == l && n > 1) {
				r = rnd(1, n);
			}
			ops.push_back(std::make_pair(c, std::make_pair(l, r)));
			in << c << ' ' << l << ' ' << r << '\n';
		}
		int want = brute08(n, ops);
		Code08_Gangster solver;
		checkText(runSolve(solver, in.str()), std::to_string(want) + "\n", "test08 round " + std::to_string(round));

		// 模版的合并集合与顺序无关：打乱一遍再跑，答案必须一样
		std::shuffle(ops.begin(), ops.end(), rng);
		std::ostringstream in2;
		in2 << n << ' ' << m << '\n';
		for (size_t i = 0; i < ops.size(); i++) {
			in2 << ops[i].first << ' ' << ops[i].second.first << ' ' << ops[i].second.second << '\n';
		}
		Code08_Gangster solver2;
		checkText(runSolve(solver2, in2.str()), std::to_string(want) + "\n",
				"test08 打乱顺序后答案应不变 round " + std::to_string(round));
	}

	// 最大规模：n = 1000, m = 5000，仍然能与暴力精确对拍
	{
		int n = 1000;
		int m = 5000;
		std::vector<std::pair<char, std::pair<int, int>>> ops;
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < m; i++) {
			char c = (rnd(0, 3) == 0) ? 'E' : 'F';
			int l = rnd(1, n);
			int r = rnd(1, n);
			while (r == l) {
				r = rnd(1, n);
			}
			ops.push_back(std::make_pair(c, std::make_pair(l, r)));
			in << c << ' ' << l << ' ' << r << '\n';
		}
		Code08_Gangster solver;
		checkText(runSolve(solver, in.str()), std::to_string(brute08(n, ops)) + "\n", "test08 最大规模");
	}
}

// ------------------------------------------------------------
// 9. Code09 异或关系：暴力 = 逐位 GF(2) 线性基
// 查询 k 个数的异或，等价于问「这一位的线性组合能不能被推出来」。
// 生成数据时把 v 限制在 [0, 16)（4 位），这样线性基能完整覆盖所有可能的位。
// ------------------------------------------------------------
struct Brute09 {
	int n;
	int BITS;
	std::vector<std::array<int, 3>> facts; // (a, b, v) : value[a] ^ value[b] = v
	int conflictAt;                        // 0 表示没矛盾

	void init(int n_) {
		n = n_;
		BITS = 4;
		facts.clear();
		conflictAt = 0;
	}

	// 把已有 facts 建成线性基，返回是否自洽
	bool build(int p, uint32_t* basis, int* rhs, bool* has) {
		for (int b = 0; b < 32; b++) {
			has[b] = false;
			basis[b] = 0;
			rhs[b] = 0;
		}
		for (size_t i = 0; i < facts.size(); i++) {
			uint32_t m = 0;
			int w = (facts[i][2] >> p) & 1;
			if (facts[i][0] < n) {
				m ^= (1u << (facts[i][0] * BITS + p));
			}
			if (facts[i][1] < n) {
				m ^= (1u << (facts[i][1] * BITS + p));
			}
			for (int b = 31; b >= 0; b--) {
				if (!((m >> b) & 1)) {
					continue;
				}
				if (!has[b]) {
					// 这一行被存进基里，就说明它本身合法，不能拿剩下的 w 再当矛盾
					has[b] = true;
					basis[b] = m;
					rhs[b] = w;
					m = 0;
					w = 0;
					break;
				}
				m ^= basis[b];
				w ^= rhs[b];
			}
			if (m == 0 && w != 0) {
				return false;
			}
		}
		return true;
	}

	// 加入一条事实（返回 false 表示矛盾，此时已把矛盾记录下来）
	bool addFact(int a, int b, int v, int factIndex) {
		facts.push_back({ a, b, v });
		uint32_t basis[32];
		int rhs[32];
		bool has[32];
		for (int p = 0; p < BITS; p++) {
			if (!build(p, basis, rhs, has)) {
				facts.pop_back();
				conflictAt = factIndex;
				return false;
			}
		}
		return true;
	}

	// 查询这些数的异或是否唯一确定
	bool query(const std::vector<int>& qs, int& out) {
		out = 0;
		uint32_t basis[32];
		int rhs[32];
		bool has[32];
		for (int p = 0; p < BITS; p++) {
			if (!build(p, basis, rhs, has)) {
				return false;
			}
			uint32_t m = 0;
			for (size_t i = 0; i < qs.size(); i++) {
				if (qs[i] < n) {
					m ^= (1u << (qs[i] * BITS + p));
				}
			}
			int w = 0;
			for (int b = 31; b >= 0; b--) {
				if (!((m >> b) & 1)) {
					continue;
				}
				if (!has[b]) {
					return false;
				}
				m ^= basis[b];
				w ^= rhs[b];
			}
			if (w) {
				out |= (1 << p);
			}
		}
		return true;
	}
};

static void test09() {
	// 手算 1：value[0]=5；查 [0] 得 5；查 [1] 推不出来
	{
		std::string hand = "3 3\nI 0 5\nQ 1 0\nQ 1 1\n0 0\n";
		Code09_ExclusiveOR s;
		checkText(runSolve(s, hand), "Case 1:\n5\nI don't know.\n\n", "test09 手算 1");
	}
	// 手算 2：第 2 条声明矛盾
	{
		std::string hand = "2 3\nI 0 1 3\nI 0 1 5\nQ 1 0\n0 0\n";
		Code09_ExclusiveOR s;
		checkText(runSolve(s, hand), "Case 1:\nThe first 2 facts are conflicting.\n\n", "test09 手算 2");
	}
	// 手算 3：大数值（2^30 - 1）也要对，验证没有按 4 位去截断
	{
		std::string hand = "2 2\nI 0 1073741823\nQ 1 0\n0 0\n";
		Code09_ExclusiveOR s;
		checkText(runSolve(s, hand), "Case 1:\n1073741823\n\n", "test09 大数值");
	}
	// 手算 4：链式推导，value0^value1=3、value1^value2=5 ⇒ value0^value2=3^5=6
	// （注意：问 value0^value1^value2 是推不出来的，v1 消不掉，只能答 I don't know.）
	{
		std::string hand = "3 3\nI 0 1 3\nI 1 2 5\nQ 2 0 2\n0 0\n";
		Code09_ExclusiveOR s;
		checkText(runSolve(s, hand), "Case 1:\n6\n\n", "test09 链式推出三个数里的两个");
	}

	for (int round = 0; round < 300; round++) {
		int n = rnd(1, 6);
		int m = rnd(1, 15);
		Brute09 brute;
		brute.init(n);
		std::ostringstream in;
		std::ostringstream exp;
		in << n << ' ' << m << '\n';
		exp << "Case 1:" << '\n';
		int facts = 0;
		bool conflicting = false;
		for (int i = 1; i <= m; i++) {
			if (rnd(0, 1) == 0 || i == 1) {
				// 声明
				int a = rnd(0, n - 1);
				int v = rnd(0, 15);
				if (rnd(0, 2) == 0) {
					in << "I " << a << ' ' << v << '\n';
					facts++;
					if (!conflicting) {
						if (!brute.addFact(a, n, v, facts)) {
							conflicting = true;
							exp << "The first " << facts << " facts are conflicting." << '\n';
						}
					}
				} else {
					int b = rnd(0, n - 1);
					in << "I " << a << ' ' << b << ' ' << v << '\n';
					facts++;
					if (!conflicting) {
						if (!brute.addFact(a, b, v, facts)) {
							conflicting = true;
							exp << "The first " << facts << " facts are conflicting." << '\n';
						}
					}
				}
			} else {
				int k = rnd(1, 3);
				std::vector<int> qs(k);
				in << "Q " << k;
				for (int j = 0; j < k; j++) {
					qs[j] = rnd(0, n - 1);
					in << ' ' << qs[j];
				}
				in << '\n';
				if (!conflicting) {
					int out;
					if (brute.query(qs, out)) {
						exp << out << '\n';
					} else {
						exp << "I don't know." << '\n';
					}
				}
			}
		}
		exp << '\n';
		in << "0 0\n";
		Code09_ExclusiveOR solver;
		std::string caseInput = in.str();
		checkText(runSolve(solver, caseInput), exp.str(),
				"test09 round " + std::to_string(round) + "\n--- input ---\n" + caseInput);
	}

	// 多组数据连跑：两组 case，检查 Case 编号与空行
	{
		std::string multi = "2 1\nI 0 7\n3 1\nQ 1 2\n0 0\n";
		Code09_ExclusiveOR s;
		checkText(runSolve(s, multi), "Case 1:\n\nCase 2:\nI don't know.\n\n", "test09 多组数据");
	}

	// 最大规模 smoke：n = 20000, m = 40000，只验格式与不崩
	{
		int n = 20000;
		int m = 40000;
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 1; i <= m; i++) {
			if (rnd(0, 1) == 0) {
				int a = rnd(0, n - 1);
				int b = rnd(0, n - 1);
				in << "I " << a << ' ' << b << ' ' << rnd(0, 1023) << '\n';
			} else {
				int k = rnd(1, 15);
				in << "Q " << k;
				for (int j = 0; j < k; j++) {
					in << ' ' << rnd(0, n - 1);
				}
				in << '\n';
			}
		}
		in << "0 0\n";
		Code09_ExclusiveOR solver;
		std::string got = runSolve(solver, in.str());
		check(got.rfind("Case 1:", 0) == 0, "test09 大规模：开头应是 Case 1:");
		check(got.size() > 1, "test09 大规模：应有输出");
	}
}

// ------------------------------------------------------------
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cout << "class156 tests start" << std::endl;
	test01();
	std::cout << "  test01 推导部分和        ok" << std::endl;
	test02();
	std::cout << "  test02 狡猾的商人        ok" << std::endl;
	test03();
	std::cout << "  test03 错误答案数量      ok" << std::endl;
	test04();
	std::cout << "  test04 银河英雄传说      ok" << std::endl;
	test05();
	std::cout << "  test05 除法求值          ok" << std::endl;
	test06();
	std::cout << "  test06 食物链            ok" << std::endl;
	test07();
	std::cout << "  test07 关押罪犯          ok" << std::endl;
	test08();
	std::cout << "  test08 团伙              ok" << std::endl;
	test09();
	std::cout << "  test09 异或关系          ok" << std::endl;
	std::cout << "all pass (checks = " << g_checks << ")" << std::endl;
	return 0;
}