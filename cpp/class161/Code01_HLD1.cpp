// 重链剖分模版题，java版 的 C++17 移植
// 一共有n个节点，给定n-1条边，节点连成一棵树
// 给定每个节点的初始权值，给定树的头节点编号root
// 一共有m条操作，每种操作是如下4种类型中的一种
// 操作 1 x y v : x到y的路径上，每个节点值增加v
// 操作 2 x y   : x到y的路径上，打印所有节点值的累加和
// 操作 3 x v   : x为头的子树上，每个节点值增加v
// 操作 4 x     : x为头的子树上，打印所有节点值的累加和
// 1 <= n、m <= 10^5
// 1 <= MOD <= 2^30
// 输入的值都为int类型
// 查询操作时，打印(查询结果 % MOD)，题目会给定MOD值
// 测试链接 : https://www.luogu.com.cn/problem/P3384
//
// 移植说明（与 java 版逐行对应，逻辑未改）：
// 1. next -> nxt，避开 std::next；MAXN、MAXN<<2 的数组尺寸保持原样。
// 2. 类字段全部提为全局变量；java 的 static 数组天然零初始化，C++ 的 BSS 也是，
//    需要复用时统一走 init()，不在各函数里散落清零。
// 3. main 里调的是迭代版 dfs3 / dfs4（java 递归版在 1e5 深链上会爆栈）；
//    递归版 dfs1 / dfs2 原样保留，作为对照，不参与运行。
// 4. 输出用 "\n" 代替 println，避免 endl 的强制 flush。

#include <iostream>
#include <cstring>
#include <algorithm>

const int MAXN = 100001;

int n, m, root, MOD;
int arr[MAXN];

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int seg[MAXN];
int cntd = 0;

long long sum[MAXN << 2];
long long addTag[MAXN << 2];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 递归版，C++可以通过，java会爆栈
// 来到节点u，节点u树上的父节点是f
// dfs1的过程去设置 fa dep siz son
void dfs1(int u, int f) {
	fa[u] = f;
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			dfs1(v, u);
		}
	}
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != f) {
			siz[u] += siz[v];
			if (son[u] == 0 || siz[son[u]] < siz[v]) {
				son[u] = v;
			}
		}
	}
}

// 递归版，C++可以通过，java会爆栈
// 来到节点u，节点u所在重链的头节点是t
// dfs2的过程去设置 top dfn seg
void dfs2(int u, int t) {
	top[u] = t;
	dfn[u] = ++cntd;
	seg[cntd] = u;
	if (son[u] == 0) {
		return;
	}
	dfs2(son[u], t);
	for (int e = head[u], v; e > 0; e = nxt[e]) {
		v = to[e];
		if (v != fa[u] && v != son[u]) {
			dfs2(v, v);
		}
	}
}

// 手写栈，替代递归：fse[i] = {当前节点, 关键值, 边的游标}
// 讲解118 讲了从递归版改迭代版的通用套路
int fse[MAXN][3];

int stacksize, first, second, edge;

void push(int fir, int sec, int edg) {
	fse[stacksize][0] = fir;
	fse[stacksize][1] = sec;
	fse[stacksize][2] = edg;
	stacksize++;
}

void pop() {
	--stacksize;
	first = fse[stacksize][0];
	second = fse[stacksize][1];
	edge = fse[stacksize][2];
}

// dfs1的迭代版
void dfs3() {
	stacksize = 0;
	push(root, 0, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) {
			fa[first] = second;
			dep[first] = dep[second] + 1;
			siz[first] = 1;
			edge = head[first];
		} else {
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != second) {
				push(to[edge], first, -1);
			}
		} else {
			for (int e = head[first], v; e > 0; e = nxt[e]) {
				v = to[e];
				if (v != second) {
					siz[first] += siz[v];
					if (son[first] == 0 || siz[son[first]] < siz[v]) {
						son[first] = v;
					}
				}
			}
		}
	}
}

// dfs2的迭代版
void dfs4() {
	stacksize = 0;
	push(root, root, -1);
	while (stacksize > 0) {
		pop();
		if (edge == -1) { // edge == -1，表示第一次来到当前节点，并且先处理重儿子
			top[first] = second;
			dfn[first] = ++cntd;
			seg[cntd] = first;
			if (son[first] == 0) {
				continue;
			}
			push(first, second, -2);
			push(son[first], second, -1);
			continue;
		} else if (edge == -2) { // edge == -2，表示处理完当前节点的重儿子，回到了当前节点
			edge = head[first];
		} else { // edge >= 0, 继续处理其他的边
			edge = nxt[edge];
		}
		if (edge != 0) {
			push(first, second, edge);
			if (to[edge] != fa[first] && to[edge] != son[first]) {
				push(to[edge], to[edge], -1);
			}
		}
	}
}

void up(int i) {
	sum[i] = (sum[i << 1] + sum[i << 1 | 1]) % MOD;
}

void lazy(int i, long long v, int len) {
	sum[i] = (sum[i] + v * len) % MOD;
	addTag[i] = (addTag[i] + v) % MOD;
}

void down(int i, int ln, int rn) {
	if (addTag[i] != 0) {
		lazy(i << 1, addTag[i], ln);
		lazy(i << 1 | 1, addTag[i], rn);
		addTag[i] = 0;
	}
}

void build(int l, int r, int i) {
	if (l == r) {
		sum[i] = arr[seg[l]] % MOD;
	} else {
		int mid = (l + r) / 2;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
}

void add(int jobl, int jobr, int jobv, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		lazy(i, jobv, r - l + 1);
	} else {
		int mid = (l + r) / 2;
		down(i, mid - l + 1, r - mid);
		if (jobl <= mid) {
			add(jobl, jobr, jobv, l, mid, i << 1);
		}
		if (jobr > mid) {
			add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

long long query(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sum[i];
	}
	int mid = (l + r) / 2;
	down(i, mid - l + 1, r - mid);
	long long ans = 0;
	if (jobl <= mid) {
		ans = (ans + query(jobl, jobr, l, mid, i << 1)) % MOD;
	}
	if (jobr > mid) {
		ans = (ans + query(jobl, jobr, mid + 1, r, i << 1 | 1)) % MOD;
	}
	return ans;
}

// 从x到y的路径上，所有节点的值增加v
void pathAdd(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			add(dfn[top[y]], dfn[y], v, 1, n, 1);
			y = fa[top[y]];
		} else {
			add(dfn[top[x]], dfn[x], v, 1, n, 1);
			x = fa[top[x]];
		}
	}
	add(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), v, 1, n, 1);
}

// x的子树上，所有节点的值增加v
void subtreeAdd(int x, int v) {
	add(dfn[x], dfn[x] + siz[x] - 1, v, 1, n, 1);
}

// 从x到y的路径上，查询所有节点的累加和
long long pathSum(int x, int y) {
	long long ans = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = (ans + query(dfn[top[y]], dfn[y], 1, n, 1)) % MOD;
			y = fa[top[y]];
		} else {
			ans = (ans + query(dfn[top[x]], dfn[x], 1, n, 1)) % MOD;
			x = fa[top[x]];
		}
	}
	ans = (ans + query(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), 1, n, 1)) % MOD;
	return ans;
}

// x的子树上，查询所有节点的累加和
long long subtreeSum(int x) {
	return query(dfn[x], dfn[x] + siz[x] - 1, 1, n, 1);
}

// 复用同一份静态空间时清空状态（单次运行不需要，对拍时需要用）
void init() {
	cntg = 0;
	cntd = 0;
	stacksize = 0;
	memset(head, 0, sizeof(head));
	memset(fa, 0, sizeof(fa));
	memset(dep, 0, sizeof(dep));
	memset(siz, 0, sizeof(siz));
	memset(son, 0, sizeof(son));
	memset(top, 0, sizeof(top));
	memset(dfn, 0, sizeof(dfn));
	memset(seg, 0, sizeof(seg));
	memset(sum, 0, sizeof(sum));
	memset(addTag, 0, sizeof(addTag));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n >> m >> root >> MOD;
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	dfs3(); // dfs3() 等同于 dfs1(root, 0)，调用迭代版防止爆栈
	dfs4(); // dfs4() 等同于 dfs2(root, root)，调用迭代版防止爆栈
	build(1, n, 1);
	for (int i = 1, op, x, y, v; i <= m; i++) {
		std::cin >> op;
		if (op == 1) {
			std::cin >> x >> y >> v;
			pathAdd(x, y, v);
		} else if (op == 2) {
			std::cin >> x >> y;
			std::cout << pathSum(x, y) << "\n";
		} else if (op == 3) {
			std::cin >> x >> v;
			subtreeAdd(x, v);
		} else {
			std::cin >> x;
			std::cout << subtreeSum(x) << "\n";
		}
	}
	return 0;
}
#endif
