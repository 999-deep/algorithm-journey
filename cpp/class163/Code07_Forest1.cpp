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
// 对应 Java 文件 : class163/Code07_Forest1.java
//
// 这题不是 dsu on tree，但用的是同一套「小并大」的思想，所以放在这一集：
//   每个点维护一棵「根到它的路径」上的可持久化权值线段树 root[u]
//   路径 u~v 的第 k 小 = 四棵树做差：root[u] + root[v] - root[lca] - root[fa[lca]]
//   连接两棵树时，把「小树」整棵拆了重新 dfs，重建它每个点的 root
//   每次合并的代价是 O(小树大小 * log n)，每个点最多被重造 log n 次，总 O(n log^2 n)
// 两个 dfs 版本都留着：
//   dfs1 是递归版，Java 上会爆栈，C++ 也能过但没必要
//   dfs2 是手写栈的迭代版（来自讲解 118 的改法），connect 里真正用的是它
// 栈帧是 4 个数：(节点, 父亲, 所在树的头, 边指针)
//   edge == -1 表示第一次来到这个点，要做「建 root、算 dep、填倍增表」这套初始化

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

struct Code07_Forest1 {

	int n = 0, m = 0, t = 0;

	vector<int> arr;        // 点权，离散化后是名次
	vector<int> sortedArr;  // 离散化用的有序数组
	int diff = 0;           // 不同权值的个数

	vector<vector<int>> g;

	// 可持久化权值线段树
	vector<int> root;       // root[u] = 点 u 那棵线段树的根
	vector<int> left, right, siz;
	int cntt = 0;

	vector<int> dep;
	vector<array<int, MAXP>> stjump;

	vector<int> treeHead;
	vector<int> setSiz;

	// 手写栈：(节点, 父亲, 所在树的头, 边指针)
	vector<array<int, 4>> stk;
	int stackSize = 0, cur = 0, father = 0, treehead = 0, edge = 0;

	void init(int n_) {
		n = n_;
		arr.assign(n + 1, 0);
		sortedArr.assign(n + 1, 0);
		g.assign(n + 1, vector<int>());
		root.assign(n + 1, 0);
		// 每个点每插入一次要新建 O(log n) 个节点，110 倍是老师留的余量
		int MAXT = (n + 5) * 110;
		left.assign(MAXT, 0);
		right.assign(MAXT, 0);
		siz.assign(MAXT, 0);
		cntt = 0;
		dep.assign(n + 1, 0);
		stjump.assign(n + 1, array<int, MAXP>());
		for (int i = 0; i <= n; i++) {
			stjump[i].fill(0);
		}
		treeHead.assign(n + 1, 0);
		setSiz.assign(n + 1, 0);
		stk.assign(n + 2, {0, 0, 0, 0});
		stackSize = 0;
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
		left[rt] = left[i];
		right[rt] = right[i];
		siz[rt] = siz[i] + 1;
		if (l < r) {
			int mid = (l + r) / 2;
			if (jobi <= mid) {
				left[rt] = insert(jobi, l, mid, left[rt]);
			} else {
				right[rt] = insert(jobi, mid + 1, r, right[rt]);
			}
		}
		return rt;
	}

	int query(int jobk, int l, int r, int u, int v, int lca, int lcafa) {
		if (l == r) {
			return l;
		}
		int lsize = siz[left[u]] + siz[left[v]] - siz[left[lca]] - siz[left[lcafa]];
		int mid = (l + r) / 2;
		if (lsize >= jobk) {
			return query(jobk, l, mid, left[u], left[v], left[lca], left[lcafa]);
		} else {
			return query(jobk - lsize, mid + 1, r, right[u], right[v], right[lca], right[lcafa]);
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

	// 递归版，C++ 可以通过，Java 无法通过，递归会爆栈
	void dfs1(int u, int fa, int treeh) {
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
				dfs1(v, u, treeh);
			}
		}
	}

	void push(int cur_, int father_, int treehead_, int edge_) {
		stk[stackSize][0] = cur_;
		stk[stackSize][1] = father_;
		stk[stackSize][2] = treehead_;
		stk[stackSize][3] = edge_;
		stackSize++;
	}

	void pop() {
		--stackSize;
		cur = stk[stackSize][0];
		father = stk[stackSize][1];
		treehead = stk[stackSize][2];
		edge = stk[stackSize][3];
	}

	// dfs1 的迭代版
	void dfs2(int i, int fa, int treeh) {
		stackSize = 0;
		push(i, fa, treeh, -1);
		while (stackSize > 0) {
			pop();
			int deg = (int)g[cur].size();
			if (edge == -1) {
				root[cur] = insert(arr[cur], 1, diff, root[father]);
				dep[cur] = dep[father] + 1;
				treeHead[cur] = treehead;
				setSiz[treehead]++;
				stjump[cur][0] = father;
				for (int p = 1; p < MAXP; p++) {
					stjump[cur][p] = stjump[stjump[cur][p - 1]][p - 1];
				}
				edge = deg == 0 ? 0 : 1;
			} else {
				edge = edge < deg ? edge + 1 : 0;
			}
			if (edge != 0) {
				push(cur, father, treehead, edge);
				int v = g[cur][edge - 1];
				if (v != father) {
					push(v, cur, treehead, -1);
				}
			}
		}
	}

	// x 所在的树和 y 所在的树，合并成一棵树
	void connect(int x, int y) {
		addEdge(x, y);
		addEdge(y, x);
		int fx = treeHead[x];
		int fy = treeHead[y];
		if (setSiz[fx] >= setSiz[fy]) {
			dfs2(y, x, fx);
		} else {
			dfs2(x, y, fy);
		}
	}

	// 离散化 + 每棵子树建立可持久化线段树 + 记录每棵树的大小和头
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
				dfs2(i, 0, i);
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
	Code07_Forest1().solve();
	return 0;
}