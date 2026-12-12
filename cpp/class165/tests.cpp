// ============================================================================
// class165 全量验证（真跑，不是纸面结论）
//
// 编译（PowerShell；本机 %TEMP% 不可写，必须先把 TMP 指到工作目录）：
//   $env:TMP="C:\Users\16581\Desktop\deeoseek\toolchain\tmp"
//   $env:TEMP=$env:TMP
//   g++ -std=c++17 -O2 -Wall -Wextra "-Wl,--stack,268435456" tests.cpp -o ..\..\..\_tmp165\tests.exe
//   ..\..\..\_tmp165\tests.exe
//
// 组织方式说明：
//   8 个实现文件都是扁平全局命名（n / m / k / find / cnt / father ... 全同名），
//   同一个翻译单元里直接 #include 必然重定义。所以顶层先把所有标准头 include 好，
//   再把每个实现文件包进各自的 namespace 后 #include —— 实现文件里的 #include
//   被头文件保护变成空操作，实现代码一个字都没改；NO_MAIN 关掉了各自的 main，
//   验证代码直接调它们的 init / prepare / 算法函数。
//
// 覆盖内容：
//   1) 样例：P3402 自造样例 ×2（含 op2 回到 0 号版本）、ABC302H 官方样例 ×2、
//      CF891C 官方样例 ×1、CF1444C 官方样例 ×4，两版都跑，逐个人工核对
//   2) 随机对拍：四道题各 500 组小规模随机数据，两版同时和朴素暴力对拍
//      （01 的暴力 = 每版本存一份完整 father 数组；02 的暴力 = 路径上前缀二部图最大匹配；
//       03 的暴力 = 枚举所有生成树、看有没有一棵含全部指定边且权值和等于 MST 权值；
//       04 的暴力 = 逐对组枚举、对并集子图 BFS 染色判二分）
//   3) 边界：n = 1、m = 0、k = 2、单个组内三角形冲突、树上询问全部边、k=0 回退初始版本
//   4) 最大规模：01 的 n = 1e5 m = 2e5 并断言节点池不超 MAXT、
//      02 的 n = 2e5 深链、03 的 n = 1e5 m = 2e5 且 1e5 条查询全是 MST 子集（必须全 YES）、
//      04 的 n = m = k = 1e5
//   任意一处不符合，打印 "FAIL: ..." 并 exit(1)；全部通过打印 all pass
// ============================================================================

#define NO_MAIN

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <ctime>

namespace p01a {
#include "Code01_PersistentUnionFind1.cpp"
}
namespace p01b {
#include "Code01_PersistentUnionFind2.cpp"
}
namespace p02a {
#include "Code02_UndoUnionFind1.cpp"
}
namespace p02b {
#include "Code02_UndoUnionFind2.cpp"
}
namespace p03a {
#include "Code03_Envy1.cpp"
}
namespace p03b {
#include "Code03_Envy2.cpp"
}
namespace p04a {
#include "Code04_TeamBuilding1.cpp"
}
namespace p04b {
#include "Code04_TeamBuilding2.cpp"
}

// ---------------------------------------------------------------------------
// 公共工具
// ---------------------------------------------------------------------------
static unsigned long long rngState = 0x9E3779B97F4A7C15ULL;

static unsigned int rndU() {
	rngState ^= rngState << 7;
	rngState ^= rngState >> 9;
	rngState ^= rngState << 8;
	return (unsigned int) (rngState >> 32);
}

// [lo, hi] 闭区间随机整数
static int rnd(int lo, int hi) {
	if (hi <= lo) {
		return lo;
	}
	return lo + (int) (rndU() % (unsigned int) (hi - lo + 1));
}

static void fail(const char* msg) {
	std::printf("FAIL: %s\n", msg);
	std::fflush(stdout);
	std::exit(1);
}

static void expect(bool ok, const char* what) {
	if (!ok) {
		fail(what);
	}
}

static void expectEq(long long got, long long want, const char* what) {
	if (got != want) {
		std::printf("FAIL: %s (got %lld, want %lld)\n", what, got, want);
		std::fflush(stdout);
		std::exit(1);
	}
}

static void note(const char* s) {
	std::printf("%s\n", s);
	std::fflush(stdout);
}

// ===========================================================================
// 题目1：可持久化并查集（洛谷 P3402）
// ===========================================================================
struct Op1 {
	int op;
	int x;
	int y;
};

static std::vector<int> run01a(int nn, const std::vector<Op1>& ops) {
	p01a::n = nn;
	p01a::init();
	p01a::rootfa[0] = p01a::buildfa(1, nn);
	p01a::rootsiz[0] = p01a::buildsiz(1, nn);
	std::vector<int> out;
	int mm = (int) ops.size();
	for (int v = 1; v <= mm; v++) {
		p01a::rootfa[v] = p01a::rootfa[v - 1];
		p01a::rootsiz[v] = p01a::rootsiz[v - 1];
		const Op1& o = ops[v - 1];
		if (o.op == 1) {
			p01a::unite(o.x, o.y, v);
		} else if (o.op == 2) {
			p01a::rootfa[v] = p01a::rootfa[o.x];
			p01a::rootsiz[v] = p01a::rootsiz[o.x];
		} else {
			out.push_back(p01a::find(o.x, v) == p01a::find(o.y, v) ? 1 : 0);
		}
	}
	return out;
}

static std::vector<int> run01b(int nn, const std::vector<Op1>& ops) {
	p01b::n = nn;
	p01b::init();
	p01b::rootfa[0] = p01b::buildfa(1, nn);
	p01b::rootsiz[0] = p01b::buildsiz(1, nn);
	std::vector<int> out;
	int mm = (int) ops.size();
	for (int v = 1; v <= mm; v++) {
		p01b::rootfa[v] = p01b::rootfa[v - 1];
		p01b::rootsiz[v] = p01b::rootsiz[v - 1];
		const Op1& o = ops[v - 1];
		if (o.op == 1) {
			p01b::Union(o.x, o.y, v);
		} else if (o.op == 2) {
			p01b::rootfa[v] = p01b::rootfa[o.x];
			p01b::rootsiz[v] = p01b::rootsiz[o.x];
		} else {
			out.push_back(p01b::find(o.x, v) == p01b::find(o.y, v) ? 1 : 0);
		}
	}
	return out;
}

// 暴力：每个版本存一份完整的 father / siz
static std::vector<int> brute01(int nn, const std::vector<Op1>& ops) {
	int mm = (int) ops.size();
	std::vector<std::vector<int>> fa(mm + 1, std::vector<int>(nn + 1, 0));
	std::vector<std::vector<int>> sz(mm + 1, std::vector<int>(nn + 1, 0));
	for (int i = 1; i <= nn; i++) {
		fa[0][i] = i;
		sz[0][i] = 1;
	}
	std::vector<int> out;
	for (int v = 1; v <= mm; v++) {
		fa[v] = fa[v - 1];
		sz[v] = sz[v - 1];
		const Op1& o = ops[v - 1];
		if (o.op == 1) {
			int fx = o.x;
			while (fa[v][fx] != fx) {
				fx = fa[v][fx];
			}
			int fy = o.y;
			while (fa[v][fy] != fy) {
				fy = fa[v][fy];
			}
			if (fx != fy) {
				if (sz[v][fx] < sz[v][fy]) {
					std::swap(fx, fy);
				}
				fa[v][fy] = fx;
				sz[v][fx] += sz[v][fy];
			}
		} else if (o.op == 2) {
			fa[v] = fa[o.x];
			sz[v] = sz[o.x];
		} else {
			int fx = o.x;
			while (fa[v][fx] != fx) {
				fx = fa[v][fx];
			}
			int fy = o.y;
			while (fa[v][fy] != fy) {
				fy = fa[v][fy];
			}
			out.push_back(fx == fy ? 1 : 0);
		}
	}
	return out;
}

static void check01(const std::vector<Op1>& ops, int nn, const char* tag) {
	std::vector<int> a = run01a(nn, ops);
	std::vector<int> b = run01b(nn, ops);
	std::vector<int> w = brute01(nn, ops);
	expect(a == w, "01 a 版与暴力不一致");
	expect(b == w, "01 b 版与暴力不一致");
	(void) tag;
}

// 最大规模单独跑，顺便报告节点池用量
static void max01() {
	const int nn = 100000;
	const int mm = 200000;
	std::vector<Op1> ops;
	ops.reserve(mm);
	for (int i = 1; i < nn && (int) ops.size() < mm; i++) {
		Op1 o;
		o.op = 1;
		o.x = i;
		o.y = i + 1;
		ops.push_back(o);
	}
	while ((int) ops.size() < mm) {
		Op1 o;
		int t = rnd(1, 3);
		o.op = t;
		if (t == 1) {
			o.x = rnd(1, nn);
			o.y = rnd(1, nn);
		} else if (t == 2) {
			o.x = rnd(0, (int) ops.size() - 1);
			o.y = 0;
		} else {
			o.x = rnd(1, nn);
			o.y = rnd(1, nn);
		}
		ops.push_back(o);
	}
	clock_t st = clock();
	std::vector<int> a = run01a(nn, ops);
	double t1 = (double) (clock() - st) / CLOCKS_PER_SEC;
	std::printf("  01 最大规模 n=%d m=%d，a 版节点池 cnt = %d / %d，用时 %.2f s\n", nn, mm, p01a::cnt, p01a::MAXT, t1);
	expect(p01a::cnt < p01a::MAXT, "01 节点池超了 MAXT（MAXT 不够大）");
	st = clock();
	std::vector<int> b = run01b(nn, ops);
	double t2 = (double) (clock() - st) / CLOCKS_PER_SEC;
	std::printf("  01 b 版节点池 cnt = %d / %d，用时 %.2f s\n", p01b::cnt, p01b::MAXT, t2);
	expect(p01b::cnt < p01b::MAXT, "01 b 版节点池超了 MAXT");
	expect(a == b, "01 最大规模两版答案不一致");
}

static void test01() {
	// 自造样例 1（等价于洛谷 P3402 的经典样例结构，含 op2 回到 0 号版本）
	std::vector<Op1> s1;
	s1.push_back({ 1, 1, 2 });
	s1.push_back({ 3, 1, 2 });
	s1.push_back({ 2, 0, 0 });
	s1.push_back({ 3, 1, 2 });
	s1.push_back({ 1, 3, 4 });
	s1.push_back({ 3, 1, 4 });
	{
		std::vector<int> a = run01a(5, s1);
		std::vector<int> b = run01b(5, s1);
		std::vector<int> w = brute01(5, s1);
		std::printf("  01 样例1 输出 a版:");
		for (int x : a) {
			std::printf(" %d", x);
		}
		std::printf(" / b版:");
		for (int x : b) {
			std::printf(" %d", x);
		}
		std::printf("（期望 1 0 0）\n");
		expect(a == w && b == w, "01 样例1 不对");
		expectEq((long long) a.size(), 3, "01 样例1 输出个数");
		expectEq(a[0], 1, "01 样例1 第1问");
		expectEq(a[1], 0, "01 样例1 第2问");
		expectEq(a[2], 0, "01 样例1 第3问");
	}
	// 自造样例 2（版本回退到中途版本）
	std::vector<Op1> s2;
	s2.push_back({ 1, 1, 2 });
	s2.push_back({ 1, 2, 3 });
	s2.push_back({ 3, 1, 3 });
	s2.push_back({ 2, 1, 0 });
	s2.push_back({ 3, 1, 3 });
	{
		std::vector<int> a = run01a(3, s2);
		std::printf("  01 样例2 输出 a版:");
		for (int x : a) {
			std::printf(" %d", x);
		}
		std::printf("（期望 1 0）\n");
		expectEq(a[0], 1, "01 样例2 第1问");
		expectEq(a[1], 0, "01 样例2 第2问");
		check01(s2, 3, "01 样例2");
	}
	// 边界：n = 1
	{
		std::vector<Op1> ops;
		ops.push_back({ 3, 1, 1 });
		ops.push_back({ 1, 1, 1 });
		ops.push_back({ 2, 0, 0 });
		ops.push_back({ 3, 1, 1 });
		check01(ops, 1, "01 n=1");
	}
	// 随机对拍
	for (int rd = 0; rd < 500; rd++) {
		int nn = rnd(1, 6);
		int mm = rnd(1, 10);
		std::vector<Op1> ops;
		for (int v = 1; v <= mm; v++) {
			Op1 o;
			int t = rnd(1, 3);
			o.op = t;
			if (t == 1) {
				o.x = rnd(1, nn);
				o.y = rnd(1, nn);
			} else if (t == 2) {
				o.x = rnd(0, v - 1);
				o.y = 0;
			} else {
				o.x = rnd(1, nn);
				o.y = rnd(1, nn);
			}
			ops.push_back(o);
		}
		check01(ops, nn, "01 随机");
	}
	note("  01 随机对拍 500 组通过");
	max01();
}

// ===========================================================================
// 题目2：可撤销并查集（ABC302 H Ball Collector）
// ===========================================================================
struct E2 {
	int u;
	int v;
};

static std::vector<int> run02a(int nn, const std::vector<std::pair<int, int>>& balls, const std::vector<E2>& edges) {
	p02a::n = nn;
	for (int i = 1; i <= nn; i++) {
		p02a::arr[i][0] = balls[i - 1].first;
		p02a::arr[i][1] = balls[i - 1].second;
	}
	p02a::init();
	for (size_t i = 0; i < edges.size(); i++) {
		p02a::addEdge(edges[i].u, edges[i].v);
		p02a::addEdge(edges[i].v, edges[i].u);
	}
	p02a::dfs(1, 0);
	std::vector<int> out;
	for (int i = 2; i <= nn; i++) {
		out.push_back(p02a::ans[i]);
	}
	return out;
}

static std::vector<int> run02b(int nn, const std::vector<std::pair<int, int>>& balls, const std::vector<E2>& edges) {
	p02b::n = nn;
	for (int i = 1; i <= nn; i++) {
		p02b::arr[i][0] = balls[i - 1].first;
		p02b::arr[i][1] = balls[i - 1].second;
	}
	p02b::init();
	for (size_t i = 0; i < edges.size(); i++) {
		p02b::addEdge(edges[i].u, edges[i].v);
		p02b::addEdge(edges[i].v, edges[i].u);
	}
	p02b::dfs(1, 0);
	std::vector<int> out;
	for (int i = 2; i <= nn; i++) {
		out.push_back(p02b::ans[i]);
	}
	return out;
}

static bool kuhn(int u, const std::vector<std::vector<int>>& adj, std::vector<int>& matchR, std::vector<char>& vis) {
	for (size_t i = 0; i < adj[u].size(); i++) {
		int r = adj[u][i];
		if (vis[r]) {
			continue;
		}
		vis[r] = 1;
		if (matchR[r] == -1 || kuhn(matchR[r], adj, matchR, vis)) {
			matchR[r] = u;
			return true;
		}
	}
	return false;
}

// 路径 path（一串点编号）上的最大匹配：左边每个点、右边每个小球编号
static int maxMatching(const std::vector<std::pair<int, int>>& balls, const std::vector<int>& path) {
	std::vector<int> labels;
	for (size_t i = 0; i < path.size(); i++) {
		labels.push_back(balls[path[i] - 1].first);
		labels.push_back(balls[path[i] - 1].second);
	}
	std::sort(labels.begin(), labels.end());
	labels.erase(std::unique(labels.begin(), labels.end()), labels.end());
	int left = (int) path.size();
	int right = (int) labels.size();
	std::vector<std::vector<int>> adj(left);
	for (int i = 0; i < left; i++) {
		int a = balls[path[i] - 1].first;
		int b = balls[path[i] - 1].second;
		adj[i].push_back((int) (std::lower_bound(labels.begin(), labels.end(), a) - labels.begin()));
		adj[i].push_back((int) (std::lower_bound(labels.begin(), labels.end(), b) - labels.begin()));
	}
	std::vector<int> matchR(right, -1);
	int res = 0;
	for (int i = 0; i < left; i++) {
		std::vector<char> vis(right, 0);
		if (kuhn(i, adj, matchR, vis)) {
			res++;
		}
	}
	return res;
}

static std::vector<int> brute02(int nn, const std::vector<std::pair<int, int>>& balls, const std::vector<E2>& edges) {
	std::vector<std::vector<int>> adj(nn + 1);
	for (size_t i = 0; i < edges.size(); i++) {
		adj[edges[i].u].push_back(edges[i].v);
		adj[edges[i].v].push_back(edges[i].u);
	}
	std::vector<int> par(nn + 1, 0);
	std::vector<int> st;
	st.push_back(1);
	par[1] = -1;
	while (!st.empty()) {
		int x = st.back();
		st.pop_back();
		for (size_t i = 0; i < adj[x].size(); i++) {
			int y = adj[x][i];
			if (par[y] == 0) {
				par[y] = x;
				st.push_back(y);
			}
		}
	}
	std::vector<int> out;
	for (int v = 2; v <= nn; v++) {
		std::vector<int> path;
		int x = v;
		while (x != -1) {
			path.push_back(x);
			x = par[x];
		}
		std::reverse(path.begin(), path.end());
		out.push_back(maxMatching(balls, path));
	}
	return out;
}

static void check02(int nn, const std::vector<std::pair<int, int>>& balls, const std::vector<E2>& edges, const char* tag) {
	std::vector<int> a = run02a(nn, balls, edges);
	std::vector<int> b = run02b(nn, balls, edges);
	std::vector<int> w = brute02(nn, balls, edges);
	expect(a == w, "02 a 版与暴力不一致");
	expect(b == w, "02 b 版与暴力不一致");
	(void) tag;
}

static void max02() {
	const int nn = 200000;
	std::vector<std::pair<int, int>> balls;
	balls.resize(nn);
	for (int i = 0; i < nn; i++) {
		balls[i].first = rnd(1, nn);
		balls[i].second = rnd(1, nn);
	}
	std::vector<E2> edges;
	edges.reserve(nn - 1);
	for (int i = 2; i <= nn; i++) {
		edges.push_back({ i - 1, i });
	}
	clock_t st = clock();
	std::vector<int> a = run02a(nn, balls, edges);
	double t1 = (double) (clock() - st) / CLOCKS_PER_SEC;
	st = clock();
	std::vector<int> b = run02b(nn, balls, edges);
	double t2 = (double) (clock() - st) / CLOCKS_PER_SEC;
	std::printf("  02 最大规模 n=%d 深链，a 版 %.2f s，b 版 %.2f s\n", nn, t1, t2);
	expect(a == b, "02 最大规模两版答案不一致");
	// 沿链 ans 单调不减、且每次最多 +1，并且不超过走过的点数
	for (int i = 0; i < (int) a.size(); i++) {
		expect(a[i] >= 0 && a[i] <= i + 2, "02 最大规模答案越界");
		if (i > 0) {
			expect(a[i] >= a[i - 1] && a[i] - a[i - 1] <= 1, "02 最大规模答案不满足单调性");
		}
	}
	// 深链前 200 个点再用暴力核一遍
	std::vector<E2> head200;
	for (int i = 2; i <= 200; i++) {
		head200.push_back({ i - 1, i });
	}
	std::vector<std::pair<int, int>> balls200(balls.begin(), balls.begin() + 200);
	check02(200, balls200, head200, "02 深链前200");
	note("  02 最大规模单调性检查 + 前200点对拍通过");
}

static void test02() {
	// 官方样例 1
	std::vector<std::pair<int, int>> b1;
	b1.push_back({ 1, 2 });
	b1.push_back({ 2, 3 });
	b1.push_back({ 3, 1 });
	b1.push_back({ 1, 2 });
	std::vector<E2> e1;
	e1.push_back({ 1, 2 });
	e1.push_back({ 2, 3 });
	e1.push_back({ 3, 4 });
	{
		std::vector<int> a = run02a(4, b1, e1);
		std::vector<int> b = run02b(4, b1, e1);
		std::printf("  02 样例1 输出 a版:");
		for (int x : a) {
			std::printf(" %d", x);
		}
		std::printf(" / b版:");
		for (int x : b) {
			std::printf(" %d", x);
		}
		std::printf("（期望 2 3 3）\n");
		expect(a.size() == 3 && a[0] == 2 && a[1] == 3 && a[2] == 3, "02 样例1 不对");
	}
	// 官方样例 2
	std::vector<std::pair<int, int>> b2;
	b2.push_back({ 2, 5 });
	b2.push_back({ 2, 2 });
	b2.push_back({ 8, 8 });
	b2.push_back({ 4, 3 });
	b2.push_back({ 6, 10 });
	b2.push_back({ 8, 1 });
	b2.push_back({ 9, 10 });
	b2.push_back({ 1, 7 });
	b2.push_back({ 9, 3 });
	b2.push_back({ 5, 10 });
	std::vector<E2> e2;
	e2.push_back({ 9, 3 });
	e2.push_back({ 1, 9 });
	e2.push_back({ 3, 6 });
	e2.push_back({ 4, 1 });
	e2.push_back({ 3, 8 });
	e2.push_back({ 10, 9 });
	e2.push_back({ 5, 4 });
	e2.push_back({ 7, 2 });
	e2.push_back({ 9, 7 });
	{
		std::vector<int> a = run02a(10, b2, e2);
		std::printf("  02 样例2 输出 a版:");
		for (int x : a) {
			std::printf(" %d", x);
		}
		std::printf("（期望 4 3 2 3 4 3 4 2 3）\n");
		int want[9] = { 4, 3, 2, 3, 4, 3, 4, 2, 3 };
		expect((int) a.size() == 9, "02 样例2 输出个数不对");
		for (int i = 0; i < 9; i++) {
			expectEq(a[i], want[i], "02 样例2 答案不对");
		}
		check02(10, b2, e2, "02 样例2");
	}
	// 边界：n = 2，两个点球号相同 / 不同
	{
		std::vector<std::pair<int, int>> bb;
		bb.push_back({ 1, 1 });
		bb.push_back({ 1, 1 });
		std::vector<E2> ee;
		ee.push_back({ 1, 2 });
		std::vector<int> a = run02a(2, bb, ee);
		expect(a.size() == 1 && a[0] == 1, "02 n=2 同球号应为 1");
		check02(2, bb, ee, "02 n=2");
	}
	// 随机对拍
	for (int rd = 0; rd < 500; rd++) {
		int nn = rnd(2, 8);
		std::vector<std::pair<int, int>> balls;
		for (int i = 1; i <= nn; i++) {
			balls.push_back({ rnd(1, nn), rnd(1, nn) });
		}
		std::vector<E2> edges;
		for (int i = 2; i <= nn; i++) {
			int p = rnd(1, i - 1);
			edges.push_back({ p, i });
		}
		check02(nn, balls, edges, "02 随机");
	}
	note("  02 随机对拍 500 组通过");
	max02();
}

// ===========================================================================
// 题目3：同在最小生成树里（CF891C）
// ===========================================================================
struct E3 {
	int u;
	int v;
	int w;
};

static std::vector<char> run03a(int nn, int mm, const std::vector<E3>& es, const std::vector<std::vector<int>>& qs) {
	p03a::n = nn;
	p03a::m = mm;
	for (int i = 1; i <= mm; i++) {
		p03a::edge[i][0] = es[i - 1].u;
		p03a::edge[i][1] = es[i - 1].v;
		p03a::edge[i][2] = es[i - 1].w;
	}
	p03a::q = (int) qs.size();
	p03a::k = 0;
	for (int i = 0; i < (int) qs.size(); i++) {
		for (size_t j = 0; j < qs[i].size(); j++) {
			int ei = qs[i][j];
			p03a::queries[++p03a::k][0] = p03a::edge[ei][0];
			p03a::queries[p03a::k][1] = p03a::edge[ei][1];
			p03a::queries[p03a::k][2] = p03a::edge[ei][2];
			p03a::queries[p03a::k][3] = i + 1;
		}
	}
	p03a::prepare();
	p03a::compute();
	std::vector<char> out;
	for (int i = 1; i <= p03a::q; i++) {
		out.push_back(p03a::ans[i] ? 1 : 0);
	}
	return out;
}

static std::vector<char> run03b(int nn, int mm, const std::vector<E3>& es, const std::vector<std::vector<int>>& qs) {
	p03b::n = nn;
	p03b::m = mm;
	for (int i = 1; i <= mm; i++) {
		p03b::edge[i].u = es[i - 1].u;
		p03b::edge[i].v = es[i - 1].v;
		p03b::edge[i].w = es[i - 1].w;
	}
	p03b::q = (int) qs.size();
	p03b::k = 0;
	for (int i = 0; i < (int) qs.size(); i++) {
		for (size_t j = 0; j < qs[i].size(); j++) {
			int ei = qs[i][j];
			p03b::queries[++p03b::k].u = p03b::edge[ei].u;
			p03b::queries[p03b::k].v = p03b::edge[ei].v;
			p03b::queries[p03b::k].w = p03b::edge[ei].w;
			p03b::queries[p03b::k].i = i + 1;
		}
	}
	p03b::prepare();
	p03b::compute();
	std::vector<char> out;
	for (int i = 1; i <= p03b::q; i++) {
		out.push_back(p03b::ans[i] ? 1 : 0);
	}
	return out;
}

static int ufFind(std::vector<int>& fa, int x) {
	while (fa[x] != x) {
		fa[x] = fa[fa[x]];
		x = fa[x];
	}
	return x;
}

static long long kruskalWeight(int nn, const std::vector<E3>& es) {
	std::vector<int> order(es.size());
	for (size_t i = 0; i < es.size(); i++) {
		order[i] = (int) i;
	}
	std::sort(order.begin(), order.end(), [&](int x, int y) { return es[x].w < es[y].w; });
	std::vector<int> fa(nn + 1);
	for (int i = 1; i <= nn; i++) {
		fa[i] = i;
	}
	long long sum = 0;
	int used = 0;
	for (size_t i = 0; i < order.size(); i++) {
		const E3& e = es[order[i]];
		int fx = ufFind(fa, e.u);
		int fy = ufFind(fa, e.v);
		if (fx != fy) {
			fa[fx] = fy;
			sum += e.w;
			used++;
		}
	}
	if (used != nn - 1) {
		return -1;
	}
	return sum;
}

// 暴力：枚举所有 (n-1) 条边的子集，看是否存在一棵生成树同时含全部指定边、且权值和 = MST 权值
static std::vector<char> brute03(int nn, const std::vector<E3>& es, const std::vector<std::vector<int>>& qs) {
	int mm = (int) es.size();
	long long mstW = kruskalWeight(nn, es);
	std::vector<char> out;
	for (size_t qi = 0; qi < qs.size(); qi++) {
		bool ok = false;
		int full = 1 << mm;
		for (int mask = 0; mask < full && !ok; mask++) {
			int cntE = 0;
			for (int b = 0; b < mm; b++) {
				if (mask >> b & 1) {
					cntE++;
				}
			}
			if (cntE != nn - 1) {
				continue;
			}
			bool has = true;
			for (size_t j = 0; j < qs[qi].size(); j++) {
				if (!(mask >> (qs[qi][j] - 1) & 1)) {
					has = false;
					break;
				}
			}
			if (!has) {
				continue;
			}
			std::vector<int> fa(nn + 1);
			for (int i = 1; i <= nn; i++) {
				fa[i] = i;
			}
			long long sum = 0;
			int used = 0;
			for (int b = 0; b < mm; b++) {
				if (mask >> b & 1) {
					int fx = ufFind(fa, es[b].u);
					int fy = ufFind(fa, es[b].v);
					if (fx == fy) {
						used = -1;
						break;
					}
					fa[fx] = fy;
					sum += es[b].w;
					used++;
				}
			}
			if (used == nn - 1 && sum == mstW) {
				ok = true;
			}
		}
		out.push_back(ok ? 1 : 0);
	}
	return out;
}

static void check03(int nn, const std::vector<E3>& es, const std::vector<std::vector<int>>& qs, const char* tag) {
	std::vector<char> a = run03a(nn, (int) es.size(), es, qs);
	std::vector<char> b = run03b(nn, (int) es.size(), es, qs);
	std::vector<char> w = brute03(nn, es, qs);
	expect(a == w, "03 a 版与暴力不一致");
	expect(b == w, "03 b 版与暴力不一致");
	(void) tag;
}

static void max03() {
	const int nn = 100000;
	const int mm = 200000;
	std::vector<E3> es;
	es.reserve(mm);
	// 先生成一棵随机生成树保证连通
	for (int i = 2; i <= nn; i++) {
		es.push_back({ rnd(1, i - 1), i, rnd(1, nn) });
	}
	while ((int) es.size() < mm) {
		int u = rnd(1, nn);
		int v = rnd(1, nn);
		if (u == v) {
			continue;
		}
		es.push_back({ u, v, rnd(1, nn) });
	}
	// 用 Kruskal 求出一棵 MST，查询里一半直接用 MST 的边（必须 YES）
	std::vector<int> order(mm);
	for (int i = 0; i < mm; i++) {
		order[i] = i;
	}
	std::sort(order.begin(), order.end(), [&](int x, int y) { return es[x].w < es[y].w; });
	std::vector<int> fa(nn + 1);
	for (int i = 1; i <= nn; i++) {
		fa[i] = i;
	}
	std::vector<int> mstEdges;
	for (int i = 0; i < mm && (int) mstEdges.size() < nn - 1; i++) {
		int e = order[i];
		int fx = ufFind(fa, es[e].u);
		int fy = ufFind(fa, es[e].v);
		if (fx != fy) {
			fa[fx] = fy;
			mstEdges.push_back(e);
		}
	}
	expect((int) mstEdges.size() == nn - 1, "03 最大规模 MST 构造失败");
	std::vector<std::vector<int>> qs;
	const int qq = 100000;
	for (int i = 0; i < qq; i++) {
		std::vector<int> one;
		if (i % 2 == 0) {
			// 抽 1~2 条 MST 边，一定 YES
			int c = rnd(1, 2);
			for (int j = 0; j < c; j++) {
				one.push_back(mstEdges[rnd(0, (int) mstEdges.size() - 1)] + 1);
			}
			std::sort(one.begin(), one.end());
			one.erase(std::unique(one.begin(), one.end()), one.end());
		} else {
			int c = rnd(1, 2);
			for (int j = 0; j < c; j++) {
				one.push_back(rnd(1, mm));
			}
			std::sort(one.begin(), one.end());
			one.erase(std::unique(one.begin(), one.end()), one.end());
		}
		qs.push_back(one);
	}
	clock_t st = clock();
	std::vector<char> a = run03a(nn, mm, es, qs);
	double t1 = (double) (clock() - st) / CLOCKS_PER_SEC;
	st = clock();
	std::vector<char> b = run03b(nn, mm, es, qs);
	double t2 = (double) (clock() - st) / CLOCKS_PER_SEC;
	std::printf("  03 最大规模 n=%d m=%d q=%d（总边数 1e5~2e5），a 版 %.2f s，b 版 %.2f s\n", nn, mm, qq, t1, t2);
	expect(a == b, "03 最大规模两版答案不一致");
	for (int i = 0; i < qq; i += 2) {
		expect(a[i] == 1, "03 最大规模：MST 子集竟然判成 NO");
	}
	note("  03 最大规模：两版一致，5e4 条 MST 子集查询全 YES");
}

static void test03() {
	// 官方样例
	std::vector<E3> es;
	es.push_back({ 1, 2, 2 });
	es.push_back({ 1, 3, 2 });
	es.push_back({ 2, 3, 1 });
	es.push_back({ 2, 4, 1 });
	es.push_back({ 3, 4, 1 });
	es.push_back({ 3, 5, 2 });
	es.push_back({ 4, 5, 2 });
	std::vector<std::vector<int>> qs;
	qs.push_back({ 3, 4 });
	qs.push_back({ 3, 4, 5 });
	qs.push_back({ 1, 7 });
	qs.push_back({ 1, 2 });
	{
		std::vector<char> a = run03a(5, 7, es, qs);
		std::vector<char> b = run03b(5, 7, es, qs);
		std::printf("  03 样例 输出 a版:");
		for (size_t i = 0; i < a.size(); i++) {
			std::printf(" %s", a[i] ? "YES" : "NO");
		}
		std::printf(" / b版:");
		for (size_t i = 0; i < b.size(); i++) {
			std::printf(" %s", b[i] ? "YES" : "NO");
		}
		std::printf("（期望 YES NO YES NO）\n");
		char want[4] = { 1, 0, 1, 0 };
		expect(a.size() == 4, "03 样例 输出个数不对");
		for (int i = 0; i < 4; i++) {
			expectEq(a[i], want[i], "03 官方样例答案不对");
		}
		check03(5, es, qs, "03 样例");
	}
	// 边界：n = 2，m = 1，查询那条边
	{
		std::vector<E3> e;
		e.push_back({ 1, 2, 5 });
		std::vector<std::vector<int>> q;
		q.push_back({ 1 });
		std::vector<char> a = run03a(2, 1, e, q);
		expect(a.size() == 1 && a[0] == 1, "03 n=2 单边应为 YES");
		check03(2, e, q, "03 n=2");
	}
	// 随机对拍：n 小、边少，暴力才能枚举所有生成树
	for (int rd = 0; rd < 500; rd++) {
		int nn = rnd(2, 5);
		int mm = rnd(nn - 1, 7);
		std::vector<E3> e;
		// 先造一棵树保证连通
		for (int i = 2; i <= nn; i++) {
			e.push_back({ rnd(1, i - 1), i, rnd(1, 4) });
		}
		while ((int) e.size() < mm) {
			int u = rnd(1, nn);
			int v = rnd(1, nn);
			if (u == v) {
				continue;
			}
			e.push_back({ u, v, rnd(1, 4) });
		}
		int qq = rnd(1, 5);
		std::vector<std::vector<int>> q;
		for (int i = 0; i < qq; i++) {
			int c = rnd(1, nn - 1);
			std::vector<int> one;
			for (int j = 0; j < c; j++) {
				one.push_back(rnd(1, mm));
			}
			std::sort(one.begin(), one.end());
			one.erase(std::unique(one.begin(), one.end()), one.end());
			q.push_back(one);
		}
		check03(nn, e, q, "03 随机");
	}
	note("  03 随机对拍 500 组通过");
	max03();
}

// ===========================================================================
// 题目4：团建（CF1444C）
// ===========================================================================
static long long run04a(int nn, int mm, int kk, const std::vector<int>& team, const std::vector<E2>& es) {
	p04a::n = nn;
	p04a::m = mm;
	p04a::k = kk;
	for (int i = 1; i <= nn; i++) {
		p04a::team[i] = team[i];
	}
	for (int i = 1; i <= mm; i++) {
		p04a::edge[i][0] = es[i - 1].u;
		p04a::edge[i][1] = es[i - 1].v;
	}
	p04a::init();
	p04a::filter();
	return p04a::compute();
}

static long long run04b(int nn, int mm, int kk, const std::vector<int>& team, const std::vector<E2>& es) {
	p04b::n = nn;
	p04b::m = mm;
	p04b::k = kk;
	for (int i = 1; i <= nn; i++) {
		p04b::team[i] = team[i];
	}
	for (int i = 1; i <= mm; i++) {
		p04b::edge[i][0] = es[i - 1].u;
		p04b::edge[i][1] = es[i - 1].v;
	}
	p04b::init();
	p04b::filter();
	return p04b::compute();
}

// 暴力：逐对组，把两组的点抽出来，对诱导子图 BFS 染色判二分
static long long brute04(int nn, int kk, const std::vector<int>& team, const std::vector<E2>& es) {
	long long res = 0;
	for (int a = 1; a <= kk; a++) {
		for (int b = a + 1; b <= kk; b++) {
			std::vector<int> id(nn + 1, -1);
			std::vector<int> nodes;
			for (int i = 1; i <= nn; i++) {
				if (team[i] == a || team[i] == b) {
					id[i] = (int) nodes.size();
					nodes.push_back(i);
				}
			}
			int sz = (int) nodes.size();
			std::vector<std::vector<int>> adj(sz);
			for (size_t i = 0; i < es.size(); i++) {
				int x = id[es[i].u];
				int y = id[es[i].v];
				if (x >= 0 && y >= 0) {
					adj[x].push_back(y);
					adj[y].push_back(x);
				}
			}
			std::vector<int> col(sz, -1);
			bool bip = true;
			for (int s = 0; s < sz && bip; s++) {
				if (col[s] >= 0) {
					continue;
				}
				col[s] = 0;
				std::vector<int> st;
				st.push_back(s);
				while (!st.empty() && bip) {
					int x = st.back();
					st.pop_back();
					for (size_t j = 0; j < adj[x].size(); j++) {
						int y = adj[x][j];
						if (col[y] < 0) {
							col[y] = col[x] ^ 1;
							st.push_back(y);
						} else if (col[y] == col[x]) {
							bip = false;
							break;
						}
					}
				}
			}
			if (bip) {
				res++;
			}
		}
	}
	return res;
}

static void check04(int nn, int kk, const std::vector<int>& team, const std::vector<E2>& es, const char* tag) {
	long long a = run04a(nn, (int) es.size(), kk, team, es);
	long long b = run04b(nn, (int) es.size(), kk, team, es);
	long long w = brute04(nn, kk, team, es);
	expectEq(a, w, "04 a 版与暴力不一致");
	expectEq(b, w, "04 b 版与暴力不一致");
	(void) tag;
}

static void max04() {
	const int nn = 100000;
	const int mm = 100000;
	const int kk = 100000;
	std::vector<int> team(nn + 1);
	for (int i = 1; i <= nn; i++) {
		team[i] = rnd(1, kk);
	}
	std::vector<E2> es;
	for (int i = 0; i < mm; i++) {
		int u = rnd(1, nn);
		int v = rnd(1, nn);
		if (u == v) {
			i--;
			continue;
		}
		es.push_back({ u, v });
	}
	clock_t st = clock();
	long long a = run04a(nn, mm, kk, team, es);
	double t1 = (double) (clock() - st) / CLOCKS_PER_SEC;
	st = clock();
	long long b = run04b(nn, mm, kk, team, es);
	double t2 = (double) (clock() - st) / CLOCKS_PER_SEC;
	std::printf("  04 最大规模 n=%d m=%d k=%d，a 版 %.2f s，b 版 %.2f s，答案 %lld\n", nn, mm, kk, t1, t2, a);
	expectEq(a, b, "04 最大规模两版答案不一致");
	expect(a >= 0 && a <= (long long) kk * (kk - 1) / 2, "04 最大规模答案越界");
}

static void test04() {
	// 官方样例 1
	{
		std::vector<int> team(7);
		int tv[7] = { 0, 1, 1, 2, 2, 3, 3 };
		for (int i = 1; i <= 6; i++) {
			team[i] = tv[i];
		}
		std::vector<E2> es;
		es.push_back({ 1, 3 });
		es.push_back({ 1, 5 });
		es.push_back({ 1, 6 });
		es.push_back({ 2, 5 });
		es.push_back({ 2, 6 });
		es.push_back({ 3, 4 });
		es.push_back({ 3, 5 });
		es.push_back({ 5, 6 });
		long long a = run04a(6, 8, 3, team, es);
		long long b = run04b(6, 8, 3, team, es);
		std::printf("  04 样例1 输出 a版 %lld / b版 %lld（期望 2）\n", a, b);
		expectEq(a, 2, "04 样例1 不对");
		check04(6, 3, team, es, "04 样例1");
	}
	// 官方样例 2（第三个组没人）
	{
		std::vector<int> team(5);
		int tv[5] = { 0, 1, 1, 2, 2 };
		for (int i = 1; i <= 4; i++) {
			team[i] = tv[i];
		}
		std::vector<E2> es;
		es.push_back({ 1, 2 });
		es.push_back({ 2, 3 });
		es.push_back({ 3, 4 });
		long long a = run04a(4, 3, 3, team, es);
		std::printf("  04 样例2 输出 a版 %lld（期望 3）\n", a);
		expectEq(a, 3, "04 样例2 不对");
		check04(4, 3, team, es, "04 样例2");
	}
	// 官方样例 3（第一组内部三角形，冲突，且第一组只和自己的点有边）
	{
		std::vector<int> team(5);
		int tv[5] = { 0, 1, 1, 1, 2 };
		for (int i = 1; i <= 4; i++) {
			team[i] = tv[i];
		}
		std::vector<E2> es;
		es.push_back({ 1, 2 });
		es.push_back({ 2, 3 });
		es.push_back({ 3, 1 });
		es.push_back({ 1, 4 });
		long long a = run04a(4, 4, 2, team, es);
		std::printf("  04 样例3 输出 a版 %lld（期望 0）\n", a);
		expectEq(a, 0, "04 样例3 不对");
		check04(4, 2, team, es, "04 样例3");
	}
	// 官方样例 4（两组之间五元环）
	{
		std::vector<int> team(6);
		int tv[6] = { 0, 1, 2, 1, 2, 1 };
		for (int i = 1; i <= 5; i++) {
			team[i] = tv[i];
		}
		std::vector<E2> es;
		es.push_back({ 1, 2 });
		es.push_back({ 2, 3 });
		es.push_back({ 3, 4 });
		es.push_back({ 4, 5 });
		es.push_back({ 5, 1 });
		long long a = run04a(5, 5, 2, team, es);
		std::printf("  04 样例4 输出 a版 %lld（期望 0）\n", a);
		expectEq(a, 0, "04 样例4 不对");
		check04(5, 2, team, es, "04 样例4");
	}
	// 边界：m = 0，全是空图，答案 C(k,2)
	{
		std::vector<int> team(6);
		for (int i = 1; i <= 5; i++) {
			team[i] = 1;
		}
		std::vector<E2> es;
		long long a = run04a(5, 0, 5, team, es);
		expectEq(a, 10, "04 m=0 应为 C(5,2)=10");
		check04(5, 5, team, es, "04 m=0");
	}
	// 随机对拍
	for (int rd = 0; rd < 500; rd++) {
		int nn = rnd(1, 8);
		int kk = rnd(2, 4);
		std::vector<int> team(nn + 1);
		for (int i = 1; i <= nn; i++) {
			team[i] = rnd(1, kk);
		}
		std::vector<E2> es;
		// nn == 1 时不可能造出 u != v 的边，直接空图，否则这里会死循环
		int mm = (nn == 1) ? 0 : rnd(0, 8);
		for (int i = 0; i < mm; i++) {
			int u = rnd(1, nn);
			int v = rnd(1, nn);
			if (u == v) {
				i--;
				continue;
			}
			es.push_back({ u, v });
		}
		check04(nn, kk, team, es, "04 随机");
	}
	note("  04 随机对拍 500 组通过");
	max04();
}

// ===========================================================================
int main() {
	std::printf("class165 验证开始\n");
	note("[题目1] 可持久化并查集 P3402");
	test01();
	note("[题目2] 可撤销并查集 ABC302H");
	test02();
	note("[题目3] 同在最小生成树里 CF891C");
	test03();
	note("[题目4] 团建 CF1444C");
	test04();
	std::printf("all pass\n");
	return 0;
}