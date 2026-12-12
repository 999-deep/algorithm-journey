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
// 对应 Java 文件 : class163/Code03_LomsatGelral2.java（源码注释里的 C++ 版）
// 和 Code03_LomsatGelral1.cpp 逻辑完全一样，区别只有两点：
//   1）输入用 cin 关同步，替代 Java 的 StreamTokenizer
//   2）累加和用 long long —— 颜色值可以到 1e5，一棵子树里同频主导色很多时
//      答案会到 1e10 量级，int 会溢出，Java 那边也是 long[]
// ans 是 long long，colorCnt / maxCnt 仍然是 int，不要一起改成 long long，
// 否则 colorCnt 当下标去查表的常数会变大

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

struct Code03_LomsatGelral2 {

	int n = 0;

	vector<int> color;
	vector<vector<int>> g;

	vector<int> fa, siz, son;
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
	Code03_LomsatGelral2().solve();
	return 0;
}
