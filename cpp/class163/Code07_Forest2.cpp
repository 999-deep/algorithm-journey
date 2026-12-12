// 森林
// 一共有n个节点，编号1~n，初始时给定m条边，所有节点可能组成森林结构
// 每个节点都给定非负的点权，一共有t条操作，每条操作是如下两种类型中的一种
// 操作 Q x y k : 点x到点y路径上所有的权值中，打印第k小的权值是多少
//                题目保证x和y联通，并且路径上至少有k个点
// 操作 L x y   : 点x和点y之间连接一条边
//                题目保证操作后，所有节点仍然是森林
// 题目要求强制在线，请不要使用离线算法
// 1 <= n、m、t <= 8 * 10^4    点权 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3302
//
// 对应 Java 文件 : class163/Code07_Forest2.java（源码注释里的 C++ 版）
// 和 Code07_Forest1.cpp 的区别：这一份只留递归 dfs，没有手写栈的迭代版，
// 因为 C++ 的递归在 n = 8e4 的链上不爆栈（Java 才会爆）。
// 所以这份 .cpp 更像「能直接背下来的板子」：
//   kth        权值离散化后二分找名次
//   insert     可持久化线段树单点插入
//   query      四棵树做差找第 k 小
//   lca        倍增求最近公共祖先
//   queryKth   把上面两件事拼起来
//   dfs        建 root、dep、倍增表
//   connect    小并大，把小的那棵树拆了重 dfs
//   prepare    离散化 + 把所有树建起来

/*<tests>
case 1（强制在线，输入里的 x、y、k 都要异或上一次答案）:
1
3 1 3
1 2 3
1 2
Q 1 2 1
L 2 3
Q 0 2 3
----
1
2
</tests>*/

#include <bits/stdc++.h>
using namespace std;

const int MAXP = 20;

struct Code07_Forest2 {

	int n = 0, m = 0, t = 0;

	vector<int> arr;
	vector<int> sortedArr;
	int diff = 0;

	vector<vector<int>> g;

	vector<int> root;
	vector<int> left_, right_, siz;
	int cntt = 0;

	vector<int> dep;
	vector<array<int, MAXP>> stjump;

	vector<int> treeHead;
	vector<int> setSiz;

	void init(int n_) {
		n = n_;
		arr.assign(n + 1, 0);
		sortedArr.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		root.assign(n + 1, 0);
		int MAXT = (n + 5) * 110;
		left_.assign(MAXT, 0);
		right_.assign(MAXT, 0);
		siz.assign(MAXT, 0);
		cntt = 0;
		dep.assign(n + 1, 0);
		stjump.assign(n + 1, array<int, MAXP>());
		for (int i = 0; i <= n; i++) {
			stjump[i].fill(0);
		}
		treeHead.assign(n + 1, 0);
		setSiz.assign(n + 1, 0);
	}

	int kth(int num) {
		int l = 1, r = diff, mid;
		while (l <= r) {
			mid = (l + r) / 2;
			if (sortedArr[mid] == num) {
				return mid;
			} else if (sortedArr[mid] < num) {
				l = mid + 1;
			} else {
				r = mid - 1;
			}
		}
		return -1;
	}

	void addEdge(int u, int v) {
		g[u].push_back(v);
	}

	int insert(int jobi, int l, int r, int i) {
		int rt = ++cntt;
		left_[rt] = left_[i];
		right_[rt] = right_[i];
		siz[rt] = siz[i] + 1;
		if (l < r) {
			int mid = (l + r) / 2;
			if (jobi <= mid) {
				left_[rt] = insert(jobi, l, mid, left_[rt]);
			} else {
				right_[rt] = insert(jobi, mid + 1, r, right_[rt]);
			}
		}
		return rt;
	}

	int query(int jobk, int l, int r, int u, int v, int lca_, int lcafa) {
		if (l == r) {
			return l;
		}
		int lsize = siz[left_[u]] + siz[left_[v]] - siz[left_[lca_]] - siz[left_[lcafa]];
		int mid = (l + r) / 2;
		if (lsize >= jobk) {
			return query(jobk, l, mid, left_[u], left_[v], left_[lca_], left_[lcafa]);
		} else {
			return query(jobk - lsize, mid + 1, r, right_[u], right_[v], right_[lca_], right_[lcafa]);
		}
	}

	int lca(int a, int b) {
		if (dep[a] < dep[b]) {
			int tmp = a;
			a = b;
			b = tmp;
		}
		for (int p = MAXP - 1; p >= 0; p--) {
			if (dep[stjump[a][p]] >= dep[b]) {
				a = stjump[a][p];
			}
		}
		if (a == b) {
			return a;
		}
		for (int p = MAXP - 1; p >= 0; p--) {
			if (stjump[a][p] != stjump[b][p]) {
				a = stjump[a][p];
				b = stjump[b][p];
			}
		}
		return stjump[a][0];
	}

	int queryKth(int x, int y, int k) {
		int xylca = lca(x, y);
		int lcafa = stjump[xylca][0];
		int i = query(k, 1, diff, root[x], root[y], root[xylca], root[lcafa]);
		return sortedArr[i];
	}

	void dfs(int u, int fa, int treeh) {
		root[u] = insert(arr[u], 1, diff, root[fa]);
		dep[u] = dep[fa] + 1;
		treeHead[u] = treeh;
		setSiz[treeh]++;
		stjump[u][0] = fa;
		for (int p = 1; p < MAXP; p++) {
			stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
		}
		for (int v : g[u]) {
			if (v != fa) {
				dfs(v, u, treeh);
			}
		}
	}

	void connect(int x, int y) {
		addEdge(x, y);
		addEdge(y, x);
		int fx = treeHead[x];
		int fy = treeHead[y];
		if (setSiz[fx] >= setSiz[fy]) {
			dfs(y, x, fx);
		} else {
			dfs(x, y, fy);
		}
	}

	void prepare() {
		for (int i = 1; i <= n; i++) {
			sortedArr[i] = arr[i];
		}
		sort(sortedArr.begin() + 1, sortedArr.begin() + n + 1);
		diff = 1;
		for (int i = 2; i <= n; i++) {
			if (sortedArr[diff] != sortedArr[i]) {
				sortedArr[++diff] = sortedArr[i];
			}
		}
		for (int i = 1; i <= n; i++) {
			arr[i] = kth(arr[i]);
		}
		for (int i = 1; i <= n; i++) {
			if (treeHead[i] == 0) {
				dfs(i, 0, i);
			}
		}
	}

	void solve() {
		int testcase;
		cin >> testcase >> n >> m >> t;
		init(n);
		for (int i = 1; i <= n; i++) {
			cin >> arr[i];
		}
		for (int i = 1, u, v; i <= m; i++) {
			cin >> u >> v;
			addEdge(u, v);
			addEdge(v, u);
		}
		prepare();
		char op;
		int x, y, k, lastAns = 0;
		for (int i = 1; i <= t; i++) {
			cin >> op >> x >> y;
			x ^= lastAns;
			y ^= lastAns;
			if (op == 'Q') {
				cin >> k;
				k ^= lastAns;
				lastAns = queryKth(x, y, k);
				cout << lastAns << "\n";
			} else {
				connect(x, y);
			}
		}
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	Code07_Forest2().solve();
	return 0;
}