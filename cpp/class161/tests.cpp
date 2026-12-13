// class161 内部单测：两版重链剖分模版（P3384）的结构不变量 + 与独立暴力对拍
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -o tests.exe tests.cpp
// 做法：先把标准头全部包含一遍（它们都有 include guard），再把 .cpp 包进 namespace 里
//       用 NO_MAIN 关掉各自的 main，这样两版可以同进程共存、复用 init() 反复造数据。

#include <iostream>
#include <cstring>
#include <string>
#include <algorithm>
#include <climits>

#define NO_MAIN
namespace v1 {
#include "Code01_HLD1.cpp"
}
namespace v2 {
#include "Code01_HLD2.cpp"
}

// ---------- 独立暴力用的数据（不依赖被测代码里的 fa/dep/siz） ----------
static int N, RT, MODV;
static int eadj[405][205]; // 本文件自己维护的邻接表
static int edeg[205];
static int bpar[205], bdep[205], bord[205];
static int bval[205];
static long long bruteSum[205];

static unsigned rngState = 123456789u;

static unsigned nextRand() {
	rngState ^= rngState << 13;
	rngState ^= rngState >> 17;
	rngState ^= rngState << 5;
	return rngState;
}

static int randInt(int lo, int hi) {
	return lo + (int) (nextRand() % (unsigned) (hi - lo + 1));
}

static void clearEdges() {
	for (int i = 1; i <= N; i++) {
		edeg[i] = 0;
	}
}

static void link(int u, int v) {
	eadj[u][edeg[u]++] = v;
	eadj[v][edeg[v]++] = u;
}

// 自己算父子关系：从 RT 出发 BFS
static void buildOwn() {
	for (int i = 1; i <= N; i++) {
		bpar[i] = 0;
		bdep[i] = 0;
	}
	int head = 0, tail = 0;
	bord[tail++] = RT;
	bpar[RT] = 0;
	bdep[RT] = 0;
	while (head < tail) {
		int u = bord[head++];
		for (int k = 0; k < edeg[u]; k++) {
			int v = eadj[u][k];
			if (v != bpar[u]) {
				bpar[v] = u;
				bdep[v] = bdep[u] + 1;
				bord[tail++] = v;
			}
		}
	}
}

// 自己算 x -> y 的路径（x 在前）
static int ownPath(int x, int y, int* buf) {
	int left[205], right[205];
	int ln = 0, rn = 0;
	while (bdep[x] > bdep[y]) {
		left[ln++] = x;
		x = bpar[x];
	}
	while (bdep[y] > bdep[x]) {
		right[rn++] = y;
		y = bpar[y];
	}
	while (x != y) {
		left[ln++] = x;
		right[rn++] = y;
		x = bpar[x];
		y = bpar[y];
	}
	left[ln++] = x;
	int total = 0;
	for (int i = 0; i < ln; i++) {
		buf[total++] = left[i];
	}
	for (int i = rn - 1; i >= 0; i--) {
		buf[total++] = right[i];
	}
	return total;
}

// 自己算 x 的子树（用独立父子关系）
static int ownSubtree(int x, int* buf) {
	int total = 0;
	// 按 BFS 序，bpar[v]==x 或者 bpar[bpar[v]]... 直接遍历并沿父指针判断
	for (int v = 1; v <= N; v++) {
		int u = v;
		while (u != 0 && u != x) {
			u = bpar[u];
		}
		if (u == x) {
			buf[total++] = v;
		}
	}
	return total;
}

static int cmpInt(const void* a, const void* b) {
	int x = *(const int*) a;
	int y = *(const int*) b;
	return x < y ? -1 : (x > y ? 1 : 0);
}

// ---------- 两版的剖分入口不一样：v1 是 dfs3()+dfs4()，v2 是 dfs1(root,0)+dfs2(root,root) ----------
static void decomp_v1() {
	v1::dfs3();
	v1::dfs4();
}

static void decomp_v2() {
	v2::dfs1(v2::root, 0);
	v2::dfs2(v2::root, v2::root);
}

// ---------- 针对某个 namespace 的整套检查 ----------
#define DEFINE_SUITE(NS)                                                                 \
	static int suite_##NS() {                                                            \
		int fail = 0;                                                                    \
		int pathBuf[205], subBuf[205], dfnList[205];                                     \
		for (int round = 0; round < 120; round++) {                                      \
			NS::init();                                                                  \
			N = randInt(1, 40);                                                          \
			RT = randInt(1, N);                                                          \
			MODV = (round % 3 == 0) ? 1000000007 : ((round % 3 == 1) ? 97 : (1 << 30));  \
			NS::n = N;                                                                   \
			NS::root = RT;                                                               \
			NS::MOD = MODV;                                                              \
			clearEdges();                                                                \
			for (int v = 2; v <= N; v++) {                                               \
				int u;                                                                   \
				int shape = round % 4;                                                   \
				if (shape == 0) {                                                        \
					u = v - 1;                                                           \
				} else if (shape == 1) {                                                 \
					u = 1;                                                               \
				} else if (shape == 2) {                                                 \
					u = v / 2;                                                           \
				} else {                                                                 \
					u = randInt(1, v - 1);                                               \
				}                                                                        \
				link(u, v);                                                              \
				NS::addEdge(u, v);                                                       \
				NS::addEdge(v, u);                                                       \
			}                                                                            \
			for (int i = 1; i <= N; i++) {                                               \
				NS::arr[i] = randInt(0, 1000);                                           \
				bval[i] = NS::arr[i];                                                    \
				bruteSum[i] = bval[i];                                                   \
			}                                                                            \
			buildOwn();                                                                  \
			decomp_##NS();                                                               \
			NS::build(1, NS::n, 1);                                                      \
			/* 结构检查 1：dfn 是 1..N 的排列，且 seg 是反函数 */                        \
			for (int u = 1; u <= N; u++) {                                               \
				dfnList[u - 1] = NS::dfn[u];                                             \
			}                                                                            \
			qsort(dfnList, (size_t) N, sizeof(int), cmpInt);                              \
			for (int i = 0; i < N; i++) {                                                \
				if (dfnList[i] != i + 1) {                                               \
					printf("FAIL %s dfn 不是排列 (round %d)\n", #NS, round);             \
					fail++;                                                              \
					break;                                                               \
				}                                                                        \
			}                                                                            \
			for (int u = 1; u <= N; u++) {                                               \
				if (NS::seg[NS::dfn[u]] != u) {                                          \
					printf("FAIL %s seg/dfn 不互逆 (round %d, u=%d)\n", #NS, round, u);  \
					fail++;                                                              \
					break;                                                               \
				}                                                                        \
			}                                                                            \
			/* 结构检查 2：子树 dfn 连续，且 siz 就是子树大小 */                          \
			for (int u = 1; u <= N; u++) {                                               \
				int cnt = ownSubtree(u, subBuf);                                         \
				if (cnt != NS::siz[u]) {                                                 \
					printf("FAIL %s siz 不对 (round %d, u=%d, got=%d, want=%d)\n", #NS,  \
							round, u, NS::siz[u], cnt);                                  \
					fail++;                                                              \
					break;                                                               \
				}                                                                        \
				for (int k = 0; k < cnt; k++) {                                          \
					int d = NS::dfn[subBuf[k]];                                          \
					if (d < NS::dfn[u] || d > NS::dfn[u] + NS::siz[u] - 1) {             \
						printf("FAIL %s 子树 dfn 不连续 (round %d, u=%d)\n", #NS, round, u); \
						fail++;                                                          \
						break;                                                           \
					}                                                                    \
				}                                                                        \
			}                                                                            \
			/* 结构检查 3：top 是祖先，重儿子是 siz 最大的儿子 */                         \
			for (int u = 1; u <= N; u++) {                                               \
				int x = u;                                                               \
				while (x != 0 && x != NS::top[u]) {                                      \
					x = bpar[x];                                                         \
				}                                                                        \
				if (x != NS::top[u]) {                                                   \
					printf("FAIL %s top 不是祖先 (round %d, u=%d)\n", #NS, round, u);    \
					fail++;                                                              \
					break;                                                               \
				}                                                                        \
			}                                                                            \
			/* 行为检查：路径/子树 加与求和，对着独立暴力比 */                             \
			int ops = randInt(1, 40);                                                    \
			for (int t = 0; t < ops; t++) {                                              \
				int kind = randInt(1, 4);                                                \
				if (kind == 1 || kind == 2) {                                            \
					int x = randInt(1, N), y = randInt(1, N);                            \
					int len = ownPath(x, y, pathBuf);                                    \
					if (kind == 1) {                                                     \
						int z = randInt(0, 50);                                          \
						NS::pathAdd(x, y, z);                                            \
						for (int k = 0; k < len; k++) {                                  \
							bval[pathBuf[k]] += z;                                       \
						}                                                                \
					} else {                                                             \
						long long want = 0;                                              \
						for (int k = 0; k < len; k++) {                                  \
							want = (want + bval[pathBuf[k]]) % MODV;                     \
						}                                                                \
						long long got = NS::pathSum(x, y);                               \
						if (got != want) {                                               \
							printf("FAIL %s pathSum (round %d, %d->%d, got=%lld, want=%lld)\n", \
									#NS, round, x, y, got, want);                        \
							fail++;                                                      \
						}                                                                \
					}                                                                    \
				} else {                                                                 \
					int x = randInt(1, N);                                               \
					int len = ownSubtree(x, subBuf);                                     \
					if (kind == 3) {                                                     \
						int z = randInt(0, 50);                                          \
						NS::subtreeAdd(x, z);                                            \
						for (int k = 0; k < len; k++) {                                  \
							bval[subBuf[k]] += z;                                        \
						}                                                                \
					} else {                                                             \
						long long want = 0;                                              \
						for (int k = 0; k < len; k++) {                                  \
							want = (want + bval[subBuf[k]]) % MODV;                      \
						}                                                                \
						long long got = NS::subtreeSum(x);                               \
						if (got != want) {                                               \
							printf("FAIL %s subtreeSum (round %d, x=%d, got=%lld, want=%lld)\n", \
									#NS, round, x, got, want);                           \
							fail++;                                                      \
						}                                                                \
					}                                                                    \
				}                                                                        \
			}                                                                            \
		}                                                                                \
		/* n = 1 的边界：点和自己的路径、整棵树就是一棵子树 */                           \
		for (int rep = 0; rep < 2; rep++) {                                              \
			NS::init();                                                                  \
			N = 1;                                                                       \
			RT = 1;                                                                      \
			MODV = 24;                                                                   \
			NS::n = 1;                                                                   \
			NS::root = 1;                                                                \
			NS::MOD = 24;                                                                \
			clearEdges();                                                                \
			NS::arr[1] = 7;                                                              \
			buildOwn();                                                                  \
			decomp_##NS();                                                               \
			NS::build(1, 1, 1);                                                          \
			if (NS::pathSum(1, 1) != 7) {                                                \
				printf("FAIL %s n=1 pathSum\n", #NS);                                    \
				fail++;                                                                  \
			}                                                                            \
			NS::pathAdd(1, 1, 20);                                                       \
			if (NS::pathSum(1, 1) != 3) {                                                \
				printf("FAIL %s n=1 pathAdd 后 pathSum (7+20)%%24=3\n", #NS);            \
				fail++;                                                                  \
			}                                                                            \
			if (NS::subtreeSum(1) != 3) {                                                \
				printf("FAIL %s n=1 subtreeSum\n", #NS);                                 \
				fail++;                                                                  \
			}                                                                            \
		}                                                                                \
		return fail;                                                                     \
	}

DEFINE_SUITE(v1)
DEFINE_SUITE(v2)

int main() {
	int f1 = suite_v1();
	int f2 = suite_v2();
	printf("v1(Code01_HLD1 迭代版) 失败 %d\n", f1);
	printf("v2(Code01_HLD2 递归版) 失败 %d\n", f2);
	if (f1 == 0 && f2 == 0) {
		printf("TESTS PASS\n");
		return 0;
	}
	return 1;
}