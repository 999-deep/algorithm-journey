// 颜色平衡的子树
// 一共有n个节点，编号1~n，给定每个节点的颜色值和父亲节点编号
// 输入保证所有节点一定组成一棵树，并且1号节点是树头
// 如果一棵子树中，存在的每种颜色的节点个数都相同，这棵子树叫颜色平衡树
// 打印整棵树中有多少个子树是颜色平衡树
// 1 <= n、颜色值 <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9233
//
// 对应 Java 文件 : class163/Code02_ColorBanlance1.java（递归版）
// Java 版注释里说得很清楚：树太深时递归会爆栈，有两个测试用例过不了，
// 能全过的是迭代版 Code02_ColorBanlance2。C++ 版照样保留递归，
// 真要跑 n = 2e5 的链，得自己加 -Wl,--stack 或者换 2 版
//
// 这题在「不同颜色数」之外多维护了一张表：
//   colorCnt[c] = 颜色 c 出现了几次
//   colorNum[k] = 出现次数正好是 k 的颜色有几种
// 于是「子树是否平衡」判据变成一个乘法：
//   设 u 的颜色是 c，count = colorCnt[c]，g = colorNum[count]
//   若 count * g == siz[u]，说明所有颜色都恰好出现了 count 次
// 撤销时 colorCnt 减一，colorNum 在 k 和 k-1 之间搬一次家

/*<tests>
case 1:
5
1 0
1 1
2 1
2 2
1 2
----
3
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200001;

struct Code02_ColorBanlance1 {

	int n = 0;

	vector<int> color;
	vector<vector<int>> g;

	vector<int> siz, son;

	// colorCnt[i] = j，表示 i 这种颜色出现了 j 次
	// colorNum[i] = j，表示出现次数为 i 的颜色一共有 j 种
	vector<int> colorCnt, colorNum;

	// 颜色平衡子树的个数
	int ans = 0;

	void init(int n_) {
		n = n_;
		color.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		siz.assign(n + 1, 0);
		son.assign(n + 1, 0);
		colorCnt.assign(MAXN, 0);
		colorNum.assign(n + 2, 0);
		ans = 0;
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

	void dfs1(int u) {
		siz[u] = 1;
		for (int v : g[u]) {
			dfs1(v);
		}
		for (int v : g[u]) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}

	// 颜色 c 的出现次数从 k-1 变成 k：colorNum 把这一种颜色从 k-1 档搬到 k 档
	void effect(int u) {
		colorCnt[color[u]]++;
		colorNum[colorCnt[color[u]] - 1]--;
		colorNum[colorCnt[color[u]]]++;
		for (int v : g[u]) {
			effect(v);
		}
	}

	void cancel(int u) {
		colorCnt[color[u]]--;
		colorNum[colorCnt[color[u]] + 1]--;
		colorNum[colorCnt[color[u]]]++;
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
		colorCnt[color[u]]++;
		colorNum[colorCnt[color[u]] - 1]--;
		colorNum[colorCnt[color[u]]]++;
		for (int v : g[u]) {
			if (v != son[u]) {
				effect(v);
			}
		}
		if (colorCnt[color[u]] * colorNum[colorCnt[color[u]]] == siz[u]) {
			ans++;
		}
		if (keep == 0) {
			cancel(u);
		}
	}

	void solve() {
		cin >> n;
		init(n);
		for (int i = 1, father; i <= n; i++) {
			cin >> color[i] >> father;
			if (i != 1) {
				addEdge(father, i);
			}
		}
		dfs1(1);
		dfs2(1, 0);
		cout << ans << "\n";
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code02_ColorBanlance1().solve();
	return 0;
}
