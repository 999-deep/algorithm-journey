// 最长重排回文路径
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每条边上都有一个字符，字符范围[a~v]，字符一共22种，重排回文路径的定义如下
// 节点a到节点b的路径，如果所有边的字符收集起来，能重新排列成回文串，该路径是重排回文路径
// 打印1~n每个节点为头的子树中，最长重排回文路径的长度
// 1 <= n <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF741D
// 测试链接 : https://codeforces.com/problemset/problem/741/D
//
// 对应 Java 文件 : class163/Code06_RearrangePalindrome2.java（源码注释里的 C++ 版）
// 和 Code06_RearrangePalindrome1.cpp 逻辑完全一样，差别只在读入：
//   Java 版自己手写了 64KB 缓冲的 FastReader，C++ 版 cin 关同步就够快
// 两个容易写错的细节，两份都一样：
//   1）answerFromLight 里减的是 dep[u] * 2，因为 dep 存的是根到点的边数 + 1，
//      两条链拼起来要减掉两倍的公共前缀，也就是两倍的 dep[u]
//   2）cancel 只把碰到的 mask 置 0，不要 memset 整个 4e6 的 maxdep，
//      否则复杂度直接退化成 O(树的深度 * 4e6)

/*<tests>
case 1:
4
1 a
2 b
2 a
----
2 1 0 0
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXV = 22;
const int MAXMASK = 1 << MAXV;

struct Code06_RearrangePalindrome2 {

	int n = 0;

	vector<vector<int>> g;
	vector<vector<int>> w;

	vector<int> siz, dep, eor, son;

	vector<int> maxdep;
	vector<int> ans;

	void init(int n_) {
		n = n_;
		g.assign(n + 1, vector<int>());
		w.assign(n + 1, vector<int>());
		siz.assign(n + 1, 0);
		dep.assign(n + 1, 0);
		eor.assign(n + 1, 0);
		son.assign(n + 1, 0);
		maxdep.assign(MAXMASK, 0);
		ans.assign(n + 1, 0);
	}

	void addEdge(int u, int v, int weight) {
		g[u].push_back(v);
		w[u].push_back(weight);
	}

	void dfs1(int u, int d, int x) {
		siz[u] = 1;
		dep[u] = d;
		eor[u] = x;
		for (int i = 0; i < (int)g[u].size(); i++) {
			dfs1(g[u][i], d + 1, x ^ (1 << w[u][i]));
		}
		for (int i = 0; i < (int)g[u].size(); i++) {
			int v = g[u][i];
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}

	void effect(int u) {
		maxdep[eor[u]] = max(maxdep[eor[u]], dep[u]);
		for (int v : g[u]) {
			effect(v);
		}
	}

	void cancel(int u) {
		maxdep[eor[u]] = 0;
		for (int v : g[u]) {
			cancel(v);
		}
	}

	void answerFromLight(int light, int u) {
		if (maxdep[eor[light]] != 0) {
			ans[u] = max(ans[u], maxdep[eor[light]] + dep[light] - dep[u] * 2);
		}
		for (int i = 0; i < MAXV; i++) {
			if (maxdep[eor[light] ^ (1 << i)] != 0) {
				ans[u] = max(ans[u], maxdep[eor[light] ^ (1 << i)] + dep[light] - dep[u] * 2);
			}
		}
		for (int v : g[light]) {
			answerFromLight(v, u);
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
		// 每一个儿子的子树，里得到的答案
		for (int v : g[u]) {
			ans[u] = max(ans[u], ans[v]);
		}
		// 选择当前节点，再选择重儿子树上的任意一点，得到的答案
		if (maxdep[eor[u]] != 0) {
			ans[u] = max(ans[u], maxdep[eor[u]] - dep[u]);
		}
		for (int i = 0; i < MAXV; i++) {
			if (maxdep[eor[u] ^ (1 << i)] != 0) {
				ans[u] = max(ans[u], maxdep[eor[u] ^ (1 << i)] - dep[u]);
			}
		}
		maxdep[eor[u]] = max(maxdep[eor[u]], dep[u]);
		// 已经遍历过的部分 × 正在并入的轻儿子，配对更新答案，然后并进表里
		for (int v : g[u]) {
			if (v != son[u]) {
				answerFromLight(v, u);
				effect(v);
			}
		}
		if (keep == 0) {
			cancel(u);
		}
	}

	void solve() {
		cin >> n;
		init(n);
		for (int i = 2, fth; i <= n; i++) {
			char c;
			cin >> fth >> c;
			addEdge(fth, i, c - 'a');
		}
		dfs1(1, 1, 0);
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
	Code06_RearrangePalindrome2().solve();
	return 0;
}
