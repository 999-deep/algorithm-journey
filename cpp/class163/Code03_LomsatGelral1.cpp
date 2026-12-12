// 主导颜色累加和
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每个节点给定一种颜色值，主导颜色累加和定义如下
// 以x为头的子树上，哪种颜色出现最多，那种颜色就是主导颜色，主导颜色可能不止一种
// 所有主导颜色的值累加起来，每个主导颜色只累加一次，就是该子树的主导颜色累加和
// 打印1~n每个节点为头的子树的主导颜色累加和
// 1 <= n、颜色值 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF600E
// 测试链接 : https://codeforces.com/problemset/problem/600/E
//
// 对应 Java 文件 : class163/Code03_LomsatGelral1.java
//
// 这题是 DSU on Tree 最经典的入门题，重点在 effect 多带一个参数 h：
//   普通颜色题给 u 的子树贡献信息时，只需要改全局 colorCnt；
//   这题「谁是主导色」是跟着某个具体子树走的，所以要知道「替谁统计」。
//   dfs2(u) 先算重儿子并保留它的统计表，于是 maxCnt[u] / ans[u] 直接从 son 抄过来，
//   再拿自己的颜色、再拿每个轻儿子树去 effect(·, u) —— 全都累加到 u 这张表上。
//   cancel 只负责把 colorCnt 抹干净，maxCnt 抹自己那一格。

/*<tests>
case 1（CF600E 官方样例）:
4
1 2 3 4
1 2
2 3
2 4
----
10 9 3 4

case 2（单点）:
1
7
----
7
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;

struct Code03_LomsatGelral1 {

	int n = 0;

	vector<int> color;
	vector<vector<int>> g;

	vector<int> fa, siz, son;

	// colorCnt[c] = 颜色 c 在当前统计表里出现几次
	// maxCnt[u]  = 子树 u 里出现次数的最大值
	// ans[u]     = 子树 u 里所有出现 maxCnt[u] 次的颜色值之和
	vector<int> colorCnt, maxCnt;
	vector<long long> ans;

	void init(int n_) {
		n = n_;
		color.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		fa.assign(n + 1, 0);
		siz.assign(n + 1, 0);
		son.assign(n + 1, 0);
		colorCnt.assign(MAXN, 0);
		maxCnt.assign(n + 1, 0);
		ans.assign(n + 1, 0);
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

	// 把 u 这棵子树整个灌进「h 这张统计表」里
	void effect(int u, int h) {
		colorCnt[color[u]]++;
		if (colorCnt[color[u]] == maxCnt[h]) {
			ans[h] += color[u];
		} else if (colorCnt[color[u]] > maxCnt[h]) {
			maxCnt[h] = colorCnt[color[u]];
			ans[h] = color[u];
		}
		for (int v : g[u]) {
			if (v != fa[u]) {
				effect(v, h);
			}
		}
	}

	void cancel(int u) {
		colorCnt[color[u]] = 0;
		maxCnt[u] = 0;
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
		// 重儿子的统计表整个继承下来
		maxCnt[u] = maxCnt[son[u]];
		ans[u] = ans[son[u]];
		colorCnt[color[u]]++;
		if (colorCnt[color[u]] == maxCnt[u]) {
			ans[u] += color[u];
		} else if (colorCnt[color[u]] > maxCnt[u]) {
			maxCnt[u] = colorCnt[color[u]];
			ans[u] = color[u];
		}
		for (int v : g[u]) {
			if (v != fa[u] && v != son[u]) {
				effect(v, u);
			}
		}
		if (keep == 0) {
			cancel(u);
		}
	}

	void solve() {
		cin >> n;
		init(n);
		for (int i = 1; i <= n; i++) {
			cin >> color[i];
		}
		for (int i = 1, u, v; i < n; i++) {
			cin >> u >> v;
			addEdge(u, v);
			addEdge(v, u);
		}
		dfs1(1, 0);
		dfs2(1, 0);
		for (int i = 1; i <= n; i++) {
			cout << ans[i] << " ";
		}
		cout << "\n";
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code03_LomsatGelral1().solve();
	return 0;
}
