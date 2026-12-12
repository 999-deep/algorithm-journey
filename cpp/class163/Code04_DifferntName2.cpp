// 不同名字数量
// 一共有n个节点，编号1~n，给定每个节点的名字和父亲节点编号
// 名字是string类型，如果父亲节点编号为0，说明当前节点是某棵树的头节点
// 注意，n个节点组成的是森林结构，可能有若干棵树
// 一共有m条查询，每条查询 x k，含义如下
// 以x为头的子树上，到x距离为k的所有节点中，打印不同名字的数量
// 1 <= n、m <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF246E
// 测试链接 : https://codeforces.com/problemset/problem/246/E
//
// 对应 Java 文件 : class163/Code04_DifferntName2.java（源码注释里的 C++ 版）
// 和 Code04_DifferntName1.cpp 逻辑完全一样，差别只有读入：
//   Java 版带一个 Kattio（PrintWriter + StringTokenizer），C++ 版直接 cin 关同步
// 面试/手写要注意的点：
//   depSet 按深度开 n + 1 个 unordered_set，深度从 1 开始，dep[0] = 0 当哨兵
//   sizeOfDeep 里的 deep > n 保护不能省 —— 查询给的 k 可以把深度顶出树外

/*<tests>
case 1:
5
a 0
b 1
a 2
c 1
a 4
6
1 2
1 1
1 3
2 1
2 0
4 1
----
1
2
0
1
1
1
</tests>*/

#include <bits/stdc++.h>
using namespace std;

struct Code04_DifferntName2 {

	int n = 0, m = 0;

	unordered_map<string, int> nameId;
	vector<char> root;
	vector<int> id;

	vector<vector<int>> g;
	vector<vector<pair<int, int>>> qs;

	vector<int> fa, siz, dep, son;

	vector<unordered_set<int>> depSet;
	vector<int> ans;

	void init(int n_) {
		n = n_;
		root.assign(n + 1, 0);
		id.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		qs.assign(n + 1, vector<pair<int, int>>());
		fa.assign(n + 1, 0);
		siz.assign(n + 1, 0);
		dep.assign(n + 1, 0);
		son.assign(n + 1, 0);
		depSet.assign(n + 1, unordered_set<int>());
		ans.assign(1, 0);
	}

	int getNameId(const string &name) {
		auto it = nameId.find(name);
		if (it != nameId.end()) {
			return it->second;
		}
		int newId = (int)nameId.size() + 1;
		nameId[name] = newId;
		return newId;
	}

	void addId(int deep, int idx) {
		depSet[deep].insert(idx);
	}

	void removeId(int deep, int idx) {
		depSet[deep].erase(idx);
	}

	int sizeOfDeep(int deep) {
		if (deep > n) {
			return 0;
		}
		return (int)depSet[deep].size();
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

	void addQuestion(int u, int ansi, int k) {
		qs[u].push_back({ansi, k});
	}

	void dfs1(int u, int f) {
		fa[u] = f;
		siz[u] = 1;
		dep[u] = dep[f] + 1;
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

	void effect(int u) {
		addId(dep[u], id[u]);
		for (int v : g[u]) {
			effect(v);
		}
	}

	void cancel(int u) {
		removeId(dep[u], id[u]);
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
		addId(dep[u], id[u]);
		for (int v : g[u]) {
			if (v != son[u]) {
				effect(v);
			}
		}
		for (auto &q : qs[u]) {
			ans[q.first] = sizeOfDeep(dep[u] + q.second);
		}
		if (keep == 0) {
			cancel(u);
		}
	}

	void solve() {
		cin >> n;
		init(n);
		for (int i = 1, father; i <= n; i++) {
			string name;
			cin >> name >> father;
			id[i] = getNameId(name);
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
		for (int i = 1, node, k; i <= m; i++) {
			cin >> node >> k;
			addQuestion(node, i, k);
		}
		for (int i = 1; i <= n; i++) {
			if (root[i]) {
				dfs2(i, 0);
			}
		}
		for (int i = 1; i <= m; i++) {
			cout << ans[i] << "\n";
		}
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code04_DifferntName2().solve();
	return 0;
}
