// ============================================================================
// class159 全量验证（真跑，不是纸面结论）
//
// 编译（PowerShell；本机 %TEMP% 不可写，必须先把 TMP 指到工作目录）：
//   $env:TMP="C:\Users\16581\Desktop\deeoseek\toolchain\tmp"
//   $env:TEMP=$env:TMP
//   g++ -std=c++17 -O2 -Wall -Wextra "-Wl,--stack,268435456" tests.cpp -o tests.exe
//   .\tests.exe
//
// 组织方式说明：
//   14 个实现文件都是扁平全局命名（n / m / arr / root / cnt / tree / pass ... 全同名），
//   同一个翻译单元里直接 #include 必然重定义。所以顶层先把所有标准头 include 好，
//   再把每个实现文件包进各自的 namespace 后 #include —— 实现文件里的 #include
//   被头文件保护变成空操作，实现代码一个字都没改；NO_MAIN 关掉了它们各自的 main，
//   验证代码直接调它们的算法函数。
//
// 覆盖内容：
//   1) 手算样例：7 道题各给一个能人工核对的小例子，两版各跑一遍
//   2) 随机对拍：每题 300~500 组小规模随机数据，两版同时和朴素暴力对拍
//   3) 边界：n = 1、k = 0、k = 全部、查询等于整段、树上祖先/自己到自己、
//      单点子树、值域压满（2^31 - 1、1e9）
//   4) 最大规模：01 的 n = m = 3e5（全部 A 操作，压节点池）、
//      02 的 n = m = 1e5、03 的 n = m = 1e5 深链、04 的 n = 2e5 m = 1e5、
//      05 的 n = 5e4、06 的 n = 1000 m = 3e5 p = 500、07 的 n = 5e4，
//      并断言可持久化前缀树的节点池用量没超 MAXT
//   任意一处不符合，打印 "FAIL: ..." 并 exit(1)；全部通过打印 all pass
// ============================================================================

#define NO_MAIN

// 实现文件里还有 iostream / string 等 include，包进 namespace 后必须已经是"已包含"状态，
// 否则标准库会被展开到 namespace 里面去，所以这里一次性把标准头全包含掉。
#include <bits/stdc++.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <array>
#include <algorithm>
#include <utility>
#include <ctime>

namespace p01a {
#include "Code01_MaxXor1.cpp"
}
namespace p01b {
#include "Code01_MaxXor2.cpp"
}
namespace p02a {
#include "Code02_StringTree1.cpp"
}
namespace p02b {
#include "Code02_StringTree2.cpp"
}
namespace p03a {
#include "Code03_PathDfnXor1.cpp"
}
namespace p03b {
#include "Code03_PathDfnXor2.cpp"
}
namespace p04a {
#include "Code04_Yummy1.cpp"
}
namespace p04b {
#include "Code04_Yummy2.cpp"
}
namespace p05a {
#include "Code05_ALO1.cpp"
}
namespace p05b {
#include "Code05_ALO2.cpp"
}
namespace p06a {
#include "Code06_XorOperation1.cpp"
}
namespace p06b {
#include "Code06_XorOperation2.cpp"
}
namespace p07a {
#include "Code07_Friends1.cpp"
}
namespace p07b {
#include "Code07_Friends2.cpp"
}

// ---------------------------------------------------------------- 工具

static unsigned long long rngState = 88172645463325252ULL;

static unsigned int rnd() {
	rngState ^= rngState << 7;
	rngState ^= rngState >> 9;
	return (unsigned int) (rngState & 0xffffffffULL);
}

static int rndInt(int lo, int hi) {
	return lo + (int) (rnd() % (unsigned int) (hi - lo + 1));
}

static int failures = 0;

static void fail(const char *what, int round) {
	printf("FAIL: %s  (round %d)\n", what, round);
	failures++;
}

// ---------------------------------------------------------------- 题目1 最大异或和

struct Op1 {
	int type; // 0 = A x，1 = Q l r x
	int a, b, c;
};

static std::vector<int> run01a(const std::vector<int> &init, const std::vector<Op1> &ops) {
	p01a::cnt = 0;
	p01a::n = (int) init.size();
	p01a::eor = 0;
	p01a::root[0] = p01a::insert(p01a::eor, 0);
	for (int i = 1; i <= p01a::n; i++) {
		p01a::eor ^= init[i - 1];
		p01a::root[i] = p01a::insert(p01a::eor, p01a::root[i - 1]);
	}
	std::vector<int> res;
	for (size_t k = 0; k < ops.size(); k++) {
		const Op1 &op = ops[k];
		if (op.type == 0) {
			p01a::eor ^= op.a;
			p01a::n++;
			p01a::root[p01a::n] = p01a::insert(p01a::eor, p01a::root[p01a::n - 1]);
		} else {
			int x = op.a, y = op.b, z = op.c;
			if (x == 1) {
				res.push_back(p01a::query(p01a::eor ^ z, 0, p01a::root[y - 1]));
			} else {
				res.push_back(p01a::query(p01a::eor ^ z, p01a::root[x - 2], p01a::root[y - 1]));
			}
		}
	}
	return res;
}

static std::vector<int> run01b(const std::vector<int> &init, const std::vector<Op1> &ops) {
	p01b::cnt = 0;
	p01b::n = (int) init.size();
	p01b::eor = 0;
	p01b::root[0] = p01b::insert(p01b::eor, 0);
	for (int i = 1; i <= p01b::n; i++) {
		p01b::eor ^= init[i - 1];
		p01b::root[i] = p01b::insert(p01b::eor, p01b::root[i - 1]);
	}
	std::vector<int> res;
	for (size_t k = 0; k < ops.size(); k++) {
		const Op1 &op = ops[k];
		if (op.type == 0) {
			p01b::eor ^= op.a;
			p01b::n++;
			p01b::root[p01b::n] = p01b::insert(p01b::eor, p01b::root[p01b::n - 1]);
		} else {
			int x = op.a, y = op.b, z = op.c;
			if (x == 1) {
				res.push_back(p01b::query(p01b::eor ^ z, 0, p01b::root[y - 1]));
			} else {
				res.push_back(p01b::query(p01b::eor ^ z, p01b::root[x - 2], p01b::root[y - 1]));
			}
		}
	}
	return res;
}

// 朴素：Q 查询直接枚举 p，从 arr[p] 一路异或到末尾
static std::vector<int> brute01(std::vector<int> arr, const std::vector<Op1> &ops) {
	std::vector<int> res;
	for (size_t k = 0; k < ops.size(); k++) {
		const Op1 &op = ops[k];
		if (op.type == 0) {
			arr.push_back(op.a);
		} else {
			int best = 0;
			for (int p = op.a; p <= op.b; p++) {
				int v = op.c;
				for (int i = p - 1; i < (int) arr.size(); i++) {
					v ^= arr[i];
				}
				if (p == op.a || v > best) {
					best = v;
				}
			}
			res.push_back(best);
		}
	}
	return res;
}

static void check01(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(1, 12);
		std::vector<int> init(n);
		for (int i = 0; i < n; i++) {
			init[i] = rndInt(0, 10000000);
		}
		int curN = n;
		int m = rndInt(1, 12);
		std::vector<Op1> ops;
		for (int i = 0; i < m; i++) {
			Op1 o;
			if (rnd() % 2 == 0) {
				o.type = 0;
				o.a = rndInt(0, 10000000);
				o.b = 0;
				o.c = 0;
				curN++;
			} else {
				o.type = 1;
				o.a = rndInt(1, curN);
				o.b = rndInt(o.a, curN);
				o.c = rndInt(0, 10000000);
			}
			ops.push_back(o);
		}
		std::vector<int> exp = brute01(init, ops);
		std::vector<int> r1 = run01a(init, ops);
		std::vector<int> r2 = run01b(init, ops);
		if (r1 != exp || r2 != exp) {
			fail("01 随机对拍", t);
			for (size_t i = 0; i < exp.size(); i++) {
				printf("  q%zu exp=%d a=%d b=%d\n", i, exp[i], i < r1.size() ? r1[i] : -1,
						i < r2.size() ? r2[i] : -1);
			}
			return;
		}
	}
	printf("01 random %d rounds : pass\n", rounds);
}

static void sample01() {
	// 手算：n = 1, arr = [1]
	// Q 1 1 0 : arr[1] ^ 0 = 1
	std::vector<int> init;
	init.push_back(1);
	std::vector<Op1> ops;
	Op1 o;
	o.type = 1;
	o.a = 1;
	o.b = 1;
	o.c = 0;
	ops.push_back(o);
	std::vector<int> exp = brute01(init, ops);
	printf("01 sample : n=1 arr={1} Q 1 1 0 -> %d (a=%d b=%d)\n", exp[0], run01a(init, ops)[0],
			run01b(init, ops)[0]);
	if (run01a(init, ops) != exp || run01b(init, ops) != exp) {
		fail("01 手算样例", -1);
	}
}

static void big01() {
	// 最大规模：n = 1e5 初始 + 2e5 次 A + 1e5 次 Q，两版对拍答案
	int n0 = 100000;
	std::vector<int> init(n0);
	for (int i = 0; i < n0; i++) {
		init[i] = rndInt(0, 10000000);
	}
	int curN = n0;
	std::vector<Op1> ops;
	for (int i = 0; i < 300000; i++) {
		Op1 o;
		if (i % 3 != 2) {
			o.type = 0;
			o.a = rndInt(0, 10000000);
			o.b = o.c = 0;
			curN++;
		} else {
			o.type = 1;
			o.a = rndInt(1, curN);
			o.b = rndInt(o.a, curN);
			o.c = rndInt(0, 10000000);
		}
		ops.push_back(o);
	}
	std::vector<int> r1 = run01a(init, ops);
	int cntA = p01a::cnt;
	std::vector<int> r2 = run01b(init, ops);
	int cntB = p01b::cnt;
	printf("01 big : n=1e5 + 2e5 A + 1e5 Q, outputs=%zu, nodes a=%d/%d b=%d/%d\n", r1.size(), cntA,
			p01a::MAXT, cntB, p01b::MAXT);
	if (r1 != r2) {
		fail("01 大数据两版不一致", -1);
	}
	if (cntA >= p01a::MAXT || cntB >= p01b::MAXT) {
		fail("01 节点池越界", -1);
	}
	// 纯 A 操作压满节点池：1(空版本) + 3e5(初始) + 3e5(A) = 600001 次 insert
	std::vector<int> init2(300000);
	for (int i = 0; i < 300000; i++) {
		init2[i] = rndInt(0, 10000000);
	}
	std::vector<Op1> ops2;
	for (int i = 0; i < 300000; i++) {
		Op1 o;
		o.type = 0;
		o.a = rndInt(0, 10000000);
		o.b = o.c = 0;
		ops2.push_back(o);
	}
	run01a(init2, ops2);
	printf("01 worst : 600001 inserts, nodes a=%d / MAXT=%d \n", p01a::cnt, p01a::MAXT);
	if (p01a::cnt >= p01a::MAXT) {
		fail("01 压满节点池越界", -1);
	}
}

// ---------------------------------------------------------------- 题目2 字符串树

struct Edge2 {
	int u, v;
	std::string w;
};

static void reset02a() {
	std::memset(p02a::head, 0, sizeof(p02a::head));
	std::memset(p02a::nxt, 0, sizeof(p02a::nxt));
	std::memset(p02a::deep, 0, sizeof(p02a::deep));
	std::memset(p02a::stjump, 0, sizeof(p02a::stjump));
	std::memset(p02a::root, 0, sizeof(p02a::root));
	p02a::cntg = 0;
	p02a::cntt = 0;
	p02a::stackSize = 0;
}

static void reset02b() {
	std::memset(p02b::head, 0, sizeof(p02b::head));
	std::memset(p02b::nxt, 0, sizeof(p02b::nxt));
	std::memset(p02b::deep, 0, sizeof(p02b::deep));
	std::memset(p02b::stjump, 0, sizeof(p02b::stjump));
	std::memset(p02b::root, 0, sizeof(p02b::root));
	p02b::cntg = 0;
	p02b::cntt = 0;
}

// 朴素：先求 lca（按深度一层层爬），再从 u、v 各自爬到 lca，路上逐条边判前缀
static std::vector<int> brute02(int n, const std::vector<Edge2> &edges,
		const std::vector<std::array<int, 3>> &qs, const std::vector<std::string> &strs) {
	std::vector<std::vector<int>> g(n + 1);
	std::vector<std::vector<std::string>> gw(n + 1);
	for (size_t i = 0; i < edges.size(); i++) {
		g[edges[i].u].push_back(edges[i].v);
		gw[edges[i].u].push_back(edges[i].w);
		g[edges[i].v].push_back(edges[i].u);
		gw[edges[i].v].push_back(edges[i].w);
	}
	std::vector<int> par(n + 1, 0), dep(n + 1, 0);
	std::vector<std::string> pw(n + 1);
	std::vector<int> st;
	st.push_back(1);
	par[1] = 0;
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		for (size_t i = 0; i < g[u].size(); i++) {
			int v = g[u][i];
			if (v == par[u]) {
				continue;
			}
			par[v] = u;
			dep[v] = dep[u] + 1;
			pw[v] = gw[u][i];
			st.push_back(v);
		}
	}
	std::vector<int> res;
	for (size_t k = 0; k < qs.size(); k++) {
		int u = qs[k][0], v = qs[k][1];
		const std::string &s = strs[k];
		int a = u, b = v;
		int cnt = 0;
		while (dep[a] > dep[b]) {
			if (pw[a].compare(0, s.size(), s) == 0 && pw[a].size() >= s.size()) {
				cnt++;
			}
			a = par[a];
		}
		while (dep[b] > dep[a]) {
			if (pw[b].compare(0, s.size(), s) == 0 && pw[b].size() >= s.size()) {
				cnt++;
			}
			b = par[b];
		}
		while (a != b) {
			if (pw[a].compare(0, s.size(), s) == 0 && pw[a].size() >= s.size()) {
				cnt++;
			}
			if (pw[b].compare(0, s.size(), s) == 0 && pw[b].size() >= s.size()) {
				cnt++;
			}
			a = par[a];
			b = par[b];
		}
		res.push_back(cnt);
	}
	return res;
}

static void check02(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(2, 10);
		std::vector<Edge2> edges;
		for (int i = 2; i <= n; i++) {
			Edge2 e;
			e.u = rndInt(1, i - 1);
			e.v = i;
			int len = rndInt(1, 3);
			for (int j = 0; j < len; j++) {
				e.w.push_back((char) ('a' + rndInt(0, 2)));
			}
			edges.push_back(e);
		}
		int m = rndInt(1, 10);
		std::vector<std::array<int, 3>> qs;
		std::vector<std::string> strs;
		for (int i = 0; i < m; i++) {
			std::array<int, 3> q;
			q[0] = rndInt(1, n);
			q[1] = rndInt(1, n);
			qs.push_back(q);
			int len = rndInt(1, 3);
			std::string s;
			for (int j = 0; j < len; j++) {
				s.push_back((char) ('a' + rndInt(0, 2)));
			}
			strs.push_back(s);
		}
		reset02a();
		reset02b();
		for (size_t i = 0; i < edges.size(); i++) {
			p02a::addEdge(edges[i].u, edges[i].v, edges[i].w.c_str());
			p02a::addEdge(edges[i].v, edges[i].u, edges[i].w.c_str());
			p02b::addEdge(edges[i].u, edges[i].v, edges[i].w);
			p02b::addEdge(edges[i].v, edges[i].u, edges[i].w);
		}
		p02a::dfs2();
		p02b::dfs(1, 0, "");
		std::vector<int> exp = brute02(n, edges, qs, strs);
		bool ok = true;
		for (int i = 0; i < m && ok; i++) {
			int r1 = p02a::compute(qs[i][0], qs[i][1], strs[i].c_str());
			int r2 = p02b::compute(qs[i][0], qs[i][1], strs[i]);
			if (r1 != exp[i] || r2 != exp[i]) {
				printf("  q%d (%d,%d,\"%s\") exp=%d a=%d b=%d\n", i, qs[i][0], qs[i][1],
						strs[i].c_str(), exp[i], r1, r2);
				ok = false;
			}
		}
		if (!ok) {
			fail("02 随机对拍", t);
			return;
		}
	}
	printf("02 random %d rounds : pass\n", rounds);
}

static void sample02() {
	// 手算：1-2 边 "ab"，2-3 边 "a"
	// 1 3 "a" -> 两条边 "ab"、"a" 都以 "a" 为前缀 = 2
	// 2 3 "ab" -> 路径只有 "a"，不是 "ab" 前缀 = 0
	std::vector<Edge2> edges;
	Edge2 e1, e2;
	e1.u = 1;
	e1.v = 2;
	e1.w = "ab";
	e2.u = 2;
	e2.v = 3;
	e2.w = "a";
	edges.push_back(e1);
	edges.push_back(e2);
	std::vector<std::array<int, 3>> qs;
	std::array<int, 3> q1, q2;
	q1[0] = 1;
	q1[1] = 3;
	q2[0] = 2;
	q2[1] = 3;
	qs.push_back(q1);
	qs.push_back(q2);
	std::vector<std::string> strs;
	strs.push_back("a");
	strs.push_back("ab");
	reset02a();
	reset02b();
	for (size_t i = 0; i < edges.size(); i++) {
		p02a::addEdge(edges[i].u, edges[i].v, edges[i].w.c_str());
		p02a::addEdge(edges[i].v, edges[i].u, edges[i].w.c_str());
		p02b::addEdge(edges[i].u, edges[i].v, edges[i].w);
		p02b::addEdge(edges[i].v, edges[i].u, edges[i].w);
	}
	p02a::dfs2();
	p02b::dfs(1, 0, "");
	int a1 = p02a::compute(1, 3, "a");
	int a2 = p02a::compute(2, 3, "ab");
	int b1 = p02b::compute(1, 3, "a");
	int b2 = p02b::compute(2, 3, "ab");
	printf("02 sample : (1,3,\"a\") = %d/%d  (2,3,\"ab\") = %d/%d  (expect 2, 0)\n", a1, b1, a2, b2);
	if (a1 != 2 || b1 != 2 || a2 != 0 || b2 != 0) {
		fail("02 手算样例", -1);
	}
}

static void big02() {
	// 最大规模：n = 1e5 随机树（长字符串），m = 1e5 查询，两版对拍
	int n = 100000;
	std::vector<Edge2> edges;
	for (int i = 2; i <= n; i++) {
		Edge2 e;
		e.u = rndInt(1, i - 1);
		e.v = i;
		int len = rndInt(1, 10);
		for (int j = 0; j < len; j++) {
			e.w.push_back((char) ('a' + rndInt(0, 25)));
		}
		edges.push_back(e);
	}
	reset02a();
	reset02b();
	for (size_t i = 0; i < edges.size(); i++) {
		p02a::addEdge(edges[i].u, edges[i].v, edges[i].w.c_str());
		p02a::addEdge(edges[i].v, edges[i].u, edges[i].w.c_str());
		p02b::addEdge(edges[i].u, edges[i].v, edges[i].w);
		p02b::addEdge(edges[i].v, edges[i].u, edges[i].w);
	}
	p02a::dfs2();
	p02b::dfs(1, 0, "");
	long long sum1 = 0, sum2 = 0;
	bool same = true;
	for (int i = 0; i < 100000; i++) {
		int u = rndInt(1, n), v = rndInt(1, n);
		int len = rndInt(1, 4);
		std::string s;
		for (int j = 0; j < len; j++) {
			s.push_back((char) ('a' + rndInt(0, 25)));
		}
		int r1 = p02a::compute(u, v, s.c_str());
		int r2 = p02b::compute(u, v, s);
		sum1 += r1;
		sum2 += r2;
		if (r1 != r2) {
			same = false;
		}
	}
	printf("02 big : n=1e5 m=1e5, nodes a=%d/%d b=%d/%d, sum=%lld/%lld\n", p02a::cntt, p02a::MAXT,
			p02b::cntt, p02b::MAXT, sum1, sum2);
	if (!same) {
		fail("02 大数据两版不一致", -1);
	}
	if (p02a::cntt >= p02a::MAXT || p02b::cntt >= p02b::MAXT) {
		fail("02 节点池越界", -1);
	}
}

// ---------------------------------------------------------------- 题目3 路径和子树的异或

struct Edge3 {
	int u, v;
};

static void reset03a() {
	std::memset(p03a::head, 0, sizeof(p03a::head));
	std::memset(p03a::deep, 0, sizeof(p03a::deep));
	std::memset(p03a::siz, 0, sizeof(p03a::siz));
	std::memset(p03a::stjump, 0, sizeof(p03a::stjump));
	std::memset(p03a::dfn, 0, sizeof(p03a::dfn));
	std::memset(p03a::root1, 0, sizeof(p03a::root1));
	std::memset(p03a::root2, 0, sizeof(p03a::root2));
	p03a::cntg = 0;
	p03a::cntt = 0;
	p03a::cntd = 0;
}

static void reset03b() {
	std::memset(p03b::head, 0, sizeof(p03b::head));
	std::memset(p03b::deep, 0, sizeof(p03b::deep));
	std::memset(p03b::siz, 0, sizeof(p03b::siz));
	std::memset(p03b::stjump, 0, sizeof(p03b::stjump));
	std::memset(p03b::dfn, 0, sizeof(p03b::dfn));
	std::memset(p03b::root1, 0, sizeof(p03b::root1));
	std::memset(p03b::root2, 0, sizeof(p03b::root2));
	p03b::cntg = 0;
	p03b::cntt = 0;
	p03b::cntd = 0;
}

// 朴素：子树 = 往上爬能碰到 x 的点；路径 = u、v 各自爬到 lca 上的点
static std::vector<int> brute03(int n, const std::vector<int> &val,
		const std::vector<Edge3> &edges, const std::vector<std::array<int, 4>> &qs) {
	std::vector<std::vector<int>> g(n + 1);
	for (size_t i = 0; i < edges.size(); i++) {
		g[edges[i].u].push_back(edges[i].v);
		g[edges[i].v].push_back(edges[i].u);
	}
	std::vector<int> par(n + 1, 0), dep(n + 1, 0);
	std::vector<int> st;
	st.push_back(1);
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		for (size_t i = 0; i < g[u].size(); i++) {
			int v = g[u][i];
			if (v == par[u]) {
				continue;
			}
			par[v] = u;
			dep[v] = dep[u] + 1;
			st.push_back(v);
		}
	}
	std::vector<int> res;
	for (size_t k = 0; k < qs.size(); k++) {
		if (qs[k][0] == 1) {
			int x = qs[k][1], y = qs[k][2];
			int best = -1;
			for (int u = 1; u <= n; u++) {
				int cur = u;
				while (cur != 0 && cur != x) {
					cur = par[cur];
				}
				if (cur == x) {
					int v = val[u] ^ y;
					if (best < 0 || v > best) {
						best = v;
					}
				}
			}
			res.push_back(best);
		} else {
			int x = qs[k][1], y = qs[k][2], z = qs[k][3];
			int a = x, b = y;
			int best = -1;
			while (a != b) {
				if (dep[a] >= dep[b]) {
					int v = val[a] ^ z;
					if (best < 0 || v > best) {
						best = v;
					}
					a = par[a];
				} else {
					int v = val[b] ^ z;
					if (best < 0 || v > best) {
						best = v;
					}
					b = par[b];
				}
			}
			int v = val[a] ^ z;
			if (best < 0 || v > best) {
				best = v;
			}
			res.push_back(best);
		}
	}
	return res;
}

static void check03(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(2, 10);
		std::vector<int> val(n + 1);
		for (int i = 1; i <= n; i++) {
			val[i] = rndInt(1, (1 << 10) - 1);
		}
		std::vector<Edge3> edges;
		for (int i = 2; i <= n; i++) {
			Edge3 e;
			e.u = rndInt(1, i - 1);
			e.v = i;
			edges.push_back(e);
		}
		int m = rndInt(1, 10);
		std::vector<std::array<int, 4>> qs;
		for (int i = 0; i < m; i++) {
			std::array<int, 4> q;
			q[0] = rndInt(1, 2);
			q[1] = rndInt(1, n);
			q[2] = rndInt(1, n);
			q[3] = rndInt(0, (1 << 10) - 1);
			qs.push_back(q);
		}
		reset03a();
		reset03b();
		for (int i = 1; i <= n; i++) {
			p03a::arr[i] = val[i];
			p03b::arr[i] = val[i];
		}
		for (size_t i = 0; i < edges.size(); i++) {
			p03a::addEdge(edges[i].u, edges[i].v);
			p03a::addEdge(edges[i].v, edges[i].u);
			p03b::addEdge(edges[i].u, edges[i].v);
			p03b::addEdge(edges[i].v, edges[i].u);
		}
		p03a::dfs1(1, 0);
		p03a::dfs2(1, 0);
		p03b::dfs1(1, 0);
		p03b::dfs2(1, 0);
		std::vector<int> exp = brute03(n, val, edges, qs);
		bool ok = true;
		for (int i = 0; i < m && ok; i++) {
			int r1, r2;
			if (qs[i][0] == 1) {
				r1 = p03a::query(qs[i][2], p03a::root1[p03a::dfn[qs[i][1]] - 1],
						p03a::root1[p03a::dfn[qs[i][1]] + p03a::siz[qs[i][1]] - 1]);
				r2 = p03b::query(qs[i][2], p03b::root1[p03b::dfn[qs[i][1]] - 1],
						p03b::root1[p03b::dfn[qs[i][1]] + p03b::siz[qs[i][1]] - 1]);
			} else {
				int lcafaA = p03a::stjump[p03a::lca(qs[i][1], qs[i][2])][0];
				int qa = p03a::query(qs[i][3], p03a::root2[lcafaA], p03a::root2[qs[i][1]]);
				int qb = p03a::query(qs[i][3], p03a::root2[lcafaA], p03a::root2[qs[i][2]]);
				r1 = qa > qb ? qa : qb;
				int lcafaB = p03b::stjump[p03b::lca(qs[i][1], qs[i][2])][0];
				int pb = p03b::query(qs[i][3], p03b::root2[lcafaB], p03b::root2[qs[i][1]]);
				int pc = p03b::query(qs[i][3], p03b::root2[lcafaB], p03b::root2[qs[i][2]]);
				r2 = pb > pc ? pb : pc;
			}
			if (r1 != exp[i] || r2 != exp[i]) {
				printf("  q%d op=%d exp=%d a=%d b=%d\n", i, qs[i][0], exp[i], r1, r2);
				ok = false;
			}
		}
		if (!ok) {
			fail("03 随机对拍", t);
			return;
		}
	}
	printf("03 random %d rounds : pass\n", rounds);
}

static void sample03() {
	// 手算：链 1-2-3，点权 1 3 2
	// 子树查询 1 1 0 -> 全树 {1,3,2} 异或 0 最大 = 3
	// 路径查询 2 1 3 3 -> 路径 1,2,3，异或 3 最大 = max(1^3=2, 3^3=0, 2^3=1) = 2
	int n = 3;
	std::vector<int> val(n + 1);
	val[1] = 1;
	val[2] = 3;
	val[3] = 2;
	std::vector<Edge3> edges;
	for (int i = 2; i <= n; i++) {
		Edge3 e;
		e.u = i - 1;
		e.v = i;
		edges.push_back(e);
	}
	reset03a();
	reset03b();
	for (int i = 1; i <= n; i++) {
		p03a::arr[i] = val[i];
		p03b::arr[i] = val[i];
	}
	for (size_t i = 0; i < edges.size(); i++) {
		p03a::addEdge(edges[i].u, edges[i].v);
		p03a::addEdge(edges[i].v, edges[i].u);
		p03b::addEdge(edges[i].u, edges[i].v);
		p03b::addEdge(edges[i].v, edges[i].u);
	}
	p03a::dfs1(1, 0);
	p03a::dfs2(1, 0);
	p03b::dfs1(1, 0);
	p03b::dfs2(1, 0);
	int a1 = p03a::query(0, p03a::root1[p03a::dfn[1] - 1], p03a::root1[p03a::dfn[1] + p03a::siz[1] - 1]);
	int b1 = p03b::query(0, p03b::root1[p03b::dfn[1] - 1], p03b::root1[p03b::dfn[1] + p03b::siz[1] - 1]);
	int lfA = p03a::stjump[p03a::lca(1, 3)][0];
	int x1 = p03a::query(3, p03a::root2[lfA], p03a::root2[1]);
	int x2 = p03a::query(3, p03a::root2[lfA], p03a::root2[3]);
	int a2 = x1 > x2 ? x1 : x2;
	int lfB = p03b::stjump[p03b::lca(1, 3)][0];
	int y1 = p03b::query(3, p03b::root2[lfB], p03b::root2[1]);
	int y2 = p03b::query(3, p03b::root2[lfB], p03b::root2[3]);
	int b2 = y1 > y2 ? y1 : y2;
	printf("03 sample : subtree(1)^0 = %d/%d  path(1,3)^3 = %d/%d  (expect 3, 2)\n", a1, b1, a2, b2);
	if (a1 != 3 || b1 != 3 || a2 != 2 || b2 != 2) {
		fail("03 手算样例", -1);
	}
}

static void big03() {
	// 最大规模：n = m = 1e5 的链（专门压递归深度）
	int n = 100000;
	reset03a();
	reset03b();
	for (int i = 1; i <= n; i++) {
		p03a::arr[i] = rndInt(1, (1 << 30) - 1);
		p03b::arr[i] = p03a::arr[i];
	}
	for (int i = 2; i <= n; i++) {
		p03a::addEdge(i - 1, i);
		p03a::addEdge(i, i - 1);
		p03b::addEdge(i - 1, i);
		p03b::addEdge(i, i - 1);
	}
	p03a::dfs1(1, 0);
	p03a::dfs2(1, 0);
	p03b::dfs1(1, 0);
	p03b::dfs2(1, 0);
	long long sum1 = 0, sum2 = 0;
	for (int k = 0; k < 100000; k++) {
		if (k % 2 == 0) {
			int x = rndInt(1, n), y = rndInt(0, (1 << 30) - 1);
			sum1 += p03a::query(y, p03a::root1[p03a::dfn[x] - 1],
					p03a::root1[p03a::dfn[x] + p03a::siz[x] - 1]);
			sum2 += p03b::query(y, p03b::root1[p03b::dfn[x] - 1],
					p03b::root1[p03b::dfn[x] + p03b::siz[x] - 1]);
		} else {
			int x = rndInt(1, n), y = rndInt(1, n), z = rndInt(0, (1 << 30) - 1);
			int lfA = p03a::stjump[p03a::lca(x, y)][0];
			int q1 = p03a::query(z, p03a::root2[lfA], p03a::root2[x]);
			int q2 = p03a::query(z, p03a::root2[lfA], p03a::root2[y]);
			sum1 += q1 > q2 ? q1 : q2;
			int lfB = p03b::stjump[p03b::lca(x, y)][0];
			int p1 = p03b::query(z, p03b::root2[lfB], p03b::root2[x]);
			int p2 = p03b::query(z, p03b::root2[lfB], p03b::root2[y]);
			sum2 += p1 > p2 ? p1 : p2;
		}
	}
	printf("03 big : n=1e5 chain m=1e5, nodes a=%d/%d b=%d/%d, sum=%lld/%lld\n", p03a::cntt,
			p03a::MAXT, p03b::cntt, p03b::MAXT, sum1, sum2);
	if (sum1 != sum2) {
		fail("03 大数据两版不一致", -1);
	}
	if (p03a::cntt >= p03a::MAXT || p03b::cntt >= p03b::MAXT) {
		fail("03 节点池越界", -1);
	}
}

// ---------------------------------------------------------------- 题目4 美味

static std::vector<int> brute04(const std::vector<int> &arr, const std::vector<std::array<int, 4>> &qs) {
	std::vector<int> res;
	for (size_t k = 0; k < qs.size(); k++) {
		int b = qs[k][0], x = qs[k][1], l = qs[k][2], r = qs[k][3];
		int best = -1;
		for (int i = l; i <= r; i++) {
			int v = b ^ (arr[i] + x);
			if (best < 0 || v > best) {
				best = v;
			}
		}
		res.push_back(best);
	}
	return res;
}

static void check04(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(1, 12);
		std::vector<int> arr(n + 1);
		for (int i = 1; i <= n; i++) {
			arr[i] = rndInt(0, 1000);
		}
		int m = rndInt(1, 12);
		std::vector<std::array<int, 4>> qs;
		for (int i = 0; i < m; i++) {
			std::array<int, 4> q;
			q[0] = rndInt(0, 1000);
			q[1] = rndInt(0, 1000);
			q[2] = rndInt(1, n);
			q[3] = rndInt(q[2], n);
			qs.push_back(q);
		}
		std::vector<int> exp = brute04(arr, qs);
		for (int pass = 0; pass < 2; pass++) {
			if (pass == 0) {
				p04a::n = n;
				for (int i = 1; i <= n; i++) {
					p04a::arr[i] = arr[i];
				}
				p04a::prepare();
			} else {
				p04b::n = n;
				for (int i = 1; i <= n; i++) {
					p04b::arr[i] = arr[i];
				}
				p04b::prepare();
			}
			for (int i = 0; i < m; i++) {
				int got = pass == 0 ? p04a::compute(qs[i][0], qs[i][1], qs[i][2], qs[i][3])
						: p04b::compute(qs[i][0], qs[i][1], qs[i][2], qs[i][3]);
				if (got != exp[i]) {
					printf("  q%d exp=%d got=%d (pass %d)\n", i, exp[i], got, pass);
					fail("04 随机对拍", t);
					return;
				}
			}
		}
	}
	printf("04 random %d rounds : pass\n", rounds);
}

static void sample04() {
	// 手算：arr = [1,2]，b=0 x=0 l=1 r=2 -> max(1,2) = 2
	std::vector<int> arr(3);
	arr[1] = 1;
	arr[2] = 2;
	std::vector<std::array<int, 4>> qs;
	std::array<int, 4> q;
	q[0] = 0;
	q[1] = 0;
	q[2] = 1;
	q[3] = 2;
	qs.push_back(q);
	std::vector<int> exp = brute04(arr, qs);
	p04a::n = 2;
	p04a::arr[1] = 1;
	p04a::arr[2] = 2;
	p04a::prepare();
	p04b::n = 2;
	p04b::arr[1] = 1;
	p04b::arr[2] = 2;
	p04b::prepare();
	printf("04 sample : b=0 x=0 [1,2] -> %d/%d (expect %d)\n", p04a::compute(0, 0, 1, 2),
			p04b::compute(0, 0, 1, 2), exp[0]);
	if (p04a::compute(0, 0, 1, 2) != exp[0] || p04b::compute(0, 0, 1, 2) != exp[0]) {
		fail("04 手算样例", -1);
	}
}

static void big04() {
	// 最大规模：n = 2e5, m = 1e5，抽 200 条和暴力对拍（其余只跑通）
	int n = 200000;
	std::vector<int> arr(n + 1);
	for (int i = 1; i <= n; i++) {
		arr[i] = rndInt(0, 99999);
	}
	p04a::n = n;
	for (int i = 1; i <= n; i++) {
		p04a::arr[i] = arr[i];
	}
	p04a::prepare();
	int m = 100000;
	long long sum1 = 0;
	std::vector<std::array<int, 4>> qs;
	for (int i = 0; i < m; i++) {
		std::array<int, 4> q;
		q[0] = rndInt(0, 99999);
		q[1] = rndInt(0, 99999);
		q[2] = rndInt(1, n);
		q[3] = rndInt(q[2], n);
		qs.push_back(q);
		sum1 += p04a::compute(q[0], q[1], q[2], q[3]);
	}
	int bad = 0;
	for (int i = 0; i < 200; i++) {
		std::vector<std::array<int, 4>> one;
		one.push_back(qs[(size_t) i]);
		std::vector<int> exp = brute04(arr, one);
		if (p04a::compute(qs[i][0], qs[i][1], qs[i][2], qs[i][3]) != exp[0]) {
			bad++;
		}
	}
	printf("04 big : n=2e5 m=1e5, nodes=%d/%d, sum=%lld, brute-check bad=%d\n", p04a::cnt,
			p04a::MAXT, sum1, bad);
	if (bad) {
		fail("04 大数据暴力抽检", -1);
	}
	if (p04a::cnt >= p04a::MAXT) {
		fail("04 节点池越界", -1);
	}
}

// ---------------------------------------------------------------- 题目5 能量密度

static int brute05(const std::vector<int> &arr) {
	int n = (int) arr.size() - 1;
	int best = 0;
	for (int l = 1; l <= n; l++) {
		for (int r = l + 1; r <= n; r++) {
			// 找次大值：必须同时记住最大值的下标，最大值换了人，次大值就是它腾出来的位置
			int mx1 = -1, mx2 = -1, pos1 = -1, pos2 = -1;
			for (int i = l; i <= r; i++) {
				if (arr[i] > mx1) {
					mx2 = mx1;
					pos2 = pos1;
					mx1 = arr[i];
					pos1 = i;
				} else if (arr[i] > mx2) {
					mx2 = arr[i];
					pos2 = i;
				}
			}
			for (int i = l; i <= r; i++) {
				if (i != pos2) {
					int v = mx2 ^ arr[i];
					if (v > best) {
						best = v;
					}
				}
			}
		}
	}
	return best;
}

static void check05(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(2, 10);
		// 没有重复数字
		std::vector<int> pool;
		for (int i = 0; i < 200; i++) {
			pool.push_back(rndInt(0, 1000000000));
		}
		std::sort(pool.begin(), pool.end());
		pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
		std::vector<int> arr(n + 1);
		for (int i = 1; i <= n; i++) {
			arr[i] = pool[(size_t) i];
		}
		// 打乱位置
		for (int i = n; i >= 2; i--) {
			int j = rndInt(1, i);
			std::swap(arr[i], arr[j]);
		}
		int exp = brute05(arr);
		p05a::n = n;
		p05a::cnt = 0;
		for (int i = 1; i <= n; i++) {
			p05a::arr[i][0] = i;
			p05a::arr[i][1] = arr[i];
		}
		p05a::prepare();
		int r1 = p05a::compute();
		p05b::n = n;
		p05b::cnt = 0;
		p05b::arr.assign(n + 1, std::make_pair(0, 0));
		for (int i = 1; i <= n; i++) {
			p05b::arr[i].first = i;
			p05b::arr[i].second = arr[i];
		}
		p05b::prepare();
		int r2 = p05b::compute();
		if (r1 != exp || r2 != exp) {
			printf("  exp=%d a=%d b=%d n=%d\n", exp, r1, r2, n);
			fail("05 随机对拍", t);
			return;
		}
	}
	printf("05 random %d rounds : pass\n", rounds);
}

static void sample05() {
	// 手算：arr = [1,2]，唯一长度 >= 2 的子数组是整段
	// 次大值 = 1，可选的另一个数是 2，1 ^ 2 = 3
	std::vector<int> arr(3);
	arr[1] = 1;
	arr[2] = 2;
	p05a::n = 2;
	p05a::cnt = 0;
	for (int i = 1; i <= 2; i++) {
		p05a::arr[i][0] = i;
		p05a::arr[i][1] = arr[i];
	}
	p05a::prepare();
	p05b::n = 2;
	p05b::cnt = 0;
	p05b::arr.assign(3, std::make_pair(0, 0));
	for (int i = 1; i <= 2; i++) {
		p05b::arr[i].first = i;
		p05b::arr[i].second = arr[i];
	}
	p05b::prepare();
	printf("05 sample : [1,2] -> %d/%d (expect %d)\n", p05a::compute(), p05b::compute(), brute05(arr));
	if (p05a::compute() != 3 || p05b::compute() != 3) {
		fail("05 手算样例", -1);
	}
}

static void big05() {
	// 最大规模 n = 5e4（没有重复数字）
	int n = 50000;
	std::vector<int> pool;
	for (int i = 0; i < n * 2; i++) {
		pool.push_back(rndInt(0, 1000000000));
	}
	std::sort(pool.begin(), pool.end());
	pool.erase(std::unique(pool.begin(), pool.end()), pool.end());
	std::vector<int> arr(n + 1);
	for (int i = 1; i <= n; i++) {
		arr[i] = pool[(size_t) i];
	}
	for (int i = n; i >= 2; i--) {
		int j = rndInt(1, i);
		std::swap(arr[i], arr[j]);
	}
	p05a::n = n;
	p05a::cnt = 0;
	for (int i = 1; i <= n; i++) {
		p05a::arr[i][0] = i;
		p05a::arr[i][1] = arr[i];
	}
	p05a::prepare();
	int r1 = p05a::compute();
	printf("05 big : n=5e4, ans=%d, nodes=%d/%d\n", r1, p05a::cnt, p05a::MAXT);
	if (p05a::cnt >= p05a::MAXT) {
		fail("05 节点池越界", -1);
	}
}

// ---------------------------------------------------------------- 题目6 异或运算

static std::vector<int> brute06(const std::vector<int> &x, const std::vector<int> &y,
		const std::vector<std::array<int, 5>> &qs) {
	std::vector<int> res;
	for (size_t k = 0; k < qs.size(); k++) {
		std::vector<int> v;
		for (int i = qs[k][0]; i <= qs[k][1]; i++) {
			for (int j = qs[k][2]; j <= qs[k][3]; j++) {
				v.push_back(x[i] ^ y[j]);
			}
		}
		std::sort(v.begin(), v.end(), std::greater<int>());
		res.push_back(v[(size_t) (qs[k][4] - 1)]);
	}
	return res;
}

static void check06(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(1, 5), m = rndInt(1, 6);
		std::vector<int> x(n + 1), y(m + 1);
		for (int i = 1; i <= n; i++) {
			x[i] = (int) (rnd() & 0x7fffffff);
		}
		for (int i = 1; i <= m; i++) {
			y[i] = (int) (rnd() & 0x7fffffff);
		}
		int p = rndInt(1, 5);
		std::vector<std::array<int, 5>> qs;
		for (int i = 0; i < p; i++) {
			std::array<int, 5> q;
			q[0] = rndInt(1, n);
			q[1] = rndInt(q[0], n);
			q[2] = rndInt(1, m);
			q[3] = rndInt(q[2], m);
			q[4] = rndInt(1, (q[1] - q[0] + 1) * (q[3] - q[2] + 1));
			qs.push_back(q);
		}
		std::vector<int> exp = brute06(x, y, qs);
		for (int pass = 0; pass < 2; pass++) {
			if (pass == 0) {
				p06a::n = n;
				p06a::m = m;
				p06a::cnt = 0;
				for (int i = 1; i <= n; i++) {
					p06a::x[i] = x[i];
				}
				for (int i = 1; i <= m; i++) {
					p06a::root[i] = p06a::insert(y[i], p06a::root[i - 1]);
				}
			} else {
				p06b::n = n;
				p06b::m = m;
				p06b::cnt = 0;
				for (int i = 1; i <= n; i++) {
					p06b::x[i] = x[i];
				}
				for (int i = 1; i <= m; i++) {
					p06b::root[i] = p06b::insert(y[i], p06b::root[i - 1]);
				}
			}
			for (int i = 0; i < p; i++) {
				int got = pass == 0 ? p06a::maxKth(qs[i][0], qs[i][1], qs[i][2], qs[i][3], qs[i][4])
						: p06b::maxKth(qs[i][0], qs[i][1], qs[i][2], qs[i][3], qs[i][4]);
				if (got != exp[i]) {
					printf("  q%d exp=%d got=%d pass=%d\n", i, exp[i], got, pass);
					fail("06 随机对拍", t);
					return;
				}
			}
		}
	}
	printf("06 random %d rounds : pass\n", rounds);
}

static void sample06() {
	// 手算：x = [1,2]，y = [3]
	// mat = [[1^3=2],[2^3=1]]，k=1 -> 2
	p06a::n = 2;
	p06a::m = 1;
	p06a::cnt = 0;
	p06a::x[1] = 1;
	p06a::x[2] = 2;
	p06a::root[1] = p06a::insert(3, p06a::root[0]);
	p06b::n = 2;
	p06b::m = 1;
	p06b::cnt = 0;
	p06b::x[1] = 1;
	p06b::x[2] = 2;
	p06b::root[1] = p06b::insert(3, p06b::root[0]);
	printf("06 sample : x={1,2} y={3} k=1 -> %d/%d (expect 2)\n", p06a::maxKth(1, 2, 1, 1, 1),
			p06b::maxKth(1, 2, 1, 1, 1));
	if (p06a::maxKth(1, 2, 1, 1, 1) != 2 || p06b::maxKth(1, 2, 1, 1, 1) != 2) {
		fail("06 手算样例", -1);
	}
}

static void big06() {
	// 最大规模：n = 1000, m = 3e5, p = 500
	int n = 1000, m = 300000;
	p06a::n = n;
	p06a::m = m;
	p06a::cnt = 0;
	for (int i = 1; i <= n; i++) {
		p06a::x[i] = (int) (rnd() & 0x7fffffff);
	}
	for (int i = 1; i <= m; i++) {
		p06a::root[i] = p06a::insert((int) (rnd() & 0x7fffffff), p06a::root[i - 1]);
	}
	long long sum = 0;
	for (int k = 0; k < 500; k++) {
		int xl = rndInt(1, n), xr = rndInt(xl, n);
		int yl = rndInt(1, m), yr = rndInt(yl, m);
		int cnt = (xr - xl + 1) * (yr - yl + 1);
		sum += p06a::maxKth(xl, xr, yl, yr, rndInt(1, cnt));
	}
	printf("06 big : n=%d m=%d p=500, nodes=%d/%d, sum=%lld\n", n, m, p06a::cnt, p06a::MAXT, sum);
	if (p06a::cnt > p06a::MAXT) {
		fail("06 节点池越界", -1);
	}
}

// ---------------------------------------------------------------- 题目7 前 k 大两两异或和

static void clear07a(int used) {
	std::memset(p07a::tree, 0, sizeof(int) * 2 * (size_t) (used + 2));
	std::memset(p07a::pass, 0, sizeof(int) * (size_t) (used + 2));
	std::memset(p07a::sum, 0, sizeof(int) * (size_t) (p07a::BIT + 1) * (size_t) (used + 2));
	p07a::cnt = 1;
}

static void clear07b(int used) {
	std::memset(p07b::tree, 0, sizeof(int) * 2 * (size_t) (used + 2));
	std::memset(p07b::pass, 0, sizeof(int) * (size_t) (used + 2));
	std::memset(p07b::sum, 0, sizeof(int) * (size_t) (p07b::BIT + 1) * (size_t) (used + 2));
	p07b::cnt = 1;
}

static long long brute07(const std::vector<int> &arr, int k) {
	int n = (int) arr.size() - 1;
	std::vector<int> v;
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			v.push_back(arr[i] ^ arr[j]);
		}
	}
	std::sort(v.begin(), v.end(), std::greater<int>());
	long long ans = 0;
	for (int i = 0; i < k && i < (int) v.size(); i++) {
		ans = (ans + v[(size_t) i]) % 1000000007;
	}
	return ans;
}

static void check07(int rounds) {
	for (int t = 0; t < rounds; t++) {
		int n = rndInt(1, 10);
		std::vector<int> arr(n + 1);
		for (int i = 1; i <= n; i++) {
			arr[i] = rndInt(0, 1000000000);
		}
		int maxK = n * (n - 1) / 2;
		int k = rndInt(0, maxK);
		long long exp = brute07(arr, k);
		p07a::n = n;
		p07a::k = k;
		for (int i = 1; i <= n; i++) {
			p07a::arr[i] = arr[i];
		}
		long long r1 = 0;
		if (k != 0) {
			p07a::prepare();
			r1 = p07a::compute();
			clear07a(p07a::cnt);
		}
		p07b::n = n;
		p07b::k = k;
		for (int i = 1; i <= n; i++) {
			p07b::arr[i] = arr[i];
		}
		long long r2 = 0;
		if (k != 0) {
			p07b::prepare();
			r2 = p07b::compute();
			clear07b(p07b::cnt);
		}
		if (r1 != exp || r2 != exp) {
			printf("  n=%d k=%d exp=%lld a=%lld b=%lld\n", n, k, exp, r1, r2);
			fail("07 随机对拍", t);
			return;
		}
	}
	printf("07 random %d rounds : pass\n", rounds);
}

static void sample07() {
	// 手算：arr = [1,2,4]，两两异或 = 1^2=3, 1^4=5, 2^4=6
	// k = 1 -> 6；k = 3 -> 3 + 5 + 6 = 14
	std::vector<int> arr(4);
	arr[1] = 1;
	arr[2] = 2;
	arr[3] = 4;
	p07a::n = 3;
	for (int i = 1; i <= 3; i++) {
		p07a::arr[i] = arr[i];
	}
	p07a::cnt = 1;
	p07a::k = 1;
	p07a::prepare();
	long long a1 = p07a::compute();
	clear07a(p07a::cnt);
	p07a::n = 3;
	for (int i = 1; i <= 3; i++) {
		p07a::arr[i] = arr[i];
	}
	p07a::k = 3;
	p07a::prepare();
	long long a3 = p07a::compute();
	clear07a(p07a::cnt);

	p07b::n = 3;
	for (int i = 1; i <= 3; i++) {
		p07b::arr[i] = arr[i];
	}
	p07b::cnt = 1;
	p07b::k = 1;
	p07b::prepare();
	long long b1 = p07b::compute();
	clear07b(p07b::cnt);
	p07b::n = 3;
	for (int i = 1; i <= 3; i++) {
		p07b::arr[i] = arr[i];
	}
	p07b::k = 3;
	p07b::prepare();
	long long b3 = p07b::compute();
	clear07b(p07b::cnt);
	printf("07 sample : [1,2,4] k=1 -> %lld/%lld (expect %lld)  k=3 -> %lld/%lld (expect %lld)\n", a1,
			b1, brute07(arr, 1), a3, b3, brute07(arr, 3));
	if (a1 != brute07(arr, 1) || b1 != brute07(arr, 1) || a3 != 14 || b3 != 14) {
		fail("07 手算样例", -1);
	}
}

static void big07() {
	// 最大规模：n = 5e4，k = 全部（最大）
	int n = 50000;
	std::vector<int> arr(n + 1);
	for (int i = 1; i <= n; i++) {
		arr[i] = rndInt(0, 1000000000);
	}
	int k = (int) ((long long) n * (n - 1) / 2);
	p07a::n = n;
	p07a::k = k;
	for (int i = 1; i <= n; i++) {
		p07a::arr[i] = arr[i];
	}
	p07a::cnt = 1;
	p07a::prepare();
	long long r = p07a::compute();
	int nodes = p07a::cnt;
	clear07a(nodes);
	// k = 全部时，答案就是把所有两两异或加起来，用一个 O(n * 31) 的独立算式交叉验证
	long long cross = 0;
	for (int b = 0; b <= 30; b++) {
		long long ones = 0;
		for (int i = 1; i <= n; i++) {
			if ((arr[i] >> b) & 1) {
				ones++;
			}
		}
		long long pairs = ones * ((long long) n - ones);
		cross = (cross + (pairs % 1000000007) * ((1LL << b) % 1000000007)) % 1000000007;
	}
	printf("07 big : n=5e4 k=all, nodes=%d/%d, ans=%lld, cross=%lld\n", nodes, p07a::MAXT, r, cross);
	if (p07a::cnt > p07a::MAXT) {
		fail("07 节点池越界", -1);
	}
	if (r != cross) {
		fail("07 大数据交叉验证", -1);
	}
}

// ---------------------------------------------------------------- main

int main(int argc, char **argv) {
	// 输出重定向到管道时是全缓冲的，跑一半看不出进行到哪，这里关掉缓冲
	setvbuf(stdout, NULL, _IONBF, 0);
	clock_t beg = clock();
	// 可选参数：只跑某一组，方便定位（不带参数 = 全跑）；b1..b7 = 单跑某题大数据
	const char *only = argc > 1 ? argv[1] : "";
	bool all = only[0] == 0;
	auto want = [&](const char *tag) { return all || std::strcmp(only, tag) == 0; };
	printf("[start]\n");
	if (want("sample")) {
		sample01();
		sample02();
		sample03();
		sample04();
		sample05();
		sample06();
		sample07();
	}
	if (want("check")) {
		check01(400);
		check02(400);
		check03(400);
		check04(400);
		check05(400);
		check06(400);
		check07(400);
	}
	if (want("big") || want("b1")) {
		big01();
	}
	if (want("big") || want("b2")) {
		big02();
	}
	if (want("big") || want("b3")) {
		big03();
	}
	if (want("big") || want("b4")) {
		big04();
	}
	if (want("big") || want("b5")) {
		big05();
	}
	if (want("big") || want("b6")) {
		big06();
	}
	if (want("big") || want("b7")) {
		big07();
	}
	double sec = (double) (clock() - beg) / CLOCKS_PER_SEC;
	if (failures == 0) {
		printf("all pass  (%.2f s)\n", sec);
	} else {
		printf("%d FAILURES  (%.2f s)\n", failures, sec);
		return 1;
	}
	return 0;
}