// 树上启发式合并（DSU on Tree）模版题
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每个节点给定一种颜色值，一共有m条查询，每条查询给定参数x
// 每条查询打印x为头的子树上，一共有多少种不同的颜色
// 1 <= n、m、颜色值 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/U41492
//
// 对应 Java 文件 : class163/Code01_DsuOnTree3.java
// 这个 Java 文件本身就是「把 C++ 版注释在 Java 里」的产物，注释里那段代码
// 跟 2 版的 dfs2 逻辑一模一样（cancel 清零 + diffColors 归零），
// 所以这里补出来的 .cpp 跟 Code01_DsuOnTree2.cpp 几乎一致，只为了跟 Java 文件一一对应
// 注释里保留了 C++ 版的原始变量名习惯：nxt 代表链式前向星的 next 指针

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

struct Code01_DsuOnTree3 {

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

	// 链式前向星在 C++ 里换成邻接表，语义不变：g[u] 是 u 的所有邻居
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
	Code01_DsuOnTree3().solve();
	return 0;
}
