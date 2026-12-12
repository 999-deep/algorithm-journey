// 树上启发式合并（DSU on Tree）模版题
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每个节点给定一种颜色值，一共有m条查询，每条查询给定参数x
// 每条查询打印x为头的子树上，一共有多少种不同的颜色
// 1 <= n、m、颜色值 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/U41492
//
// 对应 Java 文件 : class163/Code01_DsuOnTree1.java
// 这一版是「真撤销」写法：cancel 把 colorCnt 一路减回去，diffColors 跟着减
// 复杂度 O(n log n)：每个节点只会在祖先的轻边上被重复贡献，轻边最多 log n 条

/*<tests>
case 1:
7
1 2
1 3
2 4
2 5
3 6
3 7
1 2 1 2 3 4 3
7
1
2
3
4
5
6
7
----
4
2
3
1
1
1
1

case 2（单节点边界）:
1
5
1
1
----
1
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;

struct Code01_DsuOnTree1 {

	int n = 0, m = 0;

	// 每个节点的颜色
	vector<int> arr;

	// 邻接表，等价于 Java 里的链式前向星
	vector<vector<int>> g;

	// 树链剖分
	vector<int> fa, siz, son;

	// 树上启发式合并
	// colorCnt[i] = j，表示 i 这种颜色出现了 j 次
	vector<int> colorCnt;
	vector<int> ans;
	int diffColors = 0;

	void init(int n_) {
		n = n_;
		arr.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		fa.assign(n + 1, 0);
		siz.assign(n + 1, 0);
		son.assign(n + 1, 0);
		// 颜色值可以到 1e5，跟 n 无关，所以按上界开
		colorCnt.assign(MAXN, 0);
		ans.assign(n + 1, 0);
		diffColors = 0;
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

	// 重链剖分
	void dfs1(int u, int f) {
		fa[u] = f;
		siz[u] = 1;
		for (int v : g[u]) {
			if (v != f) {
				dfs1(v, u);
			}
		}
		for (int v : g[u]) {
			if (v != f) {
				siz[u] += siz[v];
				if (son[u] == 0 || siz[son[u]] < siz[v]) {
					son[u] = v;
				}
			}
		}
	}

	// 子树 u 每个节点贡献信息
	void effect(int u) {
		if (++colorCnt[arr[u]] == 1) {
			diffColors++;
		}
		for (int v : g[u]) {
			if (v != fa[u]) {
				effect(v);
			}
		}
	}

	// 子树 u 每个节点取消贡献
	void cancel(int u) {
		if (--colorCnt[arr[u]] == 0) {
			diffColors--;
		}
		for (int v : g[u]) {
			if (v != fa[u]) {
				cancel(v);
			}
		}
	}

	// 树上启发式合并的过程
	void dfs2(int u, int keep) {
		// 遍历轻儿子的子树，统计子树的答案，然后取消贡献
		for (int v : g[u]) {
			if (v != fa[u] && v != son[u]) {
				dfs2(v, 0);
			}
		}
		// 遍历重儿子的子树，统计子树的答案，然后保留贡献
		if (son[u] != 0) {
			dfs2(son[u], 1);
		}
		// 当前节点贡献信息
		if (++colorCnt[arr[u]] == 1) {
			diffColors++;
		}
		// 遍历轻儿子的子树，重新贡献一遍
		for (int v : g[u]) {
			if (v != fa[u] && v != son[u]) {
				effect(v);
			}
		}
		// 记录子树 u 的答案
		ans[u] = diffColors;
		// 如果 u 是上级节点的轻儿子，子树 u 的贡献取消，否则保留
		if (keep == 0) {
			cancel(u);
		}
	}

	void solve() {
		cin >> n;
		init(n);
		for (int i = 1, u, v; i < n; i++) {
			cin >> u >> v;
			addEdge(u, v);
			addEdge(v, u);
		}
		for (int i = 1; i <= n; i++) {
			cin >> arr[i];
		}
		dfs1(1, 0);
		dfs2(1, 0);
		cin >> m;
		for (int i = 1, cur; i <= m; i++) {
			cin >> cur;
			cout << ans[cur] << "\n";
		}
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code01_DsuOnTree1().solve();
	return 0;
}
