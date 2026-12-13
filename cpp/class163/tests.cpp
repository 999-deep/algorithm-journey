// class163 的进程内测试与对拍
// 思路：把要测的几份 cpp 用 #define NO_MAIN 包进各自的 namespace 里直接 include，
// 然后在本文件里写暴力算法，随机造小数据，把「库里函数的输出」和「暴力的输出」逐项比对。
// 标准头先在本文件顶部全部包含一遍，这样被 include 进来的 cpp 里的 #include 会被
// 头文件保护开关挡掉，不会在 namespace 里重复展开标准库。
//
// 覆盖：Code01_DsuOnTree1、Code02_ColorBanlance2、Code03_LomsatGelral1、Code07_Forest1
// （另外 12 份的验证走 bin\check.py 的进程级差分测试，见 class163.md）
//
// 编译：
//   g++ -std=c++17 -O2 -Wall -Wextra -Wl,--stack,268435456 -o bin\tests.exe tests.cpp

// 先把所有标准头引一遍：这样后面 namespace 里 #include 进来的 cpp，
// 其文件头的 #include 会被头保护开关挡成空操作，不会在 namespace 内展开 std
#include <bits/stdc++.h>

#define NO_MAIN
namespace c01 {
#include "Code01_DsuOnTree1.cpp"
}
namespace c02 {
#include "Code02_ColorBanlance2.cpp"
}
namespace c03 {
#include "Code03_LomsatGelral1.cpp"
}
namespace c07 {
#include "Code07_Forest1.cpp"
}

static int gFail = 0;
static int gTotal = 0;

static void check(bool ok, const char* what, int seed) {
	++gTotal;
	if (!ok) {
		++gFail;
		std::printf("  [FAIL] %s  (seed=%d)\n", what, seed);
	}
}

// ---------- 暴力工具 ----------
// 邻接表（无向），用 vector 存，节点 1..n
// 另外提供「以某个点为根」定向下（par / 儿子表），暴力求子树必须用定向后的儿子表，
// 否则从 u 出发绕开会顺着父边走到整棵树上去，统计出来的不是子树
struct Graph {
	int n;
	std::vector<std::vector<int>> adj;
	std::vector<std::vector<int>> ch;
	std::vector<int> par;
	explicit Graph(int n_ = 0) : n(n_), adj(n_ + 1), ch(n_ + 1), par(n_ + 1, 0) {}
	void add(int u, int v) {
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	void rootAt(int r) {
		std::fill(par.begin(), par.end(), 0);
		for (int i = 0; i <= n; i++) ch[i].clear();
		std::vector<int> st;
		st.push_back(r);
		par[r] = -1;
		for (size_t h = 0; h < st.size(); h++) {
			int u = st[h];
			for (int v : adj[u]) {
				if (v != par[u]) {
					par[v] = u;
					ch[u].push_back(v);
					st.push_back(v);
				}
			}
		}
	}
	// 只沿儿子边走：真正的子树
	void collect(int u, std::vector<int>& out) const {
		out.push_back(u);
		for (int v : ch[u]) {
			collect(v, out);
		}
	}
};

// 01：子树颜色种数
static void test01(int seed) {
	std::mt19937 rng(seed);
	int n = 1 + (int) (rng() % 12);
	int colorMax = 1 + (int) (rng() % 4);
	std::vector<int> col(n + 1);
	for (int i = 1; i <= n; i++) {
		col[i] = 1 + (int) (rng() % colorMax);
	}
	Graph g(n);
	std::vector<std::pair<int, int>> edges;
	for (int i = 2; i <= n; i++) {
		int f = 1 + (int) (rng() % (i - 1));
		edges.push_back({f, i});
		g.add(f, i);
	}
	int m = 1 + (int) (rng() % 8);
	std::vector<int> qs(m + 1);
	for (int i = 1; i <= m; i++) {
		qs[i] = 1 + (int) (rng() % n);
	}

	c01::n = n;
	c01::init();
	for (auto& e : edges) {
		c01::addEdge(e.first, e.second);
		c01::addEdge(e.second, e.first);
	}
	for (int i = 1; i <= n; i++) {
		c01::arr[i] = col[i];
	}
	c01::dfs1(1, 0);
	c01::dfs2(1, 0);

	g.rootAt(1);
	for (int i = 1; i <= m; i++) {
		int u = qs[i];
		std::vector<int> nodes;
		g.collect(u, nodes);
		bool seen[64] = {};
		int distinct = 0;
		for (int v : nodes) {
			if (!seen[col[v]]) {
				seen[col[v]] = true;
				distinct++;
			}
		}
		check(c01::ans[u] == distinct, "Code01 distinct colors", seed);
	}
}

// 02：颜色平衡树
static void test02(int seed) {
	std::mt19937 rng(seed);
	int n = 1 + (int) (rng() % 12);
	int colorMax = 1 + (int) (rng() % 4);
	std::vector<int> col(n + 1);
	std::vector<int> father(n + 1);
	for (int i = 1; i <= n; i++) {
		col[i] = 1 + (int) (rng() % colorMax);
		father[i] = (i == 1) ? 0 : 1 + (int) (rng() % (i - 1));
	}
	Graph g(n);
	for (int i = 2; i <= n; i++) {
		g.add(father[i], i);
	}
	g.rootAt(1);

	c02::n = n;
	c02::init();
	for (int i = 1; i <= n; i++) {
		c02::color[i] = col[i];
		if (i != 1) {
			c02::addEdge(father[i], i);
		}
	}
	c02::dfs1(1);
	c02::dfs2(1, 0);

	int expect = 0;
	for (int u = 1; u <= n; u++) {
		std::vector<int> nodes;
		g.collect(u, nodes);
		std::map<int, int> cnt;
		for (int v : nodes) {
			cnt[col[v]]++;
		}
		bool balanced = true;
		int first = cnt.begin()->second;
		for (auto& kv : cnt) {
			if (kv.second != first) {
				balanced = false;
			}
		}
		if (balanced) {
			expect++;
		}
	}
	check(c02::ans == expect, "Code02 balanced subtrees", seed);
}

// 03：主导颜色累加和
static void test03(int seed) {
	std::mt19937 rng(seed);
	int n = 1 + (int) (rng() % 12);
	int colorMax = 1 + (int) (rng() % 5);
	std::vector<int> col(n + 1);
	for (int i = 1; i <= n; i++) {
		col[i] = 1 + (int) (rng() % colorMax);
	}
	Graph g(n);
	std::vector<std::pair<int, int>> edges;
	for (int i = 2; i <= n; i++) {
		int f = 1 + (int) (rng() % (i - 1));
		edges.push_back({f, i});
		g.add(f, i);
	}

	c03::n = n;
	c03::init();
	for (int i = 1; i <= n; i++) {
		c03::color[i] = col[i];
	}
	for (auto& e : edges) {
		c03::addEdge(e.first, e.second);
		c03::addEdge(e.second, e.first);
	}
	c03::dfs1(1, 0);
	c03::dfs2(1, 0);

	g.rootAt(1);
	for (int u = 1; u <= n; u++) {
		std::vector<int> nodes;
		g.collect(u, nodes);
		std::map<int, int> cnt;
		for (int v : nodes) {
			cnt[col[v]]++;
		}
		int mx = 0;
		for (auto& kv : cnt) {
			mx = std::max(mx, kv.second);
		}
		long long expect = 0;
		for (auto& kv : cnt) {
			if (kv.second == mx) {
				expect += kv.first;
			}
		}
		check(c03::ans[u] == expect, "Code03 lomsat sum", seed);
	}
}

// 07：森林，路径第 k 小，强制在线
static void test07(int seed) {
	std::mt19937 rng(seed);
	int n = 1 + (int) (rng() % 12);
	int wMax = 1 + (int) (rng() % 9);
	std::vector<int> w(n + 1);
	for (int i = 1; i <= n; i++) {
		w[i] = (int) (rng() % wMax);
	}
	// 用并查集随机造森林
	struct Dsu {
		std::vector<int> p;
		explicit Dsu(int n_) : p(n_ + 1) {
			for (int i = 0; i <= n_; i++) p[i] = i;
		}
		int find(int x) {
			while (p[x] != x) {
				p[x] = p[p[x]];
				x = p[x];
			}
			return x;
		}
		bool merge(int a, int b) {
			a = find(a);
			b = find(b);
			if (a == b) return false;
			p[a] = b;
			return true;
		}
	};
	Dsu dsu(n);
	std::vector<std::vector<int>> adj(n + 1);
	std::vector<std::pair<int, int>> initEdges;
	int m = (int) (rng() % (n)); // 最多 n-1 条
	for (int tries = 0; tries < 4 * (m + 1);) {
		if ((int) initEdges.size() >= m) break;
		tries++;
		int u = 1 + (int) (rng() % n);
		int v = 1 + (int) (rng() % n);
		if (u == v) continue;
		if (dsu.merge(u, v)) {
			initEdges.push_back({u, v});
			adj[u].push_back(v);
			adj[v].push_back(u);
		}
	}

	c07::n = n;
	c07::init();
	for (int i = 1; i <= n; i++) {
		c07::arr[i] = w[i];
	}
	for (auto& e : initEdges) {
		c07::addEdge(e.first, e.second);
		c07::addEdge(e.second, e.first);
	}
	c07::prepare();

	// 暴力：BFS 求路径
	auto pathOf = [&](int x, int y, std::vector<int>& path) {
		std::vector<int> par(n + 1, 0);
		std::vector<int> vis(n + 1, 0);
		std::vector<int> st;
		st.push_back(x);
		vis[x] = 1;
		par[x] = 0;
		for (size_t h = 0; h < st.size(); h++) {
			int u = st[h];
			for (int v : adj[u]) {
				if (!vis[v]) {
					vis[v] = 1;
					par[v] = u;
					st.push_back(v);
				}
			}
		}
		if (!vis[y]) return false;
		path.clear();
		for (int v = y; v != 0; v = par[v]) {
			path.push_back(v);
			if (v == x) break;
		}
		return path.back() == x;
	};

	int lastAns = 0;
	int t = 1 + (int) (rng() % 10);
	for (int i = 1; i <= t; i++) {
		bool doQuery = (rng() % 3) != 0;
		if (doQuery) {
			int x = 1 + (int) (rng() % n);
			int y = 1 + (int) (rng() % n);
			std::vector<int> path;
			if (dsu.find(x) != dsu.find(y) || !pathOf(x, y, path)) {
				--i;
				continue;
			}
			int len = (int) path.size();
			int k = 1 + (int) (rng() % len);
			std::vector<int> vals;
			for (int v : path) vals.push_back(w[v]);
			std::sort(vals.begin(), vals.end());
			int expect = vals[k - 1];
			int got = c07::queryKth(x, y, k);
			if (got != expect) {
				std::printf("  [FAIL] Code07 kth: got=%d expect=%d (x=%d y=%d k=%d seed=%d)\n",
						got, expect, x, y, k, seed);
				gFail++;
			}
			gTotal++;
			lastAns = got;
			(void) lastAns;
		} else {
			// 找一对不在同一棵树的点，连起来
			int x = 1 + (int) (rng() % n);
			int y = 1 + (int) (rng() % n);
			if (dsu.find(x) == dsu.find(y)) {
				--i;
				continue;
			}
			dsu.merge(x, y);
			adj[x].push_back(y);
			adj[y].push_back(x);
			c07::connect(x, y);
			// 连完之后必然联通
			std::vector<int> path;
			if (!pathOf(x, y, path)) {
				check(false, "Code07 connect联通性", seed);
			}
		}
	}
}

int main() {
	std::printf("== class163 进程内测试与对拍 ==\n");
	int rounds = 300;
	for (int s = 1; s <= rounds; s++) {
		test01(s);
		test02(s);
		test03(s);
		test07(s);
	}
	std::printf("随机小数据对拍：%d 个用例组 × %d 轮，%d 项检查，失败 %d 项\n",
			rounds, rounds, gTotal, gFail);

	// 边界：n = 1
	{
		c01::n = 1;
		c01::init();
		c01::arr[1] = 7;
		c01::dfs1(1, 0);
		c01::dfs2(1, 0);
		check(c01::ans[1] == 1, "Code01 n=1", 0);

		c02::n = 1;
		c02::init();
		c02::color[1] = 3;
		c02::dfs1(1);
		c02::dfs2(1, 0);
		check(c02::ans == 1, "Code02 n=1", 0);

		c03::n = 1;
		c03::init();
		c03::color[1] = 5;
		c03::dfs1(1, 0);
		c03::dfs2(1, 0);
		check(c03::ans[1] == 5, "Code03 n=1", 0);

		c07::n = 1;
		c07::init();
		c07::arr[1] = 42;
		c07::prepare();
		check(c07::queryKth(1, 1, 1) == 42, "Code07 n=1", 0);
	}

	// 边界：同色链（Code01 全同色 = 1，Code03 = 颜色值本身）
	{
		int n = 8;
		c01::n = n;
		c01::init();
		for (int i = 2; i <= n; i++) {
			c01::addEdge(i - 1, i);
			c01::addEdge(i, i - 1);
		}
		for (int i = 1; i <= n; i++) c01::arr[i] = 9;
		c01::dfs1(1, 0);
		c01::dfs2(1, 0);
		for (int i = 1; i <= n; i++) {
			check(c01::ans[i] == 1, "Code01 同色链", i);
		}

		c03::n = n;
		c03::init();
		for (int i = 2; i <= n; i++) {
			c03::addEdge(i - 1, i);
			c03::addEdge(i, i - 1);
		}
		for (int i = 1; i <= n; i++) c03::color[i] = 4;
		c03::dfs1(1, 0);
		c03::dfs2(1, 0);
		for (int i = 1; i <= n; i++) {
			check(c03::ans[i] == 4, "Code03 同色链", i);
		}
	}

	// 边界：Code07 一条链、值全相同、问最远两个点
	{
		int n = 30;
		c07::n = n;
		c07::init();
		for (int i = 1; i <= n; i++) c07::arr[i] = 100;
		for (int i = 2; i <= n; i++) {
			c07::addEdge(i - 1, i);
			c07::addEdge(i, i - 1);
		}
		c07::prepare();
		check(c07::queryKth(1, n, 1) == 100, "Code07 长链最小", 0);
		check(c07::queryKth(1, n, n) == 100, "Code07 长链最大", 0);
		check(c07::queryKth(15, 16, 2) == 100, "Code07 相邻两点", 0);
	}

	// 节点池实测（题目7）：8 万点随机权值链，看可持久化线段树实际吃了多少节点
	{
		int n = 80000;
		std::mt19937 rng(20260101u);
		c07::n = n;
		c07::init();
		for (int i = 1; i <= n; i++) {
			c07::arr[i] = (int) (rng() % 1000000000u);
		}
		for (int i = 2; i <= n; i++) {
			c07::addEdge(i - 1, i);
			c07::addEdge(i, i - 1);
		}
		c07::prepare();
		std::printf("节点池实测（题目7，n=%d 链）：cntt=%d / MAXT=%d，diff=%d\n",
				n, c07::cntt, c07::MAXT, c07::diff);
		long long seg = 3LL * c07::MAXT * sizeof(int);
		long long all = seg + (long long) (c07::MAXN * (4 + 4 + 4 + 4 + 4 + 4 + 4) ) ;
		std::printf("  线段树三数组 %.1f MB，整个程序静态数组粗算约 %.1f MB\n",
				seg / 1048576.0, all / 1048576.0);
	}

	std::printf("总检查项 %d，失败 %d 项\n", gTotal, gFail);
	if (gFail == 0) {
		std::printf("ALL PASS\n");
		return 0;
	}
	return 1;
}