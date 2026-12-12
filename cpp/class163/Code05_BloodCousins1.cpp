// 表亲数量
// 一共有n个节点，编号1~n，给定每个节点的父亲节点编号，父亲节点为0，说明当前节点是某棵树的头
// 注意，n个节点组成的是森林结构，可能有若干棵树
// 一共有m条查询，每条查询 x k，含义如下
// 如果x往上走k的距离，没有祖先节点，打印0
// 如果x往上走k的距离，能找到祖先节点a，那么从a往下走k的距离，除了x之外，可能还有其他节点
// 这些节点叫做x的k级表亲，打印这个表亲的数量
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF208E
// 测试链接 : https://codeforces.com/problemset/problem/208/E
//
// 对应 Java 文件 : class163/Code05_BloodCousins1.java
//
// 这题的转化很关键，把「表亲」变成「同层」：
//   x 的 k 级表亲 = 从 a = x 的第 k 级祖先往下走 k 步的所有点，去掉 x 自己
//   也就是「a 的子树里，深度等于 dep[a] + k 的点数」再减 1
// 于是每个查询被搬到祖先 a 身上，dfs 到 a 时查 depCnt[dep[a] + k] 就行。
// 祖先用倍增表 stjump 求，kAncestor 是二进制拆位往上跳。
// 一个小坑：dep[a] + k 恰好等于 dep[x] ≤ n，所以 depCnt 开 n + 1 就够，不会越界

/*<tests>
case 1:
6
0
1
1
2
2
3
5
4 1
4 2
4 3
6 1
5 1
----
1 2 0 0 1
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXP = 20;

struct Code05_BloodCousins1 {

	int n = 0, m = 0;

	vector<char> root;
	vector<vector<int>> g;

	// 问题列表：qs[u] 里放 (查询编号, k)，表示「查 u 的子树里深度为 dep[u]+k 的点数」
	vector<vector<pair<int, int>>> qs;

	// 树链剖分 + 倍增表
	vector<int> siz, dep, son;
	vector<array<int, MAXP>> stjump;

	// 树上启发式合并：depCnt[d] = 当前统计表里第 d 层有几个点
	vector<int> depCnt;
	vector<int> ans;

	void init(int n_, int m_) {
		n = n_;
		m = m_;
		root.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		qs.assign(n + 1, vector<pair<int, int>>());
		siz.assign(n + 1, 0);
		dep.assign(n + 1, 0);
		son.assign(n + 1, 0);
		stjump.assign(n + 1, array<int, MAXP>());
		for (int i = 0; i <= n; i++) {
			stjump[i].fill(0);
		}
		depCnt.assign(n + 2, 0);
		ans.assign(m + 1, 0);
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

	void addQuestion(int u, int i, int k) {
		qs[u].push_back({i, k});
	}

	void dfs1(int u, int fa) {
		siz[u] = 1;
		dep[u] = dep[fa] + 1;
		stjump[u][0] = fa;
		for (int p = 1; p < MAXP; p++) {
			stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
		}
		for (int v : g[u]) {
			dfs1(v, u);
		}
		for (int v : g[u]) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}

	// 往上走 k 步，走不到返回 0
	int kAncestor(int u, int k) {
		for (int p = MAXP - 1; p >= 0; p--) {
			if (k >= (1 << p)) {
				k -= (1 << p);
				u = stjump[u][p];
			}
		}
		return u;
	}

	void effect(int u) {
		depCnt[dep[u]]++;
		for (int v : g[u]) {
			effect(v);
		}
	}

	void cancel(int u) {
		depCnt[dep[u]]--;
		for (int v : g[u]) {
			cancel(v);
		}
	}

	void dfs2(int u, int keep) {
		for (int v : g[u]) {
			if (v != son[u]) {
				dfs2(v, 0);
			}
		}
		if (son[u] != 0) {
			dfs2(son[u], 1);
		}
		depCnt[dep[u]]++;
		for (int v : g[u]) {
			if (v != son[u]) {
				effect(v);
			}
		}
		for (auto &q : qs[u]) {
			ans[q.first] = depCnt[dep[u] + q.second];
		}
		if (keep == 0) {
			cancel(u);
		}
	}

	void solve() {
		cin >> n;
		init(n, 0);
		for (int i = 1, father; i <= n; i++) {
			cin >> father;
			if (father == 0) {
				root[i] = 1;
			} else {
				addEdge(father, i);
			}
		}
		for (int i = 1; i <= n; i++) {
			if (root[i]) {
				dfs1(i, 0);
			}
		}
		cin >> m;
		ans.assign(m + 1, 0);
		for (int i = 1, u, k, kfather; i <= m; i++) {
			cin >> u >> k;
			kfather = kAncestor(u, k);
			if (kfather != 0) {
				addQuestion(kfather, i, k);
			}
		}
		for (int i = 1; i <= n; i++) {
			if (root[i]) {
				dfs2(i, 0);
			}
		}
		for (int i = 1; i <= m; i++) {
			if (ans[i] == 0) {
				cout << "0 ";
			} else {
				cout << (ans[i] - 1) << " ";
			}
		}
		cout << "\n";
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code05_BloodCousins1().solve();
	return 0;
}
