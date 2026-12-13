// ============================================================
// 第 118 集【扩展】树上问题专题1-树上倍增和LCA-上
// tests.cpp：本集 5 个文件的暴力对拍 + 最大数据边界检查
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：./tests   必须打印 all pass
// 说明：5 个 cpp 里的 main 都被 NO_MAIN 屏蔽，直接调用它们的静态函数。
//   递归版（Code02_Multiply1 / Code03_Tarjan1）在最大边界上用菊花图
//   （深度 2）验证数组边界，因为 w64devkit 默认栈只有 2MB，50 万点链
//   的递归在本地会爆栈；长链边界交给迭代版（Code02_Multiply2 /
//   Code03_Tarjan2）验证。
// ============================================================
#define NO_MAIN
#include "Code01_KthAncestor.cpp"
#include "Code02_Multiply1.cpp"
#include "Code02_Multiply2.cpp"
#include "Code03_Tarjan1.cpp"
#include "Code03_Tarjan2.cpp"

#include <random>
#include <chrono>

static mt19937 rng(20261211u);

static void check(bool ok, const string& what) {
	if (!ok) {
		cout << "FAIL: " << what << '\n';
		exit(1);
	}
}

// ------------------------------------------------------------
// 通用暴力 LCA：BFS 求 par/dep，然后一层层爬到同层再一起爬
// ------------------------------------------------------------
struct BruteTree {

	int n;
	vector<int> par;
	vector<int> dep;
	vector<vector<int>> adj;

	void init(int n_, int root, const vector<pair<int, int>>& edges) {
		n = n_;
		adj.assign(n + 1, {});
		for (auto& pr : edges) {
			adj[pr.first].push_back(pr.second);
			adj[pr.second].push_back(pr.first);
		}
		par.assign(n + 1, 0);
		dep.assign(n + 1, 0);
		vector<int> q;
		q.reserve(n);
		q.push_back(root);
		par[root] = 0;
		dep[root] = 1;
		for (size_t h = 0; h < q.size(); h++) {
			int u = q[h];
			for (int v : adj[u]) {
				if (v != par[u]) {
					par[v] = u;
					dep[v] = dep[u] + 1;
					q.push_back(v);
				}
			}
		}
	}

	int lca(int a, int b) const {
		while (dep[a] > dep[b]) {
			a = par[a];
		}
		while (dep[b] > dep[a]) {
			b = par[b];
		}
		while (a != b) {
			a = par[a];
			b = par[b];
		}
		return a;
	}
};

// 随机树：节点 1..n，节点 i 随机挂到 [1, i-1] 上
static vector<pair<int, int>> randomTree(int n) {
	vector<pair<int, int>> edges;
	for (int i = 2; i <= n; i++) {
		edges.push_back({ (int) (rng() % (i - 1)) + 1, i });
	}
	return edges;
}

// ------------------------------------------------------------
// Code01 树节点的第K个祖先
// ------------------------------------------------------------
static void testCode01() {
	// 小数据随机树 + 暴力沿 parent 往上跳
	for (int iter = 0; iter < 200; iter++) {
		int n = (int) (rng() % 40) + 1;
		vector<int> parent(n, -1);
		for (int i = 1; i < n; i++) {
			parent[i] = (int) (rng() % i);
		}
		Code01_KthAncestor::TreeAncestor obj(n, parent);
		for (int t = 0; t < 200; t++) {
			int i = (int) (rng() % n);
			int k = (int) (rng() % (n + 2));
			// 暴力：从 i 往上跳 k 步，0 是根，再往上就不存在
			int cur = i, s = k;
			while (s > 0 && cur != 0) {
				cur = parent[cur];
				s--;
			}
			int expect = (s > 0) ? -1 : cur;
			check(obj.getKthAncestor(i, k) == expect, "Code01 随机树");
		}
	}
	// 链：深度 = n，验证深层倍增（n 取 10000，避开默认 2MB 栈）
	{
		int n = 10000;
		vector<int> parent(n, -1);
		for (int i = 1; i < n; i++) {
			parent[i] = i - 1;
		}
		Code01_KthAncestor::TreeAncestor obj(n, parent);
		for (int i = 0; i < n; i++) {
			check(obj.getKthAncestor(i, 0) == i, "Code01 链 k=0");
			check(obj.getKthAncestor(i, i) == 0, "Code01 链 k=deep-1");
			check(obj.getKthAncestor(i, i + 1) == -1, "Code01 链 k=deep");
		}
	}
	// 最大边界 n = 50000（MAXN-1）：菊花图 + 随机树
	{
		int n = 50000;
		vector<int> star(n, -1);
		for (int i = 1; i < n; i++) {
			star[i] = 0;
		}
		Code01_KthAncestor::TreeAncestor s(n, star);
		for (int t = 0; t < 2000; t++) {
			int i = (int) (rng() % n);
			int k = (int) (rng() % (n + 2));
			int cur = i, step = k;
			while (step > 0 && cur != 0) {
				cur = star[cur];
				step--;
			}
			int expect = (step > 0) ? -1 : cur;
			check(s.getKthAncestor(i, k) == expect, "Code01 菊花最大边界");
		}
		vector<int> par2(n, -1);
		for (int i = 1; i < n; i++) {
			par2[i] = (int) (rng() % i);
		}
		Code01_KthAncestor::TreeAncestor r(n, par2);
		for (int t = 0; t < 2000; t++) {
			int i = (int) (rng() % n);
			int k = (int) (rng() % (n + 2));
			int cur = i, step = k;
			while (step > 0 && cur != 0) {
				cur = par2[cur];
				step--;
			}
			int expect = (step > 0) ? -1 : cur;
			check(r.getKthAncestor(i, k) == expect, "Code01 随机最大边界");
		}
	}
	cout << "Code01_KthAncestor ok\n";
}

// ------------------------------------------------------------
// Code02 树上倍增 LCA：小数据对拍
// ------------------------------------------------------------
static void testMultiplySmall() {
	for (int iter = 0; iter < 300; iter++) {
		int n = (int) (rng() % 50) + 1;
		int root = (int) (rng() % n) + 1;
		vector<pair<int, int>> edges = randomTree(n);
		BruteTree bt;
		bt.init(n, root, edges);

		Code02_Multiply1::build(n);
		for (auto& pr : edges) {
			Code02_Multiply1::addEdge(pr.first, pr.second);
			Code02_Multiply1::addEdge(pr.second, pr.first);
		}
		Code02_Multiply1::dfs(root, 0);

		Code02_Multiply2::build(n);
		for (auto& pr : edges) {
			Code02_Multiply2::addEdge(pr.first, pr.second);
			Code02_Multiply2::addEdge(pr.second, pr.first);
		}
		Code02_Multiply2::dfs(root);

		for (int t = 0; t < 100; t++) {
			int a = (int) (rng() % n) + 1;
			int b = (int) (rng() % n) + 1;
			int e = bt.lca(a, b);
			check(Code02_Multiply1::lca(a, b) == e, "Multiply1 随机树");
			check(Code02_Multiply2::lca(a, b) == e, "Multiply2 随机树");
		}
	}
	cout << "Code02 小数据对拍 ok\n";
}

// ------------------------------------------------------------
// Code02 最大边界 n = 500000
// ------------------------------------------------------------
static void testMultiplyMax() {
	const int n = 500000;
	// 菊花：递归版也能安全跑（深度 2），顺便验证 MAXN 边界
	vector<pair<int, int>> star;
	star.reserve(n - 1);
	for (int i = 2; i <= n; i++) {
		star.push_back({ 1, i });
	}
	Code02_Multiply1::build(n);
	for (auto& pr : star) {
		Code02_Multiply1::addEdge(pr.first, pr.second);
		Code02_Multiply1::addEdge(pr.second, pr.first);
	}
	Code02_Multiply1::dfs(1, 0);
	for (int t = 0; t < 2000; t++) {
		int a = (int) (rng() % n) + 1;
		int b = (int) (rng() % n) + 1;
		int expect = (a == b) ? a : 1;
		check(Code02_Multiply1::lca(a, b) == expect, "Multiply1 菊花最大边界");
	}

	// 链：迭代版跑满 500000
	Code02_Multiply2::build(n);
	for (int i = 1; i < n; i++) {
		Code02_Multiply2::addEdge(i, i + 1);
		Code02_Multiply2::addEdge(i + 1, i);
	}
	Code02_Multiply2::dfs(1);
	for (int t = 0; t < 2000; t++) {
		int a = (int) (rng() % n) + 1;
		int b = (int) (rng() % n) + 1;
		check(Code02_Multiply2::lca(a, b) == min(a, b), "Multiply2 长链最大边界");
	}
	check(Code02_Multiply2::lca(n, n) == n, "Multiply2 链自己");
	check(Code02_Multiply2::lca(n, 1) == 1, "Multiply2 链两端");
	cout << "Code02 最大边界 ok\n";
}

// ------------------------------------------------------------
// Code03 tarjan LCA：小数据对拍
// ------------------------------------------------------------
static void testTarjanSmall() {
	for (int iter = 0; iter < 300; iter++) {
		int n = (int) (rng() % 50) + 1;
		int root = (int) (rng() % n) + 1;
		int q = 60;
		vector<pair<int, int>> edges = randomTree(n);
		BruteTree bt;
		bt.init(n, root, edges);
		vector<pair<int, int>> queries;
		for (int i = 0; i < q; i++) {
			int a = (int) (rng() % n) + 1;
			int b = (int) (rng() % n) + 1;
			queries.push_back({ a, b });
		}

		Code03_Tarjan1::build(n);
		for (auto& pr : edges) {
			Code03_Tarjan1::addEdge(pr.first, pr.second);
			Code03_Tarjan1::addEdge(pr.second, pr.first);
		}
		for (int i = 0; i < q; i++) {
			Code03_Tarjan1::addQuery(queries[i].first, queries[i].second, i + 1);
			Code03_Tarjan1::addQuery(queries[i].second, queries[i].first, i + 1);
		}
		Code03_Tarjan1::tarjan(root, 0);
		for (int i = 0; i < q; i++) {
			check(Code03_Tarjan1::ans[i + 1] == bt.lca(queries[i].first, queries[i].second),
					"Tarjan1 随机树");
		}

		Code03_Tarjan2::build(n);
		for (auto& pr : edges) {
			Code03_Tarjan2::addEdge(pr.first, pr.second);
			Code03_Tarjan2::addEdge(pr.second, pr.first);
		}
		for (int i = 0; i < q; i++) {
			Code03_Tarjan2::addQuery(queries[i].first, queries[i].second, i + 1);
			Code03_Tarjan2::addQuery(queries[i].second, queries[i].first, i + 1);
		}
		Code03_Tarjan2::tarjan(root);
		for (int i = 0; i < q; i++) {
			check(Code03_Tarjan2::ans[i + 1] == bt.lca(queries[i].first, queries[i].second),
					"Tarjan2 随机树");
		}
	}
	cout << "Code03 小数据对拍 ok\n";
}

// ------------------------------------------------------------
// Code03 最大边界 n = 500000
// ------------------------------------------------------------
static void testTarjanMax() {
	const int n = 500000;
	// 菊花：递归版（深度 2）与迭代版都跑满 n
	vector<pair<int, int>> star;
	star.reserve(n - 1);
	for (int i = 2; i <= n; i++) {
		star.push_back({ 1, i });
	}
	const int q = 200000;
	vector<pair<int, int>> queries;
	queries.reserve(q);
	for (int i = 0; i < q; i++) {
		int a = (int) (rng() % n) + 1;
		int b = (int) (rng() % n) + 1;
		queries.push_back({ a, b });
	}

	Code03_Tarjan1::build(n);
	for (auto& pr : star) {
		Code03_Tarjan1::addEdge(pr.first, pr.second);
		Code03_Tarjan1::addEdge(pr.second, pr.first);
	}
	for (int i = 0; i < q; i++) {
		Code03_Tarjan1::addQuery(queries[i].first, queries[i].second, i + 1);
		Code03_Tarjan1::addQuery(queries[i].second, queries[i].first, i + 1);
	}
	Code03_Tarjan1::tarjan(1, 0);
	for (int i = 0; i < q; i++) {
		int a = queries[i].first, b = queries[i].second;
		check(Code03_Tarjan1::ans[i + 1] == ((a == b) ? a : 1), "Tarjan1 菊花最大边界");
	}

	// 长链：迭代版 tarjan + 迭代版 find，答案 = min(a, b)
	Code03_Tarjan2::build(n);
	for (int i = 1; i < n; i++) {
		Code03_Tarjan2::addEdge(i, i + 1);
		Code03_Tarjan2::addEdge(i + 1, i);
	}
	for (int i = 0; i < q; i++) {
		Code03_Tarjan2::addQuery(queries[i].first, queries[i].second, i + 1);
		Code03_Tarjan2::addQuery(queries[i].second, queries[i].first, i + 1);
	}
	Code03_Tarjan2::tarjan(1);
	for (int i = 0; i < q; i++) {
		int a = queries[i].first, b = queries[i].second;
		check(Code03_Tarjan2::ans[i + 1] == min(a, b), "Tarjan2 长链最大边界");
	}
	cout << "Code03 最大边界 ok\n";
}

int main() {
	auto t0 = chrono::steady_clock::now();
	testCode01();
	testMultiplySmall();
	testMultiplyMax();
	testTarjanSmall();
	testTarjanMax();
	auto t1 = chrono::steady_clock::now();
	cout << "耗时 "
			<< chrono::duration_cast<chrono::milliseconds>(t1 - t0).count()
			<< " ms\n";
	cout << "all pass\n";
	return 0;
}