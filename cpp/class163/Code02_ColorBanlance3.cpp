// 颜色平衡的子树
// 一共有n个节点，编号1~n，给定每个节点的颜色值和父亲节点编号
// 输入保证所有节点一定组成一棵树，并且1号节点是树头
// 如果一棵子树中，存在的每种颜色的节点个数都相同，这棵子树叫颜色平衡树
// 打印整棵树中有多少个子树是颜色平衡树
// 1 <= n、颜色值 <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P9233
//
// 对应 Java 文件 : class163/Code02_ColorBanlance3.java
// 这个 Java 文件里注释的就是 C++ 版，这里把它补成能直接编译的文件。
// C++ 版递归在 OJ 上能全过（Java 递归才爆栈），所以只保留递归写法，
// 迭代版在 Code02_ColorBanlance2.cpp，两份对照看「手写栈」怎么改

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

struct Code02_ColorBanlance3 {

	int n = 0;

	vector<int> color;
	vector<vector<int>> g;

	vector<int> siz, son;
	vector<int> colorCnt, colorNum;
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
		// 平衡判据：u 那种颜色的出现次数 × 该出现次数的颜色种数 == 子树大小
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
	Code02_ColorBanlance3().solve();
	return 0;
}
