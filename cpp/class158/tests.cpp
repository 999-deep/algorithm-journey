// ============================================================================
// class158 全量验证（真跑，不是纸面结论）
//
// 编译（PowerShell；本机 %TEMP% 不可写，必须先把 TMP 指到工作目录）：
//   $env:TMP="C:\Users\16581\Desktop\deeoseek\_tmp158\tmp"
//   $env:TEMP=$env:TMP
//   g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o ..\..\..\_tmp158\tests.exe
//   ..\..\..\_tmp158\tests.exe
//
// 组织方式说明：
//   10 个实现文件都是扁平全局命名（n / m / arr / root / cnt / ls / rs ... 全同名），
//   同一个翻译单元里直接 #include 必然重定义。所以顶层先把所有标准头 include 好，
//   再把每个实现文件包进各自的 namespace 后 #include ——
//   实现文件里的 #include 被头文件保护变成空操作，实现代码一个字都没改；
//   NO_MAIN 关掉了它们各自的 main，验证代码直接调它们的 init / prepare / 算法函数。
//
// 覆盖内容：
//   1) 手算样例：01~05 各给人工可算的小例子，两版各跑一遍，答案逐个人工核对
//   2) 随机对拍：每道题 500 组小规模随机数据，两版同时和朴素暴力对拍
//   3) 边界：n = 1、全等值、值域压满（含 2^32 - 1）、k = 0 / k 极大、
//      最深节点查询（05 会走到 dep[a] + 1 > depth 的越界分支）、单点查询
//   4) 最大规模：01/02 的 n = m = 2e5、03 的 n = 2e4 m = 2.5e4、
//      04 的 n = m = 1e5、05 的 n = m = 3e5（链 + 随机树），
//      并断言可持久化线段树的节点池用量没超 MAXT，另外抽样和暴力对拍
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
#include <climits>
#include <ctime>

// 注意：#include 是预处理指令，必须独占一行，不能写成 namespace xxx { #include ... }
namespace p01a {
#include "Code01_FirstTimeSequence1.cpp"
}
namespace p01b {
#include "Code01_FirstTimeSequence2.cpp"
}
namespace p02a {
#include "Code02_MissingSmallest1.cpp"
}
namespace p02b {
#include "Code02_MissingSmallest2.cpp"
}
namespace p03a {
#include "Code03_LargestUpMedian1.cpp"
}
namespace p03b {
#include "Code03_LargestUpMedian2.cpp"
}
namespace p04a {
#include "Code04_CountOnTree1.cpp"
}
namespace p04b {
#include "Code04_CountOnTree2.cpp"
}
namespace p05a {
#include "Code05_MoreImpressive1.cpp"
}
namespace p05b {
#include "Code05_MoreImpressive2.cpp"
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
}

struct Q2 {
	int l, r;
};

struct Q4 {
	int a, b, c, d;
};

struct Q3 {
	int u, v, k;
};

struct Edge {
	int u, v;
};

// ===========================================================================
// 题目1：第一次出现位置的序列（HDU 5919）—— 驱动两版 + 暴力
// ===========================================================================
static std::vector<int> run01a(int nn, const std::vector<int>& a, const std::vector<Q2>& qs) {
	p01a::n = nn;
	for (int i = 1; i <= nn; i++) {
		p01a::arr[i] = a[i];
	}
	p01a::init();
	p01a::prepare();
	std::vector<int> out;
	int lastAns = 0;
	for (size_t i = 0; i < qs.size(); i++) {
		int x = (qs[i].l + lastAns) % nn + 1;
		int y = (qs[i].r + lastAns) % nn + 1;
		int l = std::min(x, y), r = std::max(x, y);
		int k = (p01a::querySize(l, r, 1, nn, p01a::root[l]) + 1) / 2;
		lastAns = p01a::queryKth(k, 1, nn, p01a::root[l]);
		out.push_back(lastAns);
	}
	return out;
}

static std::vector<int> run01b(int nn, const std::vector<int>& a, const std::vector<Q2>& qs) {
	p01b::n = nn;
	for (int i = 1; i <= nn; i++) {
		p01b::arr[i] = a[i];
	}
	p01b::init();
	p01b::prepare();
	std::vector<int> out;
	int lastAns = 0;
	for (size_t i = 0; i < qs.size(); i++) {
		int x = (qs[i].l + lastAns) % nn + 1;
		int y = (qs[i].r + lastAns) % nn + 1;
		int l = std::min(x, y), r = std::max(x, y);
		int k = (p01b::querySize(l, r, 1, nn, p01b::root[l]) + 1) / 2;
		lastAns = p01b::queryKth(k, 1, nn, p01b::root[l]);
		out.push_back(lastAns);
	}
	return out;
}

// 朴素：arr[l..r] 上每个数第一次出现的位置组成序列（升序），取第 ceil(s/2) 个
static int brute01(int nn, const std::vector<int>& a, int l, int r) {
	(void) nn;
	std::vector<int> first;
	for (int p = l; p <= r; p++) {
		bool seen = false;
		for (int q = l; q < p; q++) {
			if (a[q] == a[p]) {
				seen = true;
				break;
			}
		}
		if (!seen) {
			first.push_back(p);
		}
	}
	int s = (int) first.size();
	return first[(s + 1) / 2 - 1];
}

static std::vector<int> brute01All(int nn, const std::vector<int>& a, const std::vector<Q2>& qs) {
	std::vector<int> out;
	int lastAns = 0;
	for (size_t i = 0; i < qs.size(); i++) {
		int x = (qs[i].l + lastAns) % nn + 1;
		int y = (qs[i].r + lastAns) % nn + 1;
		lastAns = brute01(nn, a, std::min(x, y), std::max(x, y));
		out.push_back(lastAns);
	}
	return out;
}

// ===========================================================================
// 题目2：区间内没有出现的最小自然数（洛谷 P4137）
// ===========================================================================
static std::vector<int> run02a(int nn, const std::vector<int>& a, const std::vector<Q2>& qs) {
	p02a::n = nn;
	for (int i = 1; i <= nn; i++) {
		p02a::arr[i] = a[i];
	}
	p02a::init();
	p02a::prepare();
	std::vector<int> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p02a::query(qs[i].l, 0, nn, p02a::root[qs[i].r]));
	}
	return out;
}

static std::vector<int> run02b(int nn, const std::vector<int>& a, const std::vector<Q2>& qs) {
	p02b::n = nn;
	for (int i = 1; i <= nn; i++) {
		p02b::arr[i] = a[i];
	}
	p02b::init();
	p02b::prepare();
	std::vector<int> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p02b::query(qs[i].l, 0, nn, p02b::root[qs[i].r]));
	}
	return out;
}

static int brute02(const std::vector<int>& a, int l, int r) {
	for (int v = 0;; v++) {
		bool has = false;
		for (int p = l; p <= r; p++) {
			if (a[p] == v) {
				has = true;
				break;
			}
		}
		if (!has) {
			return v;
		}
	}
}

// ===========================================================================
// 题目3：浮动区间的最大上中位数（洛谷 P2839）
// ===========================================================================
static std::vector<int> run03a(int nn, const std::vector<int>& v, const std::vector<Q4>& qs) {
	p03a::n = nn;
	for (int i = 1; i <= nn; i++) {
		p03a::arr[i][0] = i;
		p03a::arr[i][1] = v[i];
	}
	p03a::init();
	p03a::prepare();
	std::vector<int> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p03a::compute(qs[i].a, qs[i].b, qs[i].c, qs[i].d));
	}
	return out;
}

static std::vector<int> run03b(int nn, const std::vector<int>& v, const std::vector<Q4>& qs) {
	p03b::n = nn;
	p03b::arr.resize(nn + 1);
	for (int i = 1; i <= nn; i++) {
		p03b::arr[i] = std::make_pair(i, v[i]);
	}
	p03b::init();
	p03b::prepare();
	std::vector<int> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p03b::compute(qs[i].a, qs[i].b, qs[i].c, qs[i].d));
	}
	return out;
}

// 上中位数：长度 L 的升序序列里第 L/2 + 1 个（偶数长度取偏上的那个），
// 与题解里 "sum >= 0 <=> 中位数 >= x" 的定义一致
static int upperMedian(std::vector<int> x) {
	std::sort(x.begin(), x.end());
	return x[(int) x.size() / 2];
}

static int brute03(const std::vector<int>& a, Q4 q) {
	int best = INT_MIN;
	for (int l = q.a; l <= q.b; l++) {
		for (int r = q.c; r <= q.d; r++) {
			if (r < l) {
				continue;
			}
			std::vector<int> seg(a.begin() + l, a.begin() + r + 1);
			best = std::max(best, upperMedian(seg));
		}
	}
	return best;
}

// ===========================================================================
// 题目4：路径上的第 k 小（洛谷 P2633）
// ===========================================================================
static std::vector<long long> run04a(int nn, const std::vector<long long>& val,
		const std::vector<Edge>& es, const std::vector<Q3>& qs) {
	p04a::n = nn;
	for (int i = 1; i <= nn; i++) {
		p04a::arr[i] = val[i];
	}
	p04a::init();
	p04a::prepare();
	for (size_t i = 0; i < es.size(); i++) {
		p04a::addEdge(es[i].u, es[i].v);
		p04a::addEdge(es[i].v, es[i].u);
	}
	p04a::dfs2();
	std::vector<long long> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p04a::kth(qs[i].u, qs[i].v, qs[i].k));
	}
	return out;
}

static std::vector<long long> run04b(int nn, const std::vector<long long>& val,
		const std::vector<Edge>& es, const std::vector<Q3>& qs) {
	p04b::n = nn;
	for (int i = 1; i <= nn; i++) {
		p04b::arr[i] = val[i];
	}
	p04b::init();
	p04b::prepare();
	for (size_t i = 0; i < es.size(); i++) {
		p04b::addEdge(es[i].u, es[i].v);
		p04b::addEdge(es[i].v, es[i].u);
	}
	p04b::dfs(1, 0);
	std::vector<long long> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p04b::kth(qs[i].u, qs[i].v, qs[i].k));
	}
	return out;
}

// 暴力：BFS 出 u~v 的路径，取第 k 小
static std::vector<long long> path04(int nn, const std::vector<long long>& val,
		const std::vector<Edge>& es, int u, int v) {
	std::vector<std::vector<int>> g(nn + 1);
	for (size_t i = 0; i < es.size(); i++) {
		g[es[i].u].push_back(es[i].v);
		g[es[i].v].push_back(es[i].u);
	}
	std::vector<int> par(nn + 1, 0);
	std::vector<char> vis(nn + 1, 0);
	std::vector<int> que;
	que.push_back(u);
	vis[u] = 1;
	for (size_t qi = 0; qi < que.size(); qi++) {
		int x = que[qi];
		for (size_t ei = 0; ei < g[x].size(); ei++) {
			int y = g[x][ei];
			if (!vis[y]) {
				vis[y] = 1;
				par[y] = x;
				que.push_back(y);
			}
		}
	}
	std::vector<long long> vals;
	for (int x = v;; x = par[x]) {
		vals.push_back(val[x]);
		if (x == u) {
			break;
		}
	}
	std::sort(vals.begin(), vals.end());
	return vals;
}

// ===========================================================================
// 题目5：更为厉害（洛谷 P3899）
// ===========================================================================
static std::vector<long long> run05a(int nn, const std::vector<Edge>& es, const std::vector<Q2>& qs) {
	p05a::n = nn;
	p05a::m = (int) qs.size();
	p05a::init();
	for (size_t i = 0; i < es.size(); i++) {
		p05a::addEdge(es[i].u, es[i].v);
		p05a::addEdge(es[i].v, es[i].u);
	}
	p05a::prepare();
	std::vector<long long> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p05a::compute(qs[i].l, qs[i].r));
	}
	return out;
}

static std::vector<long long> run05b(int nn, const std::vector<Edge>& es, const std::vector<Q2>& qs) {
	p05b::n = nn;
	p05b::m = (int) qs.size();
	p05b::init();
	for (size_t i = 0; i < es.size(); i++) {
		p05b::addEdge(es[i].u, es[i].v);
		p05b::addEdge(es[i].v, es[i].u);
	}
	p05b::prepare();
	std::vector<long long> out;
	for (size_t i = 0; i < qs.size(); i++) {
		out.push_back(p05b::compute(qs[i].l, qs[i].r));
	}
	return out;
}

// 暴力：枚举 c，枚举 c 的祖先 b，去掉 b == a，检查 |dep[a] - dep[b]| <= k
static long long brute05(int nn, const std::vector<Edge>& es, int a, int k) {
	std::vector<std::vector<int>> g(nn + 1);
	for (size_t i = 0; i < es.size(); i++) {
		g[es[i].u].push_back(es[i].v);
		g[es[i].v].push_back(es[i].u);
	}
	std::vector<int> par(nn + 1, 0), dep(nn + 1, 0);
	std::vector<int> que;
	que.push_back(1);
	std::vector<char> vis(nn + 1, 0);
	vis[1] = 1;
	dep[1] = 1;
	for (size_t qi = 0; qi < que.size(); qi++) {
		int x = que[qi];
		for (size_t ei = 0; ei < g[x].size(); ei++) {
			int y = g[x][ei];
			if (!vis[y]) {
				vis[y] = 1;
				par[y] = x;
				dep[y] = dep[x] + 1;
				que.push_back(y);
			}
		}
	}
	long long ans = 0;
	for (int c = 1; c <= nn; c++) {
		bool aIsAnc = false;
		for (int y = par[c]; y != 0; y = par[y]) {
			if (y == a) {
				aIsAnc = true;
				break;
			}
		}
		if (!aIsAnc) {
			continue;
		}
		for (int b = par[c]; b != 0; b = par[b]) {
			if (b != a && std::abs(dep[b] - dep[a]) <= k) {
				ans++;
			}
		}
	}
	return ans;
}

// ===========================================================================
// 随机树生成
// ===========================================================================
static std::vector<Edge> randomTree(int nn) {
	std::vector<Edge> es;
	for (int i = 2; i <= nn; i++) {
		Edge e;
		e.u = rnd(1, i - 1);
		e.v = i;
		es.push_back(e);
	}
	return es;
}

static std::vector<Edge> chainTree(int nn) {
	std::vector<Edge> es;
	for (int i = 2; i <= nn; i++) {
		Edge e;
		e.u = i - 1;
		e.v = i;
		es.push_back(e);
	}
	return es;
}

// 取 4 个互不相同的值并升序排好，用于题目3 的 a < b < c < d
static bool pick4(int nn, int* p) {
	for (int t = 0; t < 200; t++) {
		for (int j = 0; j < 4; j++) {
			p[j] = rnd(1, nn);
		}
		if (p[0] == p[1] || p[0] == p[2] || p[0] == p[3] || p[1] == p[2] || p[1] == p[3]
				|| p[2] == p[3]) {
			continue;
		}
		std::sort(p, p + 4);
		return true;
	}
	return false;
}

// ===========================================================================
// 1) 手算样例
// ===========================================================================
static void testHandWritten() {
	// ---- 01：n = 4，arr = {2,2,2,2}
	// 第一次出现位置：任意区间里只有 1 个不同数，所以 s = 1，取第 1 个位置
	{
		int nn = 4;
		std::vector<int> a(nn + 1);
		a[1] = a[2] = a[3] = a[4] = 2;
		std::vector<Q2> qs;
		Q2 q;
		q.l = 0;
		q.r = 3; // lastAns = 0 -> 真实 l = 1, r = 4 -> 位置 1
		qs.push_back(q);
		q.l = 1;
		q.r = 2; // lastAns = 1 -> a = 3, b = 4 -> 真实 l = 3, r = 4 -> 位置 3
		qs.push_back(q);
		std::vector<int> want;
		want.push_back(1);
		want.push_back(3);
		std::vector<int> ga = run01a(nn, a, qs);
		std::vector<int> gb = run01b(nn, a, qs);
		std::vector<int> gz = brute01All(nn, a, qs);
		for (size_t i = 0; i < want.size(); i++) {
			expectEq(ga[i], want[i], "01 v1 手算");
			expectEq(gb[i], want[i], "01 v2 手算");
			expectEq(gz[i], want[i], "01 暴力 手算");
		}
	}
	// ---- 01：n = 5，arr = {1,2,1,3,2}，单次查询整段
	// 不同数的第一次出现位置 = {1,2,4}，s = 3，k = 2 -> 答案 2
	{
		int nn = 5;
		std::vector<int> a(nn + 1);
		a[1] = 1;
		a[2] = 2;
		a[3] = 1;
		a[4] = 3;
		a[5] = 2;
		std::vector<Q2> qs;
		Q2 q;
		q.l = 0;
		q.r = 4;
		qs.push_back(q);
		expectEq(run01a(nn, a, qs)[0], 2, "01 v1 手算2");
		expectEq(run01b(nn, a, qs)[0], 2, "01 v2 手算2");
	}
	// ---- 02：n = 4，arr = {0,1,2,3}
	// [1,1] 只有 0 -> mex = 1；[2,4] 有 1,2,3 -> mex = 0；[1,4] -> mex = 4
	{
		int nn = 4;
		std::vector<int> a(nn + 1);
		a[1] = 0;
		a[2] = 1;
		a[3] = 2;
		a[4] = 3;
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = 1;
		qs.push_back(q);
		q.l = 2;
		q.r = 4;
		qs.push_back(q);
		q.l = 1;
		q.r = 4;
		qs.push_back(q);
		std::vector<int> want;
		want.push_back(1);
		want.push_back(0);
		want.push_back(4);
		std::vector<int> ga = run02a(nn, a, qs);
		std::vector<int> gb = run02b(nn, a, qs);
		for (size_t i = 0; i < want.size(); i++) {
			expectEq(ga[i], want[i], "02 v1 手算");
			expectEq(gb[i], want[i], "02 v2 手算");
			expectEq(brute02(a, qs[i].l, qs[i].r), want[i], "02 暴力 手算");
		}
	}
	// ---- 03：n = 5，arr = {1,2,3,4,5}，查询 a=1 b=2 c=3 d=4
	// 候选区间 [1,3](上中位数2) [1,4](3) [2,3](3) [2,4](3) -> 最大 3
	{
		int nn = 5;
		std::vector<int> v(nn + 1);
		for (int i = 1; i <= nn; i++) {
			v[i] = i;
		}
		std::vector<Q4> qs;
		Q4 q;
		q.a = 1;
		q.b = 2;
		q.c = 3;
		q.d = 4;
		qs.push_back(q);
		expectEq(run03a(nn, v, qs)[0], 3, "03 v1 手算");
		expectEq(run03b(nn, v, qs)[0], 3, "03 v2 手算");
		expectEq(brute03(v, q), 3, "03 暴力 手算");
	}
	// ---- 04：链 1-2-3，点权 {5,1,9}
	// 路径 1~3 = {5,1,9} 排序后 {1,5,9}，k=2 -> 5；路径 2~3 = {1,9}，k=1 -> 1
	{
		int nn = 3;
		std::vector<long long> val(nn + 1);
		val[1] = 5;
		val[2] = 1;
		val[3] = 9;
		std::vector<Edge> es = chainTree(nn);
		std::vector<Q3> qs;
		Q3 q1;
		q1.u = 1;
		q1.v = 3;
		q1.k = 2;
		qs.push_back(q1);
		Q3 q2;
		q2.u = 2;
		q2.v = 3;
		q2.k = 1;
		qs.push_back(q2);
		std::vector<long long> ga = run04a(nn, val, es, qs);
		std::vector<long long> gb = run04b(nn, val, es, qs);
		expectEq(ga[0], 5, "04 v1 手算");
		expectEq(ga[1], 1, "04 v1 手算2");
		expectEq(gb[0], 5, "04 v2 手算");
		expectEq(gb[1], 1, "04 v2 手算2");
	}
	// ---- 05：链 1-2-3
	// compute(1,1) = 1（三元组 1,2,3）；compute(1,2) = 1；compute(2,1) = 1（2,1,3）；
	// compute(3,1) = 0（3 是最深节点，第二个查询区间越过 depth，走越界分支）；
	// compute(1,0) = 0（k = 0 边界）
	{
		int nn = 3;
		std::vector<Edge> es = chainTree(nn);
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = 1;
		qs.push_back(q);
		q.l = 1;
		q.r = 2;
		qs.push_back(q);
		q.l = 2;
		q.r = 1;
		qs.push_back(q);
		q.l = 3;
		q.r = 1;
		qs.push_back(q);
		q.l = 1;
		q.r = 0;
		qs.push_back(q);
		std::vector<long long> want;
		want.push_back(1);
		want.push_back(1);
		want.push_back(1);
		want.push_back(0);
		want.push_back(0);
		std::vector<long long> ga = run05a(nn, es, qs);
		std::vector<long long> gb = run05b(nn, es, qs);
		for (size_t i = 0; i < want.size(); i++) {
			expectEq(ga[i], want[i], "05 v1 手算");
			expectEq(gb[i], want[i], "05 v2 手算");
			expectEq(brute05(nn, es, qs[i].l, qs[i].r), want[i], "05 暴力 手算");
		}
	}
	note("[ok] 手算样例（01~05，两版各一遍）");
}

// ===========================================================================
// 2) 随机对拍（每题 500 组小数据，两版都跟暴力比）
// ===========================================================================
static void testRandom01() {
	for (int round = 1; round <= 500; round++) {
		int nn = rnd(1, 12);
		int maxv = rnd(0, 3);
		std::vector<int> a(nn + 1);
		for (int i = 1; i <= nn; i++) {
			a[i] = maxv == 0 ? 0 : rnd(0, maxv);
		}
		int m = rnd(1, 8);
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(0, nn - 1);
			q.r = rnd(0, nn - 1);
			qs.push_back(q);
		}
		std::vector<int> ga = run01a(nn, a, qs);
		std::vector<int> gb = run01b(nn, a, qs);
		std::vector<int> gz = brute01All(nn, a, qs);
		for (size_t i = 0; i < gz.size(); i++) {
			if (ga[i] != gz[i]) {
				std::printf("FAIL: 01 v1 随机对拍 round=%d i=%d got=%d want=%d\n", round, (int) i, ga[i], gz[i]);
				std::fflush(stdout);
				std::exit(1);
			}
			if (gb[i] != gz[i]) {
				std::printf("FAIL: 01 v2 随机对拍 round=%d i=%d got=%d want=%d\n", round, (int) i, gb[i], gz[i]);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	note("[ok] 01 随机对拍 500 组（n <= 12，值域 0~3，含大量重复）");
}

static void testRandom02() {
	for (int round = 1; round <= 500; round++) {
		int nn = rnd(1, 12);
		int maxv = rnd(0, nn + 3); // 故意让值越过 n，测试 arr[i] > n 的跳过分支
		std::vector<int> a(nn + 1);
		for (int i = 1; i <= nn; i++) {
			a[i] = rnd(0, maxv);
		}
		int m = rnd(1, 8);
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(1, nn);
			q.r = rnd(1, nn);
			if (q.l > q.r) {
				std::swap(q.l, q.r);
			}
			qs.push_back(q);
		}
		std::vector<int> ga = run02a(nn, a, qs);
		std::vector<int> gb = run02b(nn, a, qs);
		for (size_t i = 0; i < qs.size(); i++) {
			int want = brute02(a, qs[i].l, qs[i].r);
			if (ga[i] != want) {
				std::printf("FAIL: 02 v1 随机对拍 round=%d got=%d want=%d\n", round, ga[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
			if (gb[i] != want) {
				std::printf("FAIL: 02 v2 随机对拍 round=%d got=%d want=%d\n", round, gb[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	note("[ok] 02 随机对拍 500 组（n <= 12，值域故意越过 n）");
}

static void testRandom03() {
	for (int round = 1; round <= 500; round++) {
		int nn = rnd(4, 10);
		int maxv = rnd(1, 5); // 值域小 -> 大量相等值，考二分的边界
		std::vector<int> v(nn + 1);
		for (int i = 1; i <= nn; i++) {
			v[i] = rnd(1, maxv);
		}
		int m = rnd(1, 6);
		std::vector<Q4> qs;
		int pbuf[4];
		for (int i = 1; i <= m; i++) {
			if (!pick4(nn, pbuf)) {
				continue;
			}
			Q4 q;
			q.a = pbuf[0];
			q.b = pbuf[1];
			q.c = pbuf[2];
			q.d = pbuf[3];
			qs.push_back(q);
		}
		if (qs.empty()) {
			continue;
		}
		std::vector<int> ga = run03a(nn, v, qs);
		std::vector<int> gb = run03b(nn, v, qs);
		for (size_t i = 0; i < qs.size(); i++) {
			int want = brute03(v, qs[i]);
			if (ga[i] != want) {
				std::printf("FAIL: 03 v1 随机对拍 round=%d got=%d want=%d\n", round, ga[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
			if (gb[i] != want) {
				std::printf("FAIL: 03 v2 随机对拍 round=%d got=%d want=%d\n", round, gb[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	note("[ok] 03 随机对拍 500 组（n <= 10，值域 1~5，大量相等值）");
}

static void testRandom04() {
	for (int round = 1; round <= 500; round++) {
		int nn = rnd(1, 10);
		std::vector<long long> val(nn + 1);
		for (int i = 1; i <= nn; i++) {
			val[i] = (round % 5 == 0) ? (long long) (rnd(0, 1) ? 4294967295LL : rnd(1, 5)) : rnd(1, 5);
		}
		std::vector<Edge> es = randomTree(nn);
		int m = rnd(1, 6);
		std::vector<Q3> qs;
		for (int i = 1; i <= m; i++) {
			Q3 q;
			q.u = rnd(1, nn);
			q.v = rnd(1, nn);
			std::vector<long long> path = path04(nn, val, es, q.u, q.v);
			q.k = rnd(1, (int) path.size());
			qs.push_back(q);
		}
		std::vector<long long> ga = run04a(nn, val, es, qs);
		std::vector<long long> gb = run04b(nn, val, es, qs);
		for (size_t i = 0; i < qs.size(); i++) {
			std::vector<long long> path = path04(nn, val, es, qs[i].u, qs[i].v);
			long long want = path[qs[i].k - 1];
			if (ga[i] != want) {
				std::printf("FAIL: 04 v1 随机对拍 round=%d got=%lld want=%lld\n", round, ga[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
			if (gb[i] != want) {
				std::printf("FAIL: 04 v2 随机对拍 round=%d got=%lld want=%lld\n", round, gb[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	note("[ok] 04 随机对拍 500 组（n <= 10，含重复点权与 2^32 - 1）");
}

static void testRandom05() {
	for (int round = 1; round <= 500; round++) {
		int nn = rnd(1, 10);
		std::vector<Edge> es = (round % 3 == 0) ? chainTree(nn) : randomTree(nn);
		int m = rnd(1, 8);
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(1, nn);
			// 故意包含 k = 0 与 k 极大（超过 depth），走到越界分支
			q.r = (i % 4 == 0) ? 0 : rnd(0, nn + 3);
			qs.push_back(q);
		}
		std::vector<long long> ga = run05a(nn, es, qs);
		std::vector<long long> gb = run05b(nn, es, qs);
		for (size_t i = 0; i < qs.size(); i++) {
			long long want = brute05(nn, es, qs[i].l, qs[i].r);
			if (ga[i] != want) {
				std::printf("FAIL: 05 v1 随机对拍 round=%d got=%lld want=%lld\n", round, ga[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
			if (gb[i] != want) {
				std::printf("FAIL: 05 v2 随机对拍 round=%d got=%lld want=%lld\n", round, gb[i], want);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	note("[ok] 05 随机对拍 500 组（随机树 + 链，含 k = 0 与 k 极大）");
}

// ===========================================================================
// 3) 边界
// ===========================================================================
static void testEdges() {
	// ---- 01：n = 1
	{
		int nn = 1;
		std::vector<int> a(nn + 1);
		a[1] = 0;
		std::vector<Q2> qs;
		Q2 q;
		q.l = 0;
		q.r = 0;
		qs.push_back(q);
		expectEq(run01a(nn, a, qs)[0], 1, "01 n=1");
		expectEq(run01b(nn, a, qs)[0], 1, "01 n=1 v2");
	}
	// ---- 01：值域为 0 且全部相同（全等）
	{
		int nn = 6;
		std::vector<int> a(nn + 1, 0);
		std::vector<Q2> qs;
		for (int i = 0; i < 6; i++) {
			Q2 q;
			q.l = rnd(0, nn - 1);
			q.r = rnd(0, nn - 1);
			qs.push_back(q);
		}
		std::vector<int> ga = run01a(nn, a, qs);
		std::vector<int> gz = brute01All(nn, a, qs);
		for (size_t i = 0; i < gz.size(); i++) {
			expectEq(ga[i], gz[i], "01 全等值");
		}
	}
	// ---- 02：n = 1，arr = {5}（5 > n，走跳过分支）
	{
		int nn = 1;
		std::vector<int> a(nn + 1);
		a[1] = 5;
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = 1;
		qs.push_back(q);
		expectEq(run02a(nn, a, qs)[0], 0, "02 值越过 n");
		expectEq(run02b(nn, a, qs)[0], 0, "02 值越过 n v2");
	}
	// ---- 02：0..n-1 的排列，整段 mex 一定是 n（考值域上界 n 能不能被查出）
	{
		int nn = 8;
		std::vector<int> a(nn + 1);
		for (int i = 1; i <= nn; i++) {
			a[i] = i - 1;
		}
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = nn;
		qs.push_back(q);
		expectEq(run02a(nn, a, qs)[0], nn, "02 排列整段 mex");
		expectEq(run02b(nn, a, qs)[0], nn, "02 排列整段 mex v2");
	}
	// ---- 02：全 0
	{
		int nn = 5;
		std::vector<int> a(nn + 1, 0);
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = nn;
		qs.push_back(q);
		expectEq(run02a(nn, a, qs)[0], 1, "02 全 0");
	}
	// ---- 03：n = 4，只有 (1,2,3,4) 一个合法查询，全等值
	{
		int nn = 4;
		std::vector<int> v(nn + 1, 7);
		std::vector<Q4> qs;
		Q4 q;
		q.a = 1;
		q.b = 2;
		q.c = 3;
		q.d = 4;
		qs.push_back(q);
		expectEq(run03a(nn, v, qs)[0], 7, "03 全等值");
		expectEq(run03b(nn, v, qs)[0], 7, "03 全等值 v2");
	}
	// ---- 03：a b c d 相邻（b + 1 > c - 1，中间那段的空区间分支）
	{
		int nn = 6;
		std::vector<int> v(nn + 1);
		v[1] = 9;
		v[2] = 1;
		v[3] = 5;
		v[4] = 3;
		v[5] = 2;
		v[6] = 8;
		std::vector<Q4> qs;
		Q4 q;
		q.a = 2;
		q.b = 3;
		q.c = 4;
		q.d = 5;
		qs.push_back(q);
		expectEq(run03a(nn, v, qs)[0], brute03(v, q), "03 相邻 a b c d");
		expectEq(run03b(nn, v, qs)[0], brute03(v, q), "03 相邻 a b c d v2");
	}
	// ---- 04：n = 1，点权压到 2^32 - 1
	{
		int nn = 1;
		std::vector<long long> val(nn + 1);
		val[1] = 4294967295LL;
		std::vector<Edge> es;
		std::vector<Q3> qs;
		Q3 q;
		q.u = 1;
		q.v = 1;
		q.k = 1;
		qs.push_back(q);
		expectEq(run04a(nn, val, es, qs)[0], 4294967295LL, "04 n=1 极值");
		expectEq(run04b(nn, val, es, qs)[0], 4294967295LL, "04 n=1 极值 v2");
	}
	// ---- 04：n = 1 且点权全相同，k 只能取 1
	{
		int nn = 1;
		std::vector<long long> val(nn + 1);
		val[1] = 3;
		std::vector<Edge> es;
		std::vector<Q3> qs;
		Q3 q;
		q.u = 1;
		q.v = 1;
		q.k = 1;
		qs.push_back(q);
		expectEq(run04a(nn, val, es, qs)[0], 3, "04 n=1 单点");
	}
	// ---- 05：n = 1（没有三元组，答案必定 0）
	{
		int nn = 1;
		std::vector<Edge> es;
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = 1;
		qs.push_back(q);
		q.r = 0;
		qs.push_back(q);
		expectEq(run05a(nn, es, qs)[0], 0, "05 n=1");
		expectEq(run05b(nn, es, qs)[0], 0, "05 n=1 v2");
		expectEq(run05a(nn, es, qs)[1], 0, "05 n=1 k=0");
	}
	// ---- 05：链长 12，最深节点 + 极大的 k（必走 dep[a] + 1 > depth 的越界分支）
	{
		int nn = 12;
		std::vector<Edge> es = chainTree(nn);
		std::vector<Q2> qs;
		for (int a = 1; a <= nn; a++) {
			Q2 q;
			q.l = a;
			q.r = 1000000;
			qs.push_back(q);
		}
		std::vector<long long> ga = run05a(nn, es, qs);
		std::vector<long long> gb = run05b(nn, es, qs);
		for (int a = 1; a <= nn; a++) {
			long long want = brute05(nn, es, a, 1000000);
			expectEq(ga[a - 1], want, "05 深链 大 k");
			expectEq(gb[a - 1], want, "05 深链 大 k v2");
		}
	}
	// ---- 05：星形树（1 号点连接所有点）
	{
		int nn = 9;
		std::vector<Edge> es;
		for (int i = 2; i <= nn; i++) {
			Edge e;
			e.u = 1;
			e.v = i;
			es.push_back(e);
		}
		std::vector<Q2> qs;
		Q2 q;
		q.l = 1;
		q.r = 1;
		qs.push_back(q);
		q.l = 1;
		q.r = 5;
		qs.push_back(q);
		std::vector<long long> ga = run05a(nn, es, qs);
		std::vector<long long> gb = run05b(nn, es, qs);
		for (size_t i = 0; i < qs.size(); i++) {
			long long want = brute05(nn, es, qs[i].l, qs[i].r);
			expectEq(ga[i], want, "05 星形树");
			expectEq(gb[i], want, "05 星形树 v2");
		}
	}
	note("[ok] 边界：n=1、全等值、值域越界、排列整段、相邻 a b c d、2^32-1、k=0、k 极大、最深节点");
}

// ===========================================================================
// 4) 最大规模（同时验证节点池 MAXT 够不够）
// ===========================================================================
static void testMaxScale() {
	std::clock_t t0 = std::clock();

	// ---- 01：n = m = 2e5，整个数组只有一种数（可持久化线段树节点数最坏的输入）
	// 注意：结构只建一次，抽样时直接调 querySize / queryKth，不要每次重建（否则 2000 次重建跑不完）
	{
		int nn = 200000;
		std::vector<int> a(nn + 1, 0);
		int m = 200000;
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(0, nn - 1);
			q.r = rnd(0, nn - 1);
			qs.push_back(q);
		}
		std::vector<int> ga = run01a(nn, a, qs);
		std::printf("     01 节点池：v1 cnt=%d / MAXT=%d\n", p01a::cnt, p01a::MAXT);
		expect(p01a::cnt < p01a::MAXT, "01 v1 节点池超过 MAXT");
		std::vector<int> gb = run01b(nn, a, qs);
		std::printf("     01 节点池：v2 cnt=%d / MAXT=%d\n", p01b::cnt, p01b::MAXT);
		expect(p01b::cnt < p01b::MAXT, "01 v2 节点池超过 MAXT");
		for (size_t i = 0; i < qs.size(); i++) {
			if (ga[i] != gb[i]) {
				std::printf("FAIL: 01 最大规模 两版不一致 i=%d %d vs %d\n", (int) i, ga[i], gb[i]);
				std::fflush(stdout);
				std::exit(1);
			}
		}
		for (int t = 1; t <= 2000; t++) {
			int l = rnd(1, nn);
			int r = l + rnd(0, 30);
			if (r > nn) {
				r = nn;
			}
			int s = p01a::querySize(l, r, 1, nn, p01a::root[l]);
			int got = p01a::queryKth((s + 1) / 2, 1, nn, p01a::root[l]);
			expectEq(got, brute01(nn, a, l, r), "01 最大规模 抽样暴力");
		}
	}
	// ---- 02：n = m = 2e5，值域压满 0~2e5
	{
		int nn = 200000;
		std::vector<int> a(nn + 1);
		for (int i = 1; i <= nn; i++) {
			a[i] = rnd(0, 200000);
		}
		int m = 200000;
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(1, nn);
			q.r = rnd(1, nn);
			if (q.l > q.r) {
				std::swap(q.l, q.r);
			}
			qs.push_back(q);
		}
		std::vector<int> ga = run02a(nn, a, qs);
		std::printf("     02 节点池：v1 cnt=%d / MAXT=%d\n", p02a::cnt, p02a::MAXT);
		expect(p02a::cnt < p02a::MAXT, "02 v1 节点池超过 MAXT");
		std::vector<int> gb = run02b(nn, a, qs);
		std::printf("     02 节点池：v2 cnt=%d / MAXT=%d\n", p02b::cnt, p02b::MAXT);
		expect(p02b::cnt < p02b::MAXT, "02 v2 节点池超过 MAXT");
		for (size_t i = 0; i < qs.size(); i++) {
			if (ga[i] != gb[i]) {
				std::printf("FAIL: 02 最大规模 两版不一致 i=%d\n", (int) i);
				std::fflush(stdout);
				std::exit(1);
			}
		}
		for (int t = 1; t <= 2000; t++) {
			int l = rnd(1, nn);
			int r = l + rnd(0, 20);
			if (r > nn) {
				r = nn;
			}
			expectEq(p02a::query(l, 0, nn, p02a::root[r]), brute02(a, l, r), "02 最大规模 抽样暴力");
		}
	}
	// ---- 03：n = 2e4，m = 2.5e4，值域 1e9
	{
		int nn = 20000;
		std::vector<int> v(nn + 1);
		for (int i = 1; i <= nn; i++) {
			v[i] = rnd(1, 1000000000);
		}
		int m = 25000;
		std::vector<Q4> qs;
		int pbuf[4];
		for (int i = 1; i <= m; i++) {
			if (!pick4(nn, pbuf)) {
				continue;
			}
			Q4 q;
			q.a = pbuf[0];
			q.b = pbuf[1];
			q.c = pbuf[2];
			q.d = pbuf[3];
			qs.push_back(q);
		}
		std::vector<int> ga = run03a(nn, v, qs);
		std::printf("     03 节点池：v1 cnt=%d / MAXT=%d\n", p03a::cnt, p03a::MAXT);
		expect(p03a::cnt < p03a::MAXT, "03 v1 节点池超过 MAXT");
		std::vector<int> gb = run03b(nn, v, qs);
		std::printf("     03 节点池：v2 cnt=%d / MAXT=%d\n", p03b::cnt, p03b::MAXT);
		expect(p03b::cnt < p03b::MAXT, "03 v2 节点池超过 MAXT");
		for (size_t i = 0; i < qs.size(); i++) {
			if (ga[i] != gb[i]) {
				std::printf("FAIL: 03 最大规模 两版不一致 i=%d\n", (int) i);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	// ---- 04：n = m = 1e5，链（LCA 最深），点权压到 2^32 - 1
	{
		int nn = 100000;
		std::vector<long long> val(nn + 1);
		for (int i = 1; i <= nn; i++) {
			val[i] = (i % 7 == 0) ? 4294967295LL : (long long) rnd(1, 1000000000);
		}
		std::vector<Edge> es = chainTree(nn);
		int m = 100000;
		std::vector<Q3> qs;
		for (int i = 1; i <= m; i++) {
			Q3 q;
			q.u = rnd(1, nn);
			q.v = rnd(1, nn);
			int len = std::abs(q.u - q.v) + 1;
			q.k = rnd(1, len);
			qs.push_back(q);
		}
		std::vector<long long> ga = run04a(nn, val, es, qs);
		std::printf("     04 节点池：v1 cnt=%d / MAXT=%d\n", p04a::cntt, p04a::MAXT);
		expect(p04a::cntt < p04a::MAXT, "04 v1 节点池超过 MAXT");
		std::vector<long long> gb = run04b(nn, val, es, qs);
		std::printf("     04 v2（递归 dfs）cnt=%d / MAXT=%d\n", p04b::cntt, p04b::MAXT);
		expect(p04b::cntt < p04b::MAXT, "04 v2 节点池超过 MAXT");
		for (size_t i = 0; i < qs.size(); i++) {
			if (ga[i] != gb[i]) {
				std::printf("FAIL: 04 最大规模 两版不一致 i=%d\n", (int) i);
				std::fflush(stdout);
				std::exit(1);
			}
		}
		// 抽样：链上路径就是一段连续区间，直接排序核对
		for (int t = 1; t <= 200; t++) {
			int u = rnd(1, nn);
			int v = rnd(1, nn);
			int lo = std::min(u, v), hi = std::max(u, v);
			std::vector<long long> seg;
			for (int i = lo; i <= hi; i++) {
				seg.push_back(val[i]);
			}
			std::sort(seg.begin(), seg.end());
			int k = rnd(1, (int) seg.size());
			expectEq(p04a::kth(u, v, k), seg[k - 1], "04 最大规模 抽样");
		}
	}
	// ---- 05：n = m = 3e5 的随机树
	{
		int nn = 300000;
		std::vector<Edge> es = randomTree(nn);
		int m = 300000;
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(1, nn);
			q.r = rnd(0, 300000);
			qs.push_back(q);
		}
		std::vector<long long> ga = run05a(nn, es, qs);
		std::printf("     05 节点池：v1 cnt=%d / MAXT=%d\n", p05a::cntt, p05a::MAXT);
		expect(p05a::cntt < p05a::MAXT, "05 v1 节点池超过 MAXT");
		std::vector<long long> gb = run05b(nn, es, qs);
		std::printf("     05 v2（递归 dfs）cnt=%d / MAXT=%d\n", p05b::cntt, p05b::MAXT);
		expect(p05b::cntt < p05b::MAXT, "05 v2 节点池超过 MAXT");
		for (size_t i = 0; i < qs.size(); i++) {
			if (ga[i] != gb[i]) {
				std::printf("FAIL: 05 随机树 最大规模 两版不一致 i=%d\n", (int) i);
				std::fflush(stdout);
				std::exit(1);
			}
		}
	}
	// ---- 05：3e5 的链（v2 是递归 dfs，这里真的会跑到很深的栈，必须 -Wl,--stack,268435456）
	{
		int nn = 300000;
		std::vector<Edge> es = chainTree(nn);
		int m = 200000;
		std::vector<Q2> qs;
		for (int i = 1; i <= m; i++) {
			Q2 q;
			q.l = rnd(1, nn);
			q.r = rnd(1, nn);
			qs.push_back(q);
		}
		std::vector<long long> ga = run05a(nn, es, qs);
		std::vector<long long> gb = run05b(nn, es, qs);
		for (size_t i = 0; i < qs.size(); i++) {
			if (ga[i] != gb[i]) {
				std::printf("FAIL: 05 链 最大规模 两版不一致 i=%d\n", (int) i);
				std::fflush(stdout);
				std::exit(1);
			}
		}
		// 链上答案随 k 单调不减：只建一次结构，换 k 反复调 compute（不要每次重建）
		long long prev = -1;
		for (int k = 0; k <= 20; k++) {
			long long got = p05a::compute(1000, k);
			if (prev >= 0) {
				expect(got >= prev, "05 链 答案随 k 单调不减");
			}
			prev = got;
		}
	}

	double sec = (double) (std::clock() - t0) / (double) CLOCKS_PER_SEC;
	std::printf("[ok] 最大规模（01/02 2e5、03 2e4+2.5e4、04 1e5、05 3e5，节点池均未溢出），耗时 %.2f s\n", sec);
}
int main() {
	std::printf("class158 验证开始\n");
	testHandWritten();
	testRandom01();
	testRandom02();
	testRandom03();
	testRandom04();
	testRandom05();
	testEdges();
	testMaxScale();
	std::printf("all pass\n");
	return 0;
}
