// tests.cpp —— class175 根号分治：暴力对拍
// 编译（在 cpp/class175 目录下）：
//   g++ -std=c++17 -O2 -Wall -Wextra "-Wl,--stack,268435456" tests.cpp -o tests.exe
// 用法：
//   tests.exe check   : 七道题、14 个实现全部与暴力对拍
//
// 说明：每个实现文件都被包进独立的 namespace 里引入，实现代码本身一字不改。
// 注意：dp / pre / suf / f / g 都是全局数组，同一个进程里多次 prepare() 会累加，
// 所以每组随机数据之前先把上一组用到的数组清掉，等价于新进程。
//
// 内存提示：Code02 的 dp 约 160MB、Code03 的 f + g 约 640MB、Code05 的 vis 约 112MB，
// 这里两个版本都引入，BSS 合计约 1.8GB；只触碰实际用到的页，小数据对拍能跑。

#define NO_MAIN

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <vector>
#include <deque>
#include <bitset>
#include <iostream>

namespace p01a {
#include "Code01_HashCollision1.cpp"
}
namespace p01b {
#include "Code01_HashCollision2.cpp"
}
namespace p02a {
#include "Code02_ArrayQueries1.cpp"
}
namespace p02b {
#include "Code02_ArrayQueries2.cpp"
}
namespace p03a {
#include "Code03_SumOfProgression1.cpp"
}
namespace p03b {
#include "Code03_SumOfProgression2.cpp"
}
namespace p04a {
#include "Code04_Initialization1.cpp"
}
namespace p04b {
#include "Code04_Initialization2.cpp"
}
namespace p05a {
#include "Code05_Skyscraper1.cpp"
}
namespace p05b {
#include "Code05_Skyscraper2.cpp"
}
namespace p06a {
#include "Code06_TillCollapse1.cpp"
}
namespace p06b {
#include "Code06_TillCollapse2.cpp"
}
namespace p07a {
#include "Code07_GivenTree1.cpp"
}
namespace p07b {
#include "Code07_GivenTree2.cpp"
}

// ---------------- 随机数 ----------------

static unsigned long long rngState = 0x9E3779B97F4A7C15ULL;

static inline unsigned int rnd32() {
	rngState ^= rngState << 7;
	rngState ^= rngState >> 9;
	return (unsigned int) (rngState >> 16);
}

// 闭区间 [lo, hi]
static inline int rndInt(int lo, int hi) {
	return lo + (int) (rnd32() % (unsigned int) (hi - lo + 1));
}

static int failCnt = 0;

#define CHECK(cond, what)                         \
	do {                                          \
		if (!(cond)) {                            \
			std::printf("  MISMATCH: %s\n", what); \
			failCnt++;                            \
		}                                         \
	} while (0)

// ---------------- 1) 哈希冲突 ----------------

static int checkHashCollision() {
	static int a[405], save[405];
	int mismatch = 0;
	for (int rep = 0; rep < 40; rep++) {
		int n = rndInt(1, 60);
		int m = rndInt(1, 60);
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, 1000);
		}
		static int op[65], ox[65], oy[65];
		long long exp[65];
		int ec = 0;
		memcpy(save, a, sizeof(a));
		for (int i = 0; i < m; i++) {
			if (rndInt(0, 1) == 0) {
				op[i] = 0;
				ox[i] = rndInt(1, n + 5);
				oy[i] = rndInt(0, ox[i] - 1);
				long long s = 0;
				for (int j = oy[i]; j <= n; j += ox[i]) {
					s += save[j];
				}
				exp[ec++] = s;
			} else {
				op[i] = 1;
				ox[i] = rndInt(1, n);
				oy[i] = rndInt(1, 1000);
				save[ox[i]] = oy[i];
			}
		}
		// 跑实现
		p01a::n = n;
		memcpy(p01a::arr, a, sizeof(a));
		memset(p01a::dp, 0, sizeof(p01a::dp));
		p01a::prepare();
		p01b::n = n;
		memcpy(p01b::arr, a, sizeof(a));
		memset(p01b::dp, 0, sizeof(p01b::dp));
		p01b::prepare();
		int k = 0;
		for (int i = 0; i < m; i++) {
			if (op[i] == 0) {
				long long r1 = p01a::query(ox[i], oy[i]);
				long long r2 = p01b::query(ox[i], oy[i]);
				if (r1 != exp[k] || r2 != exp[k]) {
					mismatch++;
				}
				k++;
			} else {
				p01a::update(ox[i], oy[i]);
				p01b::update(ox[i], oy[i]);
			}
		}
	}
	printf("%s HashCollision 对拍 40 组（n、m <= 60，含 x > n、y = 0）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- 2) 数组查询 ----------------

static int checkArrayQueries() {
	int mismatch = 0;
	for (int rep = 0; rep < 40; rep++) {
		int n = rndInt(1, 60);
		int q = rndInt(1, 40);
		static int a[65];
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, n);
		}
		static int qp[45], qk[45];
		for (int i = 0; i < q; i++) {
			qp[i] = rndInt(1, n);
			qk[i] = rndInt(1, n + 5);
		}
		p02a::n = n;
		memcpy(p02a::arr, a, sizeof(a));
		memset(p02a::dp, 0, sizeof(p02a::dp));
		p02a::prepare();
		p02b::n = n;
		memcpy(p02b::arr, a, sizeof(a));
		memset(p02b::dp, 0, sizeof(p02b::dp));
		p02b::prepare();
		for (int i = 0; i < q; i++) {
			int p = qp[i], k = qk[i], cnt = 0;
			while (p <= n) {
				cnt++;
				p += a[p] + k;
			}
			if (p02a::query(qp[i], qk[i]) != cnt || p02b::query(qp[i], qk[i]) != cnt) {
				mismatch++;
			}
		}
	}
	printf("%s ArrayQueries 对拍 40 组（n <= 60，含 n = 1）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- 3) 等差数列求和 ----------------

static int checkSumOfProgression() {
	int mismatch = 0;
	for (int rep = 0; rep < 40; rep++) {
		int n = rndInt(1, 60);
		int q = rndInt(1, 40);
		static int a[65];
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, 1000);
		}
		static int qs[45], qd[45], qk[45];
		static long long exp[45];
		for (int i = 0; i < q; i++) {
			qs[i] = rndInt(1, n);
			qd[i] = rndInt(1, n);
			int maxK = (n - qs[i]) / qd[i] + 1;
			qk[i] = rndInt(1, maxK);
			long long s = 0;
			for (int j = 1; j <= qk[i]; j++) {
				s += 1LL * a[qs[i] + (j - 1) * qd[i]] * j;
			}
			exp[i] = s;
		}
		p03a::n = n;
		memcpy(p03a::arr, a, sizeof(a));
		memset(p03a::f, 0, sizeof(p03a::f));
		memset(p03a::g, 0, sizeof(p03a::g));
		p03a::prepare();
		p03b::n = n;
		memcpy(p03b::arr, a, sizeof(a));
		memset(p03b::f, 0, sizeof(p03b::f));
		memset(p03b::g, 0, sizeof(p03b::g));
		p03b::prepare();
		for (int i = 0; i < q; i++) {
			if (p03a::query(qs[i], qd[i], qk[i]) != exp[i] || p03b::query(qs[i], qd[i], qk[i]) != exp[i]) {
				mismatch++;
			}
		}
	}
	printf("%s SumOfProgression 对拍 40 组（n <= 60，s + (k-1)d 恰好在界内）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- 4) 初始化 ----------------

static int checkInitialization() {
	const long long MOD = 1000000007LL;
	int mismatch = 0;
	for (int rep = 0; rep < 40; rep++) {
		int n = rndInt(1, 60);
		int m = rndInt(1, 40);
		static long long a[65], save[65];
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, 1000);
			save[i] = a[i];
		}
		static int op[45], ox[45], oy[45], oz[45];
		static long long exp[45];
		int ec = 0;
		for (int i = 0; i < m; i++) {
			if (rndInt(0, 1) == 0) {
				op[i] = 1;
				ox[i] = rndInt(1, n);
				oy[i] = rndInt(1, ox[i]);
				oz[i] = rndInt(1, 1000);
				for (int j = oy[i]; j <= n; j += ox[i]) {
					save[j] += oz[i];
				}
			} else {
				op[i] = 2;
				ox[i] = rndInt(1, n);
				oy[i] = rndInt(ox[i], n);
				long long s = 0;
				for (int j = ox[i]; j <= oy[i]; j++) {
					s += save[j];
				}
				exp[ec++] = s % MOD;
			}
		}
		p04a::n = n;
		p04a::m = m;
		memset(p04a::pre, 0, sizeof(p04a::pre));
		memset(p04a::suf, 0, sizeof(p04a::suf));
		memset(p04a::sum, 0, sizeof(p04a::sum));
		memcpy(p04a::arr, a, sizeof(a));
		p04a::prepare();
		p04b::n = n;
		p04b::m = m;
		memset(p04b::pre, 0, sizeof(p04b::pre));
		memset(p04b::suf, 0, sizeof(p04b::suf));
		memset(p04b::sum, 0, sizeof(p04b::sum));
		memcpy(p04b::arr, a, sizeof(a));
		p04b::prepare();
		int k = 0;
		for (int i = 0; i < m; i++) {
			if (op[i] == 1) {
				p04a::add(ox[i], oy[i], (long long) oz[i]);
				p04b::add(ox[i], oy[i], (long long) oz[i]);
			} else {
				long long r1 = p04a::query(ox[i], oy[i]);
				long long r2 = p04b::query(ox[i], oy[i]);
				if (r1 != exp[k] || r2 != exp[k]) {
					mismatch++;
				}
				k++;
			}
		}
	}
	printf("%s Initialization 对拍 40 组（n <= 60，含 x = n、y = x）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- 5) 雅加达的摩天楼 ----------------
// 暴力口径：0-1 BFS，状态是 (狗, 所在大楼)。换狗免费，跳一步代价 1。

static int checkSkyscraper() {
	int mismatch = 0;
	for (int rep = 0; rep < 40; rep++) {
		int n = rndInt(2, 12);
		int m = rndInt(2, std::min(n, 6));
		static int dogIdx[8], dogJump[8];
		dogIdx[0] = rndInt(0, n - 1);
		dogJump[0] = rndInt(1, n);
		dogIdx[1] = rndInt(0, n - 1);
		dogJump[1] = rndInt(1, n);
		for (int i = 2; i < m; i++) {
			dogIdx[i] = rndInt(0, n - 1);
			dogJump[i] = rndInt(1, n);
		}
		int s = dogIdx[0], t = dogIdx[1];
		// 暴力
		static int dist[8][16];
		for (int i = 0; i < m; i++) {
			for (int b = 0; b < n; b++) {
				dist[i][b] = 1000;
			}
		}
		std::deque<std::pair<int, int> > dq;
		for (int i = 0; i < m; i++) {
			if (dogIdx[i] == s) {
				dist[i][s] = 0;
				dq.push_front(std::make_pair(i, s));
			}
		}
		while (!dq.empty()) {
			std::pair<int, int> cur = dq.front();
			dq.pop_front();
			int d = cur.first, b = cur.second, w = dist[d][b];
			int p = dogJump[d];
			int nb[2] = {b - p, b + p};
			for (int z = 0; z < 2; z++) {
				if (nb[z] >= 0 && nb[z] < n && dist[d][nb[z]] > w + 1) {
					dist[d][nb[z]] = w + 1;
					dq.push_back(std::make_pair(d, nb[z]));
				}
			}
			for (int i = 0; i < m; i++) {
				if (dogIdx[i] == b && dist[i][b] > w) {
					dist[i][b] = w;
					dq.push_front(std::make_pair(i, b));
				}
			}
		}
		int exp = 1000;
		for (int i = 0; i < m; i++) {
			exp = std::min(exp, dist[i][t]);
		}
		if (exp == 1000) {
			exp = -1;
		}
		if (s == t) {
			exp = 0;
		}
		// 跑实现
		p05a::n = n;
		p05a::m = m;
		p05a::cnt = 0;
		memset(p05a::head, 0, sizeof(p05a::head));
		p05b::n = n;
		p05b::m = m;
		p05b::cnt = 0;
		memset(p05b::head, 0, sizeof(p05b::head));
		for (int i = 0; i < m; i++) {
			p05a::add(dogIdx[i], dogJump[i]);
			p05b::add(dogIdx[i], dogJump[i]);
		}
		int r1 = p05a::bfs(s, t);
		int r2 = p05b::bfs(s, t);
		if (r1 != exp || r2 != exp) {
			mismatch++;
		}
	}
	printf("%s Skyscraper 对拍 40 组（n <= 12，m <= 6，含 s = t 与无法送达）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- 6) 最少划分 ----------------
// 暴力口径：dp[i] = min(dp[j-1] + 1)，要求 arr[j..i] 种类数 <= k，n 小的时候 O(n^3) 能扛。

static int bruteTillCollapse(int n, int *a, int k) {
	static int dp[65];
	dp[0] = 0;
	for (int i = 1; i <= n; i++) {
		dp[i] = 1000000;
	}
	for (int i = 1; i <= n; i++) {
		static int cnt[65];
		int kind = 0;
		memset(cnt, 0, sizeof(cnt));
		for (int j = i; j >= 1; j--) {
			if (cnt[a[j]]++ == 0) {
				kind++;
			}
			if (kind > k) {
				break;
			}
			dp[i] = std::min(dp[i], dp[j - 1] + 1);
		}
	}
	return dp[n];
}

static int checkTillCollapse() {
	int mismatch = 0;
	for (int rep = 0; rep < 30; rep++) {
		int n = rndInt(1, 55);
		static int a[65];
		int maxv = std::max(1, std::min(n, 5));
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, maxv);
		}
		p06a::n = n;
		memcpy(p06a::arr, a, sizeof(a));
		p06a::prepare();
		p06a::compute();
		p06b::n = n;
		memcpy(p06b::arr, a, sizeof(a));
		p06b::prepare();
		p06b::compute();
		int pre1 = 0, pre2 = 0;
		for (int i = 1; i <= n; i++) {
			if (p06a::ans[i] == -1) {
				p06a::ans[i] = pre1;
			}
			pre1 = p06a::ans[i];
			if (p06b::ans[i] == -1) {
				p06b::ans[i] = pre2;
			}
			pre2 = p06b::ans[i];
			int exp = bruteTillCollapse(n, a, i);
			if (p06a::ans[i] != exp || p06b::ans[i] != exp) {
				mismatch++;
			}
		}
	}
	printf("%s TillCollapse 对拍 30 组（n <= 55，值域 <= 5）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- 7) 给你一棵树 ----------------
// 暴力口径：n <= 8 时枚举所有简单路径（节点集合），对每个 k 做集合最大不相交选取。

static int p7n;
static int p7adj[12][12];
static int p7deg[12];
static std::vector<int> p7paths[12];  // 每个 k 的路径掩码

static void p7enumPath(int u, int from, int mask, int len) {
	p7paths[len].push_back(mask);
	for (int e = 0; e < p7deg[u]; e++) {
		int v = p7adj[u][e];
		if (v != from && !((mask >> v) & 1)) {
			p7enumPath(v, u, mask | (1 << v), len + 1);
		}
	}
}

static int p7best;

static void p7pack(const std::vector<int> &ps, int idx, int used, int got) {
	if (got + (int) (ps.size() - idx) <= p7best) {
		return;
	}
	if (idx == (int) ps.size()) {
		if (got > p7best) {
			p7best = got;
		}
		return;
	}
	p7pack(ps, idx + 1, used, got);
	if (!(ps[idx] & used)) {
		p7pack(ps, idx + 1, used | ps[idx], got + 1);
	}
}

static int checkGivenTree() {
	int mismatch = 0;
	for (int rep = 0; rep < 40; rep++) {
		int n = rndInt(1, 8);
		static int eu[12], ev[12];
		for (int i = 2; i <= n; i++) {
			eu[i] = i;
			ev[i] = rndInt(1, i - 1);
		}
		p07a::n = n;
		p07a::cntg = 0;
		p07a::cntd = 0;
		memset(p07a::head, 0, sizeof(p07a::head));
		p07b::n = n;
		p07b::cntg = 0;
		p07b::cntd = 0;
		memset(p07b::head, 0, sizeof(p07b::head));
		for (int i = 2; i <= n; i++) {
			p07a::addEdge(eu[i], ev[i]);
			p07a::addEdge(ev[i], eu[i]);
			p07b::addEdge(eu[i], ev[i]);
			p07b::addEdge(ev[i], eu[i]);
		}
		p07a::dfs(1, 0);
		p07b::dfs(1, 0);
		// 暴力预处理
		p7n = n;
		memset(p7deg, 0, sizeof(p7deg));
		for (int i = 2; i <= n; i++) {
			p7adj[eu[i]][p7deg[eu[i]]++] = ev[i];
			p7adj[ev[i]][p7deg[ev[i]]++] = eu[i];
		}
		for (int k = 1; k <= n; k++) {
			p7paths[k].clear();
		}
		for (int u = 1; u <= n; u++) {
			p7enumPath(u, 0, 1 << u, 1);
		}
		// 枚举方向会重复，去重在下面按集合处理
		for (int k = 1; k <= n; k++) {
			std::sort(p7paths[k].begin(), p7paths[k].end());
			p7paths[k].erase(std::unique(p7paths[k].begin(), p7paths[k].end()), p7paths[k].end());
		}
		for (int k = 1; k <= n; k++) {
			p7best = 0;
			p7pack(p7paths[k], 0, 0, 0);
			if (p07a::query(k) != p7best || p07b::query(k) != p7best) {
				mismatch++;
			}
		}
	}
	printf("%s GivenTree 对拍 40 组（n <= 8，路径集合最大不相交暴力枚举）\n", mismatch == 0 ? "PASS" : "FAIL");
	return mismatch;
}

// ---------------- main ----------------

int main() {
	if (failCnt != 0) {
		return 1;
	}
	int bad = 0;
	bad += checkHashCollision();
	bad += checkArrayQueries();
	bad += checkSumOfProgression();
	bad += checkInitialization();
	bad += checkSkyscraper();
	bad += checkTillCollapse();
	bad += checkGivenTree();
	if (bad == 0) {
		printf("==== 全部对拍通过 ====\n");
	} else {
		printf("==== 对拍失败 %d 处 ====\n", bad);
	}
	return bad == 0 ? 0 : 1;
}
