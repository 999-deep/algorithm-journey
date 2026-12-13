// class162 随机对拍 & 边界测试
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wl,--stack,268435456 tests.cpp -o tests
//
// 说明：
// 1）用 #define NO_MAIN 屏蔽每个实现文件的 main，再把实现文件包进 namespace，
//    这样 14 个文件里同名的全局变量（head、nxt、to、n、init、dfs1...）互不冲突
// 2）每个题都拿「暴力解」对拍：...1.cpp 是迭代版 + 手写 ReaderWriter，...2.cpp 是递归版 + cin/cout，
//    两版都必须和暴力解一致，顺便验证「迭代版和递归版等价」
// 3）另外有若干大数据/边界：长链、菊花图、n=1，用闭式答案或结构性结论校验
// 4）namespace 名字不能当值传参，所以每种「跑一遍某版本」的动作写成宏

#define NO_MAIN

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
#include <queue>
#include <utility>

namespace p01x {
#include "Code01_GrassPlanting1.cpp"
}
namespace p01y {
#include "Code01_GrassPlanting2.cpp"
}
namespace p02x {
#include "Code02_NationalTour1.cpp"
}
namespace p02y {
#include "Code02_NationalTour2.cpp"
}
namespace p03x {
#include "Code03_UnderMoon1.cpp"
}
namespace p03y {
#include "Code03_UnderMoon2.cpp"
}
namespace p04x {
#include "Code04_TreeKthAncestor1.cpp"
}
namespace p04y {
#include "Code04_TreeKthAncestor2.cpp"
}
namespace p05x {
#include "Code05_Walkthrough1.cpp"
}
namespace p05y {
#include "Code05_Walkthrough2.cpp"
}
namespace p06x {
#include "Code06_DominantIndices1.cpp"
}
namespace p06y {
#include "Code06_DominantIndices2.cpp"
}
namespace p07x {
#include "Code07_HotHotels1.cpp"
}
namespace p07y {
#include "Code07_HotHotels2.cpp"
}

using namespace std;

static int totalCase = 0;
static int failCase = 0;

static void report(const char* tag, bool ok) {
	totalCase++;
	if (!ok) {
		failCase++;
		cout << "[FAIL] " << tag << "\n";
	} else {
		cout << "[ok] " << tag << "\n";
	}
}

// 随机树：节点 1..n，第 i 个点挂在 [1, i-1] 里随机一个点上；边序随机打乱（父子方向不变）
static vector<pair<int, int>> genTree(int n, mt19937& rng) {
	vector<pair<int, int>> es;
	for (int i = 2; i <= n; i++) {
		int p = (int) (rng() % (unsigned) (i - 1)) + 1;
		es.push_back({p, i});
	}
	shuffle(es.begin(), es.end(), rng);
	return es;
}

// 暴力工具：固定结构 + 可修改边权，给出 x 到 y 经过的边编号序列
struct Brute {
	int n;
	vector<vector<pair<int, int>>> g;
	vector<int> w;

	void build(int n_, const vector<pair<int, int>>& es, const vector<int>& ws) {
		n = n_;
		g.assign(n + 1, vector<pair<int, int>>());
		w.assign(n + 1, 0);
		for (int i = 0; i < (int) es.size(); i++) {
			int u = es[i].first, v = es[i].second;
			g[u].push_back({v, i + 1});
			g[v].push_back({u, i + 1});
			w[i + 1] = ws[i];
		}
	}

	vector<int> edgePath(int x, int y) {
		vector<int> par(n + 1, 0), pe(n + 1, 0);
		vector<char> vis(n + 1, 0);
		queue<int> q;
		q.push(x);
		vis[x] = 1;
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			for (auto& e : g[u]) {
				if (!vis[e.first]) {
					vis[e.first] = 1;
					par[e.first] = u;
					pe[e.first] = e.second;
					q.push(e.first);
				}
			}
		}
		vector<int> ids;
		for (int cur = y; cur != x; cur = par[cur]) {
			ids.push_back(pe[cur]);
		}
		return ids;
	}
};

// ================== 01 P3038 种草：路径加 1、查询相邻两点边权 ==================
// 注意两版的清空/建图接口一致（n、init、addEdge、pathAdd、edgeQuery），只是 dfs 入口不同
#define RUN01(M, START, OUT) \
	do { \
		M::n = n; \
		M::init(); \
		for (size_t ii = 0; ii < es.size(); ii++) { \
			M::addEdge(es[ii].first, es[ii].second); \
			M::addEdge(es[ii].second, es[ii].first); \
		} \
		(START)(); \
		(OUT).clear(); \
		for (size_t ii = 0; ii < ops01.size(); ii++) { \
			if (ops01[ii].t == 'P') { \
				M::pathAdd(ops01[ii].x, ops01[ii].y, 1); \
			} else { \
				(OUT).push_back(M::edgeQuery(ops01[ii].x, ops01[ii].y)); \
			} \
		} \
	} while (0)

struct Op01 {
	char t;
	int x, y;
};

static void test01() {
	mt19937 rng(16201);
	bool ok = true;
	for (int t = 0; t < 300 && ok; t++) {
		int n = (int) (rng() % 9) + 2;
		vector<pair<int, int>> es = genTree(n, rng);
		vector<int> ws(n - 1, 0);
		Brute br;
		br.build(n, es, ws);

		int m = (int) (rng() % 12) + 1;
		vector<Op01> ops01;
		vector<int> want;
		for (int i = 0; i < m; i++) {
			if (rng() % 100 < 60) {
				int x = (int) (rng() % (unsigned) n) + 1;
				int y = (int) (rng() % (unsigned) n) + 1;
				if (x == y) {
					y = x % n + 1;
				}
				ops01.push_back({'P', x, y});
				for (int id : br.edgePath(x, y)) {
					br.w[id]++;
				}
			} else {
				auto& e = es[rng() % (unsigned) es.size()];
				ops01.push_back({'Q', e.first, e.second});
				want.push_back(br.w[br.edgePath(e.first, e.second)[0]]);
			}
		}

		vector<int> got1, got2;
		RUN01(p01x, []() {
			p01x::dfs3();
			p01x::dfs4();
		}, got1);
		RUN01(p01y, []() {
			p01y::dfs1(1, 0);
			p01y::dfs2(1, 1);
		}, got2);
		if (got1 != want || got2 != want) {
			ok = false;
		}
	}
	report("01 种草 随机对拍 300 组", ok);
}

// ================== 02 P1505 国家集训队旅游 ==================
struct Op02 {
	int t; // 0=C 1=N 2=SUM 3=MAX 4=MIN
	int a, b;
};

#define RUN02(M, OUT) \
	do { \
		M::n = n; \
		M::init(); \
		for (int ii = 1; ii < n; ii++) { \
			M::arr[ii][0] = es[ii - 1].first; \
			M::arr[ii][1] = es[ii - 1].second; \
			M::arr[ii][2] = ws[ii - 1]; \
		} \
		M::prepare(); \
		(OUT).clear(); \
		for (size_t ii = 0; ii < ops02.size(); ii++) { \
			if (ops02[ii].t == 0) { \
				M::edgeUpdate(ops02[ii].a, ops02[ii].b); \
			} else if (ops02[ii].t == 1) { \
				M::pathNegative(ops02[ii].a, ops02[ii].b); \
			} else if (ops02[ii].t == 2) { \
				(OUT).push_back(M::pathSum(ops02[ii].a, ops02[ii].b)); \
			} else if (ops02[ii].t == 3) { \
				(OUT).push_back(M::pathMax(ops02[ii].a, ops02[ii].b)); \
			} else { \
				(OUT).push_back(M::pathMin(ops02[ii].a, ops02[ii].b)); \
			} \
		} \
	} while (0)

static void test02() {
	mt19937 rng(16202);
	bool ok = true;
	for (int t = 0; t < 300 && ok; t++) {
		int n = (int) (rng() % 8) + 2;
		vector<pair<int, int>> es = genTree(n, rng);
		vector<int> ws(n - 1, 0);
		for (int i = 0; i < n - 1; i++) {
			ws[i] = (int) (rng() % 21) - 10;
		}
		Brute br;
		br.build(n, es, ws);

		vector<Op02> ops02;
		vector<int> want;
		int m = (int) (rng() % 12) + 1;
		for (int i = 0; i < m; i++) {
			int k = (int) (rng() % 5);
			if (k == 0) {
				int id = (int) (rng() % (unsigned) (n - 1)) + 1;
				int v = (int) (rng() % 21) - 10;
				ops02.push_back({0, id, v});
				br.w[id] = v;
			} else {
				int x = (int) (rng() % (unsigned) n) + 1;
				int y = (int) (rng() % (unsigned) n) + 1;
				if (x == y) {
					y = x % n + 1;
				}
				ops02.push_back({k, x, y});
				vector<int> ids = br.edgePath(x, y);
				if (k == 1) {
					for (int id : ids) {
						br.w[id] = -br.w[id];
					}
				} else if (k == 2) {
					int s = 0;
					for (int id : ids) {
						s += br.w[id];
					}
					want.push_back(s);
				} else if (k == 3) {
					int s = -2100000000;
					for (int id : ids) {
						s = max(s, br.w[id]);
					}
					want.push_back(s);
				} else {
					int s = 2100000000;
					for (int id : ids) {
						s = min(s, br.w[id]);
					}
					want.push_back(s);
				}
			}
		}

		vector<int> got1, got2;
		RUN02(p02x, got1);
		RUN02(p02y, got2);
		if (got1 != want || got2 != want) {
			ok = false;
		}
	}
	report("02 国家集训队旅游 随机对拍 300 组", ok);

	// 大数据：20 万点长链，整体取反再整体求和，应等于 -初始和
	{
		int n = 200000;
		bool big = true;
		long long sum0 = 0;
		for (int i = 1; i < n; i++) {
			sum0 += (i % 2001) - 1000;
		}
		long long want = -sum0;
		long long a = 0, b = 0;
#define BIG02(M, OUT) \
	do { \
		M::n = n; \
		M::init(); \
		for (int ii = 1; ii < n; ii++) { \
			M::arr[ii][0] = ii; \
			M::arr[ii][1] = ii + 1; \
			M::arr[ii][2] = (ii % 2001) - 1000; \
		} \
		M::prepare(); \
		M::pathNegative(1, n); \
		OUT = M::pathSum(1, n); \
	} while (0)
		BIG02(p02x, a);
		BIG02(p02y, b);
#undef BIG02
		if (a != want || b != want) {
			big = false;
		}
		report("02 20万点长链 整体取反求和", big);
	}
}

// ================== 03 P4315 月下毛景树 ==================
struct Op03 {
	int t; // 0=Change 1=Cover 2=Add 3=Max
	int a, b, c;
};

#define RUN03(M, OUT) \
	do { \
		M::n = n; \
		M::init(); \
		for (int ii = 1; ii < n; ii++) { \
			M::arr[ii][0] = es[ii - 1].first; \
			M::arr[ii][1] = es[ii - 1].second; \
			M::arr[ii][2] = ws[ii - 1]; \
		} \
		M::prepare(); \
		(OUT).clear(); \
		for (size_t ii = 0; ii < ops03.size(); ii++) { \
			if (ops03[ii].t == 0) { \
				M::edgeUpdate(ops03[ii].a, ops03[ii].b); \
			} else if (ops03[ii].t == 1) { \
				M::pathUpdate(ops03[ii].a, ops03[ii].b, ops03[ii].c); \
			} else if (ops03[ii].t == 2) { \
				M::pathAdd(ops03[ii].a, ops03[ii].b, ops03[ii].c); \
			} else { \
				(OUT).push_back(M::pathMax(ops03[ii].a, ops03[ii].b)); \
			} \
		} \
	} while (0)

static void test03() {
	mt19937 rng(16203);
	bool ok = true;
	for (int t = 0; t < 300 && ok; t++) {
		int n = (int) (rng() % 8) + 2;
		vector<pair<int, int>> es = genTree(n, rng);
		vector<int> ws(n - 1, 0);
		for (int i = 0; i < n - 1; i++) {
			ws[i] = (int) (rng() % 21) - 10;
		}
		Brute br;
		br.build(n, es, ws);

		vector<Op03> ops03;
		vector<int> want;
		int m = (int) (rng() % 12) + 1;
		for (int i = 0; i < m; i++) {
			int k = (int) (rng() % 4);
			if (k == 0) {
				int id = (int) (rng() % (unsigned) (n - 1)) + 1;
				int v = (int) (rng() % 21) - 10;
				ops03.push_back({0, id, v, 0});
				br.w[id] = v;
			} else {
				int x = (int) (rng() % (unsigned) n) + 1;
				int y = (int) (rng() % (unsigned) n) + 1;
				if (x == y) {
					y = x % n + 1;
				}
				vector<int> ids = br.edgePath(x, y);
				if (k == 1) {
					int v = (int) (rng() % 21) - 10;
					ops03.push_back({1, x, y, v});
					for (int id : ids) {
						br.w[id] = v;
					}
				} else if (k == 2) {
					int v = (int) (rng() % 21) - 10;
					ops03.push_back({2, x, y, v});
					for (int id : ids) {
						br.w[id] += v;
					}
				} else {
					ops03.push_back({3, x, y, 0});
					int s = -2100000000;
					for (int id : ids) {
						s = max(s, br.w[id]);
					}
					want.push_back(s);
				}
			}
		}

		vector<int> got1, got2;
		RUN03(p03x, got1);
		RUN03(p03y, got2);
		if (got1 != want || got2 != want) {
			ok = false;
		}
	}
	report("03 月下毛景树 随机对拍 300 组", ok);

	// 大数据：10 万点长链，先 Cover 全链成 7，再对 [1,n] 加 3，Max 应为 10
	{
		int n = 100000;
		bool big = true;
		int a = 0, b = 0;
#define BIG03(M, OUT) \
	do { \
		M::n = n; \
		M::init(); \
		for (int ii = 1; ii < n; ii++) { \
			M::arr[ii][0] = ii; \
			M::arr[ii][1] = ii + 1; \
			M::arr[ii][2] = 0; \
		} \
		M::prepare(); \
		M::pathUpdate(1, n, 7); \
		M::pathAdd(1, n, 3); \
		OUT = M::pathMax(1, n); \
	} while (0)
		BIG03(p03x, a);
		BIG03(p03y, b);
#undef BIG03
		if (a != 10 || b != 10) {
			big = false;
		}
		report("03 10万点长链 Cover+Add 之后 Max", big);
	}
}

// ================== 04 P5903 树上 k 级祖先 ==================
#define RUN04(M, OUT) \
	do { \
		M::n = n4; \
		M::init(); \
		for (int ii = 1; ii <= n4; ii++) { \
			if (father4[ii] == 0) { \
				M::root = ii; \
			} else { \
				M::addEdge(father4[ii], ii); \
			} \
		} \
		M::prepare(); \
		(OUT).clear(); \
		for (size_t ii = 0; ii < qs4.size(); ii++) { \
			(OUT).push_back(M::query(qs4[ii].first, qs4[ii].second)); \
		} \
	} while (0)

static int n4 = 0;
static vector<int> father4;
static vector<pair<int, int>> qs4;

static void test04() {
	mt19937 rng(16204);
	bool ok = true;
	for (int t = 0; t < 300 && ok; t++) {
		n4 = (int) (rng() % 12) + 1;
		vector<pair<int, int>> es = genTree(n4, rng);
		father4.assign(n4 + 1, 0);
		for (auto& e : es) {
			father4[e.second] = e.first;
		}
		vector<int> dep(n4 + 1, 0);
		for (int i = 1; i <= n4; i++) {
			int d = 0;
			for (int x = i; x != 0; x = father4[x]) {
				d++;
			}
			dep[i] = d;
		}
		int m = (int) (rng() % 10) + 1;
		qs4.clear();
		vector<int> want;
		for (int i = 0; i < m; i++) {
			int x = (int) (rng() % (unsigned) n4) + 1;
			int k = (int) (rng() % (unsigned) dep[x]);
			qs4.push_back({x, k});
			int cur = x;
			for (int j = 0; j < k; j++) {
				cur = father4[cur];
			}
			want.push_back(cur);
		}
		vector<int> got1, got2;
		RUN04(p04x, got1);
		RUN04(p04y, got2);
		if (got1 != want || got2 != want) {
			ok = false;
		}
	}
	report("04 树上 k 级祖先 随机对拍 300 组", ok);

	// 大数据：10 万点随机树 + 1 万条查询（k <= 50，暴力 O(k) 足够）
	{
		n4 = 100000;
		mt19937 rng(16205);
		vector<pair<int, int>> es = genTree(n4, rng);
		father4.assign(n4 + 1, 0);
		for (auto& e : es) {
			father4[e.second] = e.first;
		}
		qs4.clear();
		vector<int> want;
		for (int i = 0; i < 10000; i++) {
			int x = (int) (rng() % (unsigned) n4) + 1;
			int k = (int) (rng() % 51);
			int cur = x;
			bool okJump = true;
			for (int j = 0; j < k; j++) {
				if (cur == 0) {
					okJump = false;
					break;
				}
				cur = father4[cur];
			}
			if (!okJump || cur == 0) {
				continue;
			}
			qs4.push_back({x, k});
			want.push_back(cur);
		}
		vector<int> got1, got2;
		RUN04(p04x, got1);
		RUN04(p04y, got2);
		report("04 10 万点 1 万查询 大数据", got1 == want && got2 == want);
	}
}

// ================== 05 P10641 攻略 ==================
#define RUN05(M, BUILD, START, OUT) \
	do { \
		M::n = n5; \
		M::k = k5; \
		M::init(); \
		for (int ii = 1; ii <= n5; ii++) { \
			M::arr[ii] = w5[ii]; \
		} \
		(BUILD)(); \
		(START)(); \
		OUT = M::compute(); \
	} while (0)

static int n5 = 0, k5 = 0;
static vector<int> w5;

static void test05() {
	mt19937 rng(16206);
	bool ok = true;
	for (int t = 0; t < 300 && ok; t++) {
		n5 = (int) (rng() % 9) + 1;
		k5 = (int) (rng() % (unsigned) (n5 + 3)) + 1;
		w5.assign(n5 + 1, 0);
		for (int i = 1; i <= n5; i++) {
			w5[i] = (int) (rng() % 9) + 1;
		}
		vector<pair<int, int>> es = genTree(n5, rng);
		vector<int> par(n5 + 1, 0);
		vector<int> chcnt(n5 + 1, 0);
		for (auto& e : es) {
			par[e.second] = e.first;
			chcnt[e.first]++;
		}

		// 暴力：从 1 出发到叶子的路径，选 min(k, 叶子数) 条，枚举子集求并集点权和最大
		vector<int> leaves;
		for (int i = 1; i <= n5; i++) {
			if (chcnt[i] == 0) {
				leaves.push_back(i);
			}
		}
		int pick = min((int) leaves.size(), k5);
		int want = 0;
		int L = (int) leaves.size();
		for (int mask = 0; mask < (1 << L); mask++) {
			if (__builtin_popcount((unsigned) mask) != pick) {
				continue;
			}
			vector<char> sel(n5 + 1, 0);
			for (int i = 0; i < L; i++) {
				if (mask >> i & 1) {
					for (int x = leaves[i]; x != 0; x = par[x]) {
						sel[x] = 1;
					}
				}
			}
			int s = 0;
			for (int i = 1; i <= n5; i++) {
				if (sel[i]) {
					s += w5[i];
				}
			}
			want = max(want, s);
		}

		long long got1 = 0, got2 = 0;
		RUN05(p05x, ([&]() {
			for (auto& e : es) {
				p05x::addEdge(e.first, e.second);
				p05x::addEdge(e.second, e.first);
			}
		}), ([]() {
			p05x::dfs3();
			p05x::dfs4();
		}), got1);
		RUN05(p05y, ([&]() {
			for (auto& e : es) {
				p05y::addEdge(e.first, e.second);
				p05y::addEdge(e.second, e.first);
			}
		}), ([]() {
			p05y::dfs1(1, 0);
			p05y::dfs2(1, 1);
		}), got2);
		if (got1 != want || got2 != want) {
			ok = false;
			cout << "  n=" << n5 << " k=" << k5 << " want=" << want << " got1=" << got1 << " got2=" << got2 << "\n";
		}
	}
	report("05 攻略 随机对拍 300 组（含 k 大于链数的情形）", ok);

	// 菊花图：10 万点，权重全 1
	{
		n5 = 100000;
		w5.assign(n5 + 1, 1);
		bool big = true;
		// k = 1，只能选一条 1->叶子 的路径，收益 2
		k5 = 1;
		long long a = 0, b = 0;
		RUN05(p05x, ([&]() {
			for (int i = 2; i <= n5; i++) {
				p05x::addEdge(1, i);
				p05x::addEdge(i, 1);
			}
		}), ([]() {
			p05x::dfs3();
			p05x::dfs4();
		}), a);
		RUN05(p05y, ([&]() {
			for (int i = 2; i <= n5; i++) {
				p05y::addEdge(1, i);
				p05y::addEdge(i, 1);
			}
		}), ([]() {
			p05y::dfs1(1, 0);
			p05y::dfs2(1, 1);
		}), b);
		if (a != 2 || b != 2) {
			big = false;
		}
		// k 拉到 10 万（远大于链数），收益饱和成全树点权和
		k5 = 100000;
		a = 0;
		b = 0;
		RUN05(p05x, ([&]() {
			for (int i = 2; i <= n5; i++) {
				p05x::addEdge(1, i);
				p05x::addEdge(i, 1);
			}
		}), ([]() {
			p05x::dfs3();
			p05x::dfs4();
		}), a);
		RUN05(p05y, ([&]() {
			for (int i = 2; i <= n5; i++) {
				p05y::addEdge(1, i);
				p05y::addEdge(i, 1);
			}
		}), ([]() {
			p05y::dfs1(1, 0);
			p05y::dfs2(1, 1);
		}), b);
		if (a != n5 || b != n5) {
			big = false;
		}
		report("05 菊花图 10 万点 k=1 / k=n 闭式校验", big);
	}
}

// ================== 06 CF1009F Dominant Indices ==================
#define RUN06(M, BUILD, START, OUT) \
	do { \
		M::n = n6; \
		M::init(); \
		(BUILD)(); \
		(START)(); \
		(OUT).assign(n6 + 1, 0); \
		for (int ii = 1; ii <= n6; ii++) { \
			(OUT)[ii] = M::ansx[ii]; \
		} \
	} while (0)

static int n6 = 0;

static void test06() {
	mt19937 rng(16207);
	bool ok = true;
	for (int t = 0; t < 200 && ok; t++) {
		n6 = (int) (rng() % 40) + 1;
		vector<pair<int, int>> es = genTree(n6, rng);
		vector<vector<int>> g(n6 + 1);
		for (auto& e : es) {
			g[e.first].push_back(e.second);
			g[e.second].push_back(e.first);
		}
		vector<int> par(n6 + 1, 0);
		{
			vector<char> vis(n6 + 1, 0);
			queue<int> q;
			q.push(1);
			vis[1] = 1;
			while (!q.empty()) {
				int u = q.front();
				q.pop();
				for (int v : g[u]) {
					if (!vis[v]) {
						vis[v] = 1;
						par[v] = u;
						q.push(v);
					}
				}
			}
		}
		auto isAnc = [&](int a, int b) {
			for (int x = b; x != 0; x = par[x]) {
				if (x == a) {
					return true;
				}
			}
			return false;
		};
		vector<int> want(n6 + 1, 0);
		for (int u = 1; u <= n6; u++) {
			vector<int> cnt(n6 + 1, 0);
			for (int b = 1; b <= n6; b++) {
				if (!isAnc(u, b)) {
					continue;
				}
				vector<int> dist(n6 + 1, -1);
				queue<int> q;
				q.push(u);
				dist[u] = 0;
				while (!q.empty()) {
					int x = q.front();
					q.pop();
					if (x == b) {
						break;
					}
					for (int y : g[x]) {
						if (dist[y] == -1) {
							dist[y] = dist[x] + 1;
							q.push(y);
						}
					}
				}
				cnt[dist[b]]++;
			}
			int best = 0;
			for (int x = 1; x <= n6; x++) {
				if (cnt[x] > cnt[best]) {
					best = x;
				}
			}
			want[u] = best;
		}

		vector<int> got1, got2;
		RUN06(p06x, ([&]() {
			for (auto& e : es) {
				p06x::addEdge(e.first, e.second);
				p06x::addEdge(e.second, e.first);
			}
		}), ([]() {
			p06x::dfs3();
			p06x::dfs4();
		}), got1);
		RUN06(p06y, ([&]() {
			for (auto& e : es) {
				p06y::addEdge(e.first, e.second);
				p06y::addEdge(e.second, e.first);
			}
		}), ([]() {
			p06y::dfs1(1, 0);
			p06y::dfs2(1, 0);
		}), got2);
		if (got1 != want || got2 != want) {
			ok = false;
		}
	}
	report("06 Dominant Indices 随机对拍 200 组", ok);

	// 边界：10^6 长链，每点答案都是 0（距离 0、1、2... 都只有 1 个点，取最小）
	{
		n6 = 1000000;
		vector<int> got1;
		RUN06(p06x, ([&]() {
			for (int i = 2; i <= n6; i++) {
				p06x::addEdge(i - 1, i);
				p06x::addEdge(i, i - 1);
			}
		}), ([]() {
			p06x::dfs3();
			p06x::dfs4();
		}), got1);
		bool big = true;
		for (int i = 1; i <= n6; i++) {
			if (got1[i] != 0) {
				big = false;
			}
		}
		report("06 10^6 长链 迭代版（不能爆栈）", big);
	}
}

// ================== 07 P5904 火热旅馆 ==================
#define RUN07(M, BUILD, START, OUT) \
	do { \
		M::n = n7; \
		M::init(); \
		(BUILD)(); \
		(START)(); \
		OUT = M::ans; \
	} while (0)

static int n7 = 0;

static void test07() {
	mt19937 rng(16208);
	bool ok = true;
	for (int t = 0; t < 200 && ok; t++) {
		n7 = (int) (rng() % 40) + 1;
		vector<pair<int, int>> es = genTree(n7, rng);
		vector<vector<int>> g(n7 + 1);
		for (auto& e : es) {
			g[e.first].push_back(e.second);
			g[e.second].push_back(e.first);
		}
		vector<vector<int>> dist(n7 + 1, vector<int>(n7 + 1, -1));
		for (int s = 1; s <= n7; s++) {
			queue<int> q;
			q.push(s);
			dist[s][s] = 0;
			while (!q.empty()) {
				int u = q.front();
				q.pop();
				for (int v : g[u]) {
					if (dist[s][v] == -1) {
						dist[s][v] = dist[s][u] + 1;
						q.push(v);
					}
				}
			}
		}
		long long want = 0;
		for (int a = 1; a <= n7; a++) {
			for (int b = a + 1; b <= n7; b++) {
				for (int c = b + 1; c <= n7; c++) {
					if (dist[a][b] == dist[a][c] && dist[a][c] == dist[b][c]) {
						want++;
					}
				}
			}
		}

		long long got1 = 0, got2 = 0;
		RUN07(p07x, ([&]() {
			for (auto& e : es) {
				p07x::addEdge(e.first, e.second);
				p07x::addEdge(e.second, e.first);
			}
		}), ([]() {
			p07x::dfs1(1, 0);
			p07x::dfs2(1, 1);
			p07x::dfs3(1);
		}), got1);
		RUN07(p07y, ([&]() {
			for (auto& e : es) {
				p07y::addEdge(e.first, e.second);
				p07y::addEdge(e.second, e.first);
			}
		}), ([]() {
			p07y::dfs1(1, 0);
			p07y::dfs2(1, 1);
			p07y::dfs3(1);
		}), got2);
		if (got1 != want || got2 != want) {
			ok = false;
			cout << "  n=" << n7 << " want=" << want << " got1=" << got1 << " got2=" << got2 << "\n";
		}
	}
	report("07 火热旅馆 随机对拍 200 组", ok);

	// 菊花图闭式解：任选 3 个叶子两两距离都是 2 -> C(n-1, 3)
	{
		n7 = 100000;
		long long leaf = n7 - 1;
		long long want = leaf * (leaf - 1) * (leaf - 2) / 6;
		long long got1 = 0, got2 = 0;
		RUN07(p07x, ([]() {
			for (int i = 2; i <= n7; i++) {
				p07x::addEdge(1, i);
				p07x::addEdge(i, 1);
			}
		}), ([]() {
			p07x::dfs1(1, 0);
			p07x::dfs2(1, 1);
			p07x::dfs3(1);
		}), got1);
		RUN07(p07y, ([]() {
			for (int i = 2; i <= n7; i++) {
				p07y::addEdge(1, i);
				p07y::addEdge(i, 1);
			}
		}), ([]() {
			p07y::dfs1(1, 0);
			p07y::dfs2(1, 1);
			p07y::dfs3(1);
		}), got2);
		report("07 菊花图 10 万点 C(n-1,3) 校验", got1 == want && got2 == want);
	}

	// 10 万点长链：三个不同点不可能两两等距 -> 0；同时验证 10 万层递归不炸
	{
		n7 = 100000;
		long long got1 = 0, got2 = 0;
		RUN07(p07x, ([]() {
			for (int i = 2; i <= n7; i++) {
				p07x::addEdge(i - 1, i);
				p07x::addEdge(i, i - 1);
			}
		}), ([]() {
			p07x::dfs1(1, 0);
			p07x::dfs2(1, 1);
			p07x::dfs3(1);
		}), got1);
		RUN07(p07y, ([]() {
			for (int i = 2; i <= n7; i++) {
				p07y::addEdge(i - 1, i);
				p07y::addEdge(i, i - 1);
			}
		}), ([]() {
			p07y::dfs1(1, 0);
			p07y::dfs2(1, 1);
			p07y::dfs3(1);
		}), got2);
		report("07 10 万点长链 答案应为 0", got1 == 0 && got2 == 0);
	}

	// n = 1：只有一个点，答案 0
	{
		n7 = 1;
		long long got1 = 0, got2 = 0;
		RUN07(p07x, ([]() {}), ([]() {
			p07x::dfs1(1, 0);
			p07x::dfs2(1, 1);
			p07x::dfs3(1);
		}), got1);
		RUN07(p07y, ([]() {}), ([]() {
			p07y::dfs1(1, 0);
			p07y::dfs2(1, 1);
			p07y::dfs3(1);
		}), got2);
		report("07 n=1 边界", got1 == 0 && got2 == 0);
	}
}

int main() {
	ios::sync_with_stdio(false);
	test01();
	test02();
	test03();
	test04();
	test05();
	test06();
	test07();
	cout << "======== cases=" << totalCase << " fail=" << failCase << " ========\n";
	return failCase == 0 ? 0 : 1;
}