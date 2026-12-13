// class168 测试与对拍
// 做法：定义 NO_MAIN 后把 12 个实现分别包进 namespace 引入，
// 每个用例都直接操作它们内部的全局数组、调用 compute，拿 ans 和暴力解比对。
// 覆盖：三道题的原题样例 + 300 组小规模随机对拍（含重复值、单点、k 边界）+ 边界用例。
//
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -o bin/tests.exe tests.cpp

#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <vector>

#define NO_MAIN

namespace rk1 {
#include "Code01_RangeKth1.cpp"
}
namespace rk2 {
#include "Code01_RangeKth2.cpp"
}
namespace rk3 {
#include "Code01_RangeKth3.cpp"
}
namespace rk4 {
#include "Code01_RangeKth4.cpp"
}
namespace mk1 {
#include "Code02_MatrixKth1.cpp"
}
namespace mk2 {
#include "Code02_MatrixKth2.cpp"
}
namespace mk3 {
#include "Code02_MatrixKth3.cpp"
}
namespace mk4 {
#include "Code02_MatrixKth4.cpp"
}
namespace me1 {
#include "Code03_Meteors1.cpp"
}
namespace me2 {
#include "Code03_Meteors2.cpp"
}
namespace me3 {
#include "Code03_Meteors3.cpp"
}
namespace me4 {
#include "Code03_Meteors4.cpp"
}

// 线性同余随机数，固定种子保证可复现
static unsigned long long rngState = 88172645463325252ULL;

static unsigned int rnd() {
	rngState = rngState * 6364136223846793005ULL + 1442695040888963407ULL;
	return (unsigned int) (rngState >> 33);
}

static int rint(int lo, int hi) {
	return lo + (int) (rnd() % (unsigned int) (hi - lo + 1));
}

static int fails = 0;

static void expect(bool ok, const char* what) {
	if (!ok) {
		std::cout << "  FAIL: " << what << "\n";
		fails++;
	}
}

// ===================== 题目1：区间第k小（P3834） =====================

int bruteKth(const std::vector<int>& a, int l, int r, int k) {
	std::vector<int> t(a.begin() + l, a.begin() + r + 1);
	std::sort(t.begin(), t.end());
	return t[k - 1];
}

#define RK_SETUP(NS)                                                   \
	for (int i = 1; i <= n; i++) {                                      \
		NS::arr[i].i = i;                                               \
		NS::arr[i].v = a[i];                                            \
	}                                                                   \
	for (int i = 1; i <= q; i++) {                                      \
		NS::qid[i] = i;                                                 \
		NS::l[i] = ql[i];                                               \
		NS::r[i] = qr[i];                                               \
		NS::k[i] = qk[i];                                               \
	}                                                                   \
	NS::n = n;                                                          \
	NS::m = q;                                                          \
	std::memset(NS::tree, 0, sizeof(NS::tree));                         \
	std::sort(NS::arr + 1, NS::arr + n + 1, NS::numberCmp);

// 一次跑四个版本，和暴力解逐条比对
static void checkRK(int n, std::vector<int> a, int q, std::vector<int>& ql, std::vector<int>& qr, std::vector<int>& qk) {
	RK_SETUP(rk1);
	rk1::compute(1, q, 1, n);
	RK_SETUP(rk2);
	rk2::used = 0;
	rk2::compute(1, q, 1, n);
	RK_SETUP(rk3);
	rk3::compute(1, q, 1, n);
	RK_SETUP(rk4);
	rk4::used = 0;
	rk4::compute(1, q, 1, n);
	for (int i = 1; i <= q; i++) {
		int want = bruteKth(a, ql[i], qr[i], qk[i]);
		if (rk1::ans[i] != want || rk2::ans[i] != want || rk3::ans[i] != want || rk4::ans[i] != want) {
			std::cout << "  FAIL: RK n=" << n << " q=" << q << " i=" << i << " want=" << want
					<< " got=" << rk1::ans[i] << "," << rk2::ans[i] << "," << rk3::ans[i] << "," << rk4::ans[i] << "\n";
			fails++;
			return;
		}
	}
}

static void testRK() {
	std::cout << "[题目1 区间第k小] 样例\n";
	{
		// 洛谷 P3834 原题样例
		int n = 5, q = 5;
		std::vector<int> a(n + 1);
		a[1] = 25957;
		a[2] = 6405;
		a[3] = 15770;
		a[4] = 26287;
		a[5] = 26465;
		std::vector<int> ql(q + 1), qr(q + 1), qk(q + 1);
		int L[6] = {0, 2, 3, 4, 1, 4};
		int R[6] = {0, 2, 4, 5, 2, 4};
		int K[6] = {0, 1, 1, 1, 2, 1};
		for (int i = 1; i <= q; i++) {
			ql[i] = L[i];
			qr[i] = R[i];
			qk[i] = K[i];
		}
		checkRK(n, a, q, ql, qr, qk);
		expect(rk1::ans[1] == 6405 && rk1::ans[2] == 15770 && rk1::ans[3] == 26287 && rk1::ans[4] == 25957 && rk1::ans[5] == 26287,
				"P3834 样例输出 6405/15770/26287/25957/26287");
		std::cout << "  ok\n";
	}
	std::cout << "[题目1 区间第k小] 300 组随机对拍（值域 1..8，大量重复）\n";
	for (int t = 0; t < 150; t++) {
		int n = rint(1, 40);
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = rint(1, 8);
		}
		int q = rint(1, 40);
		std::vector<int> ql(q + 1), qr(q + 1), qk(q + 1);
		for (int i = 1; i <= q; i++) {
			int l = rint(1, n), r = rint(1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			qk[i] = rint(1, r - l + 1);
		}
		checkRK(n, a, q, ql, qr, qk);
	}
	std::cout << "[题目1 区间第k小] 150 组随机对拍（值域 1..1e9，几乎不重复）\n";
	for (int t = 0; t < 150; t++) {
		int n = rint(1, 40);
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = rint(1, 1000000000);
		}
		int q = rint(1, 40);
		std::vector<int> ql(q + 1), qr(q + 1), qk(q + 1);
		for (int i = 1; i <= q; i++) {
			int l = rint(1, n), r = rint(1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			qk[i] = rint(1, r - l + 1);
		}
		checkRK(n, a, q, ql, qr, qk);
	}
	std::cout << "[题目1 区间第k小] 边界：n=1 / 全部同值 / k 取两端\n";
	{
		int n = 1;
		std::vector<int> a(2);
		a[1] = 7;
		std::vector<int> ql(4), qr(4), qk(4);
		for (int i = 1; i <= 3; i++) {
			ql[i] = 1;
			qr[i] = 1;
			qk[i] = 1;
		}
		checkRK(n, a, 3, ql, qr, qk);
	}
	{
		int n = 12;
		std::vector<int> a(n + 1);
		for (int i = 1; i <= n; i++) {
			a[i] = 5;
		}
		std::vector<int> ql(3), qr(3), qk(3);
		ql[1] = 1;
		qr[1] = 12;
		qk[1] = 1;
		ql[2] = 1;
		qr[2] = 12;
		qk[2] = 12;
		checkRK(n, a, 2, ql, qr, qk);
	}
	std::cout << "  ok\n";
}

// ===================== 题目2：矩阵第k小（P1527） =====================

int bruteMatrix(const std::vector<std::vector<int> >& mat, int ja, int jb, int jc, int jd, int k) {
	std::vector<int> t;
	for (int i = ja; i <= jc; i++) {
		for (int j = jb; j <= jd; j++) {
			t.push_back(mat[i][j]);
		}
	}
	std::sort(t.begin(), t.end());
	return t[k - 1];
}

#define MK_SETUP(NS)                                                       \
	NS::cntv = 0;                                                          \
	NS::n = n;                                                             \
	NS::q = q;                                                             \
	std::memset(NS::tree, 0, sizeof(NS::tree));                            \
	for (int i = 1; i <= n; i++) {                                         \
		for (int j = 1; j <= n; j++) {                                     \
			NS::xyv[++NS::cntv].x = i;                                     \
			NS::xyv[NS::cntv].y = j;                                       \
			NS::xyv[NS::cntv].v = mat[i][j];                               \
		}                                                                  \
	}                                                                      \
	for (int i = 1; i <= q; i++) {                                         \
		NS::qid[i] = i;                                                    \
		NS::a[i] = qa[i];                                                  \
		NS::b[i] = qb[i];                                                  \
		NS::c[i] = qc[i];                                                  \
		NS::d[i] = qd[i];                                                  \
		NS::k[i] = qk[i];                                                  \
	}                                                                      \
	std::sort(NS::xyv + 1, NS::xyv + NS::cntv + 1, NS::numberCmp);

static void checkMK(int n, std::vector<std::vector<int> > mat, int q, std::vector<int>& qa, std::vector<int>& qb,
		std::vector<int>& qc, std::vector<int>& qd, std::vector<int>& qk) {
	MK_SETUP(mk1);
	mk1::compute(1, q, 1, n * n);
	MK_SETUP(mk2);
	mk2::used = 0;
	mk2::compute(1, q, 1, n * n);
	MK_SETUP(mk3);
	mk3::compute(1, q, 1, n * n);
	MK_SETUP(mk4);
	mk4::used = 0;
	mk4::compute(1, q, 1, n * n);
	for (int i = 1; i <= q; i++) {
		int want = bruteMatrix(mat, qa[i], qb[i], qc[i], qd[i], qk[i]);
		if (mk1::ans[i] != want || mk2::ans[i] != want || mk3::ans[i] != want || mk4::ans[i] != want) {
			std::cout << "  FAIL: MK n=" << n << " q=" << q << " i=" << i << " want=" << want
					<< " got=" << mk1::ans[i] << "," << mk2::ans[i] << "," << mk3::ans[i] << "," << mk4::ans[i] << "\n";
			fails++;
			return;
		}
	}
}

static void testMK() {
	std::cout << "[题目2 矩阵第k小] 样例\n";
	{
		// 洛谷 P1527 原题样例
		int n = 2, q = 2;
		std::vector<std::vector<int> > mat(n + 1, std::vector<int>(n + 1, 0));
		mat[1][1] = 2;
		mat[1][2] = 1;
		mat[2][1] = 3;
		mat[2][2] = 4;
		std::vector<int> qa(q + 1), qb(q + 1), qc(q + 1), qd(q + 1), qk(q + 1);
		qa[1] = 1;
		qb[1] = 1;
		qc[1] = 2;
		qd[1] = 2;
		qk[1] = 1;
		qa[2] = 1;
		qb[2] = 1;
		qc[2] = 2;
		qd[2] = 2;
		qk[2] = 2;
		checkMK(n, mat, q, qa, qb, qc, qd, qk);
		expect(mk1::ans[1] == 1 && mk1::ans[2] == 2 && mk2::ans[1] == 1 && mk2::ans[2] == 2
						&& mk3::ans[1] == 1 && mk3::ans[2] == 2 && mk4::ans[1] == 1 && mk4::ans[2] == 2,
				"P1527 样例输出 1/2");
		std::cout << "  ok\n";
	}
	std::cout << "[题目2 矩阵第k小] 300 组随机对拍（n<=8，值域 0..20 含 0 和重复值）\n";
	for (int t = 0; t < 300; t++) {
		int n = rint(1, 8);
		std::vector<std::vector<int> > mat(n + 1, std::vector<int>(n + 1, 0));
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				mat[i][j] = rint(0, 20);
			}
		}
		int q = rint(1, 30);
		std::vector<int> qa(q + 1), qb(q + 1), qc(q + 1), qd(q + 1), qk(q + 1);
		for (int i = 1; i <= q; i++) {
			int x1 = rint(1, n), x2 = rint(1, n);
			if (x1 > x2) {
				std::swap(x1, x2);
			}
			int y1 = rint(1, n), y2 = rint(1, n);
			if (y1 > y2) {
				std::swap(y1, y2);
			}
			qa[i] = x1;
			qc[i] = x2;
			qb[i] = y1;
			qd[i] = y2;
			qk[i] = rint(1, (x2 - x1 + 1) * (y2 - y1 + 1));
		}
		checkMK(n, mat, q, qa, qb, qc, qd, qk);
	}
	std::cout << "[题目2 矩阵第k小] 边界：n=1 单点 / 全 0 矩阵 / 整个矩阵当查询范围\n";
	{
		int n = 1, q = 1;
		std::vector<std::vector<int> > mat(2, std::vector<int>(2, 0));
		mat[1][1] = 1000000000;
		std::vector<int> qa(2), qb(2), qc(2), qd(2), qk(2);
		qa[1] = qb[1] = qc[1] = qd[1] = 1;
		qk[1] = 1;
		checkMK(n, mat, q, qa, qb, qc, qd, qk);
	}
	{
		int n = 6, q = 3;
		std::vector<std::vector<int> > mat(n + 1, std::vector<int>(n + 1, 0));
		std::vector<int> qa(q + 1), qb(q + 1), qc(q + 1), qd(q + 1), qk(q + 1);
		for (int i = 1; i <= q; i++) {
			qa[i] = 1;
			qb[i] = 1;
			qc[i] = n;
			qd[i] = n;
		}
		qk[1] = 1;
		qk[2] = 36;
		qk[3] = 18;
		checkMK(n, mat, q, qa, qb, qc, qd, qk);
	}
	std::cout << "  ok\n";
}

// ===================== 题目3：陨石雨（P3527） =====================

// 暴力：一场一场下雨，每场之后检查还没达标的国家的累计陨石
std::vector<int> bruteMeteors(int n, int m, int kk, std::vector<int>& owner, std::vector<int>& needv,
		std::vector<int>& rl, std::vector<int>& rr, std::vector<int>& rn) {
	std::vector<long long> acc(m + 1, 0);
	std::vector<int> res(n + 1, kk + 1);
	std::vector<int> done(n + 1, 0);
	int remaining = n;
	for (int t = 1; t <= kk && remaining > 0; t++) {
		int L = rl[t], R = rr[t];
		if (R < L) {
			R += m;
		}
		for (int z = L; z <= R; z++) {
			int real = z > m ? z - m : z;
			acc[real] += rn[t];
		}
		for (int c = 1; c <= n; c++) {
			if (done[c]) {
				continue;
			}
			long long s = 0;
			for (int z = 1; z <= m; z++) {
				if (owner[z] == c) {
					s += acc[z];
				}
			}
			if (s >= needv[c]) {
				done[c] = 1;
				res[c] = t;
				remaining--;
			}
		}
	}
	return res;
}

#define ME_SETUP(NS)                                                          \
	NS::n = n;                                                                \
	NS::m = m;                                                                \
	NS::k = kk;                                                               \
	NS::cnt = 0;                                                              \
	std::memset(NS::head, 0, sizeof(NS::head));                               \
	std::memset(NS::tree, 0, sizeof(NS::tree));                               \
	for (int i = 1; i <= m; i++) {                                            \
		NS::addEdge(owner[i], i);                                             \
	}                                                                         \
	for (int i = 1; i <= n; i++) {                                            \
		NS::qid[i] = i;                                                       \
		NS::need[i] = needv[i];                                               \
	}                                                                         \
	for (int i = 1; i <= kk; i++) {                                           \
		NS::rainl[i] = rl[i];                                                 \
		NS::rainr[i] = rr[i];                                                 \
		if (NS::rainr[i] < NS::rainl[i]) {                                    \
			NS::rainr[i] += m;                                                \
		}                                                                     \
		NS::num[i] = rn[i];                                                   \
	}

static void checkME(int n, int m, int kk, std::vector<int>& owner, std::vector<int>& needv,
		std::vector<int>& rl, std::vector<int>& rr, std::vector<int>& rn) {
	ME_SETUP(me1);
	me1::compute(1, n, 1, kk + 1);
	ME_SETUP(me2);
	me2::used = 0;
	me2::compute(1, n, 1, kk + 1);
	ME_SETUP(me3);
	me3::compute(1, n, 1, kk + 1);
	ME_SETUP(me4);
	me4::used = 0;
	me4::compute(1, n, 1, kk + 1);
	std::vector<int> want = bruteMeteors(n, m, kk, owner, needv, rl, rr, rn);
	for (int i = 1; i <= n; i++) {
		if (me1::ans[i] != want[i] || me2::ans[i] != want[i] || me3::ans[i] != want[i] || me4::ans[i] != want[i]) {
			std::cout << "  FAIL: ME n=" << n << " m=" << m << " k=" << kk << " country=" << i << " want=" << want[i]
					<< " got=" << me1::ans[i] << "," << me2::ans[i] << "," << me3::ans[i] << "," << me4::ans[i] << "\n";
			fails++;
			return;
		}
	}
}

static void testME() {
	std::cout << "[题目3 陨石雨] 样例\n";
	{
		// 洛谷 P3527 原题样例
		int n = 3, m = 5, kk = 3;
		std::vector<int> owner(m + 1);
		owner[1] = 1;
		owner[2] = 3;
		owner[3] = 2;
		owner[4] = 3;
		owner[5] = 1;
		std::vector<int> needv(n + 1);
		needv[1] = 10;
		needv[2] = 5;
		needv[3] = 7;
		std::vector<int> rl(kk + 1), rr(kk + 1), rn(kk + 1);
		rl[1] = 4;
		rr[1] = 2;
		rn[1] = 4;
		rl[2] = 1;
		rr[2] = 3;
		rn[2] = 1;
		rl[3] = 3;
		rr[3] = 5;
		rn[3] = 2;
		checkME(n, m, kk, owner, needv, rl, rr, rn);
		expect(me1::ans[1] == 3 && me1::ans[2] == kk + 1 && me1::ans[3] == 1 && me2::ans[1] == 3
						&& me2::ans[2] == kk + 1 && me2::ans[3] == 1 && me3::ans[1] == 3 && me3::ans[2] == kk + 1
						&& me3::ans[3] == 1 && me4::ans[1] == 3 && me4::ans[2] == kk + 1 && me4::ans[3] == 1,
				"P3527 样例：3 / NIE / 1");
		std::cout << "  ok\n";
	}
	std::cout << "[题目3 陨石雨] 300 组随机对拍（n<=6, m<=8, k<=8，含环形区间）\n";
	for (int t = 0; t < 300; t++) {
		int n = rint(1, 6), m = rint(1, 8), kk = rint(1, 8);
		std::vector<int> owner(m + 1);
		for (int z = 1; z <= m; z++) {
			owner[z] = rint(1, n);
		}
		std::vector<int> needv(n + 1);
		for (int c = 1; c <= n; c++) {
			needv[c] = rint(1, 30);
		}
		std::vector<int> rl(kk + 1), rr(kk + 1), rn(kk + 1);
		for (int i = 1; i <= kk; i++) {
			rl[i] = rint(1, m);
			rr[i] = rint(1, m);
			rn[i] = rint(1, 6);
		}
		checkME(n, m, kk, owner, needv, rl, rr, rn);
	}
	std::cout << "[题目3 陨石雨] 边界：n=m=k=1 / 需求极大必 NIE / 需求为 1 第一场就够\n";
	{
		int n = 1, m = 1, kk = 1;
		std::vector<int> owner(2, 1), needv(2, 1), rl(2, 1), rr(2, 1), rn(2, 1);
		checkME(n, m, kk, owner, needv, rl, rr, rn);
		expect(me1::ans[1] == 1, "n=m=k=1 时第一场就够");
	}
	{
		int n = 3, m = 4, kk = 5;
		std::vector<int> owner(m + 1);
		owner[1] = 1;
		owner[2] = 2;
		owner[3] = 3;
		owner[4] = 1;
		std::vector<int> needv(n + 1);
		needv[1] = 1000000000;
		needv[2] = 1000000000;
		needv[3] = 1;
		std::vector<int> rl(kk + 1), rr(kk + 1), rn(kk + 1);
		for (int i = 1; i <= kk; i++) {
			rl[i] = 1;
			rr[i] = 3;
			rn[i] = 1;
		}
		checkME(n, m, kk, owner, needv, rl, rr, rn);
		expect(me1::ans[1] == kk + 1 && me1::ans[2] == kk + 1 && me1::ans[3] == 1, "需求 1e9 必 NIE，需求 1 第一场就够");
	}
	std::cout << "  ok\n";
}

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	testRK();
	testMK();
	testME();
	if (fails == 0) {
		std::cout << "\nall pass\n";
	} else {
		std::cout << "\n" << fails << " failed\n";
	}
	return fails == 0 ? 0 : 1;
}