// class174 随机对拍 & 边界测试
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests
//
// 说明：
// 1）用 #define NO_MAIN 屏蔽每个实现文件的 main，再把实现文件包进 namespace，
//    这样 10 个文件里同名的全局变量（n、m、fa、siz、ans、blen...）互不冲突
// 2）每道题都拿「暴力解」对拍：...1.cpp 是 Java 直译版（fread ReaderWriter + 手写快排），
//    ...2.cpp 是原稿里注释掉的 C++ 版（scanf/fastio + std::sort），
//    两版都必须和暴力解一致，顺便验证「两版等价」
// 3）每道题的块长都故意配成会切出多块：题目1 用 n 到 640（blen=300 会切 1~3 块），
//    题目3 用 n 到 40（blen=sqrt(n)），题目4、5 用 q/m 到 15/12（blen 约 4~6）
// 4）随机数用 std::mt19937，固定种子，可复现

#define NO_MAIN

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>

namespace p01x {
#include "Code01_FutureDiary1.cpp"
}
namespace p01y {
#include "Code01_FutureDiary2.cpp"
}
namespace p02x {
#include "Code02_MagicGirl1.cpp"
}
namespace p02y {
#include "Code02_MagicGirl2.cpp"
}
namespace p03x {
#include "Code03_ColorfulWorld1.cpp"
}
namespace p03y {
#include "Code03_ColorfulWorld2.cpp"
}
namespace p04x {
#include "Code04_Bridge1.cpp"
}
namespace p04y {
#include "Code04_Bridge2.cpp"
}
namespace p05x {
#include "Code05_Lcm1.cpp"
}
namespace p05y {
#include "Code05_Lcm2.cpp"
}

using namespace std;

static int totalCase = 0;
static int failCase = 0;


static mt19937 rng(20260113);

static int rndInt(int lo, int hi) {
	return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

// ======================= 题目1 未来日记 =======================
static bool case01(int seed) {
	rng.seed(seed);
	int N = rndInt(1, 640);   // blen = 300，覆盖 1~3 个序列块
	int M = rndInt(1, 40);
	int V = rndInt(1, 9);
	vector<int> A(N + 1);
	for (int i = 1; i <= N; i++) {
		A[i] = rndInt(1, V);
	}
	vector<int> typ(M + 1), L(M + 1), R(M + 1), X(M + 1), Y(M + 1), K(M + 1);
	for (int i = 1; i <= M; i++) {
		typ[i] = rndInt(1, 2);
		L[i] = rndInt(1, N);
		R[i] = rndInt(L[i], N);
		if (typ[i] == 1) {
			X[i] = rndInt(1, V);
			Y[i] = rndInt(1, V);
		} else {
			K[i] = rndInt(1, R[i] - L[i] + 1);
		}
	}
	// 暴力解
	vector<int> a = A, expect;
	for (int i = 1; i <= M; i++) {
		if (typ[i] == 1) {
			for (int j = L[i]; j <= R[i]; j++) {
				if (a[j] == X[i]) a[j] = Y[i];
			}
		} else {
			vector<int> tmp(a.begin() + L[i], a.begin() + R[i] + 1);
			sort(tmp.begin(), tmp.end());
			expect.push_back(tmp[K[i] - 1]);
		}
	}
	vector<int> got;
	// 版本1
	{
		p01x::n = N;
		p01x::m = M;
		for (int i = 1; i <= N; i++) p01x::arr[i] = A[i];
		p01x::prepare();
		for (int i = 1; i <= M; i++) {
			if (typ[i] == 1) p01x::update(L[i], R[i], X[i], Y[i]);
			else got.push_back(p01x::query(L[i], R[i], K[i]));
		}
	}
	bool ok = got == expect;
	if (!ok) return false;
	// 版本2
	got.clear();
	{
		p01y::n = N;
		p01y::m = M;
		for (int i = 1; i <= N; i++) p01y::arr[i] = A[i];
		p01y::prepare();
		for (int i = 1; i <= M; i++) {
			if (typ[i] == 1) p01y::update(L[i], R[i], X[i], Y[i]);
			else got.push_back(p01y::query(L[i], R[i], K[i]));
		}
	}
	return got == expect;
}

// ======================= 题目2 魔法少女网站 =======================
static bool case02(int seed) {
	rng.seed(seed);
	int N = rndInt(1, 14);
	int M = rndInt(1, 20);
	int V = rndInt(1, 5);
	vector<int> A(N + 1);
	for (int i = 1; i <= N; i++) {
		A[i] = rndInt(1, V);
	}
	vector<int> typ(M + 1), X(M + 1), Y(M + 1), Vv(M + 1);
	for (int i = 1; i <= M; i++) {
		typ[i] = rndInt(1, 2);
		if (typ[i] == 1) {
			X[i] = rndInt(1, N);
			Vv[i] = rndInt(1, V);
		} else {
			X[i] = rndInt(1, N);
			Y[i] = rndInt(X[i], N);
			Vv[i] = rndInt(1, V);
		}
	}
	// 暴力解
	vector<int> a = A;
	vector<long long> expect;
	for (int i = 1; i <= M; i++) {
		if (typ[i] == 1) {
			a[X[i]] = Vv[i];
		} else {
			long long cnt = 0;
			for (int l = X[i]; l <= Y[i]; l++) {
				int mx = 0;
				for (int r = l; r <= Y[i]; r++) {
					mx = max(mx, a[r]);
					if (mx <= Vv[i]) cnt++;
				}
			}
			expect.push_back(cnt);
		}
	}
	vector<long long> got;
	// 版本1
	{
		p02x::n = N;
		p02x::m = M;
		for (int i = 1; i <= N; i++) p02x::arr[i] = A[i];
		for (int i = 1; i <= M; i++) {
			p02x::op[i] = typ[i];
			p02x::x[i] = X[i];
			p02x::y[i] = Y[i];
			p02x::v[i] = Vv[i];
		}
		p02x::init();
		int blen = 1 << p02x::POW;
		int bnum = (N + blen - 1) / blen;
		for (int i = 1, l, r; i <= bnum; i++) {
			l = (i - 1) * blen + 1;
			r = min(i * blen, N);
			p02x::compute(l, r);
		}
		for (int i = 1; i <= M; i++) {
			if (typ[i] == 2) got.push_back(p02x::ans[i]);
		}
	}
	bool ok = got == expect;
	if (!ok) return false;
	got.clear();
	// 版本2
	{
		p02y::n = N;
		p02y::m = M;
		for (int i = 1; i <= N; i++) p02y::arr[i] = A[i];
		for (int i = 1; i <= M; i++) {
			p02y::op[i] = typ[i];
			p02y::x[i] = X[i];
			p02y::y[i] = Y[i];
			p02y::v[i] = Vv[i];
		}
		p02y::init();
		int blen = 1 << p02y::POW;
		int bnum = (N + blen - 1) / blen;
		for (int i = 1, l, r; i <= bnum; i++) {
			l = (i - 1) * blen + 1;
			r = min(i * blen, N);
			p02y::compute(l, r);
		}
		for (int i = 1; i <= M; i++) {
			if (typ[i] == 2) got.push_back(p02y::ans[i]);
		}
	}
	return got == expect;
}

// ======================= 题目3 五彩斑斓的世界 =======================
static bool case03(int seed) {
	rng.seed(seed);
	int N = rndInt(1, 40);
	int M = rndInt(1, 25);
	int V = rndInt(1, 10);
	vector<int> A(N + 1);
	for (int i = 1; i <= N; i++) {
		A[i] = rndInt(0, V);
	}
	vector<int> typ(M + 1), L(M + 1), R(M + 1), X(M + 1);
	for (int i = 1; i <= M; i++) {
		typ[i] = rndInt(1, 2);
		L[i] = rndInt(1, N);
		R[i] = rndInt(L[i], N);
		X[i] = rndInt(0, V);
	}
	// 暴力解
	vector<int> a = A;
	vector<int> expect;
	for (int i = 1; i <= M; i++) {
		if (typ[i] == 1) {
			for (int j = L[i]; j <= R[i]; j++) {
				if (a[j] > X[i]) a[j] -= X[i];
			}
		} else {
			int cnt = 0;
			for (int j = L[i]; j <= R[i]; j++) {
				if (a[j] == X[i]) cnt++;
			}
			expect.push_back(cnt);
		}
	}
	vector<int> got;
	// 版本1
	{
		p03x::n = N;
		p03x::m = M;
		for (int i = 1; i <= N; i++) p03x::arr[i] = A[i];
		for (int i = 1; i <= M; i++) {
			p03x::op[i] = typ[i];
			p03x::ql[i] = L[i];
			p03x::qr[i] = R[i];
			p03x::qx[i] = X[i];
		}
		p03x::init();
		p03x::prepare();
		for (int i = 1, l, r; i <= p03x::bnum; i++) {
			l = (i - 1) * p03x::blen + 1;
			r = min(i * p03x::blen, N);
			p03x::compute(l, r);
		}
		for (int i = 1; i <= M; i++) {
			if (typ[i] == 2) got.push_back(p03x::ans[i]);
		}
	}
	bool ok = got == expect;
	if (!ok) return false;
	got.clear();
	// 版本2
	{
		p03y::n = N;
		p03y::m = M;
		for (int i = 1; i <= N; i++) p03y::arr[i] = A[i];
		for (int i = 1; i <= M; i++) {
			p03y::op[i] = typ[i];
			p03y::ql[i] = L[i];
			p03y::qr[i] = R[i];
			p03y::qx[i] = X[i];
		}
		p03y::init();
		p03y::prepare();
		for (int i = 1, l, r; i <= p03y::bnum; i++) {
			l = (i - 1) * p03y::blen + 1;
			r = min(i * p03y::blen, N);
			p03y::compute(l, r);
		}
		for (int i = 1; i <= M; i++) {
			if (typ[i] == 2) got.push_back(p03y::ans[i]);
		}
	}
	return got == expect;
}

// ======================= 题目4 桥梁 =======================
static bool case04(int seed) {
	rng.seed(seed);
	int N = rndInt(2, 6);
	int M = rndInt(1, 8);
	int Q = rndInt(1, 15);
	int W = rndInt(2, 8);
	vector<int> eu(M + 1), ev(M + 1), ew(M + 1);
	for (int i = 1; i <= M; i++) {
		eu[i] = rndInt(1, N);
		ev[i] = rndInt(1, N);
		while (ev[i] == eu[i]) ev[i] = rndInt(1, N);
		ew[i] = rndInt(1, W);
	}
	vector<int> typ(Q + 1), A(Q + 1), B(Q + 1);
	for (int i = 1; i <= Q; i++) {
		typ[i] = rndInt(1, 2);
		if (typ[i] == 1) {
			A[i] = rndInt(1, M);
			B[i] = rndInt(1, W);
		} else {
			A[i] = rndInt(1, N);
			B[i] = rndInt(1, W);
		}
	}
	// 暴力解：边权实时维护 + BFS
	vector<int> ww = ew;
	vector<int> expect;
	for (int i = 1; i <= Q; i++) {
		if (typ[i] == 1) {
			ww[A[i]] = B[i];
		} else {
			vector<int> vis(N + 1, 0);
			vector<int> st;
			st.push_back(A[i]);
			vis[A[i]] = 1;
			while (!st.empty()) {
				int x = st.back();
				st.pop_back();
				for (int e = 1; e <= M; e++) {
					if (ww[e] < B[i]) continue;
					int y = 0;
					if (eu[e] == x) y = ev[e];
					else if (ev[e] == x) y = eu[e];
					if (y != 0 && !vis[y]) {
						vis[y] = 1;
						st.push_back(y);
					}
				}
			}
			int cnt = 0;
			for (int v = 1; v <= N; v++) cnt += vis[v];
			expect.push_back(cnt);
		}
	}
	vector<int> got;
	// 版本1
	{
		p04x::n = N;
		p04x::m = M;
		p04x::q = Q;
		for (int i = 1; i <= M; i++) {
			p04x::u[i] = eu[i];
			p04x::v[i] = ev[i];
			p04x::w[i] = ew[i];
			p04x::edge[i] = i;
		}
		for (int i = 1; i <= Q; i++) {
			p04x::op[i] = typ[i];
			if (typ[i] == 1) {
				p04x::eid[i] = A[i];
				p04x::tow[i] = B[i];
			} else {
				p04x::nid[i] = A[i];
				p04x::car[i] = B[i];
			}
			p04x::operate[i] = i;
		}
		p04x::init();
		p04x::prepare();
		for (int i = 1, l, r; i <= p04x::bnum; i++) {
			l = (i - 1) * p04x::blen + 1;
			r = min(i * p04x::blen, Q);
			p04x::compute(l, r);
		}
		for (int i = 1; i <= Q; i++) {
			if (typ[i] == 2) got.push_back(p04x::ans[i]);
		}
	}
	bool ok = got == expect;
	if (!ok) return false;
	got.clear();
	// 版本2
	{
		p04y::n = N;
		p04y::m = M;
		p04y::q = Q;
		for (int i = 1; i <= M; i++) {
			p04y::u[i] = eu[i];
			p04y::v[i] = ev[i];
			p04y::w[i] = ew[i];
			p04y::edge[i] = i;
		}
		for (int i = 1; i <= Q; i++) {
			p04y::op[i] = typ[i];
			if (typ[i] == 1) {
				p04y::eid[i] = A[i];
				p04y::tow[i] = B[i];
			} else {
				p04y::nid[i] = A[i];
				p04y::car[i] = B[i];
			}
			p04y::operate[i] = i;
		}
		p04y::init();
		p04y::prepare();
		for (int i = 1, l, r; i <= p04y::bnum; i++) {
			l = (i - 1) * p04y::blen + 1;
			r = min(i * p04y::blen, Q);
			p04y::compute(l, r);
		}
		for (int i = 1; i <= Q; i++) {
			if (typ[i] == 2) got.push_back(p04y::ans[i]);
		}
	}
	return got == expect;
}

// ======================= 题目5 最小公倍数 =======================
// 暴力模型：把「走」当成可达状态扩展，(点, 路上最大a, 路上最大b)
// 走一条边等价于合并一次 max，走回头路不改变 max，所以这个模型就是「路径边权lcm」的准确语义
static bool case05(int seed) {
	rng.seed(seed);
	int N = rndInt(2, 5);
	int M = rndInt(1, 8);
	int Q = rndInt(1, 12);
	int V = rndInt(1, 3);
	vector<int> eu(M + 1), ev(M + 1), ea(M + 1), eb(M + 1);
	for (int i = 1; i <= M; i++) {
		eu[i] = rndInt(1, N);
		ev[i] = rndInt(1, N);
		while (ev[i] == eu[i]) ev[i] = rndInt(1, N);
		ea[i] = rndInt(0, V);
		eb[i] = rndInt(0, V);
	}
	vector<int> qu(Q + 1), qv(Q + 1), qa(Q + 1), qb(Q + 1);
	for (int i = 1; i <= Q; i++) {
		qu[i] = rndInt(1, N);
		qv[i] = rndInt(1, N);
		while (qv[i] == qu[i]) qv[i] = rndInt(1, N);
		qa[i] = rndInt(0, V);
		qb[i] = rndInt(0, V);
	}
	// 暴力解
	vector<bool> expect;
	for (int i = 1; i <= Q; i++) {
		int A = qa[i], B = qb[i];
		// vis[x][ma][mb]
		static bool vis[8][8][8];
		memset(vis, 0, sizeof(vis));
		vector<int> st;
		vis[qu[i]][0][0] = true;
		st.push_back(qu[i] * 100 + 0);
		bool find = false;
		while (!st.empty()) {
			int cur = st.back();
			st.pop_back();
			int x = cur / 100, ma = (cur / 10) % 10, mb = cur % 10;
			if (x == qv[i] && ma == A && mb == B) {
				find = true;
				break;
			}
			for (int e = 1; e <= M; e++) {
				if (ea[e] > A || eb[e] > B) continue;
				int y = 0;
				if (eu[e] == x) y = ev[e];
				else if (ev[e] == x) y = eu[e];
				if (y == 0) continue;
				int na = max(ma, ea[e]), nb = max(mb, eb[e]);
				if (!vis[y][na][nb]) {
					vis[y][na][nb] = true;
					st.push_back(y * 100 + na * 10 + nb);
				}
			}
		}
		expect.push_back(find);
	}
	vector<bool> got;
	// 版本1
	{
		p05x::n = N;
		p05x::m = M;
		p05x::q = Q;
		for (int i = 1; i <= M; i++) {
			p05x::eu[i] = eu[i];
			p05x::ev[i] = ev[i];
			p05x::ea[i] = ea[i];
			p05x::eb[i] = eb[i];
			p05x::edge[i] = i;
		}
		for (int i = 1; i <= Q; i++) {
			p05x::qu[i] = qu[i];
			p05x::qv[i] = qv[i];
			p05x::qa[i] = qa[i];
			p05x::qb[i] = qb[i];
			p05x::query[i] = i;
		}
		p05x::init();
		p05x::prepare();
		for (int i = 1, l, r; i <= p05x::bnum; i++) {
			l = (i - 1) * p05x::blen + 1;
			r = min(i * p05x::blen, M);
			p05x::compute(l, r);
		}
		for (int i = 1; i <= Q; i++) got.push_back(p05x::ans[i]);
	}
	bool ok = got == expect;
	if (!ok) return false;
	got.clear();
	// 版本2
	{
		p05y::n = N;
		p05y::m = M;
		p05y::q = Q;
		for (int i = 1; i <= M; i++) {
			p05y::eu[i] = eu[i];
			p05y::ev[i] = ev[i];
			p05y::ea[i] = ea[i];
			p05y::eb[i] = eb[i];
			p05y::edge[i] = i;
		}
		for (int i = 1; i <= Q; i++) {
			p05y::qu[i] = qu[i];
			p05y::qv[i] = qv[i];
			p05y::qa[i] = qa[i];
			p05y::qb[i] = qb[i];
			p05y::query[i] = i;
		}
		p05y::init();
		p05y::prepare();
		for (int i = 1, l, r; i <= p05y::bnum; i++) {
			l = (i - 1) * p05y::blen + 1;
			r = min(i * p05y::blen, M);
			p05y::compute(l, r);
		}
		for (int i = 1; i <= Q; i++) got.push_back(p05y::ans[i]);
	}
	return got == expect;
}

static void run(const char* name, bool (*fn)(int), int rounds) {
	int badSeed = 0;
	for (int s = 1; s <= rounds; s++) {
		if (!fn(s)) {
			badSeed = s;
			break;
		}
	}
	totalCase++;
	if (badSeed != 0) {
		failCase++;
		printf("[FAIL] %s（第一处不一致的 seed=%d）\n", name, badSeed);
	} else {
		printf("[ok] %s（%d 组，两版都与暴力一致）\n", name, rounds);
	}
}

int main() {
	const int ROUNDS = 200;
	run("题目1 未来日记 随机对拍", case01, ROUNDS);
	run("题目2 魔法少女网站 随机对拍", case02, ROUNDS);
	run("题目3 五彩斑斓的世界 随机对拍", case03, ROUNDS);
	run("题目4 桥梁 随机对拍", case04, ROUNDS);
	run("题目5 最小公倍数 随机对拍", case05, ROUNDS);
	printf("total=%d fail=%d\n", totalCase, failCase);
	if (failCase == 0) {
		printf("all pass\n");
	}
	return 0;
}
