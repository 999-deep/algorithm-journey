// 树上启发式合并（DSU on Tree）模版题
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每个节点给定一种颜色值，一共有m条查询，每条查询给定参数x
// 每条查询打印x为头的子树上，一共有多少种不同的颜色
// 1 <= n、m、颜色值 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/U41492
//
// 对应 Java 文件 : class163/Code01_DsuOnTree2.java
// 和 1 版的唯一区别在 cancel 的语义：
//   1 版是「减法撤销」——colorCnt 一路 --，diffColors 跟着减，全程精确维护
//   2 版是「暴力清零」——cancel 直接把碰到的颜色 colorCnt 置 0，
//   并且进入 cancel 之前先把 diffColors 打成 0，
//   因为轻儿子取消之后，全局统计本来就该是空的，不需要逐个减回去
//   少了两处判断，常数更小，但要求「cancel 之前统计一定是干净的」这个不变量成立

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

struct Code01_DsuOnTree2 {

	int n = 0, m = 0;

	vector<int> arr;
	vector<vector<int>> g;

	vector<int> fa, siz, son;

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
		colorCnt.assign(MAXN, 0);
		ans.assign(n + 1, 0);
		diffColors = 0;
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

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

	// 出现任何颜色，直接把这个颜色的计数量重置为 0
	// 这里不维护 diffColors，交给调用方一次性清零
	void cancel(int u) {
		colorCnt[arr[u]] = 0;
		for (int v : g[u]) {
			if (v != fa[u]) {
				cancel(v);
			}
		}
	}

	void dfs2(int u, int keep) {
		for (int v : g[u]) {
			if (v != fa[u] && v != son[u]) {
				dfs2(v, 0);
			}
		}
		if (son[u] != 0) {
			dfs2(son[u], 1);
		}
		if (++colorCnt[arr[u]] == 1) {
			diffColors++;
		}
		for (int v : g[u]) {
			if (v != fa[u] && v != son[u]) {
				effect(v);
			}
		}
		ans[u] = diffColors;
		if (keep == 0) {
			// 直接把全局的不同颜色数量重置为 0
			diffColors = 0;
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
	Code01_DsuOnTree2().solve();
	return 0;
}
