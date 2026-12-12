// 最长重排回文路径
// 一共有n个节点，编号1~n，给定n-1条边，所有节点连成一棵树，1号节点为树头
// 每条边上都有一个字符，字符范围[a~v]，字符一共22种，重排回文路径的定义如下
// 节点a到节点b的路径，如果所有边的字符收集起来，能重新排列成回文串，该路径是重排回文路径
// 打印1~n每个节点为头的子树中，最长重排回文路径的长度
// 1 <= n <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF741D
// 测试链接 : https://codeforces.com/problemset/problem/741/D
//
// 对应 Java 文件 : class163/Code06_RearrangePalindrome1.java
//
// 三条主线，缺一条就错：
// 1）路径能不能重排成回文 <-> 路径上每种字符出现次数里最多一个奇数
//    所以用 22 位掩码 eor[u] 表示「根到 u 每条边字符的奇偶性」，异或就是路径
//    路径 u~v 合法 <-> eor[u] ^ eor[v] 的 popcount <= 1
// 2）最长重排回文路径 = 深度差最大的一对合法点
//    于是 maxdep[mask] = 「当前统计表里，掩码为 mask 的点里最深深度」
//    dfs2 里先继承重儿子，再按「u 自己 + 重儿子里任意点」「已经遍历过的部分 + 新并入的轻儿子点」
//    两种组合去更新 ans[u]
// 3）轻儿子的点要先用 answerFromLight 结算（此时表里只有 u、重儿子、之前处理过的轻儿子），
//    再用 effect 并进表里 —— 顺序反了就把「同一棵子树内部的点对」当成答案了
// maxdep 大小是 1 << 22 = 4194304，16MB，掩码就是下标，不需要 map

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

struct Code06_RearrangePalindrome1 {

	int n = 0;

	vector<vector<int>> g;
	vector<vector<int>> w;   // w[u][i] 是 g[u][i] 这条边的字符编号

	vector<int> siz, dep, eor, son;

	// maxdep[mask] = 当前统计表里，根到点异或值等于 mask 的点中最大的深度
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

	// dep 从 1 开始，eor[1] = 0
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

	// 拿轻儿子 light 里的每个点，去和「表里已有的点」配对，更新子树 u 的答案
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
		// 枚举所有可能得到的异或值
		if (maxdep[eor[u]] != 0) {
			ans[u] = max(ans[u], maxdep[eor[u]] - dep[u]);
		}
		for (int i = 0; i < MAXV; i++) {
			if (maxdep[eor[u] ^ (1 << i)] != 0) {
				ans[u] = max(ans[u], maxdep[eor[u] ^ (1 << i)] - dep[u]);
			}
		}
		// 当前点的异或值，更新最大深度信息
		maxdep[eor[u]] = max(maxdep[eor[u]], dep[u]);
		// 选择遍历过的部分里的任意一点，再选择当前遍历到的子树里的任意一点，得到的答案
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
	Code06_RearrangePalindrome1().solve();
	return 0;
}
