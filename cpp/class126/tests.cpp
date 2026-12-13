// ============================================================
// 第 126 集【扩展】三进制状压dp  ·  测试
// 对拍：Code01 用暴力枚举每一格的归属；Code02 用暴力 + 独立的"逐列转移矩阵"实现；
//       Code03 用不走记忆化的深搜暴力。另加大边界与不变量检查。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_GridHappiness.cpp"
#include "Code02_GridPainting.cpp"
#include "Code03_TspTwice.cpp"

static int failures = 0;

static void check(bool cond, const string& msg) {
	if (!cond) {
		cout << "FAIL: " << msg << "\n";
		failures++;
	}
}

// ------------------------------------------------------------
// Code01 暴力：枚举每个格子的归属（0 空 / 1 内向 / 2 外向）
// ------------------------------------------------------------
static long long bruteHappiness(int rows, int cols, int in, int ex) {
	int cells = rows * cols;
	long long total = 1;
	for (int k = 0; k < cells; k++) {
		total *= 3;
	}
	vector<int> g(cells);
	long long best = LLONG_MIN;
	for (long long code = 0; code < total; code++) {
		long long x = code;
		int c1 = 0, c2 = 0;
		for (int k = 0; k < cells; k++) {
			g[k] = (int) (x % 3);
			x /= 3;
			if (g[k] == 1) c1++;
			else if (g[k] == 2) c2++;
		}
		if (c1 > in || c2 > ex) continue;
		long long h = 0;
		for (int r = 0; r < rows; r++) {
			for (int c = 0; c < cols; c++) {
				int v = g[r * cols + c];
				if (v == 0) continue;
				int nb = 0;
				if (r > 0 && g[(r - 1) * cols + c] != 0) nb++;
				if (r + 1 < rows && g[(r + 1) * cols + c] != 0) nb++;
				if (c > 0 && g[r * cols + c - 1] != 0) nb++;
				if (c + 1 < cols && g[r * cols + c + 1] != 0) nb++;
				h += (v == 1) ? (120 - 30 * nb) : (40 + 20 * nb);
			}
		}
		best = max(best, h);
	}
	return best;
}

static void testGridHappiness() {
	// 1) 小数据暴力对拍（格子数 <= 6）
	for (int rows = 1; rows <= 3; rows++) {
		for (int cols = 1; cols <= 3; cols++) {
			if (rows * cols > 6) continue;
			for (int in = 0; in <= 3; in++) {
				for (int ex = 0; ex <= 3; ex++) {
					long long b = bruteHappiness(rows, cols, in, ex);
					int d = Code01_GridHappiness::getMaxGridHappiness(rows, cols, in, ex);
					check(b == d, "Code01 " + to_string(rows) + "x" + to_string(cols) +
						" in=" + to_string(in) + " ex=" + to_string(ex) +
						" brute=" + to_string(b) + " dp=" + to_string(d));
				}
			}
		}
	}
	// 2) 边界与不变量
	check(Code01_GridHappiness::getMaxGridHappiness(5, 5, 0, 0) == 0, "Code01 空网格应为 0");
	check(Code01_GridHappiness::getMaxGridHappiness(1, 1, 1, 0) == 120, "Code01 单格内向 120");
	check(Code01_GridHappiness::getMaxGridHappiness(1, 1, 0, 1) == 40, "Code01 单格外向 40");
	check(Code01_GridHappiness::getMaxGridHappiness(1, 1, 1, 1) == 120, "Code01 单格只放一个更好");
	// 放的人越多不会更差
	int last = -1;
	for (int k = 0; k <= 6; k++) {
		int v = Code01_GridHappiness::getMaxGridHappiness(5, 5, k, 6);
		check(v >= last, "Code01 对 in 单调 k=" + to_string(k));
		last = v;
	}
	last = -1;
	for (int k = 0; k <= 6; k++) {
		int v = Code01_GridHappiness::getMaxGridHappiness(5, 5, 6, k);
		check(v >= last, "Code01 对 ex 单调 k=" + to_string(k));
		last = v;
	}
	// 3) 最大数据边界（1 <= m,n <= 5, 1 <= in,ex <= 6）
	int big = Code01_GridHappiness::getMaxGridHappiness(5, 5, 6, 6);
	check(big > 0, "Code01 5x5 6/6 应为正数");
	cout << "Code01 5x5 in=6 ex=6 => " << big << "\n";
	// 转置不变
	check(Code01_GridHappiness::getMaxGridHappiness(2, 5, 4, 3) ==
		Code01_GridHappiness::getMaxGridHappiness(5, 2, 4, 3), "Code01 转置应同解");
}

// ------------------------------------------------------------
// Code02 暴力：枚举 3^(rows*cols) 种涂色
// ------------------------------------------------------------
static long long brutePainting(int rows, int cols) {
	int cells = rows * cols;
	long long total = 1;
	for (int k = 0; k < cells; k++) {
		total *= 3;
	}
	vector<int> g(cells);
	long long cnt = 0;
	for (long long code = 0; code < total; code++) {
		long long x = code;
		for (int k = 0; k < cells; k++) {
			g[k] = (int) (x % 3);
			x /= 3;
		}
		bool ok = true;
		for (int r = 0; r < rows && ok; r++) {
			for (int c = 0; c < cols && ok; c++) {
				if (c + 1 < cols && g[r * cols + c] == g[r * cols + c + 1]) ok = false;
				if (r + 1 < rows && g[r * cols + c] == g[(r + 1) * cols + c]) ok = false;
			}
		}
		if (ok) cnt++;
	}
	return cnt;
}

// Code02 独立实现：逐列转移（枚举合法列 + 列间逐行不同）
static long long rowDpPainting(int rows, int cols) {
	int h = min(rows, cols);
	int w = max(rows, cols);
	const long long MOD = 1000000007LL;
	int maxs = 1;
	for (int k = 0; k < h; k++) maxs *= 3;
	vector<int> states;
	for (int s = 0; s < maxs; s++) {
		bool ok = true;
		int prev = -1;
		for (int k = 0, x = s; k < h; k++, x /= 3) {
			int d = x % 3;
			if (d == prev) { ok = false; break; }
			prev = d;
		}
		if (ok) states.push_back(s);
	}
	int S = (int) states.size();
	vector<long long> cur(S, 1), nxt(S, 0);
	for (int c = 1; c < w; c++) {
		fill(nxt.begin(), nxt.end(), 0);
		for (int a = 0; a < S; a++) {
			if (!cur[a]) continue;
			for (int b = 0; b < S; b++) {
				bool ok = true;
				int x = states[a], y = states[b];
				for (int k = 0; k < h; k++) {
					if (x % 3 == y % 3) { ok = false; break; }
					x /= 3;
					y /= 3;
				}
				if (ok) nxt[b] = (nxt[b] + cur[a]) % MOD;
			}
		}
		cur.swap(nxt);
	}
	long long ans = 0;
	for (int a = 0; a < S; a++) ans = (ans + cur[a]) % MOD;
	return ans;
}

static long long powmod(long long a, long long e, long long mod) {
	long long r = 1 % mod;
	a %= mod;
	while (e > 0) {
		if (e & 1) r = r * a % mod;
		a = a * a % mod;
		e >>= 1;
	}
	return r;
}

static void testGridPainting() {
	// 1) 小数据暴力对拍
	for (int rows = 1; rows <= 3; rows++) {
		for (int cols = 1; cols <= 3; cols++) {
			if (rows * cols > 9) continue;
			long long b = brutePainting(rows, cols);
			int d = Code02_GridPainting::colorTheGrid(rows, cols);
			check(b % 1000000007 == d, "Code02 " + to_string(rows) + "x" + to_string(cols) +
				" brute=" + to_string(b) + " dp=" + to_string(d));
		}
	}
	// 2) 中大数据用独立的逐列转移实现交叉验证
	int cases[][2] = { {2, 2}, {3, 4}, {4, 5}, {5, 5}, {5, 20}, {4, 100}, {5, 300} };
	for (auto& c : cases) {
		long long b = rowDpPainting(c[0], c[1]);
		int d = Code02_GridPainting::colorTheGrid(c[0], c[1]);
		check(b % 1000000007 == d, "Code02 " + to_string(c[0]) + "x" + to_string(c[1]) +
			" rowdp=" + to_string(b) + " dp=" + to_string(d));
	}
	// 3) 最大边界 1x1000：只有一行时方案数 = 3 * 2^(n-1)
	check(Code02_GridPainting::colorTheGrid(1, 1000) == 3 * powmod(2, 999, 1000000007) % 1000000007,
		"Code02 1x1000 公式");
	// 4) 极限规模必须能跑完
	int big = Code02_GridPainting::colorTheGrid(5, 1000);
	check(big >= 0 && big < 1000000007, "Code02 5x1000 结果范围");
	cout << "Code02 5x1000 => " << big << "\n";
	// 转置不变
	check(Code02_GridPainting::colorTheGrid(2, 5) == Code02_GridPainting::colorTheGrid(5, 2),
		"Code02 转置应同解");
}

// ------------------------------------------------------------
// Code03 暴力深搜：任选起点，每个点最多进两次，走遍所有点
// ------------------------------------------------------------
static int bestBrute;
static int bruteN;
static int bruteGraph[8][8];
static int cntBrute[8];

static void dfsBrute(int cur, int visited, int cost) {
	if (cost >= bestBrute) return;
	if (visited == bruteN) {
		bestBrute = cost;
		return;
	}
	for (int j = 0; j < bruteN; j++) {
		if (j == cur || cntBrute[j] >= 2 || bruteGraph[cur][j] >= INT_MAX) continue;
		cntBrute[j]++;
		dfsBrute(j, visited + (cntBrute[j] == 1 ? 1 : 0), cost + bruteGraph[cur][j]);
		cntBrute[j]--;
	}
}

static int bruteTsp(int n, const vector<vector<int>>& g) {
	bruteN = n;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) bruteGraph[i][j] = g[i][j];
	}
	bestBrute = INT_MAX;
	for (int s = 0; s < n; s++) {
		for (int i = 0; i < n; i++) cntBrute[i] = 0;
		cntBrute[s] = 1;
		dfsBrute(s, 1, 0);
	}
	return bestBrute;
}

// 用本集实现跑一次：g 为邻接矩阵（INT_MAX 表示无边）
static int runTsp(int n, const vector<vector<int>>& g) {
	Code03_TspTwice::n = n;
	Code03_TspTwice::build();
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			Code03_TspTwice::graph[i][j] = g[i][j];
		}
	}
	return Code03_TspTwice::compute();
}

static void testTspTwice() {
	mt19937 rng(20261211);
	// 1) 小数据随机对拍
	for (int iter = 0; iter < 200; iter++) {
		int n = 1 + (int) (rng() % 4);
		vector<vector<int>> g(n, vector<int>(n, INT_MAX));
		for (int i = 0; i < n; i++) {
			for (int j = i + 1; j < n; j++) {
				if (rng() % 100 < 70) {
					int w = 1 + (int) (rng() % 20);
					g[i][j] = g[j][i] = w;
				}
			}
		}
		int b = bruteTsp(n, g);
		int d = runTsp(n, g);
		check(b == d, "Code03 rand n=" + to_string(n) + " brute=" + to_string(b) + " dp=" + to_string(d));
	}
	// 2) 不连通：应为 INT_MAX（main 里输出 -1）
	{
		int n = 3;
		vector<vector<int>> g(n, vector<int>(n, INT_MAX));
		g[0][1] = g[1][0] = 5;
		check(runTsp(n, g) == INT_MAX, "Code03 不连通应无解");
	}
	// 3) n=1 不需要走路
	{
		int n = 1;
		vector<vector<int>> g(n, vector<int>(n, INT_MAX));
		check(runTsp(n, g) == 0, "Code03 n=1 应为 0");
	}
	// 4) 最大规模：10 个点全连通且边权都是 1，最优是每个点只走一次的一条链 => 9
	{
		int n = 10;
		vector<vector<int>> g(n, vector<int>(n, INT_MAX));
		for (int i = 0; i < n; i++)
			for (int j = 0; j < n; j++)
				if (i != j) g[i][j] = 1;
		check(runTsp(n, g) == 9, "Code03 n=10 全 1 边应为 9");
	}
	// 5) 最大规模随机权重，只要求跑得动且结果合理
	{
		int n = 10;
		vector<vector<int>> g(n, vector<int>(n, INT_MAX));
		for (int i = 0; i < n; i++)
			for (int j = i + 1; j < n; j++) {
				int w = 1 + (int) (rng() % 1000);
				g[i][j] = g[j][i] = w;
			}
		int d = runTsp(n, g);
		check(d > 0 && d < INT_MAX, "Code03 n=10 随机应可行");
		cout << "Code03 n=10 随机 => " << d << "\n";
	}
	// 6) 多重边取最小的语义（graph 由调用方预先取 min）
	{
		int n = 2;
		vector<vector<int>> g(n, vector<int>(n, INT_MAX));
		g[0][1] = g[1][0] = 7;
		check(runTsp(n, g) == 7, "Code03 两点最小边");
	}
}

int main() {
	testGridHappiness();
	testGridPainting();
	testTspTwice();
	if (failures == 0) {
		cout << "all pass\n";
		return 0;
	}
	cout << failures << " case(s) failed\n";
	return 1;
}