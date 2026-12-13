// ============================================================
// 第 119 集 测试：暴力对拍 + 最大数据边界
// 编译：g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp
// 说明：本集 dfs 全是递归（原版如此），Windows 下 mingw 默认栈只有 2MB，
//       所以链状深树用 -Wl,--stack,268435456 放开栈再到最大 n 跑。
// ============================================================
#define NO_MAIN
#include "Code01_EmergencyAssembly1.cpp"
#include "Code01_EmergencyAssembly2.cpp"
#include "Code02_Trucking.cpp"
#include "Code03_QueryPathMinimumChangesToSame.cpp"
#include "Code04_PassingBallMaximizeValue.cpp"
#include "Code05_PathPalindrome.cpp"

#include <random>
#include <cstdio>

static std::mt19937 rng(20261211u);
static int rnd(int l, int r) {
	return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int fails = 0;
#define CHECK(cond, ...)                              \
	do {                                              \
		if (!(cond)) {                                \
			printf("FAIL %s:%d  ", __FILE__, __LINE__);\
			printf(__VA_ARGS__);                      \
			printf("\n");                             \
			fails++;                                  \
		}                                             \
	} while (0)

// ------------------------------------------------------------
// 1. 紧急集合：小树暴力（枚举集合点）
// ------------------------------------------------------------
static void testEmergencySmall() {
	for (int iter = 0; iter < 40; iter++) {
		int n = rnd(2, 12);
		vector<vector<int>> adj(n + 1);
		Code01_EmergencyAssembly1::build(n);
		Code01_EmergencyAssembly2::build(n);
		for (int i = 2; i <= n; i++) {
			int p = rnd(1, i - 1);
			adj[i].push_back(p);
			adj[p].push_back(i);
			Code01_EmergencyAssembly1::addEdge(i, p);
			Code01_EmergencyAssembly1::addEdge(p, i);
			Code01_EmergencyAssembly2::addEdge(i, p);
			Code01_EmergencyAssembly2::addEdge(p, i);
		}
		Code01_EmergencyAssembly1::dfs(1, 0);
		Code01_EmergencyAssembly2::dfs(1, 0);
		for (int q = 0; q < 40; q++) {
			int a = rnd(1, n), b = rnd(1, n), c = rnd(1, n);
			// 暴力：三次 BFS 得到 dist，再枚举集合点
			auto bfs = [&](int src) {
				vector<int> d(n + 1, -1);
				queue<int> qu;
				qu.push(src);
				d[src] = 0;
				while (!qu.empty()) {
					int u = qu.front();
					qu.pop();
					for (int v : adj[u]) {
						if (d[v] < 0) {
							d[v] = d[u] + 1;
							qu.push(v);
						}
					}
				}
				return d;
			};
			vector<int> da = bfs(a), db = bfs(b), dc = bfs(c);
			long long best = LLONG_MAX;
			int bestNode = -1;
			for (int x = 1; x <= n; x++) {
				long long s = (long long) da[x] + db[x] + dc[x];
				if (s < best) {
					best = s;
					bestNode = x;
				}
			}
			Code01_EmergencyAssembly1::compute(a, b, c);
			long long c1 = Code01_EmergencyAssembly1::cost;
			int t1 = Code01_EmergencyAssembly1::togather;
			Code01_EmergencyAssembly2::compute(a, b, c);
			long long c2 = Code01_EmergencyAssembly2::cost;
			int t2 = Code01_EmergencyAssembly2::togather;

			CHECK(c1 == best && c2 == best, "n=%d a=%d b=%d c=%d cost1=%lld cost2=%lld brute=%lld",
				  n, a, b, c, c1, c2, best);
			// 集合点必须自己也能达到这个最优值
			CHECK((long long) da[t1] + db[t1] + dc[t1] == best, "togather1=%d not optimal", t1);
			CHECK((long long) da[t2] + db[t2] + dc[t2] == best, "togather2=%d not optimal", t2);
			(void) bestNode;
		}
	}
	printf("  [1] EmergencyAssembly 小树暴力对拍 OK\n");
}

// ------------------------------------------------------------
// 2. 紧急集合：n = 5 * 10^5 边界
//    完全二叉树形状（深度 19，不受栈限制），用独立公式核对：
//    dist 用父指针爬，三人中位数处 cost = (d(a,b)+d(a,c)+d(b,c))/2
// ------------------------------------------------------------
static int heapParent(int x) { return x >> 1; }

static int heapDepth(int x) {
	int d = 1;
	while (x > 1) {
		x >>= 1;
		d++;
	}
	return d;
}

static int heapDist(int u, int v) {
	int du = heapDepth(u), dv = heapDepth(v);
	int res = 0;
	while (du > dv) {
		u >>= 1;
		du--;
		res++;
	}
	while (dv > du) {
		v >>= 1;
		dv--;
		res++;
	}
	while (u != v) {
		u >>= 1;
		v >>= 1;
		res += 2;
	}
	return res;
}

static void testEmergencyMax() {
	const int n = 500000;
	Code01_EmergencyAssembly1::build(n);
	Code01_EmergencyAssembly2::build(n);
	for (int i = 2; i <= n; i++) {
		Code01_EmergencyAssembly1::addEdge(i, heapParent(i));
		Code01_EmergencyAssembly1::addEdge(heapParent(i), i);
		Code01_EmergencyAssembly2::addEdge(i, heapParent(i));
		Code01_EmergencyAssembly2::addEdge(heapParent(i), i);
	}
	Code01_EmergencyAssembly1::dfs(1, 0);
	Code01_EmergencyAssembly2::dfs(1, 0);

	for (int q = 0; q < 2000; q++) {
		int a = rnd(1, n), b = rnd(1, n), c = rnd(1, n);
		int dab = heapDist(a, b), dac = heapDist(a, c), dbc = heapDist(b, c);
		long long expect = (long long) (dab + dac + dbc) / 2;
		Code01_EmergencyAssembly1::compute(a, b, c);
		long long c1 = Code01_EmergencyAssembly1::cost;
		int t1 = Code01_EmergencyAssembly1::togather;
		Code01_EmergencyAssembly2::compute(a, b, c);
		CHECK(c1 == expect, "n=5e5 a=%d b=%d c=%d cost=%lld expect=%lld", a, b, c, c1, expect);
		CHECK(Code01_EmergencyAssembly2::cost == expect, "v2 mismatch");
		CHECK(heapDist(a, t1) + heapDist(b, t1) + heapDist(c, t1) == expect,
			  "togather=%d not on median", t1);
	}
	printf("  [2] EmergencyAssembly n=500000 边界 OK（公式核对）\n");
}

// ------------------------------------------------------------
// 3. 紧急集合：链状深树（dfs 递归深度 = n）
//    链上 dist(i,j)=|i-j|，三人 cost = max-min，togather = 中位数
// ------------------------------------------------------------
static void testEmergencyChain() {
	const int n = 200000;
	Code01_EmergencyAssembly1::build(n);
	for (int i = 2; i <= n; i++) {
		Code01_EmergencyAssembly1::addEdge(i, i - 1);
		Code01_EmergencyAssembly1::addEdge(i - 1, i);
	}
	Code01_EmergencyAssembly1::dfs(1, 0);
	for (int q = 0; q < 2000; q++) {
		int a = rnd(1, n), b = rnd(1, n), c = rnd(1, n);
		int lo = min(a, min(b, c)), hi = max(a, max(b, c));
		int mid = a + b + c - lo - hi;
		Code01_EmergencyAssembly1::compute(a, b, c);
		CHECK(Code01_EmergencyAssembly1::cost == (long long) (hi - lo),
			  "chain a=%d b=%d c=%d cost=%lld expect=%d", a, b, c,
			  Code01_EmergencyAssembly1::cost, hi - lo);
		CHECK(Code01_EmergencyAssembly1::togather == mid, "chain togather=%d expect=%d",
			  Code01_EmergencyAssembly1::togather, mid);
	}
	printf("  [3] EmergencyAssembly 链 n=200000 深树 OK\n");
}

// ------------------------------------------------------------
// 4. 货车运输：小图 Floyd(max-min) 暴力对拍
// ------------------------------------------------------------
static void testTruckingSmall() {
	const int INF = INT_MAX;
	for (int iter = 0; iter < 200; iter++) {
		int n = rnd(2, 9);
		int m = rnd(1, 14);
		vector<vector<int>> cap(n + 1, vector<int>(n + 1, -1));
		for (int i = 1; i <= n; i++) {
			cap[i][i] = INF;
		}
		Code02_Trucking::build(n);
		int actualM = 0;
		for (int i = 1; i <= m; i++) {
			int u = rnd(1, n), v = rnd(1, n), w = rnd(0, 20);
			cap[u][v] = max(cap[u][v], w);
			cap[v][u] = max(cap[v][u], w);
			Code02_Trucking::edges[i] = {u, v, w};
			actualM++;
		}
		Code02_Trucking::kruskal(n, actualM);
		for (int i = 1; i <= n; i++) {
			if (!Code02_Trucking::visited[i]) {
				Code02_Trucking::dfs(i, 0, 0);
			}
		}
		// Floyd 求任意两点间“最小边最大”
		for (int k = 1; k <= n; k++) {
			for (int i = 1; i <= n; i++) {
				for (int j = 1; j <= n; j++) {
					if (cap[i][k] < 0 || cap[k][j] < 0) {
						continue;
					}
					int through = min(cap[i][k], cap[k][j]);
					cap[i][j] = max(cap[i][j], through);
				}
			}
		}
		for (int a = 1; a <= n; a++) {
			for (int b = 1; b <= n; b++) {
				int expect = cap[a][b] < 0 ? -1 : cap[a][b];
				int got = Code02_Trucking::lca(a, b);
				CHECK(got == expect, "truck n=%d m=%d (%d,%d) got=%d expect=%d",
					  n, m, a, b, got, expect);
			}
		}
	}
	printf("  [4] Trucking 小图 Floyd 对拍 OK\n");
}

// ------------------------------------------------------------
// 5. 货车运输：n=10^4, m=5*10^4, q=3*10^4 边界
// ------------------------------------------------------------
static void testTruckingMax() {
	const int n = 10000, m = 50000, q = 30000;
	Code02_Trucking::build(n);
	for (int i = 1; i <= m; i++) {
		Code02_Trucking::edges[i] = {rnd(1, n), rnd(1, n), rnd(0, 100000)};
	}
	Code02_Trucking::kruskal(n, m);
	for (int i = 1; i <= n; i++) {
		if (!Code02_Trucking::visited[i]) {
			Code02_Trucking::dfs(i, 0, 0);
		}
	}
	for (int i = 1; i <= q; i++) {
		int a = rnd(1, n), b = rnd(1, n);
		int r1 = Code02_Trucking::lca(a, b);
		int r2 = Code02_Trucking::lca(b, a);
		CHECK(r1 == r2, "truck max 对称性 a=%d b=%d r1=%d r2=%d", a, b, r1, r2);
		CHECK(r1 == -1 || a == b || (r1 >= 0 && r1 <= 100000), "truck max 值域 a=%d b=%d r=%d",
			  a, b, r1);
		// 自己到自己：容量视作无穷（原 java 用 Integer.MAX_VALUE）
		CHECK(Code02_Trucking::lca(a, a) == INT_MAX, "truck self != INF");
	}
	printf("  [5] Trucking n=1e4/m=5e4/q=3e4 边界 OK\n");
}

// ------------------------------------------------------------
// 6. 边权相等的最小修改次数：小树暴力（走路径数词频）
// ------------------------------------------------------------
static vector<int> pathEdgesWeights(const vector<vector<pair<int, int>>> &adj, int a, int b) {
	int n = (int) adj.size() - 1;
	vector<int> par(n + 1, 0), pweight(n + 1, 0), dep(n + 1, 0);
	vector<int> st{1};
	par[1] = 0;
	dep[1] = 1;
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		for (auto &e : adj[u]) {
			if (e.first != par[u]) {
				par[e.first] = u;
				pweight[e.first] = e.second;
				dep[e.first] = dep[u] + 1;
				st.push_back(e.first);
			}
		}
	}
	vector<int> wa, wb;
	int u = a, v = b;
	while (dep[u] > dep[v]) {
		wa.push_back(pweight[u]);
		u = par[u];
	}
	while (dep[v] > dep[u]) {
		wb.push_back(pweight[v]);
		v = par[v];
	}
	while (u != v) {
		wa.push_back(pweight[u]);
		wb.push_back(pweight[v]);
		u = par[u];
		v = par[v];
	}
	vector<int> res = wa;
	for (int i = (int) wb.size() - 1; i >= 0; i--) {
		res.push_back(wb[i]);
	}
	return res;
}

static void testEqQuerySmall() {
	for (int iter = 0; iter < 60; iter++) {
		int n = rnd(2, 12);
		vector<vector<pair<int, int>>> adj(n + 1);
		vector<vector<int>> edges;
		// 编号 0 ~ n-1，所以内部用 +1 偏移建图，最后转回去
		for (int i = 1; i < n; i++) {
			int p = rnd(0, i - 1);
			int w = rnd(1, 26);
			edges.push_back({p, i, w});
			adj[p + 1].push_back({i + 1, w});
			adj[i + 1].push_back({p + 1, w});
		}
		int m = rnd(1, 20);
		vector<vector<int>> queries;
		for (int i = 0; i < m; i++) {
			queries.push_back({rnd(0, n - 1), rnd(0, n - 1)});
		}
		vector<int> got = Code03_QueryPathMinimumChangesToSame::minOperationsQueries(n, edges, queries);
		for (int i = 0; i < m; i++) {
			vector<int> ws = pathEdgesWeights(adj, queries[i][0] + 1, queries[i][1] + 1);
			int cnt[27] = {0};
			for (int w : ws) {
				cnt[w]++;
			}
			int mx = 0;
			for (int w = 1; w <= 26; w++) {
				mx = max(mx, cnt[w]);
			}
			int expect = (int) ws.size() - mx;
			CHECK(got[i] == expect, "eq n=%d (%d,%d) got=%d expect=%d",
				  n, queries[i][0], queries[i][1], got[i], expect);
		}
	}
	printf("  [6] QueryPathMinimumChangesToSame 小树暴力 OK\n");
}

// ------------------------------------------------------------
// 7. 同题边界：n=10^4 的链 + m=2*10^4
// ------------------------------------------------------------
static void testEqQueryMax() {
	const int n = 10000, m = 20000;
	vector<vector<pair<int, int>>> adj(n + 1);
	vector<vector<int>> edges;
	for (int i = 1; i < n; i++) {
		int w = rnd(1, 26);
		edges.push_back({i - 1, i, w});
		adj[i].push_back({i + 1, w});
		adj[i + 1].push_back({i, w});
	}
	vector<vector<int>> queries;
	for (int i = 0; i < m; i++) {
		queries.push_back({rnd(0, n - 1), rnd(0, n - 1)});
	}
	vector<int> got = Code03_QueryPathMinimumChangesToSame::minOperationsQueries(n, edges, queries);
	for (int i = 0; i < m; i++) {
		int a = queries[i][0], b = queries[i][1];
		if (a > b) {
			swap(a, b);
		}
		int lo = min(a, b), hi = max(a, b);
		int cnt[27] = {0};
		for (int e = lo; e < hi; e++) {
			cnt[edges[e][2]]++;  // 链上第 e 条边连接 e 与 e+1
		}
		int mx = 0;
		for (int w = 1; w <= 26; w++) {
			mx = max(mx, cnt[w]);
		}
		int expect = (hi - lo) - mx;
		CHECK(got[i] == expect, "eq max (%d,%d) got=%d expect=%d", lo, hi, got[i], expect);
	}
	printf("  [7] QueryPathMinimumChangesToSame n=1e4 链边界 OK\n");
}

// ------------------------------------------------------------
// 8. 传球游戏：小数据暴力
// ------------------------------------------------------------
static void testBallSmall() {
	for (int iter = 0; iter < 300; iter++) {
		int n = rnd(1, 8);
		long long k = rnd(0, 20);
		vector<int> receiver(n);
		for (int i = 0; i < n; i++) {
			receiver[i] = rnd(0, n - 1);
		}
		long long expect = 0;
		for (int s = 0; s < n; s++) {
			long long sum = s;
			int cur = s;
			for (int j = 0; j < k; j++) {
				cur = receiver[cur];
				sum += cur;
			}
			expect = max(expect, sum);
		}
		long long got = Code04_PassingBallMaximizeValue::getMaxFunctionValue(receiver, k);
		CHECK(got == expect, "ball n=%d k=%lld got=%lld expect=%lld", n, k, got, expect);
	}
	printf("  [8] PassingBallMaximizeValue 小数据暴力 OK\n");
}

// ------------------------------------------------------------
// 9. 传球游戏边界：n=1e5, k=1e10
//    自环：所有人原地，f(x)=(k+1)*x -> 取最大 x=n-1
//    纯环：每 n 步一轮，用等差公式独立算
// ------------------------------------------------------------
static void testBallMax() {
	const int n = 100000;
	const long long k = 10000000000LL;
	{
		vector<int> receiver(n);
		for (int i = 0; i < n; i++) {
			receiver[i] = i;
		}
		long long got = Code04_PassingBallMaximizeValue::getMaxFunctionValue(receiver, k);
		long long expect = (long long) (n - 1) * (k + 1);
		CHECK(got == expect, "ball selfloop got=%lld expect=%lld", got, expect);
	}
	{
		vector<int> receiver(n);
		for (int i = 0; i < n; i++) {
			receiver[i] = (i + 1) % n;
		}
		long long got = Code04_PassingBallMaximizeValue::getMaxFunctionValue(receiver, k);
		long long len = k + 1;
		long long full = len / n, rest = len % n;
		long long S = (long long) n * (n - 1) / 2;
		// 最大的一段连续 rest 个编号 = n-rest .. n-1
		long long tail = (long long) rest * (n - rest + n - 1) / 2;
		long long expect = full * S + tail;
		CHECK(got == expect, "ball cycle got=%lld expect=%lld", got, expect);
	}
	printf("  [9] PassingBallMaximizeValue n=1e5/k=1e10 边界 OK\n");
}

// ------------------------------------------------------------
// 10. 路径回文：小树暴力（把路径拔出来判回文）
// ------------------------------------------------------------
static void buildParentDep(const vector<int> &par, int n, vector<int> &dep) {
	dep.assign(n + 1, 0);
	// 用显式栈从根 1 往下算深度，避免测试代码自己踩递归栈
	vector<vector<int>> child(n + 1);
	for (int i = 2; i <= n; i++) {
		child[par[i]].push_back(i);
	}
	vector<int> st{1};
	dep[1] = 1;
	while (!st.empty()) {
		int u = st.back();
		st.pop_back();
		for (int v : child[u]) {
			dep[v] = dep[u] + 1;
			st.push_back(v);
		}
	}
}

static bool brutePalin(const vector<int> &par, const vector<int> &dep, const int *s,
					   int a, int b) {
	vector<int> left, right;
	int u = a, v = b;
	while (dep[u] > dep[v]) {
		left.push_back(s[u]);
		u = par[u];
	}
	while (dep[v] > dep[u]) {
		right.push_back(s[v]);
		v = par[v];
	}
	while (u != v) {
		left.push_back(s[u]);
		right.push_back(s[v]);
		u = par[u];
		v = par[v];
	}
	left.push_back(s[u]);
	for (int i = (int) right.size() - 1; i >= 0; i--) {
		left.push_back(right[i]);
	}
	int i = 0, j = (int) left.size() - 1;
	while (i < j) {
		if (left[i] != left[j]) {
			return false;
		}
		i++;
		j--;
	}
	return true;
}

static void testPalindromeSmall() {
	for (int iter = 0; iter < 60; iter++) {
		int n = rnd(2, 12);
		vector<int> par(n + 1, 0), dep;
		// 生成以 1 为根、父节点编号任意的树：先随机构造，再保证连通
		// 简单做法：par[i] 取 1..i-1，再把编号打乱
		vector<int> perm(n + 1);
		for (int i = 1; i <= n; i++) {
			perm[i] = i;
		}
		shuffle(perm.begin() + 1, perm.end(), rng);
		// perm[1] 保持为 1，保证 1 是根
		int rootPos = 1;
		for (int i = 1; i <= n; i++) {
			if (perm[i] == 1) {
				rootPos = i;
			}
		}
		swap(perm[1], perm[rootPos]);
		for (int i = 2; i <= n; i++) {
			par[perm[i]] = perm[rnd(1, i - 1)];
		}
		par[1] = 0;
		buildParentDep(par, n, dep);

		Code05_PathPalindrome::build(n);
		for (int i = 1; i <= n; i++) {
			Code05_PathPalindrome::s[i] = rnd(1, 3);  // 小字母表，容易撞出回文
			Code05_PathPalindrome::addEdge(i, par[i]);
			if (par[i] != 0) {
				Code05_PathPalindrome::addEdge(par[i], i);
			}
		}
		Code05_PathPalindrome::dfs(1, 0);
		for (int a = 1; a <= n; a++) {
			for (int b = 1; b <= n; b++) {
				bool expect = brutePalin(par, dep, Code05_PathPalindrome::s, a, b);
				bool got = Code05_PathPalindrome::isPalindrome(a, b);
				CHECK(got == expect, "palin n=%d (%d,%d) got=%d expect=%d", n, a, b,
					  (int) got, (int) expect);
			}
		}
	}
	printf("  [10] PathPalindrome 小树暴力 OK\n");
}

// ------------------------------------------------------------
// 11. 路径回文边界：n=10^5（完全二叉树形状，深度 17），m=2*10^4
// ------------------------------------------------------------
static void testPalindromeMax() {
	const int n = 100000, m = 20000;
	vector<int> par(n + 1, 0), dep;
	for (int i = 2; i <= n; i++) {
		par[i] = i >> 1;
	}
	buildParentDep(par, n, dep);

	Code05_PathPalindrome::build(n);
	for (int i = 1; i <= n; i++) {
		Code05_PathPalindrome::s[i] = rnd(1, 26);
		Code05_PathPalindrome::addEdge(i, par[i]);
		if (par[i] != 0) {
			Code05_PathPalindrome::addEdge(par[i], i);
		}
	}
	Code05_PathPalindrome::dfs(1, 0);
	for (int q = 0; q < m; q++) {
		int a = rnd(1, n), b = rnd(1, n);
		bool expect = brutePalin(par, dep, Code05_PathPalindrome::s, a, b);
		bool got = Code05_PathPalindrome::isPalindrome(a, b);
		CHECK(got == expect, "palin max (%d,%d) got=%d expect=%d", a, b, (int) got, (int) expect);
	}
	printf("  [11] PathPalindrome n=1e5 边界 OK\n");
}

int main() {
	printf("class119 tests begin\n");
	testEmergencySmall();
	testEmergencyMax();
	testEmergencyChain();
	testTruckingSmall();
	testTruckingMax();
	testEqQuerySmall();
	testEqQueryMax();
	testBallSmall();
	testBallMax();
	testPalindromeMax();
	testPalindromeSmall();
	if (fails == 0) {
		printf("all pass\n");
		return 0;
	}
	printf("FAILED: %d\n", fails);
	return 1;
}