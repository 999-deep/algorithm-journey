// 路径最大值与累加和，java版 的 C++17 移植
// 一共有n个节点，给定n-1条边，节点连成一棵树，每个节点给定权值
// 一共有m条操作，每种操作是如下3种类型中的一种
// 操作 CHANGE x y : x的权值修改为y
// 操作 QMAX x y   : x到y的路径上，打印节点值的最大值
// 操作 QSUM x y   : x到y的路径上，打印节点值的累加和
// 1 <= n <= 3 * 10^4
// 0 <= m <= 2 * 10^5
// -30000 <= 节点权值 <= +30000
// 测试链接 : https://www.luogu.com.cn/problem/P2590
//
// 移植说明：
// 1. sum -> sumv、max -> maxv：java 能用 max 当字段名，C++ 会和 std::max 撞车。
// 2. 输入顺序照原 java：先 n，再 n 条边，再 n 个点权，再 m 条操作。
// 3. m = 0 时一条操作都没有，照样要能正常退出（原题允许 0 <= m）。
// 4. main 调迭代版 dfs3 / dfs4；递归版 dfs1 / dfs2 保留作对照。

#include <iostream>
#include <cstring>
#include <string>
#include <algorithm>

const int MAXN = 30001;
const int INF = 10000001;

int n, m;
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

int maxv[MAXN << 2];
int sumv[MAXN << 2];

void addEdge(int u, int v) {
	nxt[++cntg] = head[u];
	to[cntg] = v;
	head[u] = cntg;
}

// 递归版，C++可以通过，java会爆栈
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
	push(1, 0, -1);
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
	push(1, 1, -1);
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
	sumv[i] = sumv[i << 1] + sumv[i << 1 | 1];
	maxv[i] = std::max(maxv[i << 1], maxv[i << 1 | 1]);
}

void build(int l, int r, int i) {
	if (l == r) {
		sumv[i] = maxv[i] = arr[seg[l]];
	} else {
		int mid = (l + r) / 2;
		build(l, mid, i << 1);
		build(mid + 1, r, i << 1 | 1);
		up(i);
	}
}

void update(int jobi, int jobv, int l, int r, int i) {
	if (l == r) {
		sumv[i] = maxv[i] = jobv;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			update(jobi, jobv, l, mid, i << 1);
		} else {
			update(jobi, jobv, mid + 1, r, i << 1 | 1);
		}
		up(i);
	}
}

int queryMax(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return maxv[i];
	}
	int mid = (l + r) / 2;
	int ans = -INF;
	if (jobl <= mid) {
		ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
	}
	if (jobr > mid) {
		ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
	}
	return ans;
}

int querySum(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return sumv[i];
	}
	int mid = (l + r) / 2;
	int ans = 0;
	if (jobl <= mid) {
		ans += querySum(jobl, jobr, l, mid, i << 1);
	}
	if (jobr > mid) {
		ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
	}
	return ans;
}

void pointUpdate(int u, int v) {
	update(dfn[u], v, 1, n, 1);
}

int pathMax(int x, int y) {
	int ans = -INF;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans = std::max(ans, queryMax(dfn[top[y]], dfn[y], 1, n, 1));
			y = fa[top[y]];
		} else {
			ans = std::max(ans, queryMax(dfn[top[x]], dfn[x], 1, n, 1));
			x = fa[top[x]];
		}
	}
	ans = std::max(ans, queryMax(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), 1, n, 1));
	return ans;
}

int pathSum(int x, int y) {
	int ans = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] <= dep[top[y]]) {
			ans += querySum(dfn[top[y]], dfn[y], 1, n, 1);
			y = fa[top[y]];
		} else {
			ans += querySum(dfn[top[x]], dfn[x], 1, n, 1);
			x = fa[top[x]];
		}
	}
	ans += querySum(std::min(dfn[x], dfn[y]), std::max(dfn[x], dfn[y]), 1, n, 1);
	return ans;
}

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
	memset(maxv, 0, sizeof(maxv));
	memset(sumv, 0, sizeof(sumv));
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	std::cin >> n;
	for (int i = 1, u, v; i < n; i++) {
		std::cin >> u >> v;
		addEdge(u, v);
		addEdge(v, u);
	}
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	dfs3(); // dfs3() 等同于 dfs1(1, 0)，调用迭代版防止爆栈
	dfs4(); // dfs4() 等同于 dfs2(1, 1)，调用迭代版防止爆栈
	build(1, n, 1);
	std::cin >> m;
	std::string op;
	int x, y;
	for (int i = 1; i <= m; i++) {
		std::cin >> op >> x >> y;
		if (op == "CHANGE") {
			pointUpdate(x, y);
		} else if (op == "QMAX") {
			std::cout << pathMax(x, y) << "\n";
		} else {
			std::cout << pathSum(x, y) << "\n";
		}
	}
	return 0;
}
#endif